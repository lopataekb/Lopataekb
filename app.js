const ITEMS = [
  { id: 1,  title: "Primary Button",   desc: "Solid action button with hover & focus states.",          tag: "Buttons",    emoji: "🔘", stars: 4.8, popular: 980,  newest: 3  },
  { id: 2,  title: "Icon Button",      desc: "Compact square button with SVG icon support.",            tag: "Buttons",    emoji: "⚡", stars: 4.5, popular: 720,  newest: 7  },
  { id: 3,  title: "Profile Card",     desc: "Avatar, name, role, and social links in one block.",      tag: "Cards",      emoji: "🪪", stars: 4.9, popular: 1450, newest: 1  },
  { id: 4,  title: "Stat Card",        desc: "Dashboard metric with trend indicator and sparkline.",    tag: "Cards",      emoji: "📊", stars: 4.7, popular: 1100, newest: 4  },
  { id: 5,  title: "Login Form",       desc: "Email + password form with validation and error states.", tag: "Forms",      emoji: "🔐", stars: 4.6, popular: 870,  newest: 6  },
  { id: 6,  title: "Search Field",     desc: "Expandable search input with autocomplete dropdown.",     tag: "Forms",      emoji: "🔍", stars: 4.8, popular: 990,  newest: 2  },
  { id: 7,  title: "Sidebar Nav",      desc: "Collapsible vertical navigation with icon + label.",      tag: "Navigation", emoji: "📂", stars: 4.7, popular: 1320, newest: 5  },
  { id: 8,  title: "Breadcrumb",       desc: "Accessible path trail with separator variants.",          tag: "Navigation", emoji: "🧭", stars: 4.3, popular: 540,  newest: 11 },
  { id: 9,  title: "Confirm Modal",    desc: "Accessible dialog with confirm/cancel actions.",          tag: "Modals",     emoji: "💬", stars: 4.6, popular: 760,  newest: 8  },
  { id: 10, title: "Image Lightbox",   desc: "Full-screen image viewer with keyboard navigation.",      tag: "Modals",     emoji: "🖼️", stars: 4.5, popular: 620,  newest: 9  },
  { id: 11, title: "Data Table",       desc: "Sortable, filterable table with pagination controls.",    tag: "Tables",     emoji: "📋", stars: 4.9, popular: 1600, newest: 10 },
  { id: 12, title: "Line Chart",       desc: "Responsive SVG chart with tooltip and legend support.",   tag: "Charts",     emoji: "📈", stars: 4.8, popular: 1200, newest: 12 },
];

const ACHIEVEMENTS = [
  { key: "first_save", threshold: 1,  icon: "💾", title: "First Save",   desc: "You saved your first component!" },
  { key: "collector",  threshold: 5,  icon: "🗂️", title: "Collector",    desc: "5 components saved — nice curation!" },
  { key: "curator",    threshold: 10, icon: "🏆", title: "Curator",      desc: "10 saves — you've built a real library!" },
  { key: "streak3",    streakMin: 3,  icon: "🔥", title: "On Fire",      desc: "3-day streak! You're building a habit." },
  { key: "streak7",    streakMin: 7,  icon: "⚡", title: "Weekly Habit", desc: "7 days in a row — unstoppable!" },
];

/* ── State ───────────────────────────────────────── */
let query     = "";
let activeTag = "";
let sortBy    = "popular";
let showSaved = false;
let favorites        = new Set();
let viewed           = [];
let streak           = { count: 0, lastVisit: null };
let earnedAchievements = new Set();

/* ── Persistence ─────────────────────────────────── */
function loadPersisted() {
  try {
    const f = localStorage.getItem("ds_favorites");
    if (f) favorites = new Set(JSON.parse(f));
    const v = localStorage.getItem("ds_viewed");
    if (v) viewed = JSON.parse(v);
    const a = localStorage.getItem("ds_achievements");
    if (a) earnedAchievements = new Set(JSON.parse(a));
    const s = localStorage.getItem("ds_streak");
    if (s) streak = JSON.parse(s);
  } catch (_) {}
}

function savePersisted() {
  localStorage.setItem("ds_favorites",    JSON.stringify([...favorites]));
  localStorage.setItem("ds_viewed",       JSON.stringify(viewed.slice(0, 20)));
  localStorage.setItem("ds_achievements", JSON.stringify([...earnedAchievements]));
  localStorage.setItem("ds_streak",       JSON.stringify(streak));
}

