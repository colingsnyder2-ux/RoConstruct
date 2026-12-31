// Banland desktop shell: icons, taskbar, Start menu, clock, themes, the logon dialog and a small window manager.
// App pages run in iframes and talk to us through window.parent.RBDesktop (see RB.open / RB.play in common.js).
const RBDesktop = (() => {
  const $ = (s, el = document) => el.querySelector(s);
  const $$ = (s, el = document) => [...el.querySelectorAll(s)];
  const THEMES = { none: "None", win95: "Windows 95", win98: "Windows 98", winxp: "Windows XP", win7: "Windows 7", vaporwave: "Vaporwave" };
  const VERSION = { none: "", win95: "95", win98: "98", winxp: "XP", win7: "7", vaporwave: "\u30F4\u30A7\u30A4\u30D1\u30FC" };
  // Themed icons are written "@name" and resolve to img/icons/<theme>/<name>.png (32 px) or <name>-16.png.
  const REAL = { win95: ["minesweeper", "solitaire", "calculator", "paint", "notepad"], win98: ["minesweeper", "solitaire", "calculator", "paint", "notepad"], winxp: ["minesweeper", "solitaire", "calculator", "paint", "notepad"], win7: ["minesweeper", "solitaire", "notepad", "paint"] }; // real OS icons for these apps
  const iconSrc = (spec, size = 32) => !String(spec || "").startsWith("@") ? String(spec).replace(/apps\/(\w+)\/icon\.png$/, (m, id) => (REAL[theme()] || []).includes(id) ? `apps/${id}/icon-${theme()}.png` : m)
    : `img/icons/${theme()}/${spec.slice(1)}${size <= 16 ? "-16" : ""}.png`;
  const iconImg = (spec, size = 32, cls = "") => String(spec || "").startsWith("@")
    ? `<img${cls ? ` class="${cls}"` : ""} data-icon="${spec.slice(1)}" data-size="${size}" src="${iconSrc(spec, size)}" alt="">`
    : `<img${cls ? ` class="${cls}"` : ""} src="${RB.esc(iconSrc(spec, size))}" alt="">`;
  function applyIcons(root = document) {
    // Win7's superbar and XP's start button draw icons bigger than 16 px: use the 32 px source there.
    const big = theme() === "win7" ? "#Taskbar img" : theme() === "winxp" ? "#StartButton img" : null;
    for (const im of root.querySelectorAll("img[data-icon]")) {
      im.src = iconSrc("@" + im.dataset.icon, big && im.matches(big) ? 32 : +im.dataset.size || 32);
    }
  }
  const MIN_W = 280, MIN_H = 160;
  const mobile = matchMedia("(max-width: 700px), (pointer: coarse) and (max-width: 900px)");
  const windows = new Map(); // id -> win
  let nextId = 1, topZ = 10, user = null, focused = null, entered = false;   // entered: guest passed the one-button screen

  // Desktop shortcuts. The website itself lives inside the Internet Explorer window.
  const ICONS = [
    { app: "roblox", title: "Banland", icon: "@roblox" },
    { app: "games", title: "Banland Games", icon: "@gamesfolder" },
    { app: "bsettings", title: "Banland Settings", icon: "@bsettings" },
    { app: "computer", title: "My Computer", icon: "@computer" },
    { app: "readme", title: "README.TXT", icon: "@notepad" },
    { app: "recycle", title: "Recycle Bin", icon: "@recycle" },
  ];
  // Start menu: programs, then the site's pages as IE favorites.
  const PROGRAMS = [
    { app: "roblox", title: "Banland", icon: "@roblox" },
    { app: "games", title: "Banland Games", icon: "@gamesfolder" },
    { app: "bsettings", title: "Banland Settings", icon: "@bsettings" },
    { app: "readme", title: "Notepad - README", icon: "@notepad" },
  ];
  // Extra apps from site/apps/apps.json (written by the apps agent). Keyed "x:<id>" to avoid clashing with built-ins.
  const EXTRA = new Map();
  const FOLDER_ICON = "@folder";
  const INTERNAL = {
    computer: { title: "My Computer", icon: "@computer", w: 480, h: 320, render: renderComputer },
    display: { title: "Display Properties", icon: "@settings", w: 420, h: 480, resizable: false, controls: "dialog", render: renderDisplay },
    bsettings: { title: "Banland Settings", icon: "@bsettings", w: 460, h: 520, resizable: false, controls: "dialog", render: renderBSettings },
    games: { title: "Banland Games", icon: "@gamesfolder", w: 880, h: 600, render: renderGames },
    readme: { title: "README.TXT - Notepad", icon: "@notepad", w: 600, h: 440, render: renderReadme },
    recycle: { title: "Recycle Bin", icon: "@recycle", w: 460, h: 300, render: renderRecycle },
  };

  // ---------- Themes ----------
  // "none" (default) = no desktop chrome at all: the website fills the screen. Picking a
  // Windows theme brings back the icons, taskbar, Start menu and window frames.
  function theme() { return document.documentElement.dataset.os || "none"; }
  function setTheme(t) {
    if (!THEMES[t]) return;
    if (t === "none") { try { localStorage.setItem("rc.retro", "none"); } catch { /* ignore */ } location.replace(robloxPath() || "/"); return; }
    document.documentElement.dataset.os = t;
    try { localStorage.setItem("rc.retro", t); } catch { /* ignore */ }
    $(".sm-banner span").innerHTML = t === "vaporwave" ? "<b>RBX</b>Banland" : `<b>Windows</b><i class="sm-ver">${VERSION[t]}</i>`;
    for (const b of document.querySelectorAll("[data-theme]")) b.setAttribute("aria-checked", String(b.dataset.theme === t));
    const link = document.getElementById("VendorCSS");
    if (link && t !== "none" && !link.href.endsWith(`/${t}.css`)) link.href = `vendor/themes/${t}.css`;
    for (const w of document.querySelectorAll(".window")) w.classList.toggle("glass", t === "win7");
    for (const v of document.querySelectorAll(".logon-banner .ver, .boot-logo sup")) v.textContent = VERSION[t];
    launcher?.rerender();
    applyWp();
    renderPrograms();
    applyIcons();
    updateClock();
  }
  window.addEventListener("storage", (e) => { if (e.key === "rc.retro" && e.newValue) setTheme(e.newValue); });

  // ---------- Wallpapers (Display Properties) ----------
  // First entry of each list is the theme's own default (no class). Backgrounds live in desktop.css as .wpbg-<id>.
  const WALLPAPERS = {
    win95: [["teal", "Teal"], ["clouds", "Clouds"], ["forest", "Forest"], ["bubbles", "Bubbles"], ["blue-rivets", "Blue Rivets"], ["stitches", "Stitches"], ["carved-stone", "Carved Stone"], ["navy", "Navy"], ["black", "Black"]],
    win98: [["teal", "Teal"], ["windows-98-wallpaper", "Windows 98"], ["setup", "Setup"], ["clouds", "Clouds"], ["forest", "Forest"], ["bubbles", "Bubbles"], ["blue-rivets", "Blue Rivets"], ["stitches", "Stitches"], ["carved-stone", "Carved Stone"], ["navy", "Navy"], ["black", "Black"]],
    winxp: [["bliss", "Bliss"], ["azul", "Azul"], ["classic", "Windows Classic"], ["xpnight", "Night"]],
    win7: [["harmony", "Harmony"], ["dark", "Aero Dark"], ["sunrise", "Sunrise"]],
    vaporwave: [["statue", "Statue"], ["neongrid", "Neon Grid"], ["sunpeaks", "Sun Peaks"], ["n64", "N64"], ["gridpeaks", "Grid Peaks"]],
  };
  const wpKey = (t) => "rc.retro.wp." + t;
  const currentWp = () => {
    const list = WALLPAPERS[theme()] || []; let id = "";
    try { id = localStorage.getItem(wpKey(theme())) || ""; } catch { /* ignore */ }
    return list.some((w) => w[0] === id) ? id : (list[0] ? list[0][0] : "");
  };
  function applyWp() {
    const list = WALLPAPERS[theme()] || [], id = currentWp();
    document.body.className = list.length && (theme() === "vaporwave" || id !== list[0][0]) ? "wpbg-" + id : "";   // vaporwave always names its wallpaper: the drawn scene is the Neon Grid one
  }
  function setWp(id) {
    try { localStorage.setItem(wpKey(theme()), id); } catch { /* ignore */ }
    applyWp();
    for (const w of windows.values()) if (w.app === "display") w.el.querySelector(".window-body").dispatchEvent(new Event("wpchange"));
  }

  // ---------- Desktop icons ----------
  function appInfo(app) {
    return INTERNAL[app] || EXTRA.get(app) || RB.apps[app] || ICONS.find((i) => i.app === app);
  }
  function renderIconList() {
    const extra = [...EXTRA.values()].filter((a) => a.desktopIcon).map((a) => ({ app: a.key, title: a.title, icon: a.icon }));
    const all = [...ICONS.slice(0, -1), ...extra, ICONS[ICONS.length - 1]]; // Recycle Bin stays last
    $("#Icons").innerHTML = all.map((ic) => {
      const info = appInfo(ic.app);
      return `<li role="option" tabindex="0" data-open="${RB.esc(ic.app)}">${iconImg(ic.icon || info.icon, 32)}<span>${RB.esc(ic.title || info.title)}</span></li>`;
    }).join("");
  }
  function renderIcons() {
    const ul = $("#Icons");
    renderIconList();
    ul.addEventListener("click", (e) => {
      const li = e.target.closest("li");
      for (const x of ul.children) x.classList.toggle("selected", x === li);
      if (li && (e.pointerType === "touch" || mobile.matches)) launch(li.dataset.open);
    });
    ul.addEventListener("dblclick", (e) => { const li = e.target.closest("li"); if (li) launch(li.dataset.open); });
    ul.addEventListener("keydown", (e) => { const li = e.target.closest("li"); if (li && e.key === "Enter") launch(li.dataset.open); });
    $("#Desktop").addEventListener("pointerdown", (e) => {
      if (!e.target.closest("#Icons li")) for (const x of ul.children) x.classList.remove("selected");
    });
  }
  function launch(app) {
    if (app === "roblox") return openRoblox();
    if (INTERNAL[app]) return openInternal(app);
    if (app === "studio") return msgBox({ title: "ROBLOX Studio", icon: "error",
      text: "RobloxStudio.exe has encountered a problem and needs to close. We are sorry for the inconvenience.\n\n(Studio isn't hooked up yet. Maybe one day!)" });
    if (!user && !entered) { showLogon(); return; }
    if (EXTRA.has(app)) openExtra(EXTRA.get(app));
    else if (app === "browser" || app === "site") browse(HOME);
    else open(app);
  }

  // ---------- Windows ----------
  function cascade(w, h) {
    const desk = $("#Desktop").getBoundingClientRect();
    const n = [...windows.values()].filter((x) => !x.minimized).length;
    const x = Math.max(0, Math.min(90 + n * 26, desk.width - w));
    const y = Math.max(0, Math.min(20 + n * 26, desk.height - h));
    return { x, y };
  }



  // background: create without focusing or a taskbar button (the game window while it loads; see revealWindow).
  // controls: "all" or "close" (dialogs). cls: extra classes on the window.
  function createWindow({ app, title, icon, w = 760, h = 560, url, content, resizable = true, background = false, controls = "all", cls = "" }) {
    const id = "w" + nextId++;
    const desk = $("#Desktop").getBoundingClientRect();
    w = Math.min(w, desk.width - 8); h = Math.min(h, desk.height - 8);
    const { x, y } = cascade(w, h);
    const el = document.createElement("div");
    el.className = "window" + (resizable ? " framed" : "") + (theme() === "win7" ? " glass" : "") + (cls ? " " + cls : "");
    el.id = id;
    el.dataset.app = app;
    el.setAttribute("role", "dialog");
    el.setAttribute("aria-label", title);
    el.style.cssText = `left:${x}px;top:${y}px;width:${w}px;height:${h}px`;
    el.innerHTML = `
      <div class="title-bar">
        <div class="title-bar-text">${iconImg(icon, 16, "title-icon")}<span class="title-label"></span></div>
        <div class="title-bar-controls">
          ${controls === "all" ? `<button type="button" class="tb-min" aria-label="Minimize" title="Minimize"></button>` : ""}
          ${resizable && controls === "all" ? `<button type="button" class="tb-max" aria-label="Maximize" title="Maximize"></button>` : ""}
          ${controls === "dialog" ? `<button type="button" class="tb-help" aria-label="Help" title="Help"></button>` : ""}
          <button type="button" class="tb-close" aria-label="Close" title="Close"></button>
        </div>
      </div>
      <div class="window-body"></div>
      ${resizable ? ["n", "s", "e", "w", "ne", "nw", "se", "sw"].map((d) => `<div class="rs rs-${d}" data-dir="${d}"></div>`).join("") : ""}`;
    const win = { id, app, el, title, icon, minimized: false, maximized: false, prev: null, url };
    $(".title-label", el).textContent = title;
    const body = $(".window-body", el);
    if (url) {
      const iframe = document.createElement("iframe");
      iframe.title = title;
      iframe.setAttribute("allow", "fullscreen; autoplay; cross-origin-isolated; gamepad; modals; clipboard-read; clipboard-write");
      iframe.src = url;
      body.appendChild(iframe);
      win.iframe = iframe;
      iframe.addEventListener("load", () => hookFrame(win));
    } else if (content) {
      body.appendChild(content);
      body.classList.add("internal");
    }
    $("#Windows").appendChild(el);

    // Taskbar button
    const btn = document.createElement("button");
    btn.type = "button";
    btn.className = "task";
    btn.setAttribute("role", "tab");
    btn.innerHTML = `${iconImg(icon, 16)}<span></span>`;
    $("span", btn).textContent = title;
    btn.title = title;
    btn.addEventListener("click", () => {
      if (focused === win && !win.minimized) minimize(win); else focus(win);
    });
    win.taskBtn = btn;
    if (!background) { $("#Tasks").appendChild(btn); applyIcons(btn); }

    el.addEventListener("pointerdown", () => focus(win), true);
    $(".tb-min", el)?.addEventListener("click", (e) => { e.stopPropagation(); minimize(win); });
    $(".tb-max", el)?.addEventListener("click", (e) => { e.stopPropagation(); toggleMax(win); });
    $(".tb-close", el).addEventListener("click", (e) => { e.stopPropagation(); close(win); });
    const bar = $(".title-bar", el);
    if (resizable) bar.addEventListener("dblclick", (e) => { if (!e.target.closest("button")) toggleMax(win); });
    bar.addEventListener("pointerdown", (e) => startDrag(e, win));
    for (const h of el.querySelectorAll(".rs")) h.addEventListener("pointerdown", (e) => startResize(e, win, h.dataset.dir));

    windows.set(id, win);
    if (background) {
      win.loading = true;
      el.classList.add("loading");
      el.style.zIndex = 1;
      $(".title-bar", el).classList.add("inactive");
      return win;
    }
    if (mobile.matches && resizable) toggleMax(win, true);
    focus(win);
    el.classList.add("opening");
    setTimeout(() => el.classList.remove("opening"), 200);
    return win;
  }

  // Shows a window created with background: true.
  function revealWindow(win) {
    if (!win.loading) return;
    win.loading = false;
    win.el.classList.remove("loading");
    $("#Tasks").appendChild(win.taskBtn);
    applyIcons(win.taskBtn);
    focus(win);
    win.el.classList.add("opening");
    setTimeout(() => win.el.classList.remove("opening"), 200);
  }

  function setTitle(win, title) {
    win.title = title;
    $(".title-label", win.el).textContent = title;
    $("span", win.taskBtn).textContent = title;
    win.taskBtn.title = title;
    win.el.setAttribute("aria-label", title);
  }

  // Same-origin app page loaded: follow its <title>, and focus the window when it is clicked.
  function hookFrame(win) {
    let doc;
    try { doc = win.iframe.contentDocument; } catch { return; }
    if (!doc) return;
    if (win.app === "roblox" && doc.head) {   // the shell has Banland Games / Banland Settings apps: drop the page's black buttons
      const st = doc.createElement("style");
      // No black Games/gear buttons (the shell has apps for them), no loading overlay (the launcher shows progress), old-style chat bar.
      st.textContent = `#gear, #gBtn { display: none !important; }
        #loading { display: none !important; }
        /* CChatPrompt (CChatPromptWindow.cpp): a plain edit bar along the bottom; idle brush 0x404040 + text 0xc8ffff (BGR), focused bg 0xfae6e6 + black text. */
        /* The real prompt is a docked edit pane under the 3D view: shrink the view instead of covering it. */
        #canvas { height: calc(100% - 20px) !important; }
        #chat { left: 0 !important; right: 0 !important; bottom: 0 !important; width: auto !important; min-width: 0 !important; height: 20px !important; padding: 0 2px !important; margin: 0 !important;
          border: 0 !important; border-radius: 0 !important; background: #404040 !important; color: #ffffc8 !important; opacity: 1 !important; font: 11px/14px Tahoma, "MS Sans Serif", sans-serif !important; box-shadow: none !important; }
        #chat::placeholder { color: #ffffc8; opacity: 1; }
        #chat:focus { background: #e6e6fa !important; color: #000 !important; }`;
      doc.head.appendChild(st);
    }
    if (win.app !== "play") {
      const sync = () => setTitle(win, (doc.title || "").replace(/\s*-\s*Banland$/, "") || appInfo(win.app)?.title || "Banland");
      sync();
      if (doc.head) new MutationObserver(sync).observe(doc.head, { subtree: true, childList: true, characterData: true });
    }
    doc.addEventListener("pointerdown", () => focus(win), true);
    doc.addEventListener("keydown", (e) => { if (e.key === "Escape" && !$("#StartMenu").hidden) closeStart(); });
  }
  // Clicking into an iframe blurs our window; use that to focus its desktop window.
  window.addEventListener("blur", () => {
    setTimeout(() => {
      const a = document.activeElement;
      if (a && a.tagName === "IFRAME") {
        const win = windows.get(a.closest(".window")?.id);
        // Only if that window is still the focused one: a link click may just have opened a new window.
        if (win && focused === win) focus(win);
      }
    });
  });

  // Flash an app's taskbar button (new chat message) unless it is already in front.
  function notify(app, strong) {
    const win = findApp(app);
    if (!win || (focused === win && !win.minimized && document.hasFocus())) return;
    win.taskBtn.classList.add("flash");
    if (strong) win.taskBtn.classList.add("flash-strong");
  }

  function focus(win) {
    if (!win) return;
    win.taskBtn?.classList.remove("flash", "flash-strong");
    if (win.loading) return;
    if (win.minimized) { win.minimized = false; win.el.hidden = false; }
    if (focused !== win) {
      win.el.style.zIndex = ++topZ;
    }
    focused = win;
    for (const w of windows.values()) {
      w.el.classList.toggle("active", w === win);
      $(".title-bar", w.el).classList.toggle("inactive", w !== win);
      w.taskBtn.classList.toggle("active", w === win);
      w.taskBtn.setAttribute("aria-selected", String(w === win));
    }
    closeStart();
  }
  function focusTop() {
    const vis = [...windows.values()].filter((w) => !w.minimized && !w.loading).sort((a, b) => b.el.style.zIndex - a.el.style.zIndex);
    if (vis[0]) focus(vis[0]);
    else {
      focused = null;
      for (const w of windows.values()) { w.el.classList.remove("active"); $(".title-bar", w.el).classList.add("inactive"); w.taskBtn.classList.remove("active"); }
    }
  }
  // ---------- Sounds (real Win95/98 schemes; XP and 7 have none yet) ----------
  const SFX_DIR = { win95: "win95", win98: "win98", vaporwave: "win98" };
  const sfx = (ev) => {
    const d = SFX_DIR[theme()];
    if (!d) return;
    try { if (localStorage.getItem("rc.retro.mute")) return; } catch { /* ignore */ }
    const a = new Audio(`sfx/${d}/${ev}.wav`);
    a.volume = 0.7;
    a.play().catch(() => {}); // missing file or autoplay not yet allowed
  };
  let startupDone = false;
  const startup = () => { if (!startupDone) { startupDone = true; sfx("startup"); } };
  document.addEventListener("pointerdown", startup, { once: true });
  document.addEventListener("keydown", startup, { once: true });

  function minimize(win) {
    sfx("min");
    win.touch?.release();
    win.minimized = true;
    win.el.hidden = true;
    if (focused === win) { focused = null; focusTop(); }
    win.taskBtn.classList.remove("active");
  }
  function toggleMax(win, force) {
    if (win.aspect) return toggleMaxAspect(win, force);
    const max = force ?? !win.maximized;
    sfx(max ? "max" : "restore");
    if (max && !win.maximized) {
      win.prev = { left: win.el.style.left, top: win.el.style.top, width: win.el.style.width, height: win.el.style.height };
    }
    win.maximized = max;
    win.el.classList.toggle("maximized", max);
    if (!max && win.prev) Object.assign(win.el.style, win.prev);
    const b = $(".tb-max", win.el);
    if (b) { b.title = max ? "Restore" : "Maximize"; b.setAttribute("aria-label", b.title); }
  }
  function close(win) {
    if (!windows.has(win.id)) return;
    if (win.app === "play" || win.app === "roblox") {
      // Unload the page explicitly: its pagehide handlers leave the multiplayer server and presence list, and the engine stops.
      clearTimeout(win.fallback);
      try { win.iframe.contentWindow.dispatchEvent(new Event("pagehide")); } catch { /* ignore */ }
      try { win.iframe.src = "about:blank"; } catch { /* ignore */ }
      if (launcher && launcher.game === win) { const L = launcher; launcher = null; close(L.win); }
    }
    win.touch?.release();
    win.onClose?.();
    win.el.remove();
    win.taskBtn.remove();
    windows.delete(win.id);
    if (focused === win) { focused = null; focusTop(); }
  }
  function closeAll() { for (const w of [...windows.values()]) close(w); }

  function startDrag(e, win) {
    if (e.button !== 0 || e.target.closest("button") || win.maximized || mobile.matches) return;
    e.preventDefault();
    const sx = e.clientX, sy = e.clientY, ox = win.el.offsetLeft, oy = win.el.offsetTop;
    const desk = $("#Desktop").getBoundingClientRect();
    track(e, (ev) => {
      const x = Math.min(Math.max(ox + ev.clientX - sx, 60 - win.el.offsetWidth), desk.width - 60);
      const y = Math.min(Math.max(oy + ev.clientY - sy, 0), desk.height - 24);
      win.el.style.left = x + "px";
      win.el.style.top = y + "px";
    });
  }
  function startResize(e, win, dir) {
    if (e.button !== 0 || win.maximized) return;
    e.preventDefault();
    e.stopPropagation();
    const sx = e.clientX, sy = e.clientY;
    const r = { x: win.el.offsetLeft, y: win.el.offsetTop, w: win.el.offsetWidth, h: win.el.offsetHeight };
    if (win.aspect) {
      // Keep the client area at the game's aspect ratio so it never letterboxes.
      const f = frameOf(win), ratio = win.aspect;
      const cw0 = r.w - f.w, ch0 = r.h - f.h;
      track(e, (ev) => {
        const dx = ev.clientX - sx, dy = ev.clientY - sy;
        let cwByX = cw0 + (dir.includes("e") ? dx : dir.includes("w") ? -dx : 0);
        let chByY = ch0 + (dir.includes("s") ? dy : dir.includes("n") ? -dy : 0);
        let cw;
        if (dir === "n" || dir === "s") cw = chByY * ratio;
        else if (dir === "e" || dir === "w") cw = cwByX;
        else cw = Math.max(cwByX, chByY * ratio); // corners: follow whichever moved more
        const c = snapClient(win.client.w, win.client.h, Math.max(240, cw));
        const w = c.w + f.w, h = c.h + f.h;
        const x = dir.includes("w") ? r.x + r.w - w : r.x;
        const y = dir.includes("n") ? Math.max(0, r.y + r.h - h) : r.y;
        Object.assign(win.el.style, { left: x + "px", top: y + "px", width: w + "px", height: h + "px" });
      });
      return;
    }
    track(e, (ev) => {
      const dx = ev.clientX - sx, dy = ev.clientY - sy;
      let { x, y, w, h } = r;
      if (dir.includes("e")) w = Math.max(MIN_W, r.w + dx);
      if (dir.includes("s")) h = Math.max(MIN_H, r.h + dy);
      if (dir.includes("w")) { w = Math.max(MIN_W, r.w - dx); x = r.x + r.w - w; }
      if (dir.includes("n")) { h = Math.max(MIN_H, r.h - dy); y = Math.max(0, r.y + r.h - h); h = r.y + r.h - y; }
      Object.assign(win.el.style, { left: x + "px", top: y + "px", width: w + "px", height: h + "px" });
    });
  }
  // Pointer tracking with iframes disabled underneath so they don't swallow the moves.
  function track(e, onMove) {
    const desk = $("#Desktop");
    desk.classList.add("dragging");
    const target = e.currentTarget;
    target.setPointerCapture?.(e.pointerId);
    const move = (ev) => onMove(ev);
    // End on any way the press can finish (window removed, capture lost, focus lost), or iframes stay click-through-dead.
    const ends = [[target, "pointerup"], [target, "pointercancel"], [target, "lostpointercapture"], [window, "pointerup"], [window, "blur"]];
    const up = () => {
      desk.classList.remove("dragging");
      target.removeEventListener("pointermove", move);
      for (const [t, n] of ends) t.removeEventListener(n, up);
    };
    target.addEventListener("pointermove", move);
    for (const [t, n] of ends) t.addEventListener(n, up);
  }

  function findApp(app) { return [...windows.values()].find((w) => w.app === app); }

  // ---------- Extra apps (site/apps/apps.json) ----------
  // Each entry: { id, title, icon, url, width, height, resizable, startMenuFolder, desktopIcon }.
  // url and icon are resolved relative to apps.json and must stay on this site.
  function localPath(raw, base) {
    if (typeof raw !== "string" || !raw || /^\s*(javascript|data|vbscript):/i.test(raw)) return null;
    let u;
    try { u = new URL(raw, base); } catch { return null; }
    if (u.origin !== location.origin) return null;
    return "/" + u.pathname.replace(/^\/+/, "") + u.search + u.hash;
  }
  function sanitizeApp(a, base) {
    if (!a || typeof a !== "object" || typeof a.id !== "string" || !/^[A-Za-z0-9][A-Za-z0-9_-]{0,40}$/.test(a.id)) return null;
    const url = localPath(a.url, base);
    if (!url) { console.warn("apps.json: bad url for", a.id); return null; }
    const num = (v, d, lo, hi) => Math.min(hi, Math.max(lo, Number.isFinite(+v) && +v > 0 ? +v : d));
    return {
      key: "x:" + a.id, id: a.id, url,
      title: String(a.title || a.id).slice(0, 60),
      icon: localPath(a.icon, base) || "@app",
      w: num(a.width, 640, 160, 1600), h: num(a.height, 480, 120, 1200),
      resizable: a.resizable !== false,
      folder: typeof a.startMenuFolder === "string" ? a.startMenuFolder.trim().slice(0, 40) : "",
      desktopIcon: a.desktopIcon === true,
    };
  }
  async function loadManifest() {
    const base = new URL("apps/apps.json", location.href);
    let data;
    try {
      const r = await fetch(base, { cache: "no-cache" });
      if (!r.ok) return;
      data = await r.json();
    } catch (e) { console.warn("apps.json:", e.message); return; }
    const list = Array.isArray(data) ? data : Array.isArray(data?.apps) ? data.apps : [];
    EXTRA.clear();
    for (const raw of list) {
      const a = sanitizeApp(raw, base);
      if (a && !EXTRA.has(a.key)) EXTRA.set(a.key, a);
    }
    renderIconList();
    renderPrograms();
  }
  function openExtra(a, url) {
    const existing = findApp(a.key);
    if (existing) {
      if (url && url !== existing.url) { existing.iframe.src = url; existing.url = url; }
      focus(existing);
      return existing;
    }
    return createWindow({ app: a.key, title: a.title, icon: a.icon, w: a.w, h: a.h, url: url || a.url, resizable: a.resizable });
  }
  const extraFor = (app) => EXTRA.get(app) || EXTRA.get("x:" + app);

  // Opens a site page in the Internet Explorer window (creating it if needed).
  function open(app, url) {
    if (INTERNAL[app]) return openInternal(app);
    const ex = extraFor(app);
    if (ex) return openExtra(ex, url ? localPath(url, location.href) : null);
    const info = RB.apps[app];
    if (!info || app === "play") return null;
    if (info.window) {
      const existing = findApp(app);
      if (existing) {
        if (url && url !== info.url) existing.iframe.src = url;
        focus(existing);
        return existing;
      }
      return createWindow({ app, title: info.title, icon: info.icon, w: info.w, h: info.h, url: url || info.url });
    }
    return browse(url || info.url);
  }

  // ---------- The "Internet Explorer" window that hosts the whole website ----------
  const FAKE_HOST = "http://www.rbxbanland.com/";
  const HOME = "home.html";
  const fakeUrl = (local) => FAKE_HOST + String(local || "").replace(/^\/+/, "");
  // Turns whatever is typed into the address bar into a local page (or the "cannot display" page).
  function resolveAddress(typed) {
    let s = String(typed || "").trim();
    if (!s) return HOME;
    if (!/^[a-z]+:\/\//i.test(s)) s = /^(www\.)?rbxbanland\.com/i.test(s) || !/\./.test(s.split("/")[0]) || /\.html?\b/.test(s) ? "http://www.rbxbanland.com/" + s.replace(/^(www\.)?rbxbanland\.com\/?/i, "") : "http://" + s;
    let u;
    try { u = new URL(s); } catch { return "ie-error.html?url=" + encodeURIComponent(typed); }
    if (/(^|\.)rbxbanland\.com$/i.test(u.hostname) || u.hostname === location.hostname) {
      const path = u.pathname.replace(/^\/+/, "") || HOME;
      return path === "index.html" ? HOME : path + u.search + u.hash;
    }
    return "ie-error.html?url=" + encodeURIComponent(u.href);
  }
  function localOf(iframe) {
    try {
      const l = iframe.contentWindow.location;
      if (l.href === "about:blank") return null;
      return l.pathname.replace(/^\/+/, "") + l.search + l.hash;
    } catch { return null; }
  }

  function browse(url) {
    let win = findApp("browser");
    if (win) {
      win.go(url);
      focus(win);
      return win;
    }
    const content = document.createElement("div");
    content.className = "ie";
    content.innerHTML = `
      <div class="ie-menubar" role="menubar">
        <div class="ie-menu"><button type="button"><u>F</u>ile</button><ul>
          <li><button type="button" data-cmd="openfile"><u>O</u>pen...</button></li><li><button type="button" data-cmd="home">Home Page</button></li><li><button type="button" data-cmd="close">Close</button></li></ul></div>
        <div class="ie-menu"><button type="button"><u>E</u>dit</button><ul>
          <li><button type="button" data-cmd="copyurl">Copy Address</button></li></ul></div>
        <div class="ie-menu"><button type="button"><u>V</u>iew</button><ul>
          <li><button type="button" data-cmd="stop">Stop</button></li><li><button type="button" data-cmd="refresh">Refresh</button></li></ul></div>
        <div class="ie-menu"><button type="button">F<u>a</u>vorites</button><ul>
          ${RB.nav.map(([href, label]) => `<li><button type="button" data-go="${href}">${iconImg("@fav", 16)}${RB.esc(label)}</button></li>`).join("")}
          <li><button type="button" data-go="about.html">About Banland</button></li></ul></div>
        <div class="ie-menu"><button type="button"><u>H</u>elp</button><ul>
          <li><button type="button" data-cmd="about">About Internet Explorer</button></li></ul></div>
        <div class="ie-throbber" aria-hidden="true"><span class="brick"></span></div>
      </div>
      <div class="ie-toolbar">
        <button type="button" data-cmd="back" title="Back"><i class="ico ico-back"></i><span>Back</span></button>
        <button type="button" data-cmd="forward" title="Forward"><i class="ico ico-fwd"></i><span>Forward</span></button>
        <button type="button" data-cmd="stop" title="Stop"><i class="ico ico-stop"></i><span>Stop</span></button>
        <button type="button" data-cmd="refresh" title="Refresh"><i class="ico ico-refresh"></i><span>Refresh</span></button>
        <button type="button" data-cmd="home" title="Home"><i class="ico ico-home"></i><span>Home</span></button>
        <span class="ie-tsep"></span>
        <button type="button" data-go="games.html" title="Games"><img src="img/icons/games.svg" alt=""><span>Games</span></button>
        <button type="button" data-go="catalog.html" title="Catalog"><img src="img/icons/catalog.svg" alt=""><span>Catalog</span></button>
        <button type="button" data-go="forums.html" title="Forums"><img src="img/icons/forums.svg" alt=""><span>Forums</span></button>
      </div>
      <form class="ie-address"><label for="ieAddr">A<u>d</u>dress</label>
        <span class="ie-addr-wrap">${iconImg("@fav", 16)}<input id="ieAddr" type="text" spellcheck="false" autocomplete="off"></span>
        <button type="submit" class="ie-go">&#10140; Go</button></form>
      <div class="ie-view"><iframe title="Banland" allow="fullscreen; autoplay; cross-origin-isolated; gamepad"></iframe></div>
      <div class="ie-status"><span class="ie-status-text">Done</span><span class="ie-progress"><span></span></span><span class="ie-zone">${iconImg("@ie", 16)}Internet</span></div>`;
    const iframe = $("iframe", content);
    const addr = $("#ieAddr", content);
    const statusText = $(".ie-status-text", content);
    const hist = [];
    let idx = -1, pendingHist = null, loading = false;

    function setLoading(on, target) {
      loading = on;
      content.classList.toggle("loading", on);
      statusText.textContent = on ? `Opening page ${fakeUrl(target || "")}...` : "Done";
      updateButtons();
    }
    function updateButtons() {
      $('[data-cmd="back"]', $(".ie-toolbar", content)).disabled = idx <= 0;
      $('[data-cmd="forward"]', $(".ie-toolbar", content)).disabled = idx >= hist.length - 1;
      $('.ie-toolbar [data-cmd="stop"]', content).disabled = !loading;
    }
    function nav(local, histIndex) {
      pendingHist = histIndex ?? null;
      setLoading(true, local);
      addr.value = fakeUrl(local);
      // replace() keeps our iframe navigations out of the real browser's history.
      try { iframe.contentWindow.location.replace(local); } catch { iframe.src = local; }
    }
    win = createWindow({ app: "browser", title: "Banland - Microsoft Internet Explorer", icon: "@ie", w: 980, h: 700, content });
    win.iframe = iframe;
    win.go = (url) => nav(resolveAddress(url));
    $(".window-body", win.el).classList.add("ie-body");

    iframe.addEventListener("load", () => {
      const local = localOf(iframe);
      if (!local) return;
      if (pendingHist !== null) idx = pendingHist;
      else if (hist[idx] !== local) { hist.splice(idx + 1); hist.push(local); idx = hist.length - 1; }
      pendingHist = null;
      addr.value = local.startsWith("ie-error.html") ? new URLSearchParams(local.split("?")[1]).get("url") || fakeUrl(local) : fakeUrl(local);
      setLoading(false);
      let doc;
      try { doc = iframe.contentDocument; } catch { return; }
      const syncTitle = () => {
        const t = (doc.title || "Banland").replace(/\s*-\s*Banland$/, "");
        setTitle(win, `${t} - Microsoft Internet Explorer`);
        $("span", win.taskBtn).textContent = t + " - Microsoft Inte...";
      };
      syncTitle();
      if (doc.head) new MutationObserver(syncTitle).observe(doc.head, { subtree: true, childList: true, characterData: true });
      doc.addEventListener("pointerdown", () => { focus(win); closeMenus(); }, true);
      // Show link targets in the status bar, like the real thing.
      doc.addEventListener("mouseover", (e) => {
        const a = e.target.closest?.("a[href]");
        if (!a || loading) return;
        const h = a.getAttribute("href");
        statusText.textContent = h.startsWith("#") ? "" : /^https?:/.test(h) ? h : fakeUrl(new URL(a.href).pathname.replace(/^\//, "") + new URL(a.href).search);
      });
      doc.addEventListener("mouseout", (e) => { if (e.target.closest?.("a[href]") && !loading) statusText.textContent = "Done"; });
      // In-page navigation (link clicks): show the throbber until the next load.
      iframe.contentWindow.addEventListener("beforeunload", () => { if (!loading) setLoading(true, ""); });
    });

    function closeMenus() { for (const m of content.querySelectorAll(".ie-menu.open")) m.classList.remove("open"); }
    content.addEventListener("click", async (e) => {
      const top = e.target.closest(".ie-menu > button");
      if (top) {
        const m = top.parentElement, was = m.classList.contains("open");
        closeMenus();
        m.classList.toggle("open", !was);
        return;
      }
      const b = e.target.closest("[data-cmd],[data-go]");
      if (!b) { if (!e.target.closest(".ie-menu")) closeMenus(); return; }
      closeMenus();
      if (b.dataset.go) return nav(b.dataset.go);
      switch (b.dataset.cmd) {
        case "back": if (idx > 0) nav(hist[idx - 1], idx - 1); break;
        case "forward": if (idx < hist.length - 1) nav(hist[idx + 1], idx + 1); break;
        case "stop": try { iframe.contentWindow.stop(); } catch { /* ignore */ } setLoading(false); break;
        case "refresh": { const l = localOf(iframe) || hist[idx] || HOME; nav(l, idx); break; }
        case "home": nav(HOME); break;
        case "openfile": openFileDialog((f) => nav("/" + f.replace(/^\//, ""))); break;
        case "close": close(win); break;
        case "copyurl": try { await navigator.clipboard.writeText(addr.value); } catch { /* ignore */ } break;
        case "about": msgBox({ title: "About Internet Explorer", icon: "info",
          html: "<b>Microsoft&reg; Internet Explorer</b><br>Version 5.0 (Banland Edition)<br><br>Not really. This is a pretend browser window drawn by Banland, a fan project." }); break;
      }
    });
    content.addEventListener("mouseover", (e) => {
      const top = e.target.closest(".ie-menu");
      if (top && content.querySelector(".ie-menu.open") && !top.classList.contains("open")) { closeMenus(); top.classList.add("open"); }
    });
    $(".ie-address", content).addEventListener("submit", (e) => { e.preventDefault(); nav(resolveAddress(addr.value)); });
    addr.addEventListener("focus", () => addr.select());
    nav(resolveAddress(url));
    return win;
  }

  // ---------- Playing a game: "Roblox" launcher dialog + hidden RobloxApp.exe window ----------
  // play.html (inside the game window) posts { rb: "play", kind: "progress" | "ready" | "error", ... } to us.
  const GAME_DEFAULT = { w: 800, h: 600 };
  const NO_MESSAGE_FALLBACK_MS = 25000; // an older play.html that never posts: show the window anyway
  let launcher = null; // { win, game, setProgress(pct, text, detail), fail(text) }

  // Outer size minus client (iframe) size of a window, for the current theme.
  function frameOf(win) {
    const body = $(".window-body", win.el);
    return { w: win.el.offsetWidth - body.clientWidth, h: win.el.offsetHeight - body.clientHeight };
  }
  function deskRect() { return $("#Desktop").getBoundingClientRect(); }
  // Exact-ratio sizes: with a w:h client reduced to a:b (e.g. 960x720 -> 4:3), widths are multiples of a.
  const gcd = (a, b) => (b ? gcd(b, a % b) : a);
  function ratioSteps(cw, ch) {
    const g = gcd(Math.round(cw), Math.round(ch)) || 1;
    const a = Math.round(cw) / g, b = Math.round(ch) / g;
    return a <= 64 && b <= 64 ? { a, b } : null; // odd sizes: fall back to rounding
  }
  // Client size at ratio cw:ch with width close to (and not above) wantW.
  function snapClient(cw, ch, wantW) {
    const st = ratioSteps(cw, ch);
    if (!st) return { w: Math.round(wantW), h: Math.round(wantW * ch / cw) };
    const n = Math.max(1, Math.floor(wantW / st.a));
    return { w: n * st.a, h: n * st.b };
  }
  // Largest client size with the given ratio that fits (maxW x maxH), never larger than cw x ch.
  function fitRatio(cw, ch, maxW, maxH) {
    const k = Math.min(1, maxW / cw, maxH / ch);
    return snapClient(cw, ch, cw * k);
  }
  // Sizes the window so its client area is exactly cw x ch CSS px (scaled down to fit), centered unless keepPos.
  function setClientSize(win, cw, ch, keepPos) {
    const f = frameOf(win), d = deskRect();
    const c = fitRatio(cw, ch, d.width - f.w, d.height - f.h);
    const w = c.w + f.w, h = c.h + f.h;
    const left = keepPos ? Math.min(Math.max(0, win.el.offsetLeft), d.width - w) : Math.round((d.width - w) / 2);
    const top = keepPos ? Math.min(Math.max(0, win.el.offsetTop), d.height - h) : Math.max(0, Math.round((d.height - h) / 2));
    Object.assign(win.el.style, { left: left + "px", top: top + "px", width: w + "px", height: h + "px" });
  }
  function toggleMaxAspect(win, force) {
    const max = force ?? !win.maximized;
    if (max && !win.maximized) win.prev = { left: win.el.style.left, top: win.el.style.top, width: win.el.style.width, height: win.el.style.height };
    win.maximized = max;
    win.el.classList.toggle("max-aspect", max);
    if (max) {
      const d = deskRect(), f = frameOf(win);
      const k = Math.min((d.width - f.w) / win.client.w, (d.height - f.h) / win.client.h);
      const c = snapClient(win.client.w, win.client.h, win.client.w * k);
      setClientSize(win, c.w, c.h);
    } else if (win.prev) Object.assign(win.el.style, win.prev);
    const b = $(".tb-max", win.el);
    if (b) { b.title = max ? "Restore" : "Maximize"; b.setAttribute("aria-label", b.title); }
  }
  window.addEventListener("resize", () => {
    const g = findApp("play");
    if (g?.aspect && g.maximized) toggleMaxAspect(g, true);
  });

  function progressHtml() {
    const t = theme();
    if (t === "winxp") return `<progress class="launcher-bar" max="100"></progress>`;
    if (t === "win7") return `<div class="launcher-bar animate" role="progressbar" aria-valuemin="0" aria-valuemax="100"><div></div></div>`;
    return `<div class="launcher-bar progress-indicator segmented"><span class="progress-indicator-bar"></span></div>`;
  }

  function openLauncher(game) {
    const content = document.createElement("div");
    content.className = "launcher";
    content.innerHTML = `
      <div class="launcher-hero">
        <img class="launcher-logo" src="${iconSrc("@roblox")}" alt="">
        <div class="launcher-text"><div class="launcher-title">Starting Banland...</div></div>
      </div>
      <div class="launcher-main">
        <div class="launcher-statusrow"><span class="launcher-detail">Waiting for the engine to start...</span><span class="launcher-eta"></span></div>
        <div class="launcher-progress">${progressHtml()}</div>
        <div class="launcher-buttons"><button type="button" class="launcher-cancel">Cancel</button></div>
      </div>`;
    const d = deskRect();
    const win = createWindow({ app: "launcher", title: "Banland", icon: "@roblox", w: 340, h: 220, content, resizable: false, controls: "close", cls: "launcher-window" });
    win.el.style.height = "auto";
    win.el.style.left = Math.round((d.width - win.el.offsetWidth) / 2) + "px";
    win.el.style.top = Math.round((d.height - win.el.offsetHeight) / 2.4) + "px";
    $(".window-body", win.el).classList.add("launcher-body");
    let failed = false, pct = 0;
    const L = {
      win, game,
      setProgress(p, text, detail) {
        if (failed) return;
        if (typeof p === "number" && isFinite(p)) pct = Math.max(0, Math.min(100, p));
        if (text) $(".launcher-title", content).textContent = text;
        if (detail !== undefined) {
          const parts = (detail || "").split(" — ");
          $(".launcher-detail", content).textContent = parts[0] || "";
          $(".launcher-eta", content).textContent = parts[1] || "";
        }
        const bar = $(".launcher-bar", content);
        bar.classList.toggle("has-progress", pct > 0);
        if (bar.tagName === "PROGRESS") bar.value = pct;
        else (bar.querySelector(".progress-indicator-bar, div") || bar).style.width = pct + "%";
        if (bar.getAttribute("role") === "progressbar") bar.setAttribute("aria-valuenow", String(Math.round(pct)));
      },
      fail(text) {
        failed = true;
        content.classList.add("failed");
        $(".launcher-title", content).textContent = "An error occurred while starting Banland";
        $(".launcher-detail", content).textContent = text || "Something went wrong. Please try again.";
        $(".launcher-cancel", content).textContent = "OK";
        const bar = $(".launcher-bar", content);
        bar.classList.add("error");
        focus(win);
      },
      rerender() { $(".launcher-progress", content).innerHTML = progressHtml(); $(".launcher-logo", content).src = iconSrc("@roblox"); L.setProgress(pct); },
    };
    $(".launcher-cancel", content).addEventListener("click", () => cancelLaunch());
    win.onClose = () => { if (launcher === L) { launcher = null; if (game.loading) close(game); } };
    launcher = L;
    L.setProgress(0);
    return L;
  }
  function closeLauncher() {
    if (!launcher) return;
    const L = launcher;
    launcher = null;
    close(L.win);
  }
  function cancelLaunch() {
    const L = launcher;
    closeLauncher();
    if (L && windows.has(L.game.id)) close(L.game);
  }
  // ---------- Touch controls for the game (phones/tablets) ----------
  // A virtual joystick (WASD), Jump (Space) and zoom (I/O) over the game. Keys are dispatched as KeyboardEvents into
  // play.html's #Emu frame (the emulator listens on its window); without one we post {rb:"input"} to play.html instead.
  const coarse = matchMedia("(pointer: coarse)");
  const KEYS = { w: ["KeyW", "w", 87], a: ["KeyA", "a", 65], s: ["KeyS", "s", 83], d: ["KeyD", "d", 68],
    space: ["Space", " ", 32], i: ["KeyI", "i", 73], o: ["KeyO", "o", 79] };
  function sendKey(game, name, down) {
    const [code, key, keyCode] = KEYS[name];
    let target = null;
    try { target = game.iframe.contentDocument?.getElementById("Emu")?.contentWindow || null; } catch { /* ignore */ }
    if (target && target.KeyboardEvent) {
      target.dispatchEvent(new target.KeyboardEvent(down ? "keydown" : "keyup", { code, key, keyCode, which: keyCode, bubbles: true, cancelable: true }));
    } else {
      try { game.iframe.contentWindow.postMessage({ rb: "input", kind: "key", code, key, keyCode, down }, location.origin); } catch { /* ignore */ }
    }
  }
  function attachTouchControls(game) {
    if (game.touch) return;
    const held = new Set();
    const set = (name, down) => {
      if (down === held.has(name)) return;
      if (down) held.add(name); else held.delete(name);
      sendKey(game, name, down);
    };
    const pad = document.createElement("div");
    pad.className = "touchpad";
    pad.innerHTML = `
      <div class="tp-stick" aria-label="Move"><div class="tp-knob"></div></div>
      <div class="tp-right">
        <button type="button" class="tp-zoom" data-key="i" aria-label="Zoom in">+</button>
        <button type="button" class="tp-zoom" data-key="o" aria-label="Zoom out">&minus;</button>
        <button type="button" class="tp-jump" data-key="space" aria-label="Jump">JUMP</button>
      </div>
      <button type="button" class="tp-hide" title="Hide touch controls">&#127918;</button>`;
    $(".window-body", game.el).appendChild(pad);
    // Joystick -> WASD
    const stick = $(".tp-stick", pad), knob = $(".tp-knob", pad);
    let sid = null;
    const moveStick = (e) => {
      const r = stick.getBoundingClientRect(), R = r.width / 2;
      let dx = e.clientX - (r.left + R), dy = e.clientY - (r.top + R);
      const len = Math.hypot(dx, dy), k = len > R ? R / len : 1;
      dx *= k; dy *= k;
      knob.style.transform = `translate(${dx}px, ${dy}px)`;
      const nx = dx / R, ny = dy / R, T = 0.35;
      set("w", ny < -T); set("s", ny > T); set("a", nx < -T); set("d", nx > T);
    };
    const endStick = () => { sid = null; knob.style.transform = ""; for (const k of ["w", "a", "s", "d"]) set(k, false); };
    stick.addEventListener("pointerdown", (e) => { e.preventDefault(); sid = e.pointerId; stick.setPointerCapture(sid); moveStick(e); });
    stick.addEventListener("pointermove", (e) => { if (e.pointerId === sid) moveStick(e); });
    stick.addEventListener("pointerup", endStick);
    stick.addEventListener("pointercancel", endStick);
    for (const b of pad.querySelectorAll("[data-key]")) {
      const k = b.dataset.key;
      b.addEventListener("pointerdown", (e) => { e.preventDefault(); b.setPointerCapture(e.pointerId); b.classList.add("down"); set(k, true); });
      const up = () => { b.classList.remove("down"); set(k, false); };
      b.addEventListener("pointerup", up);
      b.addEventListener("pointercancel", up);
      b.addEventListener("contextmenu", (e) => e.preventDefault());
    }
    $(".tp-hide", pad).addEventListener("click", () => pad.classList.toggle("collapsed"));
    game.touch = { pad, release: () => { for (const k of [...held]) set(k, false); } };
  }

  function gameReady(game, width, height) {
    clearTimeout(game.fallback);
    if (!game.loading) return;
    const cw = width > 0 ? width : game.client.w, ch = height > 0 ? height : game.client.h;
    game.aspect = cw / ch;
    game.client = { w: cw, h: ch };
    setClientSize(game, cw, ch);
    closeLauncher();
    revealWindow(game);
    // Phones/tablets: biggest aspect-correct size, plus on-screen controls.
    if (mobile.matches || coarse.matches) { toggleMaxAspect(game, true); attachTouchControls(game); }
    try { game.iframe.focus(); game.iframe.contentWindow.focus(); } catch { /* ignore */ }
  }

  window.addEventListener("message", (e) => {
    const d = e.data;
    if (!d || typeof d !== "object" || d.rb !== "play") return;
    const game = findApp("play");
    if (!game || !game.iframe || e.source !== game.iframe.contentWindow) return;
    game.heard = true;
    if (d.kind === "progress") launcher?.setProgress(Number(d.pct), typeof d.text === "string" ? d.text.slice(0, 120) : "", typeof d.detail === "string" ? d.detail.slice(0, 200) : undefined);
    else if (d.kind === "ready") gameReady(game, Number(d.width), Number(d.height));
    else if (d.kind === "error") {
      clearTimeout(game.fallback);
      const text = typeof d.text === "string" ? d.text.slice(0, 300) : "";
      if (launcher) launcher.fail(text);
      else msgBox({ title: "Roblox", icon: "error", text: text || "The game hit an error." });
    }
  });

  // One RobloxApp.exe at a time: the emulator is heavy.
  async function play(placeId, placeName, url) {
    const info = RB.apps.play;
    const existing = findApp("play");
    if (existing) {
      if (existing.placeId === placeId) { if (existing.loading && launcher) focus(launcher.win); else focus(existing); return existing; }
      const ok = await msgBox({ title: "RobloxApp.exe", icon: "warn",
        text: `ROBLOX is already running ${existing.placeName}. Close it and start ${placeName}?`, buttons: ["Yes", "No"] });
      if (ok !== "Yes") { if (!existing.loading) focus(existing); return existing; }
      closeLauncher();
      close(existing);
    }
    // The emulator needs SharedArrayBuffer, which browsers only allow on secure (https or localhost) pages.
    if (!window.crossOriginIsolated) {
      const go = await msgBox({ title: "Roblox", icon: "warn", buttons: ["Try anyway", "Cancel"],
        text: "This page isn't loaded over a secure (https) connection, so the game engine can't start in fast mode " +
          "and probably won't run.\n\nOn a phone or another computer, use the https link from the Banland tunnel " +
          "(start-rbxbanland.bat on the host PC) instead of the http://192.168... address." });
      if (go !== "Try anyway") return null;
    }
    // Client area we intend to show (CSS px), 4:3 by default, clamped to the desktop.
    const d = deskRect();
    const client = fitRatio(GAME_DEFAULT.w, GAME_DEFAULT.h, d.width - 24, d.height - 48);
    const src = `${url}${url.includes("?") ? "&" : "?"}embed=1&cw=${client.w}&ch=${client.h}`;
    const game = createWindow({ app: "play", title: info.title, icon: info.icon, w: client.w + 20, h: client.h + 40, url: src,
      background: true, cls: "game-window" });
    game.placeId = placeId;
    game.placeName = placeName;
    game.client = client;
    game.aspect = client.w / client.h;
    setTitle(game, `RobloxApp.exe - ${placeName}`);
    setClientSize(game, client.w, client.h);
    openLauncher(game);
    // An older play.html that never talks to us: reveal the window after a while instead of hanging forever.
    game.iframe.addEventListener("load", () => {
      clearTimeout(game.fallback);
      game.fallback = setTimeout(() => { if (game.loading && !game.heard) gameReady(game, client.w, client.h); }, NO_MESSAGE_FALLBACK_MS);
    }, { once: true });
    return game;
  }

  // The game itself: the normal page in a window (?retro=0 keeps it from opening the shell again).
  let lastRobloxPath = "";
  function robloxPath() {
    const w = findApp("roblox");
    try { const l = w && w.iframe.contentWindow.location; if (l && l.href !== "about:blank") return l.pathname + l.search.replace(/[?&]retro=0/, "").replace(/^&/, "?"); } catch { /* ignore */ }
    return lastRobloxPath;
  }
  function openRoblox(path) {
    let w = findApp("roblox");
    if (w && w.quiet && !path) { w = null; }
    if (w && !path) { if (!w.loading) focus(w); else if (launcher) focus(launcher.win); return w; }
    return launchPath(path || "/", "Banland");   // every (re)load goes through the launcher
  }
  // Launch a place: close the website window, show the launcher, and boot the game in a hidden window that appears once
  // the page's own loading overlay is done. mode: "solo" (this tab only) or "online" (its game server).
  const gameKey = (g) => g.file.replace(/^games\//, "").replace(/\.rbxl$/, "");
  function playGame(g, mode) {
    const key = gameKey(g);
    try {
      const r = JSON.parse(localStorage.getItem("rc2008.recentGames") || "[]");
      localStorage.setItem("rc2008.recentGames", JSON.stringify([g.file, ...r.filter((f) => f !== g.file)].slice(0, 30)));
    } catch { /* ignore */ }
    // The 'Crossroads' entry is the site's default public server via ?mp=1; solo still passes ?game= so autoJoin doesn't hijack it.
    const path = g.file === "games/2006/2006M_-_Crossroads.rbxl" && mode === "online" ? "/?mp=1" : "/?game=" + encodeURIComponent(key) + (mode === "online" ? "&mp=game" : "");
    return launchPath(path, g.title, g.thumb ? "/" + g.thumb : "");
  }
  function launchPath(path, name, thumb) {
    closeLauncher();
    const old = findApp("roblox");
    if (old) close(old);
    lastRobloxPath = path;
    const d = deskRect(), cw = Math.min(1000, d.width - 130), ch = Math.min(680, d.height - 50);
    const game = createWindow({ app: "roblox", title: name, icon: "@roblox", w: cw, h: ch, url: path + (path.includes("?") ? "&" : "?") + "retro=0", background: true });
    const L = openLauncher(game);
    L.setProgress(0, `Starting ${name}...`, "Waiting for the engine to start...");
    const showThumb = (src) => {
      const box = $(".launcher", L.win.el);
      if (!src || !box || box.querySelector(".launcher-thumb")) return;
      const im = document.createElement("img");
      im.className = "launcher-thumb"; im.alt = ""; im.src = src; im.onerror = () => im.remove();
      $(".launcher-hero", box).prepend(im);
      L.win.el.style.height = "auto";
    };
    showThumb(thumb);
    const t0 = Date.now();
    const done = () => { clearInterval(poll); if (game.loading && windows.has(game.id)) { closeLauncher(); revealWindow(game); } };
    const poll = setInterval(() => {
      if (!windows.has(game.id) || !game.loading) return clearInterval(poll);
      let doc = null;
      try { doc = game.iframe.contentDocument; } catch { /* ignore */ }
      const ov = doc && doc.getElementById("loading");
      if (ov) {
        const lt = doc.getElementById("loadThumb");
        if (lt && lt.src && !lt.hidden) showThumb(lt.src);
        if (ov.classList.contains("done")) return done();
        const pct = parseFloat(doc.getElementById("loadPct")?.textContent);
        const st = (doc.getElementById("loadStatus")?.textContent || "").trim();
        if (/crash|error|failed|could not/i.test(st)) { clearInterval(poll); return launcher?.fail(st); }
        launcher?.setProgress(isFinite(pct) ? pct : undefined, `Starting ${name}...`, (doc.getElementById("loadStatus")?.textContent || "").slice(0, 120));
      }
      if (Date.now() - t0 > 90000) done();   // never leave the launcher up forever
    }, 250);
    return game;
  }
  // Banland Settings: the page's own settings menu, opened in the (re)opened Banland window.
  // Banland Settings: a themed panel of the shell's own (not the page's dark menu). Its controls mirror the game page's
  // #menu controls one-to-one (value copied both ways, events re-fired), so every setting keeps its real handler.
  const BS_TABS = [["pane-settings", "General"], ["pane-character", "Character"], ["pane-shaders", "Graphics"], ["pane-place", "Place"], ["pane-output", "Output"], ["pane-credits", "Credits"]];
  // Tabs whose UI is a full-window page overlay (avatar editor, output log): the button brings the game window forward and opens it there.
  const BS_OPEN = { "pane-character": ["Character editor", "Open character editor", (d) => d.defaultView.__avOpen?.()],
    "pane-output": ["Output log", "Open output", (d) => { d.getElementById("menu").classList.add("open"); d.querySelector('.tabs span[data-t="output"]').click(); }] };
  function showEngine() {
    const w = findApp("roblox"); if (!w) return;
    if (w.quiet) { w.quiet = false; revealWindow(w); } else focus(w);
  }
  function engineDoc() {
    let w = findApp("roblox");
    if (!w) {   // no game open: boot the page quietly (no launcher, no window) just to own the settings controls
      w = createWindow({ app: "roblox", title: "Banland", icon: "@roblox", w: 800, h: 560, url: "/?retro=0", background: true });
      w.quiet = true;
    }
    try { const d = w.iframe.contentDocument; return d && d.getElementById("menu") ? d : null; } catch { return null; }
  }
  let bsSeq = 0;
  function renderBSettings(el) {
    el.innerHTML = `<div class="dp bs">
      <menu class="dp-tabs" role="tablist">${BS_TABS.map(([id, l], i) => `<li aria-selected="${i === 0}"><a href="#" data-tab="${id}">${l}</a></li>`).join("")}</menu>
      <div class="dp-panel bs-panel" role="tabpanel"><p class="bs-wait">Waiting for Banland to start...</p></div>
      <div class="dp-buttons"><button type="button" class="dp-ok default">Close</button></div></div>`;
    const panel = $(".bs-panel", el), tabs = $(".dp-tabs", el);
    let doc = null, cur = BS_TABS[0][0];
    const pairs = [];
    const push = (from, to) => { if (from.type === "checkbox") to.checked = from.checked; else to.value = from.value; };
    const build = () => {
      pairs.length = 0; panel.innerHTML = "";
      for (const [id] of BS_TABS) {
        const page = document.createElement("div"); page.className = "bs-page"; page.dataset.page = id; page.hidden = id !== cur;
        if (BS_OPEN[id]) {
          const [h, label, fn] = BS_OPEN[id];
          page.innerHTML = `<h4>${h}</h4><div class="row"><span>Opens in the game window.</span><button type="button">${label}</button></div>`;
          page.querySelector("button").addEventListener("click", () => { showEngine(); fn(doc); });
          panel.appendChild(page); continue;
        }
        for (const n of doc.getElementById(id).children) {
          if (n.hidden || n.style.display === "none" || n.querySelector("input[type=file], #optRetro") || n.id === "rowDreamscape") continue;
          if (n.classList.contains("note") && /retro desktop/.test(n.textContent)) continue;   // the shell has its own theme row
          const c = n.cloneNode(true);
          for (const x of c.querySelectorAll("[id]")) x.removeAttribute("id");
          for (const x of c.querySelectorAll("[onclick]")) x.removeAttribute("onclick");
          const oc = [...n.querySelectorAll("input,select,button")], cc = [...c.querySelectorAll("input,select,button")];
          oc.forEach((o, i) => {
            const m = cc[i]; if (!m) return;
            if (m.tagName === "BUTTON") m.addEventListener("click", () => { if (o.id === "gOpen") return launch("games"); o.click(); if (id === "pane-place") showEngine(); });
            else { pairs.push([o, m]); push(o, m);
              for (const ev of ["input", "change"]) m.addEventListener(ev, () => { push(m, o); o.dispatchEvent(new Event(ev, { bubbles: true })); }); }
          });
          const cb = c.querySelector("input[type=checkbox]");
          if (cb) { const k = "bs" + (bsSeq++); cb.id = k; const l = document.createElement("label"); l.htmlFor = k; l.textContent = c.querySelector("span").textContent; c.querySelector("span").replaceWith(l); c.classList.add("cb"); c.prepend(cb); }
          page.appendChild(c);
          if (id === "pane-settings" && n.tagName === "H4" && n.textContent === "Appearance") {   // theme picker is the shell's own
            const r = document.createElement("div"); r.className = "row";
            r.innerHTML = `<span>Desktop theme</span><select>${Object.entries(THEMES).map(([k, v]) => `<option value="${k}"${k === theme() ? " selected" : ""}>${v}</option>`).join("")}</select>`;
            r.querySelector("select").addEventListener("change", (e) => setTheme(e.target.value));
            page.appendChild(r);
          }
        }
        panel.appendChild(page);
      }
    };
    tabs.addEventListener("click", (e) => {
      const a = e.target.closest("a[data-tab]"); if (!a) return; e.preventDefault(); cur = a.dataset.tab;
      for (const li of tabs.children) li.setAttribute("aria-selected", String(li.contains(a)));
      for (const p of $$(".bs-page", panel)) p.hidden = p.dataset.page !== cur;
    });
    $(".dp-ok", el).addEventListener("click", () => close(findApp("bsettings")));
    const tick = () => {
      if (!el.isConnected) return clearInterval(timer);
      const d = engineDoc();
      if (!d) return;
      if (d !== doc) { doc = d; build(); return; }
      for (const [o, m] of pairs) if (m !== document.activeElement && !(m.type === "range" && m.matches(":active"))) push(o, m);
    };
    const timer = setInterval(tick, 700);
    setTimeout(tick, 50);   // after createWindow has attached el
  }

  function renderGames(el) {
    el.classList.add("gm");
    el.innerHTML = `<div class="gm-bar">
        <input type="search" class="gm-q" placeholder="Search games..." aria-label="Search games">
        <select class="gm-au" aria-label="Creator"><option value="">All creators</option></select>
        <select class="gm-sort" aria-label="Sort"><option value="play">Most played</option><option value="visits">Most visited</option><option value="title">A-Z</option><option value="random">Random</option></select>
        <button type="button" class="gm-rand" title="Open a random game">Random game</button>
      </div>
      <div class="gm-main"><ul class="gm-tabs" role="tablist" aria-label="Categories"></ul>
        <div class="gm-grid" tabindex="0"><p class="gm-msg">Loading games...</p></div></div>
      <div class="statusbar gm-status">Loading...</div>`;
    const tabsEl = $(".gm-tabs", el), grid = $(".gm-grid", el), status = $(".gm-status", el);
    const q = $(".gm-q", el), au = $(".gm-au", el), sort = $(".gm-sort", el);
    const favs = new Set((() => { try { return JSON.parse(localStorage.getItem("rc2008.favGames") || "[]"); } catch { return []; } })());
    const saveFavs = () => { try { localStorage.setItem("rc2008.favGames", JSON.stringify([...favs])); } catch { /* ignore */ } };
    const recent = () => { try { return JSON.parse(localStorage.getItem("rc2008.recentGames") || "[]"); } catch { return []; } };
    let games = [], visits = {}, srv = null, year = "Popular", sel = null;
    const playing = (g) => (srv && srv[g.file] ? srv[g.file].players : 0);
    const visited = (g) => visits[g.file] || 0;
    const tabLabel = (y) => y === "Popular" ? "Popular" : y === "Recent" ? `Recent (${recent().length})` : y === "upload" ? `User made (${games.filter((g) => g.year === "upload").length})`
      : y === "tc" ? `Team Create (${games.filter((g) => g.year === "tc").length})` : y === "people" ? `People${folk ? ` (${folk.filter((p) => p.online).length} online)` : ""}` : y;
    const rand = $(".gm-rand", el);
    let shuffleSeed = 1;
    let detail = null;   // game whose detail view is open
    function drawDetail(g) {
      const i = games.indexOf(g), pl = g.tcKey ? `${g.editors} editing` : `${playing(g)} playing`, made = g.year === "upload" || g.year === "tc" ? (g.time ? new Date(g.time).getFullYear() : "") : g.year;
      const acts = g.tcKey ? `<button type="button" class="default" data-act="team">Edit in Team Create</button>`
        : g.supported ? `<button type="button" class="default" data-act="solo">Play Solo</button><button type="button" data-act="online">${srv && srv[g.file] ? "Join" : "Play online"}</button>` : `<span class="gm-off">unsupported</span>`;
      status.textContent = g.title;
      grid.innerHTML = `<div class="gm-detail" data-i="${i}"><button type="button" class="gm-back" data-act="back">&lt; Back</button>
        <div class="gm-dth">${g.thumb ? `<img src="/${RB.esc(g.thumb)}" alt="" onerror="this.remove()">` : ""}</div>
        <div class="gm-dinfo"><h3>${RB.esc(g.title)}</h3>
          <div class="gm-by"><div class="gm-cava"></div><div class="gm-meta">${g.owner ? "by " + RB.esc(g.owner) : ""}${made ? " &middot; " + RB.esc(String(made)) : ""}</div></div>
          <div class="gm-vote"></div>
          <div class="gm-meta${g.tcKey ? "" : playing(g) ? " live" : ""}">${pl}${g.tcKey ? "" : " &middot; " + visited(g).toLocaleString("en-US") + " visits"}</div>
          ${g.description ? `<p class="gm-desc">${RB.esc(g.description)}</p>` : ""}
          <div class="gm-acts"><button type="button" data-act="fav">${favs.has(g.file) ? "Unfavorite" : "Favorite"}</button>${acts}</div></div>
        <div class="gm-dsec gm-evt" hidden></div><div class="gm-dsec gm-srv" hidden></div><div class="gm-dsec gm-com" hidden></div></div>`;
      if (!g.tcKey) enrichDetail(g, grid.querySelector(".gm-detail"));
    }
    // ---- detail extras: creator render, likes, servers, comments (same endpoints as the website's game page) ----
    const uidOf = () => { try { return localStorage["rc2008.uid"] || ""; } catch { return ""; } };
    const hdr = () => { const o = readLS("rc2008.owner"), u = uidOf(); return o.uid === u && o.secret ? { "X-Uid": u, "X-Owner": o.secret } : { "X-Uid": u }; };
    const readLS = (k) => { try { return JSON.parse(localStorage[k]) || {}; } catch { return {}; } };
    const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
    const post = (url, body) => fetch(url, { method: "POST", headers: hdr(), body: JSON.stringify({ uid: uidOf(), ...body }) })
      .then(async (r) => ({ ok: r.ok, j: await r.json().catch(() => ({})) })).catch(() => ({ ok: false, j: {} }));
    const ago = (t) => { const x = (Date.now() - t) / 1000; return x < 60 ? "just now" : x < 3600 ? Math.floor(x / 60) + "m ago" : x < 86400 ? Math.floor(x / 3600) + "h ago" : x < 2592000 ? Math.floor(x / 86400) + "d ago" : new Date(t).toLocaleDateString(); };
    function engineThumb(look) {
      engineDoc();   // a (quiet) game page owns the avatar renderer
      const w = findApp("roblox"), win = w && w.iframe && w.iframe.contentWindow;
      return win && win.__personThumb ? win.__personThumb(look) : null;
    }
    async function enrichDetail(g, root) {
      const stale = () => detail !== g || !root.isConnected;
      const $r = (q2) => root.querySelector(q2);
      // creator character render
      fetch("/game/creator?game=" + encodeURIComponent(g.file)).then((r) => (r.ok ? r.json() : null)).catch(() => null).then(async (r) => {
        for (let i = 0; i < 40 && !stale(); i++) {
          const pr = engineThumb((r && r.look) || null);
          if (pr) { const u = await pr; if (u && !stale()) $r(".gm-cava").innerHTML = `<img src="${u}" alt="">`; return; }
          await sleep(1500);
        }
      });
      // likes / dislikes
      const vs = await fetch("/game/votes", { headers: hdr(), cache: "no-store" }).then((r) => (r.ok ? r.json() : null)).catch(() => null);
      if (!stale() && vs) {
        let [up, dn] = (vs.votes || {})[g.file] || [0, 0], mine = (vs.mine || {})[g.file] || 0;
        const token = readLS("rc2008.play")[g.file], box = $r(".gm-vote");
        const paint = () => {
          box.innerHTML = `<button type="button" data-v="1" class="${mine === 1 ? "on" : ""}" ${token ? "" : "disabled"} title="${token ? "Like" : "Play this game to vote"}">&#128077; ${up}</button><button type="button" data-v="-1" class="${mine === -1 ? "on" : ""}" ${token ? "" : "disabled"} title="${token ? "Dislike" : "Play this game to vote"}">&#128078; ${dn}</button><span class="gm-meta">${up + dn ? Math.round(100 * up / (up + dn)) + "% liked" : "no votes yet"}${token ? "" : " &middot; play to vote"}</span>`;
        };
        paint();
        box.onclick = async (e) => {
          const b = e.target.closest("button[data-v]"); if (!b || !token) return;
          const v = +b.dataset.v, r = await post("/game/vote", { game: g.file, token, vote: mine === v ? 0 : v });
          if (r.ok) { up = r.j.up; dn = r.j.down; mine = r.j.mine || 0; paint(); }
        };
      }
      // host a Discord event (the bot holds the server-wide cooldown)
      if (g.supported) {
        const evs = $r(".gm-evt"), token = readLS("rc2008.play")[g.file], guest = /^guest\b/i.test(readLS("rc2008.avatar").name || "Guest");
        evs.hidden = false;
        evs.innerHTML = `<h4>Host an event</h4>` + (guest
          ? `<div class="gm-meta">Guests can't host events. Pick a username first.</div>`
          : token
          ? `<div class="gm-evf"><button type="button">Host event</button><span class="gm-meta gm-evm">Posts this game in Discord and pings the Events role. One per server every 30 min.</span></div>`
          : `<div class="gm-meta">Play this game first, then you can host an event for it.</div>`);
        if (token && !guest) {
          const b = evs.querySelector("button"), m = evs.querySelector(".gm-evm");
          b.onclick = async () => {
            b.disabled = true; m.textContent = "Posting...";
            const me = readLS("rc2008.avatar"), pr = engineThumb(me), avatar = pr ? await Promise.race([pr, sleep(8000)]) : "";   // your character render for the Discord post
            const r = await fetch("/game/event", { method: "POST", headers: hdr(), body: JSON.stringify({ uid: uidOf(), game: g.file, token, name: me.name || "", avatar: typeof avatar === "string" ? avatar : "" }) })
              .then(async (x) => ({ ok: x.ok, j: await x.json().catch(() => ({})) })).catch(() => ({ ok: false, j: {} }));
            const wait = r.j.retry_after ? ` Try again in ${Math.ceil(r.j.retry_after / 60)} min.` : "";
            m.textContent = r.ok ? "Event posted in Discord!" : (r.j.error ? r.j.error[0].toUpperCase() + r.j.error.slice(1) : r.j.retry_after ? "The server is on cooldown" : "Could not post") + "." + wait;
            b.disabled = !!r.ok;
          };
        }
      }
      // who is playing now
      fetch("/people", { cache: "no-store" }).then((r) => (r.ok ? r.json() : null)).catch(() => null).then((all) => {
        if (stale() || !all) return;
        const n = playing(g), names = all.filter((p) => p.online && p.mode === "play" && p.game === g.file).map((p) => p.name).slice(0, n);
        const sec = $r(".gm-srv"); sec.hidden = false;
        sec.innerHTML = `<h4>Servers</h4>` + (n ? `<div class="gm-srvrow"><div><b>${n} ${n === 1 ? "player" : "players"}</b><div class="gm-meta">${RB.esc(names.join(", "))}</div></div><button type="button" class="default" data-act="online">Join</button></div>` : `<div class="gm-meta">No one is playing</div>`);
      });
      // comments
      const sec = $r(".gm-com"); sec.hidden = false;
      sec.innerHTML = `<h4>Comments</h4><div class="gm-cform"></div><div class="gm-cnote gm-meta"></div><div class="gm-clist"></div><button type="button" class="gm-cmore" hidden>Show more</button>`;
      const list = $r(".gm-clist", sec) || sec.querySelector(".gm-clist"), note = sec.querySelector(".gm-cnote"), more = sec.querySelector(".gm-cmore"), head = sec.querySelector("h4");
      let last = 0, total = 0;
      const form = (parent, label) => {
        const f = document.createElement("div"); f.className = "gm-cf";
        f.innerHTML = `<textarea maxlength="500" rows="2" placeholder="${parent ? "Write a reply" : "Write a comment"}"></textarea><span class="gm-meta"></span><button type="button" class="default">${label}</button>`;
        const ta = f.querySelector("textarea"), msg = f.querySelector("span"), go2 = f.querySelector("button");
        go2.onclick = async () => {
          if (!ta.value.trim()) return;
          go2.disabled = true;
          const r = await post("/comments/add", { game: g.file, parent, text: ta.value, name: readLS("rc2008.avatar").name || "Player" });
          go2.disabled = false;
          if (!r.ok) { msg.textContent = r.j.error || "could not post"; return; }
          ta.value = ""; msg.textContent = ""; load(true);
        };
        return f;
      };
      const item = (c, top) => {
        const e = document.createElement("div"); e.className = "gm-c";
        e.innerHTML = `<div class="gm-cwho"><b>${RB.esc(c.name)}</b>${c.creator ? `<span class="gm-tag">Creator</span>` : ""}<small>${ago(c.t)}</small></div><div class="gm-ctxt">${RB.esc(c.text)}</div><div class="gm-cacts"><button type="button" data-k="like" class="${c.liked ? "on" : ""}">&hearts; ${c.likes || ""}</button>${top ? `<button type="button" data-k="reply">Reply</button>` : ""}<button type="button" data-k="report">Report</button></div>`;
        const acts = e.querySelector(".gm-cacts"); let reply = null;
        acts.onclick = async (ev) => {
          const b = ev.target.closest("button[data-k]"); if (!b) return;
          if (b.dataset.k === "like") { const r = await post("/comments/like", { id: c.id, on: !c.liked }); if (r.ok) { c.liked = r.j.liked; c.likes = r.j.likes; b.className = c.liked ? "on" : ""; b.innerHTML = "&hearts; " + (c.likes || ""); } else note.textContent = r.j.error || "could not like"; }
          else if (b.dataset.k === "reply") { if (reply) { reply.remove(); reply = null; } else { reply = form(c.id, "Reply"); acts.after(reply); } }
          else { b.disabled = true; const r = await post("/comments/report", { id: c.id }); b.textContent = r.ok ? "Reported" : r.j.error || "could not report"; }
        };
        for (const x of c.replies || []) { const ch = item(x, false); ch.classList.add("gm-reply"); e.append(ch); }
        return e;
      };
      async function load(reset) {
        more.disabled = true;
        const r = await fetch("/comments?game=" + encodeURIComponent(g.file) + (reset || !last ? "" : "&before=" + last), { headers: hdr(), cache: "no-store" }).then((x) => (x.ok ? x.json() : null)).catch(() => null);
        more.disabled = false;
        if (stale()) return;
        if (!r || !r.comments) { note.textContent = "Comments are unavailable right now."; return; }
        if (reset) { list.textContent = ""; last = 0; }
        for (const c of r.comments) { list.append(item(c, true)); last = c.id; }
        total = r.total; head.textContent = total ? `Comments (${total})` : "Comments";
        more.hidden = !r.more; note.textContent = total ? "" : "No comments yet.";
      }
      sec.querySelector(".gm-cform").append(form(0, "Post"));
      more.onclick = () => load(false);
      load(true);
    }
    let folk = null, folkAt = 0;
    const peopleLoad = async () => {
      folkAt = Date.now();
      const r = await fetch("/people", { cache: "no-store" }).then((x) => (x.ok ? x.json() : null)).catch(() => null);
      if (Array.isArray(r)) folk = r;
      if (el.isConnected && year === "people") render();
    };
    const peopleTimer = setInterval(() => { if (!el.isConnected) return clearInterval(peopleTimer); if (year === "people" && Date.now() - folkAt > 9000) peopleLoad(); }, 3000);
    const status_of = (p) => !p.online ? "Offline" : p.mode === "studio" ? "In Studio" : p.title ? (p.mode === "play" ? "Playing " : p.mode === "solo" ? "Playing solo: " : "Online - ") + p.title : p.mode === "menu" ? "Online" : "Playing";
    const thumbs = new Map();   // look JSON -> data URL of the character render (made by the game page's own avatar viewer)
    let thumbTimer = 0;
    function fillThumbs() {
      clearTimeout(thumbTimer);
      if (!el.isConnected || year !== "people") return;
      const todo = $$(".gm-av[data-look]", grid).filter((n) => !n.querySelector("img"));
      if (!todo.length) return;
      engineDoc();   // makes sure a (quiet) game page exists: it owns the avatar renderer
      const w = findApp("roblox"), win = w && w.iframe && w.iframe.contentWindow;
      if (win && win.__personThumb) for (const n of todo) {
        const key = n.dataset.look, look = JSON.parse(key);
        if (thumbs.has(key)) { n.innerHTML = `<img src="${thumbs.get(key)}" alt="">`; continue; }
        win.__personThumb(look).then((u) => { if (!u) return; thumbs.set(key, u); for (const m of $$(".gm-av[data-look]", grid)) if (m.dataset.look === key && !m.querySelector("img")) m.innerHTML = `<img src="${u}" alt="">`; }).catch(() => {});
      }
      thumbTimer = setTimeout(fillThumbs, 1500);
    }
    function drawPeople(needle) {
      const list = (folk || []).filter((p) => !needle || (p.name + " " + (p.title || "")).toLowerCase().includes(needle));
      status.textContent = `${list.length} ${list.length === 1 ? "person" : "people"}`;
      if (!folk) { grid.innerHTML = `<p class="gm-msg">Loading people...</p>`; return; }
      const row = (p) => {
        const g = p.game && games.find((x) => x.file === p.game && !x.tcKey);
        const act = g && g.supported && (p.mode === "play" || p.mode === "solo") ? `<button type="button" class="default" data-pg="${RB.esc(p.game)}" data-pm="${p.mode}">${p.mode === "play" ? "Join" : "Play"}</button>` : "";
        const key = JSON.stringify(p.look || null), got = thumbs.get(key);
        return `<div class="gm-card gm-person"><div class="gm-av" data-look="${RB.esc(key)}">${got ? `<img src="${got}" alt="">` : RB.esc((p.name || "?")[0].toUpperCase())}</div><div class="gm-pw"><div class="gm-ti" title="${RB.esc(p.name)}">${RB.esc(p.name)}</div><div class="gm-meta${p.online ? " live" : ""}">${RB.esc(status_of(p))}</div></div>${act}</div>`;
      };
      const part = (online) => { const some = list.filter((p) => !!p.online === online); return some.length ? `<div class="gm-phead">${online ? "Online" : "Offline"} &middot; ${some.length}</div>` + some.map(row).join("") : ""; };
      grid.innerHTML = part(true) + part(false) || `<p class="gm-msg">No people found.</p>`;
      fillThumbs();
    }
    rand.addEventListener("click", () => { const p = games.filter((g) => g.supported && g.year !== "tc"); if (p.length) go(p[Math.floor(Math.random() * p.length)], "solo"); });
    function render() {
      rand.hidden = year !== "Popular" || !!detail;
      grid.classList.toggle("gm-people", year === "people");
      au.hidden = sort.hidden = year === "people" || !!detail;
      const years = ["Popular", "people", "Recent", "upload", "tc", ...new Set(games.map((g) => g.year).filter((y) => y !== "upload" && y !== "tc" && y !== "people"))];
      if (!years.includes(year)) year = "Popular";
      tabsEl.innerHTML = years.map((y) => `<li role="tab" tabindex="0" data-y="${RB.esc(y)}" aria-selected="${y === year}">${iconImg(y === "Popular" || y === "people" ? "@roblox" : "@folder", 16)}<span>${RB.esc(tabLabel(y))}</span></li>`).join("");
      if (detail && year !== "people") { applyIcons(tabsEl); return drawDetail(detail); }
      if (year === "people") { applyIcons(tabsEl); if (!folk || Date.now() - folkAt > 9000) peopleLoad(); return drawPeople(q.value.trim().toLowerCase()); }
      const inYear = year === "Popular" ? games.filter((g) => !g.tcKey) : year === "Recent" ? recent().map((f) => games.find((g) => g.file === f)).filter(Boolean) : games.filter((g) => g.year === year);
      const cur = au.value;
      au.innerHTML = `<option value="">All creators</option>` + [...new Set(inYear.map((g) => g.owner))].sort((a, b) => String(a).toLowerCase() < String(b).toLowerCase() ? -1 : 1)
        .map((a) => `<option value="${RB.esc(a)}">${RB.esc(a || "(no owner)")}</option>`).join("");
      au.value = [...au.options].some((o) => o.value === cur) ? cur : "";
      const needle = q.value.trim().toLowerCase();
      let list = inYear.filter((g) => (!au.value || g.owner === au.value) && (!needle || (g.title + " " + g.owner).toLowerCase().includes(needle)));
      if (year !== "Recent") {
        const rnd = (f) => { let h = shuffleSeed; for (const c of f) h = Math.imul(h ^ c.charCodeAt(0), 2654435761) >>> 0; return h; };
        list.sort(sort.value === "random" ? (a, b) => rnd(a.file) - rnd(b.file) : sort.value === "title" ? (a, b) => a.title.localeCompare(b.title)
          : sort.value === "visits" ? (a, b) => visited(b) - visited(a) || playing(b) - playing(a) || a.title.localeCompare(b.title)
          : (a, b) => playing(b) - playing(a) || visited(b) - visited(a) || a.title.localeCompare(b.title));
        list = [...list.filter((g) => favs.has(g.file)), ...list.filter((g) => !favs.has(g.file))];
        if (year === "Popular" && !needle && !au.value) list = list.slice(0, 60);
      }
      status.textContent = `${list.length} game${list.length === 1 ? "" : "s"}` + (year === "Popular" && !needle ? " (top 60)" : "");
      grid.innerHTML = list.length ? list.map((g) => {
        const i = games.indexOf(g), pl = g.tcKey ? `${g.editors} editing` : `${playing(g)} playing`;
        const acts = g.tcKey ? `<button type="button" data-act="team">Edit in Team Create</button>`
          : g.supported ? `<button type="button" class="default" data-act="solo">Play Solo</button><button type="button" data-act="online">${srv && srv[g.file] ? "Join" : "Play online"}</button>` : `<span class="gm-off">unsupported</span>`;
        return `<div class="gm-card${sel === i ? " selected" : ""}${g.supported ? "" : " off"}" data-i="${i}" tabindex="0">
          <div class="gm-th">${g.thumb ? `<img loading="lazy" decoding="async" src="/${RB.esc(g.thumb)}" alt="" onerror="this.remove()">` : ""}<span class="gm-fav${favs.has(g.file) ? " on" : ""}" data-act="fav" title="Favorite">&#9733;</span></div>
          <div class="gm-ti" title="${RB.esc(g.title)}">${RB.esc(g.title)}</div>
          <div class="gm-meta">${g.owner ? "by " + RB.esc(g.owner) : "&nbsp;"}</div>
          <div class="gm-meta${g.tcKey ? "" : playing(g) ? " live" : ""}">${pl}${g.tcKey ? "" : " &middot; " + visited(g).toLocaleString("en-US") + " visits"}</div>
          <div class="gm-acts">${acts}</div></div>`;
      }).join("") : `<p class="gm-msg">No games found.</p>`;
      applyIcons(tabsEl);
    }
    const go = (g, act) => {
      if (act === "team") return launchPath("/?studio=" + encodeURIComponent(g.tcKey), g.title);
      if (g.supported) playGame(g, act === "online" ? "online" : "solo");
    };
    tabsEl.addEventListener("click", (e) => { const t = e.target.closest("[data-y]"); if (t) { year = t.dataset.y; detail = null; au.value = ""; render(); } });
    tabsEl.addEventListener("keydown", (e) => { if (e.key === "Enter") e.target.click(); });
    for (const c of [q, au, sort]) c.addEventListener(c === q ? "input" : "change", () => { detail = null; if (c === sort) shuffleSeed = (Math.random() * 4e9) >>> 0; render(); });
    grid.addEventListener("click", (e) => {
      const pb = e.target.closest("[data-pg]");
      if (pb) { const g = games.find((x) => x.file === pb.dataset.pg); if (g) playGame(g, pb.dataset.pm === "play" ? "online" : "solo"); return; }
      const dv = e.target.closest(".gm-detail");
      if (dv) {
        const g = games[+dv.dataset.i], act = e.target.closest("[data-act]")?.dataset.act;
        if (act === "back") { detail = null; return render(); }
        if (act === "fav") { favs.has(g.file) ? favs.delete(g.file) : favs.add(g.file); saveFavs(); return render(); }
        if (act) go(g, act);
        return;
      }
      const card = e.target.closest(".gm-card"); if (!card) return;
      const g = games[+card.dataset.i], act = e.target.closest("[data-act]")?.dataset.act;
      if (act === "fav") { favs.has(g.file) ? favs.delete(g.file) : favs.add(g.file); saveFavs(); return render(); }
      if (act) return go(g, act);
      sel = +card.dataset.i; detail = g; render();
    });
    grid.addEventListener("dblclick", (e) => { const card = e.target.closest(".gm-card"); if (card && !e.target.closest("button, [data-act]")) go(games[+card.dataset.i], "solo"); });
    grid.addEventListener("keydown", (e) => { const card = e.target.closest(".gm-card"); if (card && e.key === "Enter" && e.target === card) go(games[+card.dataset.i], "solo"); });
    Promise.all([
      fetch("/games.json").then((r) => r.json()),
      fetch("/visits").then((r) => (r.ok ? r.json() : {})).catch(() => ({})),
      fetch("/servers").then((r) => (r.ok ? r.json() : null)).catch(() => null),
      fetch("/teamcreate/list").then((r) => (r.ok ? r.json() : [])).catch(() => []),
      fetch("/uploads").then((r) => (r.ok ? r.json() : [])).catch(() => []),
    ]).then(([list, v, s, tc, up]) => {
      games = list.concat(up).filter((g) => g.supported !== false || g.year === "upload").concat(tc.map((t) => ({ year: "tc", category: "", owner: t.host, title: t.title, file: t.file, bytes: t.bytes, supported: true, thumb: t.thumb || null, tcKey: t.key, editors: t.editors })));
      visits = v || {}; srv = s && Object.fromEntries(s.map((x) => [x.game, x]));
      const dg = games.find((x) => x.file === "games/2006/2006M_-_Crossroads.rbxl"), t11 = games.find((x) => x.file === "games/2011/Roblox_-_Crossroads_(2011_update).rbxl");
      if (dg && t11 && t11.thumb) dg.thumb = t11.thumb;   // default place: show the 2011 Crossroads it really is
      render();
    }).catch(() => { grid.innerHTML = `<p class="gm-msg">Could not load the games list.</p>`; status.textContent = ""; });
  }

  function renderDisplay(el) {
    // Real tab sets: Win98 = Background/Screen Saver/Appearance/Effects/Web/Settings, XP = Themes/Desktop/Screen Saver/Appearance/Settings.
    const tabDefs = theme() === "winxp"
      ? [["themes", "Themes"], ["background", "Desktop"], ["screensaver", "Screen Saver"], ["appearance", "Appearance"], ["settings", "Settings"]]
      : [["background", "Background"], ["screensaver", "Screen Saver"], ["appearance", "Appearance"], ["effects", "Effects"], ["web", "Web"], ["settings", "Settings"]];
    el.innerHTML = `<div class="dp">
      <menu class="dp-tabs" role="tablist">
        ${tabDefs.map(([id, label], i) => `<li aria-selected="${i === 0}"><a href="#" data-tab="${id}">${label}</a></li>`).join("")}
      </menu>
      <div class="dp-panel" role="tabpanel">
        <div class="dp-page" data-page="themes" hidden><fieldset class="dp-box"><legend>Theme</legend>
          <select class="dp-select dp-themesel">${Object.entries(THEMES).map(([k, v]) => `<option value="${k}"${k === theme() ? " selected" : ""}>${v}</option>`).join("")}</select></fieldset>
          <div class="dp-monitor"><div class="dp-screen"></div></div></div>
        <div class="dp-page" data-page="background">
          <div class="dp-monitor"><div class="dp-screen"></div></div>
          <fieldset class="dp-box dp-wallpaper"><legend>Wallpaper</legend>
            <div class="dp-wp-label">Select an HTML Document or a picture:</div>
            <div class="dp-wp-body">
              <ul class="dp-list" role="listbox" aria-label="Wallpaper"></ul>
              <div class="dp-wp-side">
                <button type="button">Browse...</button>
                <button type="button">Pattern...</button>
                <label class="dp-wp-disp">Display:<select><option>Center</option><option>Tile</option><option>Stretch</option></select></label>
              </div>
            </div>
          </fieldset>
        </div>
        <div class="dp-page" data-page="screensaver" hidden>
          <div class="dp-monitor"><div class="dp-screen"></div></div>
          <fieldset class="dp-box dp-ss"><legend>Screen Saver</legend>
            <div class="dp-ss-row"><select class="dp-select dp-ssel"><option>None</option><option>3D Maze</option><option>Flying Windows</option><option>Mystify</option><option>Starfield Simulation</option></select><button type="button">Settings...</button><button type="button">Preview</button></div>
            <div class="dp-ss-row dp-ss-row2">
              <label class="dp-ss-pw"><input type="checkbox"> Password protected</label>
              <button type="button">Change...</button>
              <label class="dp-ss-wait">Wait:<input type="number" value="14" min="1" max="60"> minutes</label>
            </div>
          </fieldset>
          <fieldset class="dp-box dp-energy"><legend>Energy saving features of monitor</legend>
            <p>To adjust the power settings for your monitor, click Settings.</p>
            <div class="dp-energy-btns"><button type="button">Settings...</button></div>
          </fieldset>
        </div>
        <div class="dp-page" data-page="appearance" hidden>
          <div class="dp-preview" aria-hidden="true">
            <div class="pv-title pv-inactive"><span>Inactive Window</span><i class="pv-btns"><b></b><b></b><b></b></i></div>
            <div class="pv-title pv-active"><span>Active Window</span><i class="pv-btns"><b></b><b></b><b></b></i></div>
            <div class="pv-win">
              <div class="pv-row"><u>N</u>ormal <u>D</u>isabled <u>S</u>elected</div>
              <div class="pv-text">Window Text</div>
              <div class="pv-msg">
                <div class="pv-title pv-active pv-msgtitle"><span>Message Box</span><i class="pv-btns pv-x"><b></b></i></div>
                <div class="pv-msgbody">Message Text<button type="button" class="pv-ok">OK</button></div>
              </div>
            </div>
          </div>
          <div class="dp-app">
            <div class="dp-app-row"><label>Scheme:</label><select class="dp-select"><option>Windows Standard</option><option>Windows Classic</option><option>High Contrast Black</option></select><button type="button">Save As...</button><button type="button">Delete</button></div>
            <div class="dp-app-row"><label>Item:</label><select class="dp-select"><option>Desktop</option><option>Active Title Bar</option><option>Menu</option><option>Message Box</option></select><label>Size:</label><input type="number" value="1" min="1" max="30"><label>Color:</label><button type="button" class="dp-color"></button><label>Color 2:</label><button type="button" class="dp-color dp-color2"></button></div>
            <div class="dp-app-row"><label>Font:</label><select class="dp-select"><option></option><option>MS Sans Serif</option></select><label>Size:</label><input type="number" value="8" min="1" max="30"><label>Color:</label><button type="button" class="dp-color dp-fcolor"></button><button type="button" class="dp-fontbtn">B</button><button type="button" class="dp-fontbtn"><i>I</i></button></div>
          </div>
        </div>
        <div class="dp-page" data-page="effects" hidden><fieldset class="dp-box"><legend>Effects</legend>
          <label><input type="checkbox" checked> Animate windows, menus and lists</label><br>
          <label><input type="checkbox" checked> Smooth edges of screen fonts</label><br>
          <label><input type="checkbox" checked> Show window contents while dragging</label></fieldset></div>
        <div class="dp-page" data-page="web" hidden><fieldset class="dp-box"><legend>Web</legend>
          <label><input type="checkbox"> Show Web content on my Active Desktop</label><ul class="dp-list dp-weblist"><li>Banland</li></ul></fieldset></div>
        <div class="dp-page" data-page="settings" hidden>
          <div class="dp-monitor"><div class="dp-screen"></div></div>
          <div class="dp-displayline">Display:<br><b class="dp-displayname">Banland Virtual Display</b></div>
          <fieldset class="dp-box dp-colors"><legend>${theme() === "winxp" ? "Color quality" : "Colors"}</legend>
            <select class="dp-select dp-colorsel"><option>True Color (32 bit)</option><option>High Color (16 bit)</option><option>256 Colors</option></select>
            <div class="dp-palette" aria-hidden="true"></div>
          </fieldset>
          <fieldset class="dp-box dp-res-box"><legend>${theme() === "winxp" ? "Screen resolution" : "Screen area"}</legend>
            <div class="dp-area"><span>Less</span><input type="range" class="dp-res" aria-label="Screen area"><span>More</span></div>
            <div class="dp-reslabel"></div>
          </fieldset>
          <div class="dp-advanced">${theme() === "winxp" ? `<button type="button">Troubleshoot...</button>` : ""}<button type="button">Advanced...</button></div>
        </div>
      </div>
      <div class="dp-buttons"><button type="button" class="dp-ok default">OK</button><button type="button" class="dp-cancel">Cancel</button><button type="button" class="dp-apply" disabled>Apply</button></div>
    </div>`;
    const ul = $(".dp-list", el), screens = $$(".dp-screen", el), list = WALLPAPERS[theme()] || [];
    const sync = () => {
      const id = currentWp();
      for (const s of screens) s.className = "dp-screen wpbg-" + id;
      for (const li of ul.children) li.classList.toggle("selected", li.dataset.id === id);
    };
    ul.innerHTML = list.map(([id, name]) => `<li role="option" tabindex="0" data-id="${id}">${RB.esc(name)}</li>`).join("");
    ul.addEventListener("click", (e) => { const li = e.target.closest("li"); if (li) setWp(li.dataset.id); });
    ul.addEventListener("keydown", (e) => { const li = e.target.closest("li"); if (li && (e.key === "Enter" || e.key === " ")) { e.preventDefault(); setWp(li.dataset.id); } });
    el.addEventListener("wpchange", sync);
    // Real Win98 tabs: the selected page's tab joins the raised panel.
    const tabs = $(".dp-tabs", el);
    const showPage = (a) => {
      for (const li of tabs.children) li.setAttribute("aria-selected", String(li.contains(a)));
      for (const p of $$(".dp-page", el)) p.hidden = p.dataset.page !== a.dataset.tab;
    };
    tabs.addEventListener("click", (e) => {
      const a = e.target.closest("a[data-tab]");
      if (!a) return;
      e.preventDefault();
      showPage(a);
    });
    const firstTab = tabs.querySelector("a[data-tab]");
    if (firstTab) showPage(firstTab);
    const palEl = $(".dp-palette", el);
    if (palEl) palEl.innerHTML = ["#000000","#800000","#008000","#808000","#000080","#800080","#008080","#c0c0c0","#808080","#ff0000","#00ff00","#ffff00","#0000ff","#ff00ff","#00ffff","#ffffff"].map((c) => `<i style="background:${c}"></i>`).join("");
    const res = $(".dp-res", el), resLabel = $(".dp-reslabel", el);
    if (res && resLabel) {
      const w = innerWidth, h = innerHeight;
      res.min = 640; res.max = 1920; res.step = 16; res.value = Math.min(1920, Math.max(640, w));
      const label = () => { resLabel.textContent = `${res.value} by ${Math.round(res.value * h / w)} pixels`; };
      label();
      res.addEventListener("input", label);
    }
    $(".dp-ok", el).addEventListener("click", () => close(findApp("display")));
    $(".dp-cancel", el).addEventListener("click", () => close(findApp("display")));
    $(".dp-themesel", el)?.addEventListener("change", (e) => setTheme(e.target.value));
    sync();
  }
  // Right-click on the desktop: Properties / Personalize opens Display Properties.
  function initContext() {
    const menu = document.createElement("div");
    menu.id = "CtxMenu"; menu.hidden = true;
    document.body.appendChild(menu);
    const hide = () => { menu.hidden = true; };
    $("#Desktop").addEventListener("contextmenu", (e) => {
      if (e.target.closest(".window, #Icons li") || !(WALLPAPERS[theme()] || []).length) return;
      e.preventDefault();
      menu.innerHTML = `<button type="button" data-act="refresh">Refresh</button><div class="ctx-sep"></div><button type="button" data-act="display">${theme() === "win7" ? "Personalize" : "Properties"}</button>`;
      menu.hidden = false;
      menu.style.left = Math.min(e.clientX, innerWidth - menu.offsetWidth - 2) + "px";
      menu.style.top = Math.min(e.clientY, innerHeight - menu.offsetHeight - 2) + "px";
    });
    menu.addEventListener("click", (e) => { const b = e.target.closest("button"); hide(); if (b && b.dataset.act === "display") openInternal("display"); });
    document.addEventListener("pointerdown", (e) => { if (!e.target.closest("#CtxMenu")) hide(); });
    document.addEventListener("keydown", (e) => { if (e.key === "Escape") hide(); });
  }

  function openInternal(app) {
    const info = INTERNAL[app];
    const existing = findApp(app);
    if (existing) { focus(existing); return existing; }
    const content = document.createElement("div");
    content.className = "internal-" + app;
    info.render(content);
    return createWindow({ app, title: info.title, icon: info.icon, w: info.w, h: info.h, resizable: info.resizable !== false, controls: info.controls || "all", content });
  }

  // ---------- Built-in "programs" ----------
  function renderComputer(el) {
    const drives = [
      ["G:", "Banland Games (G:)", "@gamesfolder", "games"], ["B:", "Banland (B:)", "@roblox", "roblox"],
    ];
    el.innerHTML = `<div class="explorer-bar">Address <span class="addr">My Computer</span></div>
      <ul class="explorer">${drives.map(([, name, icon, app]) =>
        `<li tabindex="0" data-open="${app}">${iconImg(icon, 32)}<span>${RB.esc(name)}</span></li>`).join("")}</ul>
      <div class="statusbar">${drives.length} object(s)</div>`;
    el.addEventListener("dblclick", (e) => { const li = e.target.closest("[data-open]"); if (li) launch(li.dataset.open); });
    el.addEventListener("keydown", (e) => { const li = e.target.closest("[data-open]"); if (li && e.key === "Enter") launch(li.dataset.open); });
    el.addEventListener("click", (e) => {
      const li = e.target.closest("[data-open]");
      for (const x of el.querySelectorAll("[data-open]")) x.classList.toggle("selected", x === li);
      if (li && mobile.matches) launch(li.dataset.open);
    });
  }
  function renderReadme(el) {
    el.innerHTML = `<div class="menubar"><u>F</u>ile &nbsp; <u>E</u>dit &nbsp; <u>S</u>earch &nbsp; <u>H</u>elp</div><textarea class="notepad" readonly spellcheck="false" wrap="off"></textarea>`;
    $("textarea", el).value = `WELCOME TO BANLAND!!!
=====================

Retro desktop theme. Banland runs in its own window: drag it by the
title bar, resize it from any edge, minimise, maximise or close it.

* BANLAND - the game. Use its Games button to browse places.
* BANLAND GAMES - every place with its thumbnail. Double-click to play.
* RIGHT-CLICK the desktop > Properties - change the background.
* START > SETTINGS - Windows 95, 98, XP, 7 or Vaporwave. "None" returns to the
  normal site (that is the default).

Banland is a fan project. It is not affiliated with Roblox Corporation.`;
  }
  function renderRecycle(el) {
    const junk = [["noob_hat.rbxm", "2 KB"], ["my_first_place (copy 3).rbxl", "88 KB"], ["builders_club_receipt.txt", "1 KB"], ["free_robux_generator.exe", "666 KB"]];
    el.innerHTML = `<div class="explorer-bar">Address <span class="addr">Recycle Bin</span></div>
      <table class="details"><thead><tr><th>Name</th><th>Size</th></tr></thead><tbody>${junk.map(([n, s]) =>
        `<tr><td>${iconImg("@notepad", 16)} ${n}</td><td>${s}</td></tr>`).join("")}</tbody></table>
      <div class="statusbar">${junk.length} object(s) <button type="button" id="EmptyBin">Empty Recycle Bin</button></div>`;
    $("#EmptyBin", el).addEventListener("click", async () => {
      const r = await msgBox({ title: "Confirm File Delete", icon: "warn", text: "Are you sure you want to delete free_robux_generator.exe? It looks important.", buttons: ["Yes", "No"] });
      if (r === "Yes") msgBox({ title: "Error Deleting File", icon: "error", text: "Cannot delete free_robux_generator.exe: There is no such thing as free ROBUX." });
    });
  }

  // ---------- Message boxes ----------
  function msgBox({ title = "Banland", text = "", html = "", icon = "info", buttons = ["OK"], align = "" }) {
    sfx({ error: "error", warning: "exclamation", question: "question", info: "asterisk" }[icon] || "beep");
    return new Promise((resolve) => {
      const over = document.createElement("div");
      over.className = "msgbox-wrap";
      over.innerHTML = `<div class="window msgbox active${theme() === "win7" ? " glass" : ""}" role="alertdialog" aria-modal="true">
        <div class="title-bar"><div class="title-bar-text"><span class="title-label"></span></div>
          <div class="title-bar-controls"><button type="button" class="tb-close" aria-label="Close"></button></div></div>
        <div class="window-body">
          <div class="msg-body"><span class="msg-icon msg-${icon}" aria-hidden="true"></span><div class="msg-text"></div></div>
          <div class="msg-buttons${align === "right" ? " right" : ""}">${buttons.map((b, i) => `<button type="button" class="msg-btn${i ? "" : " default"}">${RB.esc(b)}</button>`).join("")}</div>
        </div></div>`;
      $(".title-label", over).textContent = title;
      const t = $(".msg-text", over);
      if (html) t.innerHTML = html; else t.textContent = text;
      document.body.appendChild(over);
      over.style.zIndex = 100000 + topZ;
      const done = (v) => { over.remove(); resolve(v); };
      over.querySelectorAll(".msg-buttons .msg-btn").forEach((b, i) => b.addEventListener("click", () => done(buttons[i])));
      $(".tb-close", over).addEventListener("click", () => done(null));
      over.addEventListener("keydown", (e) => { if (e.key === "Escape") done(null); });
      $(".msg-buttons .msg-btn", over).focus();
    });
  }

  // ---------- Start menu ----------
  // Start menu content follows the real layout of each Windows: 95/98 one column (Programs, Settings, Help, Log Off, Shut Down),
  // XP and 7 two columns (pinned + All Programs | places), so it is rebuilt whenever the theme changes.
  const mi = (attrs, icon, label, size = 32) => `<li><button type="button" role="menuitem" ${attrs}>${iconImg(icon, size)}<span>${label}</span></button></li>`;
  const sub = (icon, label, items, size = 32, cls = "") => `<li class="sm-sub ${cls}"><button type="button" role="menuitem" aria-haspopup="menu" class="sm-folder">${iconImg(icon, size)}<span>${label}</span><b class="arrow"></b></button><ul class="sm-submenu" role="menu">${items}</ul></li>`;
  function allPrograms() {
    const folders = new Map(), loose = [];
    for (const a of EXTRA.values()) {
      const f = (a.folder || "").split("/")[0];
      if (f) { if (!folders.has(f)) folders.set(f, []); folders.get(f).push(a); } else loose.push(a);
    }
    const app = (a) => mi(`data-app="${RB.esc(a.key || a.app)}"`, a.icon, RB.esc(a.title), 16);
    return [...folders].sort().map(([n, l]) => sub(FOLDER_ICON, RB.esc(n), l.sort((x, y) => x.title.localeCompare(y.title)).map(app).join(""), 16)).join("")
      + PROGRAMS.filter((a) => a.app !== "readme").map(app).join("") + loose.map(app).join("");
  }
  const dispItem = () => `<li><button type="button" role="menuitem" data-internal="display">${iconImg("@settings", 16)}<span>${theme() === "win7" ? "Personalization" : "Display Properties..."}</span></button></li><li class="sm-sep" role="separator"></li>`;
  const themeItems = () => Object.entries(THEMES).map(([k, v]) =>
    `<li><button type="button" role="menuitemradio" data-theme="${k}" aria-checked="${k === theme()}"><span class="radio"></span>${k === "none" ? "None (back to website)" : v}</button></li>`).join("");
  function renderPrograms() {
    const t = theme(), ul = $("#SmPrograms"), sys = $("#SmSystem");
    if (!ul || !sys) return;
    const e = [...EXTRA.values()];
    if (t === "win95" || t === "win98" || t === "vaporwave") {
      ul.innerHTML = sub("@folder", "<u>P</u>rograms", allPrograms(), 32);
      sys.innerHTML = sub("@settings", "<u>S</u>ettings", dispItem() + themeItems(), 32)
        + mi('data-internal="readme"', "@help", "<u>H</u>elp")
        + `<li class="sm-sep" role="separator"></li>`
        + mi('id="LogOffBtn"', "@logoff", "<u>L</u>og Off...") + mi('id="ShutDownBtn"', "@shutdown", "Sh<u>u</u>t Down...");
    } else {
      const pinned = [...PROGRAMS.filter((a) => a.app !== "readme"), ...e.filter((a) => ["notepad", "paint", "calculator", "minesweeper", "solitaire"].includes(a.id)).map((a) => ({ app: a.key, title: a.title, icon: a.icon }))];
      const subt = t === "winxp" ? { roblox: "Play online", games: "Browse places", bsettings: "Options and graphics" } : {};
      ul.innerHTML = pinned.map((a, i) => mi(`data-app="${RB.esc(a.app)}"`, a.icon, RB.esc(a.title) + (subt[a.app] ? `<small>${subt[a.app]}</small>` : ""), 32) + (t === "winxp" && i === 1 ? `<li class="sm-sep" role="separator"></li>` : "")).join("")
        + sub("@folder", "All Programs", allPrograms(), 16, "sm-all");
      sys.innerHTML = t === "winxp"
        ? mi('data-app="computer"', "@computer", "My Computer") + mi('data-app="recycle"', "@recycle", "Recycle Bin")
          + sub("@settings", "Control Panel", dispItem() + themeItems(), 32) + mi('data-internal="readme"', "@help", "Help and Support")
        : mi('data-app="computer"', "@computer", "Computer") + mi('data-app="games"', "@gamesfolder", "Games")
          + `<li class="sm-sep" role="separator"></li>` + sub("@settings", "Control Panel", dispItem() + themeItems(), 32) + mi('data-internal="readme"', "@help", "Help and Support");
    }
    applyIcons($("#StartMenu"));
  }
  function renderStart() {
    renderPrograms();
    const menu = $("#StartMenu");
    $("#StartButton").addEventListener("click", (e) => { e.stopPropagation(); menu.hidden ? openStart() : closeStart(); });
    menu.addEventListener("click", (e) => {
      const b = e.target.closest("button");
      if (!b) return;
      if (!b.closest(".sm-sub > button, .sm-all > button")) sfx("command");
      if (b.dataset.app) { closeStart(); launch(b.dataset.app); }
      else if (b.dataset.go) { closeStart(); if (user) browse(b.dataset.go); else showLogon(); }
      else if (b.dataset.internal) { closeStart(); launch(b.dataset.internal); }
      else if (b.dataset.theme) { setTheme(b.dataset.theme); closeStart(); }
      else if (b.id === "ThemeMenuBtn" || b.classList.contains("sm-folder")) {
        const li = b.parentElement, was = li.classList.contains("open");
        for (const o of menu.querySelectorAll(".sm-sub.open")) if (!o.contains(li) && o !== li) o.classList.remove("open");
        li.classList.toggle("open", !was);
      }
      else if (b.id === "LogOffBtn" || b.classList.contains("sm-logoff")) { closeStart(); logOff(); }
      else if (b.id === "ShutDownBtn" || b.classList.contains("sm-shutdown")) { closeStart(); shutDown(); }
    });
    // Win7-style search box: filters the programs column.
    $("#SmSearch").addEventListener("input", (e) => {
      const q = e.target.value.trim().toLowerCase();
      for (const li of $("#SmPrograms").children) li.hidden = !!q && !li.textContent.toLowerCase().includes(q);
    });
    document.addEventListener("pointerdown", (e) => {
      if (!menu.hidden && !e.target.closest("#StartMenu, #StartButton")) closeStart();
    });
    document.addEventListener("keydown", (e) => {
      if (e.key === "Escape" && !menu.hidden) { closeStart(); $("#StartButton").focus(); }
    });
    $("#QuickLaunch").addEventListener("click", (e) => {
      const b = e.target.closest("[data-quick]");
      if (!b) return;
      if (b.dataset.quick === "desktop") showDesktop(); else launch(b.dataset.quick);
    });
    $("#ShowDesktop").addEventListener("click", showDesktop);
  }
  function openStart() {
    const menu = $("#StartMenu");
    menu.hidden = false;
    sfx("popup");
    $("#StartButton").classList.add("pressed");
    $("#StartButton").setAttribute("aria-expanded", "true");
  }
  function closeStart() {
    const menu = $("#StartMenu");
    if (menu.hidden) return;
    menu.hidden = true;
    $("#SmSearch").value = "";
    for (const li of $("#SmPrograms").children) li.hidden = false;
    menu.querySelector(".sm-sub")?.classList.remove("open");
    $("#StartButton").classList.remove("pressed");
    $("#StartButton").setAttribute("aria-expanded", "false");
  }
  function showDesktop() {
    const anyVisible = [...windows.values()].some((w) => !w.minimized);
    for (const w of windows.values()) if (anyVisible) minimize(w);
    if (!anyVisible) for (const w of windows.values()) focus(w);
  }

  // ---------- Tray ----------
  function updateClock() {
    const now = new Date();
    const time = now.toLocaleTimeString("en-US", { hour: "numeric", minute: "2-digit" });
    const date = now.toLocaleDateString("en-US", { month: "numeric", day: "numeric", year: "numeric" });
    $("#Clock").innerHTML = theme() === "win7" ? `<span>${time}</span><span>${date}</span>` : `<span>${time}</span>`;
    $("#Clock").title = now.toLocaleDateString("en-US", { weekday: "long", month: "long", day: "numeric", year: "numeric" });
  }
  function renderUser() {
    const name = user ? user.username : "Guest";
    $("#SmUser").textContent = name;
    const u2 = $("#SmUser2"); if (u2) u2.textContent = name;
    const u3 = $("#SmUser3"); if (u3) u3.textContent = user ? name : "";
    const tm = $("#TrayMoney"); if (tm) tm.innerHTML = user
      ? `<span class="robux" title="ROBUX">R$${RB.num(user.robux)}</span><span class="tix" title="Tix">${RB.num(user.tix)}T</span>` : "";
    const av = $("#SmAvatar");
    av.innerHTML = "";
    if (user) RB.items().then((items) => RBAvatar.headshot(av, user.avatar, items, 48)).catch(() => {});
  }
  async function refreshUser() {
    user = await RB.me(true).catch(() => null);
    renderUser();
  }

  // ---------- Logon / log off / shut down ----------
  function showLogon(message) {
    if ($("#Logon")) return;
    closeStart();
    const over = $("#Overlay");
    over.hidden = false;
    const uname = user ? user.username : "Guest";
    const enter = () => { entered = true; over.hidden = true; over.innerHTML = ""; start(); };
    if (theme() === "winxp") {
      // Real XP Welcome screen (refxp_login.png, 800x600): wordmark and hint on the left, divider, user tile with password
      // field and green arrow on the right, "Turn off computer" bar at the bottom.
      over.innerHTML = `<div class="xp-welcome" id="Logon">
        <div class="xw-left">
          <div class="xw-logo"><img src="img/icons/winxp/start.png" alt=""><div class="xw-word"><span class="xw-ms">Microsoft&reg;</span><br><b>Windows</b><i>xp</i></div></div>
          <p class="xw-hint">${message ? RB.esc(message) : "To begin, click your user name"}</p>
        </div>
        <div class="xw-divider"></div>
        <div class="xw-user">
          <div class="xw-tile">
            <span class="xw-avatar"></span>
            <div class="xw-col">
              <b class="xw-name">${RB.esc(uname)}</b>
              <span class="xw-sub">Type your password</span>
              <div class="xw-passrow"><input type="password" class="xw-pass" aria-label="Password"><button type="button" class="xw-go" aria-label="Log on"></button></div>
            </div>
          </div>
        </div>
        <div class="xw-bottom">
          <button type="button" class="xw-off"><img src="img/icons/winxp/shutdown.png" alt="">Turn off computer</button>
          <p>After you log on, you can add or change accounts.<br>Just go to Control Panel and click User Accounts.</p>
        </div>
      </div>`;
      $(".xw-go", over).addEventListener("click", enter);
      $(".xw-off", over).addEventListener("click", () => shutDown());
      $(".xw-pass", over).addEventListener("keydown", (e) => { if (e.key === "Enter") { e.preventDefault(); enter(); } });
      $(".xw-pass", over).focus();
      return;
    }
    over.innerHTML = `<form class="window logon active enter-screen" id="Logon">
      <div class="title-bar">
        <div class="title-bar-text"><span class="title-label">Welcome to Windows</span></div>
        <div class="title-bar-controls">
          <button type="button" class="tb-help" aria-label="Help" title="Help"></button>
          <button type="button" class="tb-close" aria-label="Close" title="Close"></button>
        </div>
      </div>
      <div class="window-body">
        <div class="logon-banner"><span class="brick"></span><span class="word">RBX<i>Banland</i></span></div>
        <div class="logon-body">
          <img class="keyicon" src="img/icons/win98/logoff.png" alt="">
          <div class="logon-fields">
            <p id="LogonMsg">${message ? RB.esc(message) : "Type a user name and password to log on to Windows."}</p>
            <label><span>User name:</span><input id="LogonUser" autocomplete="username" value="${RB.esc(uname)}"></label>
            <label><span>Password:</span><input type="password" id="LogonPass" autocomplete="current-password"></label>
          </div>
          <div class="logon-buttons">
            <button type="submit" class="default">${theme() === "none" ? "Enter" : "OK"}</button>
            <button type="button" class="logon-cancel">Cancel</button>
          </div>
        </div>
      </div>
    </form>`;
    const form = $("#Logon");
    form.addEventListener("submit", (e) => {
      e.preventDefault();
      entered = true;
      over.hidden = true;
      over.innerHTML = "";
      start();
    });
    $(".logon-cancel", form).addEventListener("click", () => { entered = true; over.hidden = true; over.innerHTML = ""; });
    const userField = $("#LogonUser", form);
    if (userField) { userField.focus(); userField.select(); } else $("button.default", form).focus();
  }

  async function logOff() {
    const r = await msgBox({ title: "Log Off", icon: "logoff", text: "Return to the normal Banland site?", buttons: ["Yes", "No"] });
    if (r === "Yes") { sfx("shutdown"); setTheme("none"); }
  }
  function loggedOut() {
    closeAll();
    user = null;
    RB._me = null;
    renderUser();
    showLogon("You have been logged off.");
  }

  async function shutDown() {
    if (theme() === "winxp") return xpShutDown();
    const r = await msgBox({ title: "Shut Down Banland", icon: "question",
      html: "What do you want the computer to do?<br><br><input type=\"radio\" name=\"sd\" id=\"sd1\"><label for=\"sd1\">Stand by</label><br><input type=\"radio\" name=\"sd\" id=\"sd2\" checked><label for=\"sd2\">Shut down</label><br><input type=\"radio\" name=\"sd\" id=\"sd3\"><label for=\"sd3\">Restart</label>",
      buttons: ["OK", "Cancel"], align: "right" });
    if (r !== "OK") return;
    closeAll();
    const s = document.createElement("div");
    s.className = "safe-off";
    s.innerHTML = `<p>It's now safe to turn off<br>your computer.</p><small>(click anywhere to turn it back on)</small>`;
    document.body.appendChild(s);
    s.addEventListener("click", () => location.reload());
  }
  // XP "Turn off computer" dialog: measured from GUIdebook winxppro.png (314x200, 43px header, 32px tiles at x-centres 71/157/242 y=82, Cancel 75x23 bottom-right).
  function xpShutDown() {
    const over = document.createElement("div");
    over.className = "xp-off-wrap";
    over.innerHTML = `<div class="xp-off" role="dialog" aria-modal="true" aria-label="Turn off computer">
      <div class="xp-off-head"><span>Turn off computer</span><img src="img/icons/winxp/start.png" alt=""></div>
      <div class="xp-off-body">
        <button type="button" class="xp-off-tile" data-act="standby"><i class="tile tile-standby"><b class="glyph"></b></i><span><u>S</u>tand By</span></button>
        <button type="button" class="xp-off-tile" data-act="off"><i class="tile tile-off"><b class="glyph"></b></i><span><u>T</u>urn Off</span></button>
        <button type="button" class="xp-off-tile" data-act="restart"><i class="tile tile-restart"><b class="glyph"></b></i><span><u>R</u>estart</span></button>
      </div>
      <div class="xp-off-foot"><button type="button" class="xp-off-cancel">Cancel</button></div>
    </div>`;
    document.body.appendChild(over);
    const done = () => over.remove();
    over.querySelector(".xp-off-cancel").addEventListener("click", done);    over.querySelectorAll(".xp-off-tile").forEach((b) => b.addEventListener("click", () => {
      const act = b.dataset.act;
      done();
      if (act === "restart") location.reload();
      else if (act === "off") {
        closeAll();
        const s = document.createElement("div");
        s.className = "safe-off";
        s.innerHTML = `<p>It's now safe to turn off<br>your computer.</p><small>(click anywhere to turn it back on)</small>`;
        document.body.appendChild(s);
        s.addEventListener("click", () => location.reload());
      }
    }));
  }

  // Win98 Open dialog (reference: GUIdebook interface/dialogs/openfile/win98.png, 428x266).
  function openFileDialog(onOpen) {
    const over = document.createElement("div");
    over.className = "msgbox-wrap openfile-wrap";
    const files = RB.nav.map(([href]) => href).filter((h) => h && h !== "/").concat(["about.html"]);
    over.innerHTML = `<div class="window openfile active" role="dialog" aria-modal="true" aria-label="Open">
      <div class="title-bar"><div class="title-bar-text"><span class="title-label">Open</span></div>
        <div class="title-bar-controls"><button type="button" class="tb-help" aria-label="Help"></button><button type="button" class="tb-close" aria-label="Close"></button></div></div>
      <div class="window-body">
        <div class="of-toolbar"><label for="ofLook">Look in:</label>
          <div class="of-look" id="ofLook">${iconImg("@folder", 16)}<span>Banland</span><b class="of-drop"></b></div>
          <button type="button" class="of-tb of-tb-up" aria-label="Up One Level"></button>
          <button type="button" class="of-tb of-tb-new" aria-label="Create New Folder">${iconImg("@folder", 16)}</button>
          <button type="button" class="of-tb of-tb-view" aria-label="Views"></button>
        </div>
        <ul class="of-list" role="listbox" aria-label="Files">
          ${files.map((f) => `<li role="option" tabindex="0" data-file="${RB.esc(f)}">${iconImg("@ie", 16)}<span>${RB.esc(f)}</span></li>`).join("")}
        </ul>
        <div class="of-row"><label for="ofName">File name:</label><input id="ofName" spellcheck="false"><button type="button" class="of-open default">Open</button></div>
        <div class="of-row"><label for="ofType">Files of type:</label><select id="ofType"><option>Text Documents</option><option>All Files</option></select><button type="button" class="of-cancel">Cancel</button></div>
      </div></div>`;
    document.body.appendChild(over);
    const name = $("#ofName", over), list = $(".of-list", over);
    const done = () => over.remove();
    const openSel = () => { const f = name.value.trim(); if (!f) return; done(); onOpen(f); };
    list.addEventListener("click", (e) => { const li = e.target.closest("li"); if (li) name.value = li.dataset.file; });
    list.addEventListener("dblclick", (e) => { const li = e.target.closest("li"); if (li) { name.value = li.dataset.file; openSel(); } });
    $(".of-open", over).addEventListener("click", openSel);
    $(".of-cancel", over).addEventListener("click", done);
    $(".tb-close", over).addEventListener("click", done);
    name.addEventListener("keydown", (e) => { if (e.key === "Enter") { e.preventDefault(); openSel(); } });
    const first = list.querySelector("li");
    if (first) { name.value = first.dataset.file; first.focus(); }
  }

  // ---------- Startup ----------

  async function start() {
    renderUser();
    entered = true;
    let firstTime = false;
    try { firstTime = !localStorage.getItem("rbx.readme"); localStorage.setItem("rbx.readme", "1"); } catch { /* ignore */ }
    const go = new URLSearchParams(location.search).get("go");
    // Hide the shell's own URL: the address bar should look like the page that was opened (same as with no theme).
    if (go && go[0] === "/") { try { history.replaceState(null, "", go); } catch { /* ignore */ } }
    const gp = go && go[0] === "/" && /^\/(solo|play|studio|team)\/|[?&](game|studio)=/.test(go) ? decodeURIComponent((go.match(/^\/(?:solo|play|studio|team)\/([^/?]+)/) || go.match(/[?&]game=([^&]+)/) || [])[1] || "").replace(/_/g, " ") : "";
    if (gp) launchPath(go, gp.replace(/\b\w/g, (c) => c.toUpperCase())); else openRoblox(go && go[0] === "/" ? go : "/");
    if (firstTime && !mobile.matches) openInternal("readme");
    // Test hook: ?menu=1 opens the Start menu, ?menu=2 also opens the Programs submenu; ?open=<app>[:<tab>] opens a built-in app on top.
    const menuQ = new URLSearchParams(location.search).get("menu");
    if (menuQ) setTimeout(() => { openStart(); if (menuQ === "2") for (const f of $$(".sm-programs .sm-folder")) f.click(); }, 300);
    const openQ = new URLSearchParams(location.search).get("open");
    if (openQ) setTimeout(() => {
      const [openApp, openTab] = openQ.split(":");
      if (openApp === "logon") showLogon();
      else if (openApp === "shutdown") shutDown();
      else if (openApp === "logoff") logOff();
      else if (openApp === "openfile") openFileDialog((f) => openUrl("/" + f.replace(/^\//, ""), f));
      else openInternal(openApp);
      if (openTab) setTimeout(() => document.querySelector(`.dp-tabs a[data-tab="${openTab}"]`)?.click(), 300);
    }, 300);
  }
  const RB_num = (n) => RB.num(n);

  function init() {
    { const q = new URLSearchParams(location.search); if (THEMES[q.get("t")]) { document.documentElement.dataset.os = q.get("t"); try { localStorage.setItem("rc.retro", q.get("t")); } catch { /* ignore */ } } }
    { const q = new URLSearchParams(location.search); if (q.get("wp")) try { localStorage.setItem(wpKey(theme()), q.get("wp")); } catch { /* ignore */ } }
    setTheme(theme());
    renderIcons();
    initContext();
    renderStart();
    updateClock();
    setInterval(updateClock, 10000);
    // Refresh currency/online state now and then (purchases in app windows call refreshUser directly).
    setInterval(() => { if (user && !document.hidden) refreshUser(); }, 120000);
    mobile.addEventListener?.("change", () => { if (mobile.matches) for (const w of windows.values()) toggleMax(w, true); });
    loadManifest();
    start();
  }

  function openUrl(url, title, opts = {}) {
    const local = localPath(url, location.href);
    if (!local) return null;
    const key = "url:" + local;
    const existing = findApp(key);
    if (existing) { focus(existing); return existing; }
    return createWindow({ app: key, title: title || "Banland", icon: opts.icon || "@app",
      w: opts.w || 820, h: opts.h || 620, url: local, resizable: opts.resizable !== false });
  }

  const api = { open, openUrl, logon: () => showLogon(), play, notify, reloadApps: loadManifest, apps: () => [...EXTRA.values()].map((a) => ({ ...a })), setTheme, theme, refreshUser, loggedOut, msgBox, openInternal, get user() { return user; } };
  window.RBDesktop = api;
  init();
  return api;
})();
