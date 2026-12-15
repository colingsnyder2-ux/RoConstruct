# Banland

Source of the banland.dev browser build: `rebuild/2008-06/wasm-client` (site, server, build scripts), with `native-classes`, `native-headers` and `wasm-castle` (engine C++).

Run: build with `wasm-client/build_browser_client.py`, then `python rebuild/2008-06/wasm-client/serve.py 8795 work/wasm-client/stable-build`; multiplayer is `node rebuild/2008-06/wasm-client/mp_server.cjs --map crossroads`.

Not included, supply your own:
- Roblox client content (textures, sounds, fonts, meshes): from your own 2008 client; see `stage_avatar_assets.py`, `stage_place_assets.py`, `fetch_assets.py`.
- Place files (maps): see `stage_games.py`; paths under `clients/`.
- Third-party code and toolchains: Emscripten in `tools/emsdk`, Ogre 1.4.5 in `tools/libs`, rbxgs in `tools/rbxgs`, gl4es, Bullet and Jolt under `work/wasm-client`.