/* ── TRIGGER: Daily Streak ───────────────────────── */
function updateStreak() {
  const today     = new Date().toDateString();
  const yesterday = new Date(Date.now() - 86400000).toDateString();
  if (streak.lastVisit === today) return;
  streak.count = (streak.lastVisit === yesterday) ? (streak.count || 0) + 1 : 1;
  streak.lastVisit = today;
  savePersisted();
}

function renderStreak() {
  const el = document.getElementById("streak-badge");
  if (!el) return;
  if (streak.count >= 2) {
    el.textContent = `🔥 ${streak.count}`;
    el.style.display = "inline-flex";
  } else {
    el.style.display = "none";
  }
}

/* ── TRIGGER: Component of the Day ──────────────── */
function getDailyItem() {
  const dayIndex = Math.floor(Date.now() / 86400000) % ITEMS.length;
  return ITEMS[dayIndex];
}

function renderTriggerBanner() {
  const banner = document.getElementById("trigger-banner");
  if (!banner) return;
  const item   = getDailyItem();
  const isFaved = favorites.has(item.id);

  banner.innerHTML = `
    <div class="trigger-label">✦ Today's Pick</div>
    <div class="trigger-content">
      <span class="trigger-emoji">${item.emoji}</span>
      <div class="trigger-info">
        <div class="trigger-title">${item.title}</div>
        <div class="trigger-desc">${item.desc}</div>
      </div>
      <div class="trigger-actions">
        <button class="trigger-explore-btn" data-tag="${item.tag}">Explore ${item.tag}</button>
        <button class="trigger-fav-btn ${isFaved ? "active" : ""}" data-id="${item.id}" title="${isFaved ? "Remove from saved" : "Save"}">
          ${isFaved ? "♥" : "♡"}
        </button>
      </div>
    </div>
  `;

  banner.querySelector(".trigger-explore-btn").addEventListener("click", () => {
    showSaved = false;
    navExplore.classList.add("active");
    navSaved.classList.remove("active");
    activeTag = item.tag;
    document.querySelectorAll(".tag").forEach(t =>
      t.classList.toggle("active", t.dataset.tag === activeTag)
    );
    render();
    document.querySelector(".results-section").scrollIntoView({ behavior: "smooth" });
  });

  banner.querySelector(".trigger-fav-btn").addEventListener("click", e => {
    toggleFavorite(item.id, e.currentTarget);
    renderTriggerBanner();
  });
}

/* ── Filter / Sort ───────────────────────────────── */
function baseItems() {
  return showSaved ? ITEMS.filter(i => favorites.has(i.id)) : ITEMS;
}

function filtered() {
  return baseItems().filter(item => {
    const matchQuery = !query ||
      item.title.toLowerCase().includes(query) ||
      item.desc.toLowerCase().includes(query) ||
      item.tag.toLowerCase().includes(query);
    const matchTag = !activeTag || item.tag === activeTag;
    return matchQuery && matchTag;
  });
}

function sorted(items) {
  return [...items].sort((a, b) => {
    if (sortBy === "popular") return b.popular - a.popular;
    if (sortBy === "newest")  return a.newest  - b.newest;
    if (sortBy === "az")      return a.title.localeCompare(b.title);
    return 0;
  });
}

/* ── Render ──────────────────────────────────────── */
function render() {
  const results = sorted(filtered());
  const base    = baseItems().length;

  if (results.length === base && !query && !activeTag) {
    resultsCountEl.textContent = showSaved
      ? `${base} saved component${base !== 1 ? "s" : ""}`
      : `Showing all ${base} results`;
  } else {
    resultsCountEl.textContent = `${results.length} result${results.length !== 1 ? "s" : ""} found`;
  }

  if (results.length === 0) {
    grid.innerHTML = "";
    emptyEl.style.display = "block";
    emptyEl.textContent = showSaved
      ? "Nothing saved yet — click ♡ on any component to save it!"
      : "No results found. Try a different keyword.";
    return;
  }
  emptyEl.style.display = "none";

  grid.innerHTML = results.map(item => {
    const isFaved = favorites.has(item.id);
    return `
      <div class="card" role="article" tabindex="0" aria-label="${item.title}" data-id="${item.id}">
        <div class="card-preview" style="background:${previewBg(item.tag)}">${item.emoji}</div>
        <div class="card-body">
          <div class="card-title">${highlight(item.title)}</div>
          <div class="card-desc">${highlight(item.desc)}</div>
          <div class="card-footer">
            <span class="card-tag">${item.tag}</span>
            <div class="card-footer-right">
              <span class="card-stars"><span>★</span> ${item.stars.toFixed(1)}</span>
              <!-- INVESTMENT: heart button lets users build their collection -->
              <button
                class="fav-btn${isFaved ? " active" : ""}"
                data-id="${item.id}"
                title="${isFaved ? "Remove from saved" : "Save component"}"
                aria-label="${isFaved ? "Remove from saved" : "Save component"}"
              >${isFaved ? "♥" : "♡"}</button>
            </div>
          </div>
        </div>
      </div>`;
  }).join("");

  syncSavedCount();
}

