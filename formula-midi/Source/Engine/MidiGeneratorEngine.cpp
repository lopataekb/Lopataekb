#include "MidiGeneratorEngine.h"
#include "ScaleQuantizer.h"
#include <algorithm>

namespace formula
{

namespace
{
    // GM drum map under the "middle C = C3" convention used in the brief
    // (Kick = C1, Snare/Clap = D1, Hi-Hat = F#1).
    constexpr int8_t kKickNote = 36;
    constexpr int8_t kHiHatNote = 42;
}

MidiPattern MidiGeneratorEngine::generate (const GenerationRequest& request,
                                            const StyleProfile& style,
                                            juce::Random& rng)
{
    MidiPattern pattern;
    pattern.genreId = style.id;
    pattern.rootMidiNote = request.rootMidiNote;
    pattern.stepsPerBar = request.stepsPerBar;
    pattern.bars = request.bars;
    pattern.bpm = style.defaultBpm;
    pattern.seed = (uint64_t) rng.nextInt64();

    const GenerationContext ctx { request.stepsPerBar, request.bars };

    const Scale* scale = Scales::findByName (request.scaleName);
    if (scale == nullptr)
        scale = &Scales::naturalMinor();

    const HarmonicContext harmony = HarmonicContext::build (request.rootMidiNote,
                                                             *scale,
                                                             style.chordIntervalsFromRoot,
                                                             style.harmonicChangeRateBarsPerChord,
                                                             request.bars);

    auto kick = generateKick (style, ctx, rng);
    pattern.lane (InstrumentLane::HiHat)   = generateHiHat (style, ctx, rng);
    pattern.lane (InstrumentLane::BassSub) = generateBassSub (style, ctx, harmony, kick);
    pattern.lane (InstrumentLane::Chord)   = generateChord (style, ctx, harmony);
    pattern.lane (InstrumentLane::Kick)    = std::move (kick);

    // Not yet implemented for any genre (see Step 2 follow-up) — kept as
    // explicit empty lanes so the sequencer/exporter/preview pipeline
    // always has all nine lanes to iterate over.
    pattern.lane (InstrumentLane::SnareClap)  = generateStub (InstrumentLane::SnareClap, ctx.stepsPerBar);
    pattern.lane (InstrumentLane::Percussion) = generateStub (InstrumentLane::Percussion, ctx.stepsPerBar);
    pattern.lane (InstrumentLane::BassMid)    = generateStub (InstrumentLane::BassMid, ctx.stepsPerBar);
    pattern.lane (InstrumentLane::Pad)        = generateStub (InstrumentLane::Pad, ctx.stepsPerBar);
    pattern.lane (InstrumentLane::Melody)     = generateStub (InstrumentLane::Melody, ctx.stepsPerBar);

    return pattern;
}

LanePattern MidiGeneratorEngine::generateKick (const StyleProfile& style,
                                                const GenerationContext& ctx,
                                                juce::Random& rng)
{
    LanePattern lane;
    lane.lane = InstrumentLane::Kick;
    lane.stepsPerBar = ctx.stepsPerBar;

    for (int bar = 0; bar < ctx.bars; ++bar)
    {
        const int barOffset = bar * ctx.stepsPerBar;
        const bool dropThisBar = style.kickDropCandidateStep >= 0
                                  && rng.nextFloat() < style.kickDropProbability;

        for (int canonicalStep : style.kickCanonicalSteps)
        {
            if (dropThisBar && canonicalStep == style.kickDropCandidateStep)
                continue;

            const bool accented = std::find (style.kickAccentCanonicalSteps.begin(),
                                              style.kickAccentCanonicalSteps.end(),
                                              canonicalStep) != style.kickAccentCanonicalSteps.end();

            const int jitter = style.kickVelocityJitter > 0
                                ? rng.nextInt (style.kickVelocityJitter * 2 + 1) - style.kickVelocityJitter
                                : 0;
            const int velocity = style.kickVelocityBase + jitter
                                  + (accented ? style.kickAccentVelocityBoost : 0);

            MidiStepEvent ev;
            ev.stepIndex = barOffset + rescaleCanonicalStep (canonicalStep, ctx.stepsPerBar);
            ev.midiNote = kKickNote;
            ev.velocity = (uint8_t) juce::jlimit (1, 127, velocity);
            ev.accent = accented;
            ev.gateLengthInSteps = 1.0f;
            lane.events.push_back (ev);
        }
    }

    return lane;
}

LanePattern MidiGeneratorEngine::generateHiHat (const StyleProfile& style,
                                                 const GenerationContext& ctx,
                                                 juce::Random& rng)
{
    LanePattern lane;
    lane.lane = InstrumentLane::HiHat;
    lane.stepsPerBar = ctx.stepsPerBar;

    for (int bar = 0; bar < ctx.bars; ++bar)
    {
        const int barOffset = bar * ctx.stepsPerBar;

        for (int canonicalStep : style.hatPrimaryCanonicalSteps)
        {
            MidiStepEvent ev;
            ev.stepIndex = barOffset + rescaleCanonicalStep (canonicalStep, ctx.stepsPerBar);
            ev.midiNote = kHiHatNote;
            ev.velocity = (uint8_t) juce::jlimit (1, 127, 95 + rng.nextInt (11));
            ev.microTimingOffsetSteps = style.hatSwingFractionOfStep;
            ev.gateLengthInSteps = 0.5f;
            lane.events.push_back (ev);
        }

        for (int canonicalStep : style.hatTextureCanonicalSteps)
        {
            if (rng.nextFloat() >= style.hatTextureProbability)
                continue;

            MidiStepEvent ev;
            ev.stepIndex = barOffset + rescaleCanonicalStep (canonicalStep, ctx.stepsPerBar);
            ev.midiNote = kHiHatNote;
            ev.velocity = (uint8_t) juce::jlimit (1, 127, style.hatTextureVelocity + rng.nextInt (11) - 5);
            ev.gateLengthInSteps = 0.25f;
            lane.events.push_back (ev);
        }

        if (! style.hatPrimaryCanonicalSteps.empty() && rng.nextFloat() < style.hatRatchetProbability)
        {
            const int lastStep = ctx.stepsPerBar - 1;
            for (int r = 0; r < 3; ++r)
            {
                MidiStepEvent ev;
                ev.stepIndex = barOffset + lastStep;
                ev.midiNote = kHiHatNote;
                ev.velocity = (uint8_t) juce::jlimit (1, 127, 80 - r * 10);
                ev.microTimingOffsetSteps = r * 0.3f;   // fast retriggers within the step
                ev.gateLengthInSteps = 0.2f;
                lane.events.push_back (ev);
            }
        }
    }

    return lane;
}

LanePattern MidiGeneratorEngine::generateBassSub (const StyleProfile& style,
                                                   const GenerationContext& ctx,
                                                   const HarmonicContext& harmony,
                                                   const LanePattern& kick)
{
    LanePattern lane;
    lane.lane = InstrumentLane::BassSub;
    lane.stepsPerBar = ctx.stepsPerBar;

    if (style.subInterlock == BassInterlockMode::PumpingRetrigger)
    {
        for (size_t i = 0; i < kick.events.size(); ++i)
        {
            const auto& kickEv = kick.events[i];
            const int bar = kickEv.stepIndex / ctx.stepsPerBar;
            const int rootNote = harmony.chordAtBar (bar).rootMidiNote;
            const int nextStep = (i + 1 < kick.events.size())
                                      ? kick.events[i + 1].stepIndex
                                      : (bar + 1) * ctx.stepsPerBar;

            MidiStepEvent ev;
            ev.stepIndex = kickEv.stepIndex;
            ev.midiNote = (int8_t) rootNote;
            ev.velocity = 100;
            ev.microTimingOffsetSteps = 0.05f;   // just after the kick, not stacked on top of it
            ev.gateLengthInSteps = juce::jmax (0.5f, (float) (nextStep - kickEv.stepIndex) - 0.1f);
            lane.events.push_back (ev);
        }
    }
    else // SustainedDrone
    {
        for (const auto& chord : harmony.progression)
        {
            MidiStepEvent ev;
            ev.stepIndex = chord.startBar * ctx.stepsPerBar;
            ev.midiNote = (int8_t) chord.rootMidiNote;
            ev.velocity = 96;
            ev.gateLengthInSteps = (float) (chord.lengthBars * ctx.stepsPerBar);
            lane.events.push_back (ev);
        }
    }

    return lane;
}

LanePattern MidiGeneratorEngine::generateChord (const StyleProfile& style,
                                                 const GenerationContext& ctx,
                                                 const HarmonicContext& harmony)
{
    LanePattern lane;
    lane.lane = InstrumentLane::Chord;
    lane.stepsPerBar = ctx.stepsPerBar;

    for (int bar = 0; bar < ctx.bars; ++bar)
    {
        const auto& chord = harmony.chordAtBar (bar);
        const int barOffset = bar * ctx.stepsPerBar;

        for (int canonicalStep : style.chordCanonicalSteps)
        {
            const int stepIndex = barOffset + rescaleCanonicalStep (canonicalStep, ctx.stepsPerBar);

            for (int interval : chord.intervalsFromRoot)
            {
                MidiStepEvent ev;
                ev.stepIndex = stepIndex;
                ev.midiNote = (int8_t) (chord.rootMidiNote + 12 + interval);  // one octave above the sub
                ev.velocity = 90;
                ev.gateLengthInSteps = style.chordGateLengthInSteps;
                lane.events.push_back (ev);
            }
        }
    }

    return lane;
}

LanePattern MidiGeneratorEngine::generateStub (InstrumentLane lane, int stepsPerBar) const
{
    LanePattern p;
    p.lane = lane;
    p.stepsPerBar = stepsPerBar;
    return p;
}

} // namespace formula
