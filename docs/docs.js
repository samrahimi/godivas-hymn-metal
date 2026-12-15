// Navigation, search, and snippets all use the HTML as their source of truth.
const $ = selector => document.querySelector(selector);
const all = selector => [...document.querySelectorAll(selector)];
const pages = all("aside a").map(link => {
  let group = link.previousElementSibling;
  while (!group.matches(".group")) group = group.previousElementSibling;
  const article = $(link.hash);
  const title = link.textContent.replace(/v[12]$/, "").trim();
  return {
    link, article, title,
    group,
    headings: [...article.querySelectorAll("h1, h2, h3, dt")].map(h => h.textContent).join(" ").toLowerCase(),
    text: article.textContent.toLowerCase()
  };
});
const menu = $("#menu");
const main = $("main");
const finder = $("#finder");
const query = $("#query");
const matches = $("#matches");
const cinema = $("#cinema");
const video = $("#cinema video");
const marbleRun = $("#marble-run");

function showMenu(open) {
  document.body.classList.toggle("menu-open", open);
  menu.setAttribute("aria-expanded", String(open));
  menu.setAttribute("aria-label", open ? "Close navigation" : "Open navigation");
  menu.querySelector("use").setAttribute("href", open ? "#i-close" : "#i-menu");
  main.inert = open;
}

function route() {
  showMenu(false);
  if (location.hash === "#content") {
    main.focus();
    return;
  }
  const index = Math.max(0, pages.findIndex(page => page.link.hash === location.hash));
  const active = pages[index];
  if (active.article.contains(marbleRun)) marbleRun.preload = "metadata";
  else if (!marbleRun.paused) marbleRun.pause();
  for (const page of pages) {
    page.article.hidden = page !== active;
    if (page === active) page.link.setAttribute("aria-current", "page");
    else page.link.removeAttribute("aria-current");
  }
  document.title = active.title + " · StageKit docs";
  const pager = $(".pager");
  pager.replaceChildren();
  for (const offset of [-1, 1]) {
    const page = pages[index + offset];
    if (!page) continue;
    const a = document.createElement("a");
    a.href = page.link.hash;
    a.className = offset < 0 ? "prev" : "next";
    const label = document.createElement("small");
    label.textContent = offset < 0 ? "← Previous" : "Next →";
    a.append(label, page.title);
    pager.append(a);
  }
  if (document.body.classList.contains("ready")) main.focus({preventScroll: true});
  document.body.classList.add("ready");
  window.scrollTo(0, 0);
}

menu.onclick = () => showMenu(!document.body.classList.contains("menu-open"));
$(".scrim").onclick = () => showMenu(false);
matchMedia("(max-width: 940px)").onchange = () => showMenu(false);
$(".skip").onclick = event => {
  event.preventDefault();
  showMenu(false);
  main.focus();
  window.scrollTo(0, 0);
};
document.addEventListener("click", event => {
  const a = event.target.closest('a[href^="#"]');
  if (!a || event.metaKey || event.ctrlKey || a.classList.contains("skip")) return;
  if (finder.open) finder.close();
  showMenu(false);
  if (a.hash === location.hash) {
    event.preventDefault();
    route();
  }
});
window.addEventListener("hashchange", route);
route();

function theme(light) {
  document.documentElement.dataset.theme = light ? "light" : "dark";
  $("#theme use").setAttribute("href", light ? "#i-moon" : "#i-sun");
  $("#theme").setAttribute("aria-label", light ? "Switch to dark mode" : "Switch to light mode");
  $('meta[name="theme-color"]').content = light ? "#ffffff" : "#0b0e13";
}
try { theme(localStorage.stagekitTheme === "light"); } catch {}
$("#theme").onclick = () => {
  theme(document.documentElement.dataset.theme !== "light");
  try { localStorage.stagekitTheme = document.documentElement.dataset.theme; } catch {}
};

let selection = 0;
function selectMatch(i, scroll = true) {
  const items = matches.querySelectorAll("a");
  if (!items.length) return;
  selection = (i + items.length) % items.length;
  items.forEach((item, j) => item.classList.toggle("chosen", j === selection));
  if (scroll) items[selection].scrollIntoView({block: "nearest"});
}