function syncSavedCount() {
  const el = document.getElementById("saved-count");
  if (!el) return;
  const n = favorites.size;
  el.textContent = n;
  el.style.display = n > 0 ? "inline-flex" : "none";
}

/* ── INVESTMENT: Favorites ───────────────────────── */
function toggleFavorite(id, buttonEl) {
  const wasFaved = favorites.has(id);
  if (wasFaved) {
    favorites.delete(id);
  } else {
    favorites.add(id);
    if (buttonEl) {
      const r = buttonEl.getBoundingClientRect();
      spawnParticles(r.left + r.width / 2, r.top + r.height / 2);
    }
  }
  savePersisted();
  checkAchievements();
  syncSavedCount();

  const btn = grid.querySelector(`.fav-btn[data-id="${id}"]`);
  if (btn) {
    const nowFaved = !wasFaved;
    btn.classList.toggle("active", nowFaved);
    btn.textContent = nowFaved ? "♥" : "♡";
    btn.title = nowFaved ? "Remove from saved" : "Save component";
    if (nowFaved) {
      btn.classList.add("fav-pop");
      setTimeout(() => btn.classList.remove("fav-pop"), 400);
    }
  }

  if (showSaved && wasFaved) render();
}

/* ── REWARD: Achievements ────────────────────────── */
function checkAchievements() {
  ACHIEVEMENTS.forEach(ach => {
    if (earnedAchievements.has(ach.key)) return;
    const earned =
      (ach.threshold !== undefined && favorites.size >= ach.threshold) ||
      (ach.streakMin !== undefined && streak.count  >= ach.streakMin);
    if (earned) {
      earnedAchievements.add(ach.key);
      savePersisted();
      showToast(`${ach.icon} ${ach.title}`, ach.desc);
    }
  });
}

/* ── REWARD: Particle Burst ──────────────────────── */
function spawnParticles(cx, cy) {
  const colors = ["#7c6af7", "#f76af7", "#f7c26a", "#6af7b0", "#f76a6a"];
  for (let i = 0; i < 12; i++) {
    const p = document.createElement("div");
    p.className = "particle";
    p.style.cssText = [
      `left:${cx}px`,
      `top:${cy}px`,
      `background:${colors[i % colors.length]}`,
      `--dx:${(Math.random() - 0.5) * 90}px`,
      `--dy:${(Math.random() - 0.7) * 90}px`,
    ].join(";");
    document.body.appendChild(p);
    setTimeout(() => p.remove(), 700);
  }
}

/* ── REWARD: Toast Notifications ────────────────── */
function showToast(title, message) {
  const container = document.getElementById("toast-container");
  const toast = document.createElement("div");
  toast.className = "toast";
  toast.innerHTML = `<strong>${title}</strong><span>${message}</span>`;
  container.appendChild(toast);
  requestAnimationFrame(() => toast.classList.add("show"));
  setTimeout(() => {
    toast.classList.remove("show");
    setTimeout(() => toast.remove(), 350);
  }, 3500);
}

