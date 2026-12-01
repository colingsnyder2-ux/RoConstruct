/* Library attribution is an estimate of executable code, not DLL completeness. */
const originalLibraryClassification = classify;
classify = function (data) {
  return originalLibraryClassification(data).map(([lib, part, exact], i) => {
    const f = data.funcs[i], src = f[2] === 100 && f[5], unit = data.units[f[3]] || "";
    const native = typeof integrationData !== "undefined" && integrationData?.client === data.name
      ? integrationData.inactive?.[hex(f[0])] : null;
    if (native?.[1] && /^_?png_/.test(native[0]))
      return ["libpng", "Native libpng source", true];
    if (native?.[1] && /^boost::multi_index::/.test(native[0]))
      return ["boost", "Boost.MultiIndex native source", true];
    if (src && !src[2] && /^ogre-/.test(src[0]) && /(?:^|\/)roc_[^/]*\.(?:c|cpp)$/i.test(src[1]) && /^RBX::/.test(unit))
      return [ENGINE, partOf(ENGINE, null, unit, ""), false];
    if (src && /^(wildmagic-|templates-)/.test(src[0]))
      return ["Codegen analogs", src[0] + " (source authenticity unproven)", exact];
    if (lib === "Wild Magic") return [UNLABELED, "Near codegen analogs (ownership unproven)", false];
    if (lib === "Ogre") {
      part = src && /^ogre-1\.4\.5(?:-|$)/.test(src[0]) ? "Ogre 1.4.5 recipe"
        : src && /^ogre-/.test(src[0]) ? "Other Ogre versions (codegen analogs)"
        : /Rbx|VisualEngine|TwoDManager/.test(unit) ? "Roblox Ogre extensions (class label)"
        : "Ogre class label / shared bodies";
    }
    if (lib === "G3D" && src && /g3d/.test(src[0]))
      part = /-png(?:-|$)/.test(src[0]) ? "Bundled PNG source"
        : /(?:^|\/)GLG3Dcpp\//.test(src[1]) || /^contrib\//.test(src[1]) ? "GLG3D source"
        : /ijg|jpeg/.test(src[0] + "/" + src[1]) ? "Bundled JPEG source" : "G3D core source";
    return [lib, part, exact];
  });
};

libraryTable = function (data, integration = false, switcher = false) {
  const native = integrationData?.client === data.name ? integrationData : null;
  const integrated = new Set(native?.native || []);
  const blank = () => ({n: 0, m: 0, b: 0, mb: 0, sb: 0, pb: 0, native: 0, nb: 0, inactive: 0, ib: 0, draft: 0, db: 0, waiting: 0, ab: 0, aib: 0, ob: 0, oib: 0, parts: new Map(), fs: new Set()});
  const add = (r, f) => {
    r.n++; r.b += f[1];
    if (native?.authentic?.[hex(f[0])]) {r.ab += f[1]; if (integrated.has(hex(f[0]))) r.aib += f[1];}
    else if (native?.organized?.[hex(f[0])]) {r.ob += f[1]; if (integrated.has(hex(f[0]))) r.oib += f[1];}
    if (integrated.has(hex(f[0]))) {r.native++; r.nb += f[1];}
    else if (native?.inactive?.[hex(f[0])]) {
      if (native.inactive[hex(f[0])][1]) {r.inactive++; r.ib += f[1];}
      else {r.draft++; r.db += f[1];}
    } else if (f[2] === 100) r.waiting += f[1];
    if (f[2] === 100) {r.m++; r.mb += f[1]; if (f[5]) r.sb += f[1];}
    else if (f[2] > 0) r.pb += f[1];
  };
  const rows = new Map();
  classify(data).forEach(([lib, part], i) => {
    if (!rows.has(lib)) rows.set(lib, blank());
    const r = rows.get(lib), f = data.funcs[i];
    if (!r.parts.has(part)) r.parts.set(part, blank());
    add(r, f); add(r.parts.get(part), f); r.parts.get(part).fs.add(f);
  });
  data.groups = new Map();
  const bySize = m => [...m].sort((a, b) => b[1].b - a[1].b);
  const cells = r => integration
    ? `<td title="Integrated: ${fmt(r.native)} · Inactive exact: ${fmt(r.inactive)} · Draft: ${fmt(r.draft)} · Byte-exact: ${fmt(r.m)}">${fmt(r.native + r.inactive)} / ${fmt(r.n)}${r.draft ? ` <small>(+${fmt(r.draft)} draft)</small>` : ""}</td>
       <td>${pct(r.nb + r.ib, r.b)} <small>of ${mb(r.b)}</small></td>
       <td style="min-width:160px">${integrationCoverageBar({bytes:r.b,integratedBytes:r.nb,nearlyBytes:r.ib+r.db,draftBytes:r.db,waitingBytes:r.waiting,authenticBytes:r.ab,authenticIntegrated:r.aib,organizedBytes:r.ob,organizedIntegrated:r.oib})}</td>`
    : `<td>${fmt(r.m)} / ${fmt(r.n)}</td>
       <td>${pct(r.mb, r.b)} <small>of ${mb(r.b)}</small></td>
       <td style="min-width:160px">${codeBar(r.sb,r.mb-r.sb,r.pb,r.b)}</td>`;
  return `<div class="head"><h2>Libraries</h2><p>Click a row to expand.</p></div>
    ${switcher ? sectionMode("libraries", "Library coverage view") : ""}
    <div class="table"><table id="libs"><thead><tr><th>Library</th><th>${integration ? "Native" : "Matched"}</th><th>Code</th><th>Coverage</th></tr></thead><tbody>
    ${bySize(rows).map(([lib,r],i) => `<tr class="lib" data-lib="${i}"><td><span class="caret">\u25b8</span>${esc(lib)}</td>${cells(r)}</tr>` +
      bySize(r.parts).map(([part,p],j) => (data.groups.set(`${i}.${j}`,[`${lib} \u203a ${part}`,p.fs]),
        `<tr class="part" data-of="${i}" hidden><td>${esc(part)} <button class="mapbtn" data-g="${i}.${j}">Map</button></td>${cells(p)}</tr>`)).join("")).join("")}
    </tbody></table></div>
    <div class="legend">${integration ? `<span><i style="background:${NC.organized}"></i>organized</span><span><i style="background:${NC.integrated}"></i>integrated</span><span><i style="background:${NC.inactive}"></i>inactive</span><span><i style="background:${NC.draft}"></i>draft</span><span><i style="background:${NC.none}"></i>unmined</span>` : '<span><i style="background:#4a90e2"></i>source</span><span><i style="background:#46b949"></i>mined</span><span><i style="background:#2b7a38"></i>partial</span>'}</div>`;
};

if (typeof progress !== "undefined" && progress) route(false);
