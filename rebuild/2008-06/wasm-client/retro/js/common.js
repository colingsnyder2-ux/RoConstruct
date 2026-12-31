// Minimal RB for the Banland retro shell (desktop.js expects it): no accounts, no site pages.
const RB = {
  apps: {}, nav: [],
  esc: (s) => String(s).replace(/[&<>"']/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c])),
  num: (n) => Number(n).toLocaleString("en-US"),
  me: async () => null,
};