/* ── ACTION: Surprise Me ─────────────────────────── */
function surpriseMe() {
  const pool = sorted(ITEMS);
  const item = pool[Math.floor(Math.random() * pool.length)];

  showSaved = false;
  query     = "";
  activeTag = "";
  input.value = "";
  navExplore.classList.add("active");
  navSaved.classList.remove("active");
  document.querySelectorAll(".tag").forEach(t => t.classList.remove("active"));
  render();

  const card = grid.querySelector(`.card[data-id="${item.id}"]`);
  if (!card) return;

  card.classList.add("highlighted");
  card.scrollIntoView({ behavior: "smooth", block: "center" });
  const r = card.getBoundingClientRect();
  spawnParticles(r.left + r.width / 2, r.top + r.height / 2);
  setTimeout(() => card.classList.remove("highlighted"), 2000);
  showToast(`${item.emoji} ${item.title}`, "Here's your surprise pick!");
  trackView(item.id);
}

/* ── INVESTMENT: View History ────────────────────── */
function trackView(id) {
  viewed = [id, ...viewed.filter(v => v !== id)].slice(0, 20);
  savePersisted();
}

/* ── Helpers ─────────────────────────────────────── */
function highlight(text) {
  if (!query) return text;
  const re = new RegExp(`(${escRe(query)})`, "gi");
  return text.replace(re, '<mark style="background:rgba(124,106,247,0.35);color:inherit;border-radius:2px">$1</mark>');
}

function escRe(s) { return s.replace(/[.*+?^${}()|[\]\\]/g, "\\$&"); }

function previewBg(tag) {
  return ({
    Buttons:    "linear-gradient(135deg,#1e1e2a,#2a2a40)",
    Cards:      "linear-gradient(135deg,#1a2030,#1e2840)",
    Forms:      "linear-gradient(135deg,#1e2a1e,#202e20)",
    Navigation: "linear-gradient(135deg,#2a1e2a,#301e30)",
    Modals:     "linear-gradient(135deg,#2a2a1e,#302e1e)",
    Tables:     "linear-gradient(135deg,#1e2a2a,#1e3030)",
    Charts:     "linear-gradient(135deg,#1e1e2a,#1a1a36)",
    Animations: "linear-gradient(135deg,#2a1a1e,#36181e)",
  })[tag] || "var(--surface2)";
}

/* ── DOM refs ────────────────────────────────────── */
const input        = document.getElementById("search-input");
const btn          = document.getElementById("search-btn");
const tagList      = document.getElementById("tag-list");
const grid         = document.getElementById("results-grid");
const resultsCountEl = document.getElementById("results-count");
const emptyEl      = document.getElementById("empty-msg");
const sortSel      = document.getElementById("sort-select");
const navExplore   = document.getElementById("nav-explore");
const navSaved     = document.getElementById("nav-saved");

/* ── Events ──────────────────────────────────────── */
btn.addEventListener("click", () => {
  query = input.value.trim().toLowerCase();
  render();
});

input.addEventListener("keydown", e => {
  if (e.key === "Enter") { query = input.value.trim().toLowerCase(); render(); }
});

input.addEventListener("input", () => {
  if (input.value === "") { query = ""; render(); }
});

tagList.addEventListener("click", e => {
  const tag = e.target.closest(".tag");
  if (!tag) return;
  const val = tag.dataset.tag;
  if (activeTag === val) {
    activeTag = "";
    tag.classList.remove("active");
  } else {
    document.querySelectorAll(".tag").forEach(t => t.classList.remove("active"));
    activeTag = val;
    tag.classList.add("active");
  }
  render();
});

sortSel.addEventListener("change", () => { sortBy = sortSel.value; render(); });

grid.addEventListener("click", e => {
  const favBtn = e.target.closest(".fav-btn");
  if (favBtn) {
    e.stopPropagation();
    toggleFavorite(Number(favBtn.dataset.id), favBtn);
    return;
  }
  const card = e.target.closest(".card");
  if (card) trackView(Number(card.dataset.id));
});

document.getElementById("surprise-btn").addEventListener("click", surpriseMe);

navSaved.addEventListener("click", e => {
  e.preventDefault();
  showSaved = true;
  navExplore.classList.remove("active");
  navSaved.classList.add("active");
  query = ""; activeTag = ""; input.value = "";
  document.querySelectorAll(".tag").forEach(t => t.classList.remove("active"));
  render();
});

navExplore.addEventListener("click", e => {
  e.preventDefault();
  showSaved = false;
  navExplore.classList.add("active");
  navSaved.classList.remove("active");
  render();
});

/* ── Init ────────────────────────────────────────── */
loadPersisted();
updateStreak();
renderStreak();
checkAchievements();
renderTriggerBanner();
render();
input.focus();
