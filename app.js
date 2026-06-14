const ITEMS = [
  { id: 1,  title: "Primary Button",       desc: "Solid action button with hover & focus states.",           tag: "Buttons",    emoji: "🔘", stars: 4.8, popular: 980, newest: 3  },
  { id: 2,  title: "Icon Button",           desc: "Compact square button with SVG icon support.",             tag: "Buttons",    emoji: "⚡", stars: 4.5, popular: 720, newest: 7  },
  { id: 3,  title: "Profile Card",          desc: "Avatar, name, role, and social links in one block.",       tag: "Cards",      emoji: "🪪", stars: 4.9, popular: 1450, newest: 1 },
  { id: 4,  title: "Stat Card",             desc: "Dashboard metric with trend indicator and sparkline.",     tag: "Cards",      emoji: "📊", stars: 4.7, popular: 1100, newest: 4  },
  { id: 5,  title: "Login Form",            desc: "Email + password form with validation and error states.",  tag: "Forms",      emoji: "🔐", stars: 4.6, popular: 870,  newest: 6  },
  { id: 6,  title: "Search Field",          desc: "Expandable search input with autocomplete dropdown.",      tag: "Forms",      emoji: "🔍", stars: 4.8, popular: 990,  newest: 2  },
  { id: 7,  title: "Sidebar Nav",           desc: "Collapsible vertical navigation with icon + label.",       tag: "Navigation", emoji: "📂", stars: 4.7, popular: 1320, newest: 5  },
  { id: 8,  title: "Breadcrumb",            desc: "Accessible path trail with separator variants.",           tag: "Navigation", emoji: "🧭", stars: 4.3, popular: 540,  newest: 11 },
  { id: 9,  title: "Confirm Modal",         desc: "Accessible dialog with confirm/cancel actions.",           tag: "Modals",     emoji: "💬", stars: 4.6, popular: 760,  newest: 8  },
  { id: 10, title: "Image Lightbox",        desc: "Full-screen image viewer with keyboard navigation.",       tag: "Modals",     emoji: "🖼️", stars: 4.5, popular: 620,  newest: 9  },
  { id: 11, title: "Data Table",            desc: "Sortable, filterable table with pagination controls.",     tag: "Tables",     emoji: "📋", stars: 4.9, popular: 1600, newest: 10 },
  { id: 12, title: "Line Chart",            desc: "Responsive SVG chart with tooltip and legend support.",   tag: "Charts",     emoji: "📈", stars: 4.8, popular: 1200, newest: 12 },
];

let query = "";
let activeTag = "";
let sortBy = "popular";

const input    = document.getElementById("search-input");
const btn      = document.getElementById("search-btn");
const clearBtn = document.getElementById("clear-btn");
const hintEl   = document.getElementById("search-hint");
const tagList  = document.getElementById("tag-list");
const grid     = document.getElementById("results-grid");
const countEl  = document.getElementById("results-count");
const emptyEl  = document.getElementById("empty-msg");
const sortSel  = document.getElementById("sort-select");

function filtered() {
  return ITEMS.filter(item => {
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

function render() {
  const results = sorted(filtered());
  countEl.textContent = results.length === ITEMS.length
    ? `Showing all ${results.length} results`
    : `${results.length} result${results.length !== 1 ? "s" : ""} found`;

  if (results.length === 0) {
    grid.innerHTML = "";
    emptyEl.style.display = "block";
    return;
  }
  emptyEl.style.display = "none";

  grid.innerHTML = results.map(item => `
    <div class="card" role="article" tabindex="0" aria-label="${item.title}">
      <div class="card-preview" style="background:${previewBg(item.tag)}">${item.emoji}</div>
      <div class="card-body">
        <div class="card-title">${highlight(item.title)}</div>
        <div class="card-desc">${highlight(item.desc)}</div>
        <div class="card-footer">
          <span class="card-tag">${item.tag}</span>
          <span class="card-stars"><span>★</span> ${item.stars.toFixed(1)}</span>
        </div>
      </div>
    </div>
  `).join("");
}

function highlight(text) {
  if (!query) return text;
  const re = new RegExp(`(${escRe(query)})`, "gi");
  return text.replace(re, '<mark style="background:rgba(124,106,247,0.35);color:inherit;border-radius:2px">$1</mark>');
}

function escRe(s) {
  return s.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");
}

function previewBg(tag) {
  const map = {
    Buttons:    "linear-gradient(135deg,#1e1e2a,#2a2a40)",
    Cards:      "linear-gradient(135deg,#1a2030,#1e2840)",
    Forms:      "linear-gradient(135deg,#1e2a1e,#202e20)",
    Navigation: "linear-gradient(135deg,#2a1e2a,#301e30)",
    Modals:     "linear-gradient(135deg,#2a2a1e,#302e1e)",
    Tables:     "linear-gradient(135deg,#1e2a2a,#1e3030)",
    Charts:     "linear-gradient(135deg,#1e1e2a,#1a1a36)",
    Animations: "linear-gradient(135deg,#2a1a1e,#36181e)",
  };
  return map[tag] || "var(--surface2)";
}

function updateClearBtn() {
  clearBtn.hidden = input.value === "";
}

/* ── Events ─────────────────────────────── */

btn.addEventListener("click", () => {
  query = input.value.trim().toLowerCase();
  render();
});

input.addEventListener("keydown", e => {
  if (e.key === "Enter") {
    query = input.value.trim().toLowerCase();
    render();
  }
  if (e.key === "Escape") {
    input.value = "";
    query = "";
    updateClearBtn();
    render();
    input.blur();
  }
});

input.addEventListener("input", () => {
  query = input.value.trim().toLowerCase();
  updateClearBtn();
  render();
});

clearBtn.addEventListener("click", () => {
  input.value = "";
  query = "";
  updateClearBtn();
  render();
  input.focus();
});

document.addEventListener("keydown", e => {
  if (e.key === "/" && document.activeElement !== input) {
    e.preventDefault();
    input.focus();
    input.select();
  }
});

input.addEventListener("focus", () => { hintEl.style.opacity = "0"; });
input.addEventListener("blur",  () => { hintEl.style.opacity = "0.7"; });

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

sortSel.addEventListener("change", () => {
  sortBy = sortSel.value;
  render();
});

render();
