# Banland Studio MCP

Drive the 2008 Studio from an AI client (OpenCode, Claude, ...) over MCP:
open/edit places, read & write scripts, move/add/delete parts, undo/redo,
run Lua, and Play Solo this is tested headlessly and in a real browser tab.

Two backends, same tool names (`tools.cjs`):

## Anyone mode (bridge) — recommended for people

1. Open banland.dev, go into **Studio** (any place), click **MCP** in the
   top menu bar (after Games). The panel shows a pairing code + config.
2. Download `bridge.zip` from the panel (or `/mcp/bridge.zip`), unzip.
3. Add the config snippet from the panel to your MCP client, e.g. OpenCode:

```json
{
  "mcp": {
    "banland-studio": {
      "type": "local",
      "command": ["node", "bridge.cjs"],
      "environment": {
        "BANLAND_MCP_CODE": "<code from the panel>",
        "BANLAND_BASE": "https://banland.dev"
      }
    }
  }
}
```

The bridge has no engine files: it forwards tool calls through the
serve.py relay (`/mcp/call|poll|result|status|heartbeat`, keyed by pairing
code) to your open Studio tab, which executes them in the real engine.
Keep the tab open. In the panel, status shows bridge ♥ tab readiness.

## Headless mode (dev/CI, no browser)

```sh
node mcp/server.cjs            # stdio MCP, embeds stable-build engine wasm
BANLAND_BUILD=... BANLAND_UID=<uid> BANLAND_BASE=http://127.0.0.1:8795 node mcp/server.cjs
```

Same hosting pattern as `mp_server.cjs` (`_rbx_init_headless` -> load ->
fixed 1/30 steps; edit mode keeps authored sources, play mode applies the
script-compat rewrites). `studio_screenshot` uses Playwright/Edge against
a running serve.py (headless engine has no renderer).

## Tools (28)

Document: `place_open`, `place_save`, `place_save_upload` (new or in-place
replace), `place_summary`. Explorer: `tree_list`, `instance_get/set/create/delete`
(paths like `Workspace/Folder/Part#2`). Scripts: `script_find/read/write`
(Source via props — hidden from the grid but get/set-able; verified P0).
History: `history_info/undo/redo` (mutations auto-waypoint).
Lua: `lua_exec` (gate with `BANLAND_MCP_ALLOW_EXEC=0`), `lua_query`, `get_output`.
Playtest: `play_start/stop/step/key`, `play_assert_torso_moved`, `input_mouse`
(left/right/move/delta/wheel), `wait_until` (poll a Lua expr).
Misc: `verb`, `studio_screenshot`/`screenshot` (works in Studio edit **and** Play Solo).

2008 notes: `CFrame` has no string getter (grid skips it) — use `Position`
(Vector3 prop) or `{position, angles}` / 12-number CFrame via Lua fallback.
Sizes/Positions round-trip numerically (floats canonicalize, e.g. 0.4 ->
0.400000006).

## Tests

```sh
node mcp/spike_p0.cjs                       # P0: load/Source/size/save/reload round-trip
node mcp/test_client.cjs                    # P1+P2 headless (open/edit/save/play/ragdoll equip)
node mcp/test_client.cjs --publish --screenshot   # + P3 publish/delete, P4 screenshot
# bridge: open banland.dev/studio/<place> in a browser, set
# localStorage rc2008.mcpCode=bridge-test-code-01 there, then:
BANLAND_MCP_CODE=bridge-test-code-01 node mcp/test_bridge.cjs
```

## Files

- `engine.cjs` — headless engine host (load/step/exec/props/tree/save).
- `server.cjs` — MCP server, headless backend.
- `bridge.cjs` + `protocol.cjs` + `tools.cjs` — anyone-mode forwarder (the zip).
- Page side: `window.__mcpExec` + panel in `../index.html`, MCP menu item
  (39003) in `studio/studio.js`, relay endpoints in `../serve.py`.