function search() {
  const words = query.value.trim().toLowerCase().split(/\s+/).filter(Boolean);
  const results = pages.map(page => {
    let score = 1;
    for (const word of words) {
      if (page.title.toLowerCase().includes(word)) score += 8;
      else if (page.headings.includes(word)) score += 3;
      else if (!page.text.includes(word)) return {score: 0};
    }
    return {page, score};
  }).filter(result => result.score).sort((a, b) => b.score - a.score);
  matches.replaceChildren();
  results.forEach(({page}, i) => {
    const a = document.createElement("a");
    a.href = page.link.hash;
    const label = document.createElement("small");
    label.textContent = page.group.textContent;
    a.append(label, page.title);
    a.onpointermove = () => selectMatch(i, false);
    a.onfocus = () => selectMatch(i);
    matches.append(a);
  });
  if (!results.length) {
    const message = document.createElement("p");
    message.textContent = "No results. Try “materials”, “audio” or “replay”.";
    matches.append(message);
  }
  matches.scrollTop = 0;
  selectMatch(0, false);
}

function openSearch() {
  showMenu(false);
  query.value = "";
  search();
  finder.showModal();
  query.focus();
}
$("#search").onclick = openSearch;
query.oninput = search;
query.onkeydown = event => {
  if (event.key === "Enter") $("#matches .chosen")?.click();
  if (["ArrowDown", "ArrowUp"].includes(event.key)) {
    event.preventDefault();
    selectMatch(selection + (event.key === "ArrowDown" ? 1 : -1));
  }
};
document.addEventListener("keydown", event => {
  if (finder.open || cinema.open) return;
  if (event.key === "Escape" && document.body.classList.contains("menu-open")) {
    showMenu(false);
    menu.focus();
  }
  if (event.key === "/" || ((event.ctrlKey || event.metaKey) && event.key.toLowerCase() === "k")) {
    event.preventDefault();
    openSearch();
  }
});

for (const dialog of [finder, cinema]) {
  dialog.querySelector("[data-close]").onclick = () => dialog.close();
  dialog.onclick = event => {
    if (event.target !== dialog) return;
    const rect = dialog.getBoundingClientRect();
    if (event.clientX < rect.left || event.clientX > rect.right ||
        event.clientY < rect.top || event.clientY > rect.bottom) dialog.close();
  };
}
for (const play of all("[data-play]")) {
  play.onclick = event => {
    event.preventDefault();
    cinema.showModal();
    video.currentTime = 0;
    video.play().catch(() => {}); // Native playback controls remain available.
  };
}
cinema.onclose = () => video.pause();

for (const link of all(".chapters a")) {
  link.onclick = event => {
    if (event.metaKey || event.ctrlKey || event.shiftKey || event.altKey) return;
    event.preventDefault();
    marbleRun.currentTime = Number(link.hash.slice(3)); // #t=seconds
    marbleRun.play().catch(() => {}); // Native playback controls remain available.
  };
}

for (const pre of all("pre")) {
  const block = document.createElement("div");
  block.className = "snippet";
  const bar = document.createElement("div");
  bar.className = "toolbar";
  const copy = document.createElement("button");
  copy.className = "copy";
  copy.innerHTML = '<svg aria-hidden="true"><use href="#i-copy"/></svg><span aria-live="polite">Copy</span>';
  let timer;
  copy.onclick = async () => {
    const code = pre.querySelector("code");
    const feedback = copy.querySelector("span");
    try {
      await navigator.clipboard.writeText(code.textContent);
      feedback.textContent = "Copied";
    } catch {
      window.getSelection().selectAllChildren(code);
      feedback.textContent = "Selected";
    }
    clearTimeout(timer);
    timer = setTimeout(() => { feedback.textContent = "Copy"; }, 1600);
  };
  bar.append(pre.dataset.lang || "Terminal", copy);
  pre.before(block);
  block.append(bar, pre);
}

const presets = all("[data-mat]");
presets.forEach((button, index) => {
  button.onclick = () => {
    presets.forEach(item => item.setAttribute("aria-pressed", String(item === button)));
    $("#preview").src = "media/sample-" + index + ".jpg";
    $("#preview").alt = button.textContent + " sphere on a brushed-metal plinth";
    $("#material").textContent = "ball({0, 1.35, 0}, 1.04, M(" + button.dataset.mat + "));";
  };
});
