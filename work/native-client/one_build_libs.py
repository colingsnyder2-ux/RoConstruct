"""ONE_BUILD step 2: vendor libs for 2008-06, compiled from recipe/upstream source only.

Per module: every layer is compiled with roc.rebuild.compile_direct (plain cl, content-hash cache incl.
include deps) into out/one-build/libs/cache/<Module>/layer-*, then archived with lib.exe into
out/one-build/libs/<Module>.lib. Earlier layers win on same-named objects (same rule as build_module:
native layers shadow upstream). Report: out/one-build/libs/report.json.
usage: python one_build_libs.py [Module ...]
"""
import json, os, sys, time, subprocess, traceback
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
os.environ.setdefault("ROC_JOBS", "6")  # cap on parallel cl.exe
from roc import rebuild, libs

CLIENT = "2008-06"
OUT = ROOT / "out" / "one-build" / "libs"
MODULES = ["zlib", "zlib-winapi", "libpng", "jpeg", "lua", "lua-cpp", "boost", "g3d", "g3d-gl", "xtp", "raknet", "scintilla"]


def layer_inputs(spec, layer, ov):
    """(sources, includes, defines, flags, append) for one layer; mirrors rebuild.build_module."""
    if layer["mode"] == "recipe":
        r = libs.RECIPES[layer["recipe"]]
        src = libs._case_path(libs.LIBS / r["src"])
        listed = r.get("files")
        if layer["files"] == "recipe" and isinstance(listed, list):
            files = list(listed)
        else:
            globs = (listed if layer["files"] == "recipe" else layer["files"]).split()
            files = sorted(p.relative_to(src).as_posix() for g in globs for p in src.glob(g) if not p.name.startswith("roc_"))
        files = [f for f in files if f not in layer.get("exclude", [])]
        if ov and src.resolve().is_relative_to(Path(ov[0]).resolve()) and not isinstance(listed, list):
            osrc = Path(ov[1]) / src.resolve().relative_to(Path(ov[0]).resolve())
            extra = {p.relative_to(osrc).as_posix() for g in globs for p in osrc.glob(g) if not p.name.startswith("roc_")}
            files = sorted((set(files) | extra) - set(layer.get("exclude", [])))
        tree = rebuild.patched_tree(CLIENT, layer["recipe"])
        includes = [tree] + [rebuild._in_tree(libs._case_path(libs.LIBS / i), src, tree) for i in r.get("include", []) if i != "WINSDK"]
        defines = (r.get("defines", "") + " " + layer.get("extra_defines", "")).strip()
        flags = " ".join([layer["flags"]] + ["/FI" + h for h in r.get("preinclude", [])])
        return [tree / f for f in files], includes, defines, flags, None
    r = libs.RECIPES[layer["includes_from_recipe"]] if layer.get("includes_from_recipe") else {"include": []}
    includes = [(libs.LIBS / i).resolve() for i in r["include"] if i != "WINSDK"]
    includes += [rebuild._spec_path(CLIENT, i) for i in layer.get("extra_includes", [])]
    defines = libs.RECIPES[layer["defines_from_recipe"]]["defines"] if layer.get("defines_from_recipe") else layer.get("defines", "")
    defines = (defines + " " + layer.get("extra_defines", "")).strip()
    sources = [p for g in layer["files"].split() for p in sorted((ROOT / layer["dir"]).glob(g))
               if not p.name.startswith("roc_") and p.name not in layer.get("exclude", [])]
    append = (ROOT / layer["append_include"]).resolve() if layer.get("append_include") else None
    return sources, includes, defines, layer["flags"], append


def build(name):
    spec = rebuild.load_module(CLIENT, name)
    mod = spec["name"]
    rec = dict(module=mod, status="ok", layers={}, errors={})
    t0 = time.time()
    if not spec["layers"]:
        tc = rebuild.toolchain()
        rec.update(status="external-msvc-rtm-static", note="no source layers; exe links MSVC RTM atls.lib/mfcs90.lib",
                   libs=[str(tc["atls"]), str(tc["mfcs90"])])
        rec["seconds"] = 0
        return rec
    ov = rebuild.build_overlay(CLIENT, mod, spec.get("overlay"))
    objs = {}
    for layer in spec["layers"]:
        folder = OUT / "cache" / mod / ("layer-" + layer["name"])
        sources, includes, defines, flags, append = layer_inputs(spec, layer, ov)
        t = time.time()
        ot = dict(layer["origtree"], tree=str(includes[0])) if layer.get("origtree") else None  # compile from the original build path
        res = rebuild.compile_direct(CLIENT, sources, folder, includes, defines, flags, cl=layer.get("cl", rebuild.BUILD),
                                     append=append, overlay=ov, cl_variant=layer.get("cl_variant"), origtree=ot)
        if layer.get("fallback_cl"):
            res.update(rebuild.compile_direct(CLIENT, [Path(k) for k, (ok, _) in res.items() if not ok], folder, includes,
                                              defines, flags, cl=layer["fallback_cl"], append=append, overlay=ov))
        errs = {Path(k).name: v for k, (ok, v) in res.items() if not ok}
        live = {Path(s).stem + ".obj" for s in sources}
        for o in folder.glob("*.obj"):
            if o.name not in live:
                o.unlink()
        rec["layers"][layer["name"]] = dict(sources=len(sources), failed=len(errs), seconds=round(time.time() - t, 1))
        if errs:
            rec["errors"][layer["name"]] = errs
        for o in sorted(folder.glob("*.obj")):
            objs.setdefault(o.name.lower(), o)  # earlier layer wins
    if rec["errors"]:
        rec["status"] = "compile-failed"
        first = next(iter(next(iter(rec["errors"].values())).items()))
        rec["first_error"] = "%s: %s" % (first[0], str(first[1])[:600])
    if objs:
        tc = rebuild.toolchain(spec["layers"][0].get("cl", rebuild.BUILD), variant=spec["layers"][0].get("cl_variant"))
        lib = OUT / (mod + ".lib")
        lib.unlink(missing_ok=True)
        rsp = OUT / "cache" / mod / "objs.rsp"
        rsp.write_text("\n".join('"%s"' % o for o in objs.values()))
        code, text = rebuild.run(tc, "lib", ["/nologo", "/OUT:" + str(lib), "@" + str(rsp)], OUT)
        if code or not lib.exists():
            rec["status"] = "lib-failed"
            rec["first_error"] = text[-600:]
        else:
            rec["lib"] = str(lib)
            rec["objects"] = len(objs)
            if rec["status"] == "compile-failed":
                rec["status"] = "partial"  # lib lacks the failed objects
    rec["seconds"] = round(time.time() - t0, 1)
    return rec


if __name__ == "__main__":
    OUT.mkdir(parents=True, exist_ok=True)
    names = sys.argv[1:] or MODULES
    rp = OUT / "report.json"
    report = json.loads(rp.read_text()) if rp.exists() and sys.argv[1:] else {}
    for n in names:
        try:
            r = build(n)
        except Exception:
            r = dict(module=n, status="error", first_error=traceback.format_exc()[-800:])
        report[r["module"]] = r
        print("%-10s %-24s %6ss %s" % (r["module"], r["status"], r.get("seconds"), r.get("first_error", "")[:200].replace("\n", " ")), flush=True)
        rp.write_text(json.dumps(report, indent=1))
