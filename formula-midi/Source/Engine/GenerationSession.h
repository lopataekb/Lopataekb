#pragma once

namespace formula
{

// Caps consecutive "Generate" hits per preset to discourage mindless
// clicking; changing any input parameter (genre, key, scale, steps) unlocks
// it again via onParametersChanged().
class GenerationSession
{
public:
    bool canGenerate() const noexcept   { return count < kMaxGenerations; }
    int remaining() const noexcept      { return kMaxGenerations - count; }
    int maxGenerations() const noexcept { return kMaxGenerations; }

    void registerGeneration() noexcept  { if (canGenerate()) ++count; }
    void onParametersChanged() noexcept { count = 0; }

private:
    static constexpr int kMaxGenerations = 12;
    int count = 0;
};

} // namespace formula
