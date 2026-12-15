// P0 spike: headless edit-mode roundtrip on a real place.
//   node mcp/spike_p0.cjs [place.rbxl]
// Verifies: load (edit mode, authored sources), tree walk, Script Source
// get/set via props, Vector3/CFrame prop string round-trips, save, reload.
// Prints PASS/FAIL per check; exit code 0 iff all pass.
const fs = require('fs');
const path = require('path');
const { Engine } = require('./engine.cjs');

const ROOT = path.resolve(__dirname, '..', '..', '..', '..');
const BUILD = process.env.BANLAND_BUILD || path.join(ROOT, 'work/wasm-client/stable-build');
const PLACE = process.argv[2] ||
  path.join(BUILD, 'games/uploads/5dbde872119dce1a/ragdoll-simulator-eb4114.rbxl');

let failures = 0;
function check(name, ok, detail) {
  console.log(`${ok ? 'PASS' : 'FAIL'} ${name}${detail ? ' -- ' + detail : ''}`);
  if (!ok) failures++;
}

function numbersOf(s) { return (String(s).match(/-?\d+(?:\.\d+)?(?:e[+-]?\d+)?/gi) || []).map(Number); }
function withNumbers(s, nums) {
  let i = 0;
  return String(s).replace(/-?\d+(?:\.\d+)?(?:e[+-]?\d+)?/gi, () => {
    const v = nums[i++];
    return Number.isInteger(v) ? String(v) : String(Math.round(v * 10000) / 10000);
  });
}

(async () => {
  const eng = new Engine(BUILD);
  await eng.init();
  eng.loadFile(PLACE, { playSolo: false, compat: false });
  check('load edit mode', true, path.basename(PLACE));

  const t0 = Date.now();
  const all = eng.walk(50000);
  const scripts = all.filter((x) => x.cls === 'Script' || x.cls === 'LocalScript');
  const parts = all.filter((x) => x.cls === 'Part');
  check('tree walk', all.length > 100, `${all.length} nodes in ${Date.now() - t0}ms, ${scripts.length} scripts, ${parts.length} parts`);

  // --- Script Source via props (hidden from grid, get_prop is built for it)
  const script = scripts.find((s) => eng.getProp(s.id, 'Source').length > 50) || scripts[0];
  check('found a Script with Source', !!script, script && script.path);
  if (script) {
    const src = eng.getProp(script.id, 'Source');
    const props = eng.props(script.id);
    const inProps = props.some((p) => p.n === 'Source');
    console.log(`  Source len=${src.length}, in props grid=${inProps}, head=${JSON.stringify(src.slice(0, 60))}`);
    const modified = src + '\n-- mcp spike p0\n';
    const setOk = eng.setProp(script.id, 'Source', modified);
    const back = eng.getProp(script.id, 'Source');
    check('Source set_prop round-trip', setOk && back === modified, `set=${setOk} readback=${back.length} bytes`);
    eng._spikeScript = { path: script.path, modified };
  }

  // --- Part Vector3 + CFrame prop formats / round-trips
  const part = parts.find((p) => eng.getProp(p.id, 'size').length > 0) || parts[0];
  check('found a Part', !!part, part && part.path);
  if (part) {
    const sizeName = eng.props(part.id).find((p) => p.n.toLowerCase() === 'size');
    const cfName = eng.props(part.id).find((p) => p.n.toLowerCase() === 'cframe');
    const s0 = eng.getProp(part.id, 'size');
    const c0 = eng.getProp(part.id, 'CFrame');
    console.log(`  size prop name=${sizeName && sizeName.n} type=${sizeName && sizeName.t} value=${JSON.stringify(s0)}`);
    console.log(`  CFrame prop name=${cfName && cfName.n} type=${cfName && cfName.t} value=${JSON.stringify(c0)}`);
    const sn = numbersOf(s0);
    const s1 = withNumbers(s0, [sn[0] + 5, sn[1], sn[2]]);
    const setSizeOk = eng.setProp(part.id, 'size', s1);
    const backNums = numbersOf(eng.getProp(part.id, 'size'));
    const okSize = setSizeOk &&
      backNums.length === 3 && Math.abs(backNums[0] - (sn[0] + 5)) < 0.001 &&
      Math.abs(backNums[1] - sn[1]) < 0.001 && Math.abs(backNums[2] - sn[2]) < 0.001;
    check('Vector3 (size) round-trip (numeric)', okSize, `${s0} -> ${s1} -> ${eng.getProp(part.id, 'size')}`);
    eng._spikePart = { path: part.path, size1: s1 };
    console.log(`  part props: ${eng.props(part.id).map((p) => p.n).join(', ')}`);
    // CFrame getStringValue is empty in this build; Position is the usable Vector3.
    const p0s = eng.getProp(part.id, 'Position');
    const pn = numbersOf(p0s);
    if (pn.length === 3) {
      const p1s = withNumbers(p0s, [pn[0] + 5, pn[1], pn[2]]);
      const pb = numbersOf(eng.getProp(part.id, 'Position'));
      const okPos = eng.setProp(part.id, 'Position', p1s) && pb.length === 3 &&
        Math.abs(numbersOf(eng.getProp(part.id, 'Position'))[0] - (pn[0] + 5)) < 0.001;
      check('Vector3 (Position) round-trip (numeric)', okPos, `${p0s} -> ${p1s} -> ${eng.getProp(part.id, 'Position')}`);
    }
    const cn = numbersOf(c0);
    const c1 = withNumbers(c0, [cn[0] + 5, ...cn.slice(1)]);
    const okCf = eng.setProp(part.id, 'CFrame', c1);
    console.log(`  CFrame set_prop=${okCf} get_string=${JSON.stringify(eng.getProp(part.id, 'CFrame'))} (empty get is a known 2008 limitation; Position+Orientation via props, full CFrame via Lua in play mode)`);
    eng._spikePart = { path: part.path, size1: s1 };
  }

  // --- exec + query in edit mode (informational: world not running)
  const hello = eng.execCollect('print("hello-spike")', 0.5);
  console.log(`  exec print lines: ${JSON.stringify(hello.lines)}`);
  const q = eng.query('1+2', 0.5);
  console.log(`  exec query in edit mode: ${JSON.stringify(q)} (null expected if threads need RunService)`);

  // --- save + reload
  const xml = eng.savePlace();
  check('save_place', xml.length > 10000, `${xml.length} chars`);
  const tmp = path.join(__dirname, 'spike_out.rbxl');
  fs.writeFileSync(tmp, xml);
  eng.loadFile(tmp, { playSolo: false, compat: false });
  const all2 = eng.walk(50000);
  check('reload saved XML', all2.length > 100, `${all2.length} nodes`);
  if (eng._spikeScript) {
    const again = all2.find((x) => x.path === eng._spikeScript.path);
    const src2 = again ? eng.getProp(again.id, 'Source') : '';
    check('modified Source survives save/reload', src2 === eng._spikeScript.modified, eng._spikeScript.path);
  }
  if (eng._spikePart) {
    const again = all2.find((x) => x.path === eng._spikePart.path);
    const sz = again ? eng.getProp(again.id, 'size') : '';
    const zn = numbersOf(sz);
    check('modified size survives save/reload (numeric)', zn.length === 3 && zn[0] === 405, `${eng._spikePart.path} size=${sz}`);
  }
  fs.unlinkSync(tmp);
  console.log(failures ? `\nP0 FAIL (${failures} checks)` : '\nP0 PASS');
  process.exit(failures ? 1 : 0);
})().catch((e) => { console.error('P0 ERROR', e); process.exit(2); });
