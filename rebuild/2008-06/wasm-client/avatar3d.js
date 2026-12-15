// Dependency-free WebGL viewer for the avatar modal and the item thumbnails (render_avatar_thumbs.cjs).
// Draws the R6 character from avatar_catalog.json items: body colors, Shirt/Pants templates (585x559 clothing template layout)
// on torso/arms/legs, the ShirtGraphic on the torso front, the face decal on the head (the 2008
// HeadMesh mapping, see faceMesh), heads (SpecialMesh/Cylinder/Block) and hats (Handle + SpecialMesh FileMesh v1/v2, texture,
// VertexColor) placed like Accoutrement: Handle = Head * (0, 0.5, 0) [Humanoid::getTopOfHead] * AttachmentPoint^-1.
// Space: Roblox character space (faces -Z, right = +X, torso centre at the origin).
// usage: const v = AV3D.create(canvas, { defaultFace }); v.setColors([6 css colors: head, larm, rarm, torso, lleg, rleg]);
//        v.setItems({ shirt, pants, tshirt, face, head, hats: [] }) (catalog items) -> Promise; v.onPick = (partIndex) => {};
(function () {
  'use strict';
  // ---- clothing template: [x, y, w, h] in the 585x559 template. Face names are the limb's own sides; legs use the arm slots.
  const TW = 585, TH = 559;
  const RLIMB = { L: [19, 355, 64, 128], B: [85, 355, 64, 128], R: [151, 355, 64, 128], F: [217, 355, 64, 128], U: [217, 289, 64, 64], D: [217, 485, 64, 64] };
  const LLIMB = { F: [308, 355, 64, 128], L: [374, 355, 64, 128], B: [440, 355, 64, 128], R: [506, 355, 64, 128], U: [308, 289, 64, 64], D: [308, 485, 64, 64] };
  const TORSO = { F: [231, 74, 128, 128], B: [427, 74, 128, 128], R: [165, 74, 64, 128], L: [361, 74, 64, 128], U: [231, 8, 128, 64], D: [231, 204, 128, 64] };
  // parts in avatar.colors order: [name, centre, size, template, uses shirt, uses pants]
  const PARTS = [
    ['Head', [0, 1.5, 0], [2, 1, 1]],
    ['Left Arm', [-1.5, 0, 0], [1, 2, 1], LLIMB, 1, 0, { U: 'studs', D: 'inlet' }],
    ['Right Arm', [1.5, 0, 0], [1, 2, 1], RLIMB, 1, 0, { U: 'studs', D: 'inlet' }],
    ['Torso', [0, 0, 0], [2, 2, 1], TORSO, 1, 1, { U: 'studs', D: 'inlet' }],
    ['Left Leg', [-0.5, -2, 0], [1, 2, 1], LLIMB, 0, 1, { U: 'studs' }],
    ['Right Leg', [0.5, -2, 0], [1, 2, 1], RLIMB, 0, 1, { U: 'studs' }],
  ];   // surfaces: the 2008 character's own (Top Studs, Bottom Inlet on torso/arms; dumped from the running engine)
  // box face corners TL, TR, BR, BL as seen from outside (image up/right), unit half-size; F faces -Z.
  const FACES = {
    F: [[1, 1, -1], [-1, 1, -1], [-1, -1, -1], [1, -1, -1], [0, 0, -1]],
    B: [[-1, 1, 1], [1, 1, 1], [1, -1, 1], [-1, -1, 1], [0, 0, 1]],
    R: [[1, 1, 1], [1, 1, -1], [1, -1, -1], [1, -1, 1], [1, 0, 0]],
    L: [[-1, 1, -1], [-1, 1, 1], [-1, -1, 1], [-1, -1, -1], [-1, 0, 0]],
    U: [[1, 1, 1], [-1, 1, 1], [-1, 1, -1], [1, 1, -1], [0, 1, 0]],
    D: [[1, -1, -1], [-1, -1, -1], [-1, -1, 1], [1, -1, 1], [0, -1, 0]],
  };

  // ---- geometry: {p: [], n: [], t: []} flat triangle lists
  const geo = () => ({ p: [], n: [], t: [], s: [] });
  function quad(g, c, n, uv, su) {   // c: 4 corners TL TR BR BL, uv: 4 [u, v], su: 4 [u, v] in Surfaces.png (or none: smooth)
    for (const i of [0, 1, 2, 0, 2, 3]) { g.p.push(...c[i]); g.n.push(...n); g.t.push(...uv[i]); g.s.push(...(su ? su[i] : [-1, -1])); }
  }
  // 2008 surface texture (content/textures/Surfaces.png, 64x512): 4 sections of 2x4 studs (Studs, Inlet, Weld, Glue), 32 px per stud;
  // LevelBuilder::buildFace (QuadVolumeFace.h): u = studs * 0.5 (wraps every 2 studs), v = offset(type) * 0.5 + studs * 0.0625.
  const SURF_V = { studs: 0, inlet: 0.25 };
  const surfUV = (c, type) => {
    const w = Math.hypot(...c[1].map((x, i) => x - c[0][i])), h = Math.hypot(...c[2].map((x, i) => x - c[1][i])), o = SURF_V[type];
    return [[0, o], [w * 0.5, o], [w * 0.5, o + h * 0.0625], [0, o + h * 0.0625]];
  };
  // Box part, optionally with the 2008 bevel (BrickMesh::create / createSpecialBrick: currentBevel 0.065 when Rendering.Bevels is
  // on; BevelMesh::Builder adds 12 edge quads + 8 corner triangles between faces inset by the bevel). Face texture coordinates
  // come from where a point lies on the full face, so the inset face crops the template border like the engine's margin.
  function box(size, center, rects, surf, bev) {   // rects: face -> [x,y,w,h] template px (or null: 0..1 per face); surf: face -> 'studs'|'inlet'
    const g = geo(), h = size.map((s) => s / 2), b = bev || 0, P = {};
    const sub3 = (a, c) => a.map((x, i) => x - c[i]), dot3 = (a, c) => a[0] * c[0] + a[1] * c[1] + a[2] * c[2];
    for (const k in FACES) {   // face parameterisation: point -> [s, t] in 0..1 across the full face (s: TL->TR, t: TL->BL)
      const f = FACES[k], c = f.slice(0, 4).map((v) => v.map((x, i) => x * h[i])), r = rects && rects[k];
      const ex = sub3(c[1], c[0]), ey = sub3(c[3], c[0]), st = (p) => [dot3(sub3(p, c[0]), ex) / dot3(ex, ex), dot3(sub3(p, c[0]), ey) / dot3(ey, ey)];
      const su = surf && surf[k] ? surfUV(c, surf[k]) : null;
      P[k] = { n: f[4], st, uv: (p) => { const [a, t] = st(p); return r ? [(r[0] + a * r[2]) / TW, (r[1] + t * r[3]) / TH] : [a, t]; },
        su: su && ((p) => { const [a, t] = st(p); return [su[0][0] + a * (su[1][0] - su[0][0]), su[0][1] + t * (su[3][1] - su[0][1])]; }) };
    }
    const put = (k, pts, n, smooth) => {   // triangle fan of local points; UVs from face k; n: one normal, or one per point
      for (const i of pts.length === 4 ? [0, 1, 2, 0, 2, 3] : [0, 1, 2]) {
        const p = pts[i]; g.p.push(...p.map((x, j) => x + center[j])); g.n.push(...(Array.isArray(n[0]) ? n[i] : n)); g.t.push(...P[k].uv(p));
        g.s.push(...(!smooth && P[k].su ? P[k].su(p) : [-1, -1]));
      }
    };
    const inset = (k, p) => p.map((x, i) => FACES[k][4][i] ? x : Math.sign(x) * (Math.abs(x) - b));
    for (const k in FACES) put(k, FACES[k].slice(0, 4).map((v) => inset(k, v.map((x, i) => x * h[i]))), FACES[k][4]);
    if (b > 0) {
      const KEY = { '1,0,0': 'R', '-1,0,0': 'L', '0,1,0': 'U', '0,-1,0': 'D', '0,0,1': 'B', '0,0,-1': 'F' };
      const fk = (ax, sg) => KEY[[0, 1, 2].map((i) => i === ax ? sg : 0).join(',')];
      const pt = (ax, sg, o) => [0, 1, 2].map((i) => i === ax ? sg * h[i] : o[i] * (h[i] - b));   // point on face (ax, sg), other coords at o * (h - b)
      for (let k = 0; k < 3; k++) for (const si of [-1, 1]) for (const sj of [-1, 1]) {   // edges along axis k
        const i = (k + 1) % 3, j = (k + 2) % 3, o = (sk) => { const v = [0, 0, 0]; v[i] = si; v[j] = sj; v[k] = sk; return v; };
        // smooth: each chamfer vertex takes the normal of the face it borders, so the strip shades as a rounded edge
        const ni = [0, 0, 0], nj = [0, 0, 0]; ni[i] = si; nj[j] = sj;
        const n = [ni, ni, nj, nj];
        const a0 = pt(i, si, o(-1)), a1 = pt(i, si, o(1)), b1 = pt(j, sj, o(1)), b0 = pt(j, sj, o(-1));
        put(fk(i, si), [a0, a1, b1, b0], n, true);
      }
      for (const sx of [-1, 1]) for (const sy of [-1, 1]) for (const sz of [-1, 1]) {   // corners
        const o = [sx, sy, sz], n = [[sx, 0, 0], [0, sy, 0], [0, 0, sz]];
        put(fk(1, sy), [pt(0, sx, o), pt(1, sy, o), pt(2, sz, o)], n, true);
      }
    }
    return g;
  }
  // 2008 HeadMesh shape (ViewNewHeadMesh.cpp): cylinder of radius min(x,z)/2, height y, edges rounded with bevel = min(x,z)/4.
  function headShape(size) {
    const g = geo(), d = Math.min(size[0], size[2]), r = d / 2, hy = size[1] / 2, bev = d / 4, SEG = 32, RING = 6;
    const rings = [];   // [radiusXZ, y, ny, nr]
    for (let i = 0; i <= RING; i++) { const a = -Math.PI / 2 + (i / RING) * Math.PI / 2; rings.push([r - (1 - Math.cos(a)) * bev, -hy + bev + Math.sin(a) * bev, Math.sin(a), Math.cos(a)]); }
    for (let i = 0; i <= RING; i++) { const a = (i / RING) * Math.PI / 2; rings.push([r - (1 - Math.cos(a)) * bev, hy - bev + Math.sin(a) * bev, Math.sin(a), Math.cos(a)]); }
    const pt = (ring, s) => { const a = (s / SEG) * Math.PI * 2, [rr, y, ny, nr] = ring; return [[Math.sin(a) * rr, y, Math.cos(a) * rr], [Math.sin(a) * nr, ny, Math.cos(a) * nr]]; };
    for (let i = 0; i < rings.length - 1; i++) for (let s = 0; s < SEG; s++) {
      const q = [pt(rings[i + 1], s), pt(rings[i + 1], s + 1), pt(rings[i], s + 1), pt(rings[i], s)];
      for (const j of [0, 2, 1, 0, 3, 2]) { g.p.push(...q[j][0]); g.n.push(...q[j][1]); g.t.push(0, 0); }
    }
    for (const [ring, y, ny] of [[rings[rings.length - 1], hy, 1], [rings[0], -hy, -1]]) for (let s = 0; s < SEG; s++) {   // end caps
      const a = pt(ring, s)[0], b = pt(ring, s + 1)[0];
      for (const p of [[0, y, 0], a, b]) { g.p.push(...p); g.n.push(0, ny, 0); g.t.push(0, 0); }
    }
    return g;
  }
  function sphere(size) {
    const g = geo(), S = 24, R = 12;
    const pt = (i, j) => { const th = (i / R) * Math.PI, ph = (j / S) * Math.PI * 2, n = [Math.sin(th) * Math.sin(ph), Math.cos(th), Math.sin(th) * Math.cos(ph)]; return [n.map((x, k) => x * size[k] / 2), n, [j / S, i / R]]; };
    for (let i = 0; i < R; i++) for (let j = 0; j < S; j++) {
      const q = [pt(i, j), pt(i, j + 1), pt(i + 1, j + 1), pt(i + 1, j)];
      for (const k of [0, 2, 1, 0, 3, 2]) { g.p.push(...q[k][0]); g.n.push(...q[k][1]); g.t.push(...q[k][2]); }
    }
    return g;
  }
  function cylinder(size, axisY) {   // axisY: upright (CylinderMesh head); else along X (2008 Cylinder MeshType)
    const g = geo(), S = 32, hy = size[1] / 2, hz = axisY ? Math.min(size[0], size[2]) / 2 : size[2] / 2, hx = axisY ? hz : size[0] / 2;
    const P = (a, e) => axisY ? [Math.sin(a) * hx, e * hy, Math.cos(a) * hz] : [e * hx, Math.sin(a) * hy, Math.cos(a) * hz];
    const N = (a) => axisY ? [Math.sin(a), 0, Math.cos(a)] : [0, Math.sin(a), Math.cos(a)];
    const E = (e) => axisY ? [0, e, 0] : [e, 0, 0];
    for (let s = 0; s < S; s++) {
      const a0 = (s / S) * Math.PI * 2, a1 = ((s + 1) / S) * Math.PI * 2;
      const tri = (pts, ns) => { for (let k = 0; k < 3; k++) { g.p.push(...pts[k]); g.n.push(...ns[k]); g.t.push(0, 0); } };
      tri([P(a0, 1), P(a1, -1), P(a1, 1)], [N(a0), N(a1), N(a1)]); tri([P(a0, 1), P(a0, -1), P(a1, -1)], [N(a0), N(a0), N(a1)]);
      tri([E(1).map((x, i) => x * [hx, hy, hz][i]), P(a0, 1), P(a1, 1)].map((v) => v), [E(1), E(1), E(1)]);
      tri([E(-1).map((x, i) => x * [hx, hy, hz][i]), P(a1, -1), P(a0, -1)], [E(-1), E(-1), E(-1)]);
    }
    return g;
  }
  // Roblox FileMesh: "version 1.00" text (positions x0.5), "version 1.01" text, "version 2.00" binary. UV v is bottom-up (1 - v here).
  function parseMesh(buf) {
    const u8 = new Uint8Array(buf), head = new TextDecoder('latin1').decode(u8.subarray(0, 12));
    const g = geo();
    if (head.startsWith('version 2.')) {
      const dv = new DataView(buf), nl = u8.indexOf(10) + 1;
      const hs = dv.getUint16(nl, true), vs = u8[nl + 2], fs = u8[nl + 3], nv = dv.getUint32(nl + 4, true), nf = dv.getUint32(nl + 8, true);
      const vo = nl + hs, fo = vo + nv * vs, V = [];
      for (let i = 0; i < nv; i++) { const o = vo + i * vs, f = (k) => dv.getFloat32(o + k * 4, true); V.push([[f(0), f(1), f(2)], [f(3), f(4), f(5)], [f(6), f(7)]]); }
      for (let i = 0; i < nf; i++) for (let k = 0; k < 3; k++) { const v = V[dv.getUint32(fo + i * fs + k * 4, true)]; if (!v) continue; g.p.push(...v[0]); g.n.push(...v[1]); g.t.push(v[2][0], 1 - v[2][1]); }
      return g;
    }
    if (!head.startsWith('version 1.')) return null;
    const text = new TextDecoder('latin1').decode(u8), sc = head.startsWith('version 1.00') ? 0.5 : 1;
    const nums = (text.split('\n').slice(2).join('\n').match(/-?[\d.]+(?:e[-+]?\d+)?/gi) || []).map(Number);
    for (let i = 0; i + 8 < nums.length; i += 9) { g.p.push(nums[i] * sc, nums[i + 1] * sc, nums[i + 2] * sc); g.n.push(nums[i + 3], nums[i + 4], nums[i + 5]); g.t.push(nums[i + 6], 1 - nums[i + 7]); }
    return g;
  }
  // face decal, the 2008 HeadMesh mapping (ViewNewHeadMesh.cpp CylinderTransform, as drawn in-game): only the straight band of the
  // head cylinder (between the top and bottom bevels, bevel = min(x, z) / 4) over +-45 deg around the front carries the texture,
  // u 0..1 linear in the angle, v 0.305 (top) .. 0.605 (bottom), measured in-game with a u/v gradient. Faces drawn for the later
  // head are pre-squeezed into that band by stage_avatar_assets.py (warp_face), so the preview and the game show the same face.
  const FACE_V0 = 0.305, FACE_V1 = 0.605;
  function faceMesh(g) {
    const out = geo(), lo = [1e9, 1e9, 1e9], hi = [-1e9, -1e9, -1e9];
    bounds(g, lo, hi);
    const cx = (lo[0] + hi[0]) / 2, cz = (lo[2] + hi[2]) / 2, bev = Math.min(hi[0] - lo[0], hi[2] - lo[2]) / 4, b0 = lo[1] + bev - 1e-4, b1 = hi[1] - bev + 1e-4;
    const th = (i) => Math.atan2(-(g.p[i] - cx), -(g.p[i + 2] - cz));   // 0 = straight ahead (-Z), + toward the character's left
    for (let i = 0; i < g.p.length; i += 9) {
      let ok = true;
      for (let k = 0; k < 9; k += 3) if (Math.abs(th(i + k)) > Math.PI / 4 + 1e-4) ok = false;
      if (g.n[i + 1] > 0.999 && g.n[i + 4] > 0.999 && g.n[i + 7] > 0.999 || g.n[i + 1] < -0.999 && g.n[i + 4] < -0.999 && g.n[i + 7] < -0.999) ok = false;   // flat end caps carry no face
      if (!ok) continue;
      for (let k = 0; k < 9; k += 3) {
        const y = g.p[i + k + 1];
        out.p.push(g.p[i + k], y, g.p[i + k + 2]); out.n.push(g.n[i + k], g.n[i + k + 1], g.n[i + k + 2]);
        out.t.push(0.5 + th(i + k) / (Math.PI / 2), FACE_V0 + (FACE_V1 - FACE_V0) * (b1 - y) / (b1 - b0));
      }
    }
    return out;
  }
  const bounds = (g, lo, hi) => { for (let i = 0; i < g.p.length; i += 3) for (let k = 0; k < 3; k++) { lo[k] = Math.min(lo[k], g.p[i + k]); hi[k] = Math.max(hi[k], g.p[i + k]); } };
  const xform = (g, f) => { g.s = []; for (let i = 0; i < g.p.length; i += 3) { const [p, n] = f([g.p[i], g.p[i + 1], g.p[i + 2]], [g.n[i], g.n[i + 1], g.n[i + 2]]); g.p.splice(i, 3, ...p); g.n.splice(i, 3, ...n); } return g; };

  // ---- item parsing
  const num = (s) => +s || 0;
  const v3 = (t, nm) => { const m = t.match(new RegExp('<Vector3 name="' + nm + '">\\s*<X>([^<]*)</X>\\s*<Y>([^<]*)</Y>\\s*<Z>([^<]*)</Z>')); return m ? [num(m[1]), num(m[2]), num(m[3])] : null; };
  const content = (t, nm) => { const m = t.match(new RegExp('<Content name="' + nm + '">\\s*<url>\\s*([^<]*?)\\s*</url>')); return m ? m[1] : ''; };
  function cframe(t, nm) {
    const m = t.match(new RegExp('<CoordinateFrame name="' + nm + '">([\\s\\S]*?)</CoordinateFrame>'));
    if (!m) return { p: [0, 0, 0], r: [1, 0, 0, 0, 1, 0, 0, 0, 1] };
    const g = (k) => { const x = m[1].match(new RegExp('<' + k + '>([^<]*)</' + k + '>')); return x ? num(x[1]) : 0; };
    return { p: [g('X'), g('Y'), g('Z')], r: ['R00', 'R01', 'R02', 'R10', 'R11', 'R12', 'R20', 'R21', 'R22'].map(g) };
  }
  function resolve(url, it) {
    if (!url) return '';
    let m = url.match(/shareddata\/charcustom\/(.+)$/);
    if (m) return 'avatar/charcustom/' + m[1];
    m = url.match(/(?:asset\/?\?(?:version=\d+&(?:amp;)?)?id=|shareddata\/assets\/)(\d+)/i);
    if (m) return ((it && it.assets) || []).find((a) => a.split('/').pop() === m[1]) || 'assets/' + m[1];
    return '';
  }
  const textCache = new Map();
  const fetchText = (u) => { if (!textCache.has(u)) textCache.set(u, fetch(u).then((r) => r.ok ? r.text() : '').catch(() => '')); return textCache.get(u); };
  const bufCache = new Map();
  const fetchBuf = (u) => { if (!bufCache.has(u)) bufCache.set(u, fetch(u).then((r) => r.ok ? r.arrayBuffer() : null).catch(() => null)); return bufCache.get(u); };
  const rbxm = (it) => it && it.files && it.files[0] && /\.rbxm$/.test(it.files[0]) ? fetchText('avatar/charcustom/' + it.files[0]) : Promise.resolve('');
  async function clothingTex(it, prop) {
    if (!it) return '';
    const t = await rbxm(it);
    return resolve(content(t, prop), it) || (it.assets && it.assets[0]) || '';
  }
  // brick colors used by hat Handles without a texture (subset; unknown -> grey)
  let brickHex = (n) => '#a3a2a5';

  async function hatSpec(it) {
    const t = await rbxm(it);
    const hi = t.indexOf('<Item class="Hat"');
    if (hi < 0) return null;
    const ht = t.slice(hi), att = cframe(ht, 'AttachmentPoint');
    const pi = ht.search(/<Item class="Part"/);
    if (pi < 0) return null;
    const pt = ht.slice(pi);
    const mi = pt.search(/<Item class="(?:SpecialMesh|BlockMesh|CylinderMesh)"/);
    const nextPart = pt.slice(1).search(/<Item class="Part"/);
    const mt = mi >= 0 && (nextPart < 0 || mi < nextPart + 1) ? pt.slice(mi) : '';
    const bc = pt.match(/<int name="BrickColor">(\d+)</);
    const spec = { att, size: v3(pt, 'size') || [1, 1, 1], color: brickHex(bc ? +bc[1] : 194), mt: -1 };
    if (mt) {
      const cls = mt.match(/class="(\w+)"/)[1], tok = mt.match(/<token name="MeshType">(\d+)</);
      spec.mt = cls === 'SpecialMesh' ? (tok ? +tok[1] : 0) : cls === 'CylinderMesh' ? 7 : 6;
      spec.scale = v3(mt, 'Scale') || [1, 1, 1]; spec.off = v3(mt, 'Offset') || [0, 0, 0]; spec.vc = v3(mt, 'VertexColor') || [1, 1, 1];
      spec.mesh = resolve(content(mt, 'MeshId'), it); spec.tex = resolve(content(mt, 'TextureId'), it);
    }
    return spec;
  }
  // geometry of a SpecialMesh-like spec {mt, scale, off, mesh} for a part of `size`; null when it cannot be drawn
  async function shapeGeo(sp, size) {
    const sc = sp.scale || [1, 1, 1], ps = size.map((s, i) => s * sc[i]);
    let g;
    switch (sp.mt) {
      case 0: g = headShape(ps); break;
      case 3: g = sphere(ps); break;
      case 4: g = cylinder(ps, false); break;
      case 7: g = cylinder(ps, true); break;
      case 5: {
        const b = sp.mesh && await fetchBuf(sp.mesh);
        g = b && parseMesh(b);
        if (!g) return null;
        xform(g, (p, n) => [p.map((x, i) => x * sc[i]), n]);
        break;
      }
      default: g = box(ps, [0, 0, 0]);
    }
    const o = sp.off || [0, 0, 0];
    return xform(g, (p, n) => [p.map((x, i) => x + o[i]), n]);
  }

  // ---- GL
  const VS = `attribute vec3 aP; attribute vec3 aN; attribute vec2 aT; attribute vec2 aS; uniform mat4 uVP; varying vec3 vN; varying vec2 vT; varying vec2 vS; varying vec3 vP;
void main() { gl_Position = uVP * vec4(aP, 1.0); vN = aN; vT = aT; vS = aS; vP = aP; }`;
  const FS = `precision mediump float; varying vec3 vN; varying vec2 vT; varying vec2 vS; varying vec3 vP;
uniform vec3 uColor; uniform sampler2D uA; uniform sampler2D uB; uniform sampler2D uS; uniform float uUseA; uniform float uUseB; uniform float uMode; uniform float uSel; uniform float uSurfK; uniform vec3 uEye;
void main() {
  vec3 c = uColor; float a = 1.0; float cov = 0.0;   // cov: how much of the face a shirt/pants texel covers (covered studs/inlets are hidden, as in the engine)
  if (uMode < 0.5) {
    if (uUseB > 0.5) { vec4 b = texture2D(uB, vT); c = mix(c, b.rgb, b.a); cov = b.a; }
    if (uUseA > 0.5) { vec4 t = texture2D(uA, vT); c = mix(c, t.rgb, t.a); cov = max(cov, t.a); }
  } else if (uMode < 1.5) {
    if (uUseA > 0.5) { vec4 t = texture2D(uA, vT); if (t.a < 0.5) discard; c = t.rgb * uColor; }
  } else { vec4 t = texture2D(uA, vT); if (t.a < 0.02) discard; c = t.rgb; a = t.a; }
  if (vS.x >= 0.0 && uSurfK > 0.0) c *= mix(texture2D(uS, vS).rgb * uSurfK, vec3(1.0), cov);   // studs / inlets, mid-grey texture -> x1 on average
  // 2008 look: bright ambient, one key light from the camera's upper left, a soft fill and a small specular highlight (shiny plastic)
  vec3 n = normalize(vN), L = normalize(vec3(-0.45, 0.75, -0.55)), V = normalize(uEye - vP);
  float d = max(dot(n, L), 0.0) * 0.55 + max(dot(n, normalize(vec3(0.6, 0.2, 0.7))), 0.0) * 0.15;
  float sp = pow(max(dot(reflect(-L, n), V), 0.0), 24.0) * 0.22;
  c = c * (0.56 + d) + vec3(sp);
  c = mix(c, vec3(1.0), uSel * 0.28);   // selected body part: lighter
  gl_FragColor = vec4(c, a);
}`;
  const hex = (h) => { const m = String(h || '#888').replace('#', ''); const v = m.length === 3 ? m.split('').map((x) => x + x).join('') : m; return [0, 2, 4].map((i) => parseInt(v.slice(i, i + 2), 16) / 255 || 0); };

  function create(canvas, opts) {
    opts = opts || {};
    const gl = canvas.getContext('webgl', { antialias: true, alpha: true, premultipliedAlpha: false, preserveDrawingBuffer: !!opts.preserve });
    if (!gl) return null;
    const sh = (type, src) => { const s = gl.createShader(type); gl.shaderSource(s, src); gl.compileShader(s); if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) throw new Error(gl.getShaderInfoLog(s)); return s; };
    const prog = gl.createProgram();
    gl.attachShader(prog, sh(gl.VERTEX_SHADER, VS)); gl.attachShader(prog, sh(gl.FRAGMENT_SHADER, FS)); gl.linkProgram(prog); gl.useProgram(prog);
    const A = { p: gl.getAttribLocation(prog, 'aP'), n: gl.getAttribLocation(prog, 'aN'), t: gl.getAttribLocation(prog, 'aT'), s: gl.getAttribLocation(prog, 'aS') };
    const U = {}; for (const k of ['uVP', 'uColor', 'uA', 'uB', 'uS', 'uUseA', 'uUseB', 'uMode', 'uSel', 'uSurfK', 'uEye']) U[k] = gl.getUniformLocation(prog, k);
    gl.uniform1i(U.uA, 0); gl.uniform1i(U.uB, 1); gl.uniform1i(U.uS, 2); gl.uniform1f(U.uSurfK, 0);
    const upload = (g) => {
      const mk = (arr) => { const b = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, b); gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(arr), gl.STATIC_DRAW); return b; };
      const n = g.p.length / 3, sv = g.s && g.s.length === n * 2 ? g.s : new Array(n * 2).fill(-1);
      return { p: mk(g.p), n: mk(g.n), t: mk(g.t), s: mk(sv), count: n };
    };
    const texCache = new Map();
    const loadTex = (url) => {
      if (!url) return Promise.resolve(null);
      if (!texCache.has(url)) texCache.set(url, new Promise((res) => {
        const im = new Image(); im.crossOrigin = 'anonymous';
        im.onload = () => {
          const t = gl.createTexture(); gl.bindTexture(gl.TEXTURE_2D, t);
          gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, false);
          gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, im);
          for (const [k, v] of [[gl.TEXTURE_MIN_FILTER, gl.LINEAR], [gl.TEXTURE_MAG_FILTER, gl.LINEAR], [gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE], [gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE]]) gl.texParameteri(gl.TEXTURE_2D, k, v);
          res(t);
        };
        im.onerror = () => res(null);
        im.src = url;
      }));
      return texCache.get(url);
    };

    // Surfaces.png: repeat-wrapped (64x512, power of two); uSurfK = 1 / its mean grey so studs shade around the brick color
    let surfTex = null;
    if (opts.surfaces) {
      const im = new Image();
      im.onload = () => {
        surfTex = gl.createTexture(); gl.bindTexture(gl.TEXTURE_2D, surfTex);
        gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, im);
        for (const [k, val] of [[gl.TEXTURE_MIN_FILTER, gl.LINEAR], [gl.TEXTURE_MAG_FILTER, gl.LINEAR], [gl.TEXTURE_WRAP_S, gl.REPEAT], [gl.TEXTURE_WRAP_T, gl.REPEAT]]) gl.texParameteri(gl.TEXTURE_2D, k, val);
        const c2 = document.createElement('canvas'); c2.width = 64; c2.height = 128; const x = c2.getContext('2d'); x.drawImage(im, 0, 0);
        const d = x.getImageData(0, 0, 64, 128).data; let m = 0; for (let i = 0; i < d.length; i += 4) m += (d[i] + d[i + 1] + d[i + 2]) / 3;
        gl.useProgram(prog); gl.uniform1f(U.uSurfK, 255 / (m / (64 * 128)));
        v.redraw();
      };
      im.src = opts.surfaces;
    }
    const st = { colors: ['#f5cd30', '#a4bd47', '#a4bd47', '#0d69ac', '#a4bd47', '#a4bd47'], shirt: null, pants: null, tshirt: null, face: null, headG: null, headTex: null, headIsFile: false, hats: [], sel: -1 };
    let limbs = [];
    const buildLimbs = (bev) => {
      for (const b of limbs) if (b) [b.p, b.n, b.t, b.s].forEach((x) => gl.deleteBuffer(x));
      limbs = PARTS.map(([, c, s, rects, , , surf], i) => i === 0 ? null : upload(box(s, c, rects, surf, bev ? 0.065 : 0)));
    };
    buildLimbs(opts.bevel);
    const tshirtG = upload((() => { const g = geo(); quad(g, [[1, 1, -0.502], [-1, 1, -0.502], [-1, -1, -0.502], [1, -1, -0.502]], [0, 0, -1], [[0, 0], [1, 0], [1, 1], [0, 1]]); return g; })());
    const defHead = { mt: 0, scale: [1.25, 1.25, 1.25] };
    let headBox = [1.25, 1.25, 1.25];
    const setHead = async (sp) => {   // head spec -> head geometry (part 2x1x1) placed at the head centre
      const g = await shapeGeo(sp, [2, 1, 1]) || await shapeGeo(defHead, [2, 1, 1]);
      xform(g, (p, n) => [[p[0], p[1] + 1.5, p[2]], n]);
      const lo = [1e9, 1e9, 1e9], hi = [-1e9, -1e9, -1e9];
      bounds(g, lo, hi);
      headBox = hi.map((h, k) => h - lo[k]);
      return { g: upload(g), face: sp.mt === 0 || sp.mt === 3 ? upload(faceMesh(g)) : null, lo, hi };
    };

    // camera: orbit around the target
    const cam = { yaw: Math.PI + 0.45, pitch: 0.12, dist: 11, target: [0, -0.1, 0], fov: 59.4, fit: !opts.noInput, zoom: 1 };   // fit: dist follows the canvas aspect (whole character), zoom scales it
    const v = { canvas, gl, cam, onPick: null, onChange: null };
    const sub = (a, b) => a.map((x, i) => x - b[i]), cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
    const norm = (a) => { const l = Math.hypot(...a) || 1; return a.map((x) => x / l); };
    const dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    const eye = () => [cam.target[0] + Math.sin(cam.yaw) * Math.cos(cam.pitch) * cam.dist, cam.target[1] + Math.sin(cam.pitch) * cam.dist, cam.target[2] + Math.cos(cam.yaw) * Math.cos(cam.pitch) * cam.dist];
    function viewProj() {
      const e = eye(), f = norm(sub(cam.target, e)), r = norm(cross(f, [0, 1, 0])), u = cross(r, f);
      const asp = canvas.width / canvas.height, t = 1 / Math.tan(cam.fov * Math.PI / 360), n = 0.1, fa = 100;
      const P = [t / asp, 0, 0, 0, 0, t, 0, 0, 0, 0, (fa + n) / (n - fa), -1, 0, 0, 2 * fa * n / (n - fa), 0];
      const V = [r[0], u[0], -f[0], 0, r[1], u[1], -f[1], 0, r[2], u[2], -f[2], 0, -dot(r, e), -dot(u, e), dot(f, e), 1];
      const M = new Array(16).fill(0);
      for (let c = 0; c < 4; c++) for (let rr = 0; rr < 4; rr++) for (let k = 0; k < 4; k++) M[c * 4 + rr] += P[k * 4 + rr] * V[c * 4 + k];
      return { M, e, f, r, u, t, asp };
    }
    const draw = (b, color, mode, ta, tb, sel) => {
      if (!b) return;
      for (const [loc, buf, n] of [[A.p, b.p, 3], [A.n, b.n, 3], [A.t, b.t, 2], [A.s, b.s, 2]]) { gl.bindBuffer(gl.ARRAY_BUFFER, buf); gl.enableVertexAttribArray(loc); gl.vertexAttribPointer(loc, n, gl.FLOAT, false, 0, 0); }
      gl.uniform3fv(U.uColor, color); gl.uniform1f(U.uMode, mode); gl.uniform1f(U.uSel, sel ? 1 : 0);
      gl.activeTexture(gl.TEXTURE0); gl.bindTexture(gl.TEXTURE_2D, ta || null); gl.uniform1f(U.uUseA, ta ? 1 : 0);
      gl.activeTexture(gl.TEXTURE1); gl.bindTexture(gl.TEXTURE_2D, tb || null); gl.uniform1f(U.uUseB, tb ? 1 : 0);
      gl.drawArrays(gl.TRIANGLES, 0, b.count);
    };
    let raf = 0;
    v.render = () => {
      raf = 0;
      const dpr = opts.dpr || window.devicePixelRatio || 1, w = Math.round(canvas.clientWidth * dpr) || canvas.width, h = Math.round(canvas.clientHeight * dpr) || canvas.height;
      if (!opts.fixedSize && (canvas.width !== w || canvas.height !== h)) { canvas.width = w; canvas.height = h; }
      if (cam.fit) { const t = Math.tan(cam.fov * Math.PI / 360); cam.dist = (Math.max(3.1 / t, 2.3 / (t * canvas.width / canvas.height)) + 0.6) * cam.zoom; }
      gl.viewport(0, 0, canvas.width, canvas.height);
      gl.clearColor(0, 0, 0, 0); gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
      gl.enable(gl.DEPTH_TEST); gl.disable(gl.BLEND); gl.disable(gl.CULL_FACE);
      const vp = viewProj();
      gl.uniformMatrix4fv(U.uVP, false, vp.M); gl.uniform3fv(U.uEye, vp.e);
      gl.activeTexture(gl.TEXTURE2); gl.bindTexture(gl.TEXTURE_2D, surfTex);
      const hide = v.hide || {};
      for (let i = 1; i < 6; i++) if (!hide.body) draw(limbs[i], hex(st.colors[i]), 0, PARTS[i][4] && st.shirt, PARTS[i][5] && st.pants, st.sel === i);
      if (st.head && !hide.head) draw(st.head.g, st.headTex ? [1, 1, 1] : hex(st.colors[0]), st.headTex ? 1 : 0, st.headTex, null, st.sel === 0);
      for (const h of st.hats) if (h.b) draw(h.b, h.color, 1, h.tex, null, false);
      gl.enable(gl.BLEND); gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA);
      gl.enable(gl.POLYGON_OFFSET_FILL); gl.polygonOffset(-1, -2);
      if (st.tshirt && !hide.body) draw(tshirtG, [1, 1, 1], 2, st.tshirt, null, st.sel === 3);
      if (st.face && st.head && st.head.face && !hide.head && !hide.face) draw(st.head.face, [1, 1, 1], 2, st.face, null, st.sel === 0);
      gl.disable(gl.POLYGON_OFFSET_FILL);
    };
    v.redraw = () => { if (!raf) raf = requestAnimationFrame(v.render); };
    v.clearTex = () => { for (const t of texCache.values()) t.then((x) => x && gl.deleteTexture(x)); texCache.clear(); };
    v.setBevel = (on) => { buildLimbs(on); v.redraw(); };   // Rendering.Bevels: 2008 0.065-stud bevel on the body parts
    v.setColors = (c) => { st.colors = c.slice(); v.redraw(); };
    v.setBrickHex = (f) => { brickHex = f; };
    v.select = (i) => { st.sel = i; v.redraw(); };
    let gen = 0;
    v.setItems = async (items) => {
      const my = ++gen;
      const [shirt, pants, tshirt, faceT, head, hats] = await Promise.all([
        clothingTex(items.shirt, 'ShirtTemplate').then(loadTex), clothingTex(items.pants, 'PantsTemplate').then(loadTex),
        clothingTex(items.tshirt, 'Graphic').then(loadTex),
        loadTex(items.face ? resolve(items.face.tex, items.face) : opts.defaultFace || ''),
        (async () => { const m = items.head && items.head.mesh;
          const sp = m ? Object.assign({}, m, { mesh: resolve(m.mid, items.head), mt: m.cls === 'CylinderMesh' ? 7 : m.cls === 'BlockMesh' ? 6 : m.mt }) : defHead; const h = await setHead(sp); h.tex = sp.mt === 5 ? await loadTex(resolve(sp.tid, items.head)) : null; return h; })(),
        Promise.all((items.hats || []).filter(Boolean).map(async (it) => {
          const sp = await hatSpec(it);
          if (!sp) return {};
          const g = sp.mt < 0 ? box(sp.size, [0, 0, 0]) : await shapeGeo(sp, sp.size);
          if (!g) return {};
          const R = sp.att.r, P = sp.att.p;   // world = head + (0, 0.5, 0) + R^T (v - P)
          xform(g, (p, n) => {
            const d = sub(p, P);
            return [[R[0] * d[0] + R[3] * d[1] + R[6] * d[2], R[1] * d[0] + R[4] * d[1] + R[7] * d[2] + 2, R[2] * d[0] + R[5] * d[1] + R[8] * d[2]],
              [R[0] * n[0] + R[3] * n[1] + R[6] * n[2], R[1] * n[0] + R[4] * n[1] + R[7] * n[2], R[2] * n[0] + R[5] * n[1] + R[8] * n[2]]];
          });
          const tex = sp.mt >= 0 && sp.tex ? await loadTex(sp.tex) : null;
          const lo = [1e9, 1e9, 1e9], hi = [-1e9, -1e9, -1e9];
          bounds(g, lo, hi);
          return { lo, hi, b: upload(g), tex, color: tex ? (sp.vc || [1, 1, 1]) : hex(sp.color).map((x, i) => x * ((sp.vc || [1, 1, 1])[i])) };
        })),
      ]);
      if (my !== gen) return;
      const del = (b) => b && [b.p, b.n, b.t].forEach((x) => gl.deleteBuffer(x));
      if (st.head) { del(st.head.g); del(st.head.face); }
      for (const h of st.hats) del(h.b);
      Object.assign(st, { shirt, pants, tshirt, face: faceT, head, headTex: head.tex, hats });
      v.render();
    };
    // framing (thumbnails): bounds of 'hats', 'head' or part indices; frame() aims the camera so the box fills the view
    v.bounds = (what) => {
      const lo = [1e9, 1e9, 1e9], hi = [-1e9, -1e9, -1e9], add = (a, b) => { for (let k = 0; k < 3; k++) { lo[k] = Math.min(lo[k], a[k]); hi[k] = Math.max(hi[k], b[k]); } };
      if (what === 'hats') { for (const h of st.hats) if (h.b) add(h.lo, h.hi); }
      else if (what === 'head') { if (st.head) add(st.head.lo, st.head.hi); }
      else for (const i of what) { const [, c, s] = PARTS[i]; add(c.map((x, k) => x - s[k] / 2), c.map((x, k) => x + s[k] / 2)); }
      return lo[0] > hi[0] ? null : { lo, hi };
    };
    v.frame = (b, margin) => {
      const c = b.lo.map((x, k) => (x + b.hi[k]) / 2), r = Math.hypot(...b.hi.map((x, k) => (x - b.lo[k]) / 2));
      cam.target = c; cam.dist = r * (margin || 1.04) / Math.sin(cam.fov * Math.PI / 360);
    };
    // one catalog item alone (grid tiles, render_avatar_thumbs.cjs): a hat by itself, clothing on the mannequin, a face/head close up.
    // Renders into this viewer's canvas; resolves false when nothing could be drawn (caller keeps its PNG). spin: extra yaw.
    const ITEM = {   // [what to frame, yaw from front, pitch, hidden layers, fill]
      hats: ['hats', 0.55, 0.3, { body: 1, head: 1 }, 0.92], faces: ['head', 0, 0, { body: 1 }, 0.92], heads: ['head', 0.5, 0.15, { body: 1 }, 0.92],
      shirts: [[0, 1, 2, 3], 0.35, 0.12, {}, 0.9], tshirts: [[3], 0.2, 0.05, {}, 0.9], pants: [[3, 4, 5], 0.35, 0.12, { head: 1 }, 1.0],
    };
    const F = { shirts: 'shirt', pants: 'pants', tshirts: 'tshirt', faces: 'face', heads: 'head' };
    let itemKey = '';
    v.renderItem = async (kind, it, spin) => {
      const fr = ITEM[kind];
      if (!fr || !it) return false;
      const key = kind + '|' + it.id;
      if (key !== itemKey) {
        v.clearTex();   // the shared tile viewer walks hundreds of items: keep only the current one's textures on the GPU
        const items = { hats: kind === 'hats' ? [it] : [] };
        if (F[kind]) items[F[kind]] = it;
        await v.setItems(items);
        itemKey = key;
        v.itemOk = !!(kind === 'hats' ? st.hats.some((h) => h.b) : kind === 'faces' ? st.face : kind === 'heads' ? st.head : st[F[kind]]);
      }
      if (!v.itemOk) return false;
      v.hide = fr[3]; cam.fit = false; cam.yaw = Math.PI + fr[1] + (spin || 0); cam.pitch = fr[2];
      const bx = v.bounds(fr[0]);
      if (!bx) return false;
      v.frame(bx, fr[4]);
      v.render();
      return true;
    };
    // pick: ray from the pixel against the part boxes (head: its drawn bounding box)
    v.pick = (cx, cy) => {
      const rc = canvas.getBoundingClientRect(), { e, f, r, u, t, asp } = viewProj();
      const nx = ((cx - rc.left) / rc.width) * 2 - 1, ny = 1 - ((cy - rc.top) / rc.height) * 2;
      const d = norm(f.map((x, i) => x + r[i] * nx * asp / t + u[i] * ny / t));
      let best = -1, bt = 1e9;
      PARTS.forEach(([, c, s], i) => {
        const hs = (i === 0 ? headBox : s).map((x) => x / 2);
        let t0 = -1e9, t1 = 1e9;
        for (let k = 0; k < 3; k++) {
          if (Math.abs(d[k]) < 1e-9) { if (Math.abs(e[k] - c[k]) > hs[k]) return; continue; }
          let a = (c[k] - hs[k] - e[k]) / d[k], b = (c[k] + hs[k] - e[k]) / d[k];
          if (a > b) [a, b] = [b, a];
          t0 = Math.max(t0, a); t1 = Math.min(t1, b);
        }
        if (t0 <= t1 && t0 > 0 && t0 < bt) { bt = t0; best = i; }
      });
      return best;
    };
    // drag to spin, wheel to zoom, click (no drag) to pick
    if (!opts.noInput) {
      let drag = null;
      canvas.style.touchAction = 'none';
      canvas.addEventListener('pointerdown', (ev) => { drag = { x: ev.clientX, y: ev.clientY, moved: 0 }; canvas.setPointerCapture(ev.pointerId); });
      canvas.addEventListener('pointermove', (ev) => {
        if (!drag) return;
        const dx = ev.clientX - drag.x, dy = ev.clientY - drag.y; drag.x = ev.clientX; drag.y = ev.clientY; drag.moved += Math.abs(dx) + Math.abs(dy);
        cam.yaw -= dx * 0.01; cam.pitch = Math.max(-1.3, Math.min(1.3, cam.pitch + dy * 0.01)); v.redraw();
      });
      canvas.addEventListener('pointerup', (ev) => {
        if (drag && drag.moved < 5 && v.onPick) v.onPick(v.pick(ev.clientX, ev.clientY));
        drag = null;
      });
      canvas.addEventListener('wheel', (ev) => { ev.preventDefault(); if (cam.fit) cam.zoom = Math.max(0.3, Math.min(2.2, cam.zoom * Math.exp(ev.deltaY * 0.001))); else cam.dist = Math.max(3, Math.min(25, cam.dist * Math.exp(ev.deltaY * 0.001))); v.redraw(); }, { passive: false });
      if (window.ResizeObserver) new ResizeObserver(() => v.redraw()).observe(canvas);
    }
    if (!opts.noInput) window.__av3 = v;   // the main (editor) viewer, for tests
    return v;
  }
  window.AV3D = { create, PARTS: PARTS.map((p) => p[0]), graphicUrl: (it) => clothingTex(it, 'Graphic') };
})();
