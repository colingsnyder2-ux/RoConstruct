// Shared MCP tool schemas for the Banland Studio MCP (headless server.cjs
// and browser bridge.cjs advertise exactly the same tools).
const obj = (properties, required) => ({
  type: 'object',
  properties,
  required: required || [],
  additionalProperties: false,
});
const pathProp = { type: 'string', description: 'Instance path, e.g. "Workspace/Folder/Part". Same-name siblings: append #n (1-based), e.g. "Workspace/Part#2".' };
const valueProp = {
  description: 'Property value: string, number, boolean, or [x,y,z] array for Vector3/Color3. CFrame also accepts [x,y,z,r00..r22] or {position:[x,y,z], angles:[rx,ry,rz]}.',
};

const TOOLS = [
  { name: 'place_open', description: 'Open a .rbxl place in the engine (edit mode by default; playSolo=true starts the world with a local player). Bridge mode also accepts raw file content (base64, up to ~25MB decoded) or {game:"<slug>"} navigation.', inputSchema: obj({
    file: { type: 'string', description: 'Local .rbxl/.rbxlx/.xml path (headless backend)' },
    builtin: { type: 'string', description: 'Built-in map name under the build maps dir, e.g. "crossroads"' },
    contentBase64: { type: 'string', description: 'Whole .rbxl file, base64-encoded (headless and bridge backends)' },
    filename: { type: 'string', description: 'Label for contentBase64 opens' },
    game: { type: 'string', description: 'Bridge mode: Banland game slug/key to navigate this tab to (Studio route)' },
    playSolo: { type: 'boolean', description: 'Load in play-solo mode (world running) instead of edit mode' },
  }) },
  { name: 'studio_reload', description: 'Reload the current document in place (bridge: re-applies the Studio doc in the browser tab, restarting Play Solo if active; headless: reloads the loaded bytes in the same mode). Use after edits made elsewhere (e.g. a publish) so the open Studio shows current content.', inputSchema: obj({}) },
  { name: 'camera_set', description: 'Aim the 2008 camera: set CoordinateFrame from position (default: current) toward lookAt or a target instance path. Works in Studio edit and Play Solo.', inputSchema: obj({
    position: { type: 'array', items: { type: 'number' }, description: '[x,y,z]; default keeps the current camera position' },
    lookAt: { type: 'array', items: { type: 'number' }, description: '[x,y,z] point to look at' },
    targetPath: { type: 'string', description: 'Instance path whose Position to look at (alternative to lookAt)' },
  }) },
  { name: 'place_save', description: 'Save the current document to a local .rbxl file.', inputSchema: obj({
    out: { type: 'string', description: 'Output file path' },
  }, ['out']) },
  { name: 'place_save_upload', description: 'Publish the current document to banland.dev: replaces an existing own upload in place when game is given (same slug/link), otherwise creates a new upload with title.', inputSchema: obj({
    uid: { type: 'string', description: 'Owner uid (16 hex); defaults to BANLAND_UID env' },
    game: { type: 'string', description: 'Existing upload file path, e.g. games/uploads/<uid>/<slug>.rbxl (replace mode)' },
    title: { type: 'string', description: 'Title for a new upload' },
    base: { type: 'string', description: 'Site base URL (default BANLAND_BASE env or http://127.0.0.1:8795)' },
  }) },
  { name: 'place_summary', description: 'Counts and top-level children of the loaded document.', inputSchema: obj({}) },
  { name: 'tree_list', description: 'List instances under a path (Explorer tree).', inputSchema: obj({
    path: pathProp,
    depth: { type: 'integer', description: 'Levels below path (default 2, max 12)' },
    maxNodes: { type: 'integer', description: 'Cap on returned nodes (default 1000)' },
  }) },
  { name: 'instance_get', description: 'One instance by path with its reflected properties.', inputSchema: obj({ path: pathProp }, ['path']) },
  { name: 'instance_set', description: 'Set one property by path (waypoint recorded by the engine). CFrame in edit mode goes through Lua; Position (Vector3) works via props.', inputSchema: obj({
    path: pathProp, prop: { type: 'string' }, value: valueProp,
  }, ['path', 'prop', 'value']) },
  { name: 'instance_create', description: 'Create an instance of a class under a parent path (selection-based insert, like Studio Insert > Object). Optional initial props (Position/Size arrays etc.).', inputSchema: obj({
    parentPath: pathProp, className: { type: 'string' }, name: { type: 'string' },
    props: { type: 'object', additionalProperties: true },
  }, ['parentPath', 'className']) },
  { name: 'instance_delete', description: 'Delete an instance by path (Parent=nil, like Studio Delete).', inputSchema: obj({ path: pathProp }, ['path']) },
  { name: 'batch_create', description: 'Create many instances in one round trip (map building). Each item: {parentPath, className, name?, props?} like instance_create.', inputSchema: obj({
    items: { type: 'array', items: { type: 'object', additionalProperties: true }, description: 'Up to ~500 items' },
  }, ['items']) },
  { name: 'instance_find', description: 'Find instances by class and/or name substring (generalizes script_find).', inputSchema: obj({
    cls: { type: 'string', description: 'Exact class name, e.g. Part, Script, SpawnLocation' },
    nameQuery: { type: 'string', description: 'Case-insensitive substring of the instance name' },
    underPath: pathProp,
  }) },
  { name: 'script_find', description: 'List Script/LocalScript instances (optionally name-filtered) with source lengths.', inputSchema: obj({
    query: { type: 'string', description: 'Substring filter on the instance name' },
  }) },
  { name: 'script_read', description: 'Read a Script/LocalScript Source by path.', inputSchema: obj({ path: pathProp }, ['path']) },
  { name: 'script_write', description: 'Replace a Script/LocalScript Source by path (verified by readback).', inputSchema: obj({
    path: pathProp, source: { type: 'string' },
  }, ['path', 'source']) },
  { name: 'history_info', description: 'Undo/redo captions from ChangeHistory.', inputSchema: obj({}) },
  { name: 'history_undo', description: 'Undo one ChangeHistory step.', inputSchema: obj({}) },
  { name: 'history_redo', description: 'Redo one ChangeHistory step.', inputSchema: obj({}) },
  { name: 'lua_exec', description: 'Run Lua statements in the DataModel and return captured prints. Gated: set BANLAND_MCP_ALLOW_EXEC=0 to disable.', inputSchema: obj({
    code: { type: 'string' }, stepSeconds: { type: 'number', description: 'Seconds to step after exec (default 0.2)' },
  }, ['code']) },
  { name: 'lua_query', description: 'Evaluate a Lua expression and return tostring() of it (prints nothing itself).', inputSchema: obj({
    expr: { type: 'string' }, stepSeconds: { type: 'number' },
  }, ['expr']) },
  { name: 'get_output', description: 'Captured engine/Lua output lines since a marker index (errors flagged).', inputSchema: obj({
    since: { type: 'integer', description: 'Start line index (default 0); response carries next index' },
    limit: { type: 'integer', description: 'Max lines (default 500)' },
  }) },
  { name: 'verb', description: 'Run a 2008 Studio verb by name (Run, Stop, SelectAll, Delete, ...).', inputSchema: obj({
    name: { type: 'string' }, doIt: { type: 'boolean', description: 'Default true; false only queries enabled/checked state' },
  }, ['name']) },
  { name: 'play_start', description: 'Restart the loaded place in play-solo mode (compat rewrites applied, world running, local player spawned).', inputSchema: obj({}) },
  { name: 'play_stop', description: 'Reload the place back into edit mode (play edits are discarded; save first if needed).', inputSchema: obj({}) },
  { name: 'play_step', description: 'Advance the simulation by stepping the engine at fixed 1/30s.', inputSchema: obj({
    seconds: { type: 'number', description: 'Seconds to simulate (max 60 per call)' },
  }, ['seconds']) },
  { name: 'play_key', description: 'Send a keyboard key down/up to the game (SDL codes; "KeyW", "Space", "ArrowUp", single letters, ...).', inputSchema: obj({
    key: { type: 'string' }, down: { type: 'boolean' },
  }, ['key', 'down']) },
  { name: 'play_assert_torso_moved', description: 'Measure local-player Torso displacement over simulated seconds (optionally holding a key). Returns before/after/distance.', inputSchema: obj({
    seconds: { type: 'number' }, key: { type: 'string', description: 'Optional key to hold during the step' },
    minStuds: { type: 'number', description: 'Reported for convenience; the caller judges' },
  }, ['seconds']) },
  { name: 'studio_screenshot', description: 'Screenshot of a Banland page (default /studio). Works in Studio edit mode and in Play Solo. Returns an image.', inputSchema: obj({
    path: { type: 'string', description: 'Site path, e.g. /studio/ragdoll_simulator or /solo/ragdoll_simulator (headless backend loads it in a browser; bridge backend captures the open tab)' },
    waitMs: { type: 'integer', description: 'Settle time after load (default 4000 headless / 800 bridge)' },
  }) },
  { name: 'screenshot', description: 'Alias of studio_screenshot: capture the current view — works in Studio edit mode and in Play Solo.', inputSchema: obj({
    path: { type: 'string', description: 'Headless backend only: page path to open first' },
    waitMs: { type: 'integer' },
  }) },
  { name: 'screenshot_at', description: 'Move the camera to a preset (position/lookAt/targetPath, same semantics as camera_set) then capture a screenshot in one call. Works in Studio and Play Solo. Headless: opens path (default /studio) in a real browser first; bridge: uses the open tab.', inputSchema: obj({
    position: { type: 'array', items: { type: 'number' }, description: '[x,y,z] camera position' },
    lookAt: { type: 'array', items: { type: 'number' }, description: '[x,y,z] point to look at' },
    targetPath: { type: 'string', description: 'Instance path to look at (alternative to lookAt)' },
    path: { type: 'string', description: 'Headless only: page path to open, e.g. /studio/ragdoll_simulator or /solo/ragdoll_simulator' },
    waitMs: { type: 'integer', description: 'Settle time (default 4000 headless / 800 bridge)' },
  }) },
  { name: 'input_mouse', description: 'Send a mouse event to the game canvas (Play Solo clicks, right-drag look). Coordinates are canvas-relative CSS pixels; omit x/y for canvas centre.', inputSchema: obj({
    action: { type: 'string', enum: ['down', 'up', 'move', 'delta', 'wheel'], description: 'down/up = button press/release' },
    button: { type: 'integer', description: '1 = left, 2 = right (default 1)' },
    x: { type: 'number' }, y: { type: 'number' },
    dx: { type: 'number', description: 'For move/delta (default 0)' },
    dy: { type: 'number' },
  }, ['action']) },
  { name: 'wait_until', description: 'Poll a Lua expression (stepping/sleeping between checks) until it returns "true" or the timeout elapses. Returns {satisfied, value, waitedSeconds}.', inputSchema: obj({
    expr: { type: 'string', description: 'Lua expression; satisfied iff tostring(result) === "true"' },
    timeoutSeconds: { type: 'number', description: 'Default 10, max 120' },
  }, ['expr']) },
];

module.exports = { TOOLS };
