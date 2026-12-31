# Render parity harness (original June 2008 client vs wasm client)

Original = Ogre 1.4 (confirmed: Ogre log in the client's gfx log, `Ogre::` RTTI in rgmain.dll); GL mode (graphicsMode 4, rggl.dll) is the
reference because the wasm build ports the same Ogre GL RenderSystem. `--mode 3` captures Direct3D9 (rgdx.dll) instead.
Bevels + Shadow forced On (settings XML + Lua `settings().Rendering.Shadow/Bevels`).

    python rebuild/2008-06/wasm-client/render_parity/run.py TAG [--only a,b] [--mode 4] [--skip-orig] [--url http://localhost:8795]

- First run captures the original (~15 s/scene, one Roblox.exe per scene, from a COPY in work/render-parity/original; the Desktop folder is never run).
  References are cached in work/render-parity/ref-mode<N>/; later runs only re-shoot wasm (24 scenes ≈ 1 min, 6 parallel pages).
- Output: work/render-parity/runs/TAG/{wasm,diff}; diff PNG = ref | wasm | |diff|x4; results.json; table printed (MAE 0-255, %>16, %any, PSNR, mean signed RGB wasm-ref).
- Test a renderer build without touching the served one: serve it on another port and pass `--url`.
- Scenes (scenes.py): same Lua in both clients; only 2008 Lighting props exist (TimeOfDay, GeographicLatitude, ShadowColor, Brightness,
  ColorShift_Top/Bottom, Ambient). No fog / OutdoorAmbient in this client. Lua cannot set SpecialMesh.MeshId in 2008 (teapot needs a .rbxl scene: TODO).
- Masked in the metric: engine Tools/Insert bar (top-left), nav buttons (bottom-right, also where the engine cursor is parked).

## Fast live flow (preferred)
`python rebuild/2008-06/wasm-client/render_parity/run_live.py TAG [--only a,b] [--skip-orig] [--skip-wasm] [--mode 4] [--url U]`
One Studio session per client; a master Lua walks all scenes on a timer (marker part sync). ~3 min for ~90 scenes; original refs cached in
work/render-parity/live-ref-mode4. wasm side uses Studio edit mode (no character): `__loadMapUrl(url, label, true)`.
Scenes live in scenes.py (groups: blank, all/lt_ lighting sweep, face_ per-face, cast_ caster-count). Ghost-shadow repro: work/render-parity/ghost.cjs.
