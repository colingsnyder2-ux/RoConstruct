// Script compatibility for places saved by newer clients: prelude + source rewrites + class remaps + CDATA conversion.
// Shared by index.html (window.RCCompat) and mp_server.cjs (require). No dependencies.
(function (root, factory) {
  if (typeof module === 'object' && module.exports) module.exports = factory(); else root.RCCompat = factory();
})(typeof self !== 'undefined' ? self : this, function () {
  // Places saved by later Studios wrap script Source in <![CDATA[...]]>. The 2008 TextXmlParser (0058cc80 readTag,
  // readText + decodeString) has no CDATA support (no "CDATA" string in the exe): the section is read as a tag, which
  // fails with "tag expected" or silently garbles the script. Rewrite each section as the entity-escaped text the 2008
  // writer (encodedWrite 0058e4a0) would have produced; decodeString restores the exact bytes. Byte-level, no re-encoding.
  // Script compatibility for places saved by newer clients (revival-style source patching, applied at load).
  // Each Source gets a one-line prelude glued onto line 1 (line numbers unchanged) that supplies later globals,
  // and calls to members the 2008 engine lacks are rewritten to prelude helpers or their 2008 names.
  // The text is still XML-escaped here, so the prelude avoids < > & and quotes.
  const SCRIPT_PRELUDE = 'local Workspace,Game=Workspace or workspace,Game or game;' +
    'local Wait,Spawn,Delay,ypcall,elapsedTime=Wait or wait,Spawn or spawn,Delay or delay,ypcall or pcall,elapsedTime or time;' +
    'pcall(function() CFrame.Angles=CFrame.Angles or CFrame.fromEulerAnglesXYZ;Color3.fromRGB=Color3.fromRGB or function(r,g,b) return Color3.new(r/255,g/255,b/255) end end);' +
    'local function __isa(o,c) if o==nil then return false end local n=o.className if n==c or c==[[Instance]] then return true end ' +
    'local P={Part=1,Seat=1,SpawnLocation=1,TrussPart=1,WedgePart=1,VehicleSeat=1,SkateboardPlatform=1,CornerWedgePart=1,FlagStand=1,Platform=1} ' +
    'local B={BasePart=P,FormFactorPart=P,BaseScript={Script=1,LocalScript=1},LuaSourceContainer={Script=1,LocalScript=1},' +
    'ValueBase={IntValue=1,StringValue=1,NumberValue=1,BoolValue=1,ObjectValue=1,Vector3Value=1,CFrameValue=1,BrickColorValue=1,Color3Value=1},' +
    'DataModelMesh={SpecialMesh=1,BlockMesh=1,CylinderMesh=1},FileMesh={SpecialMesh=1},BackpackItem={Tool=1,HopperBin=1},' +
    'PVInstance={Part=1,Seat=1,SpawnLocation=1,TrussPart=1,WedgePart=1,Model=1,Workspace=1},Model={Model=1,Workspace=1}} ' +
    'return B[c]~=nil and B[c][n]~=nil end;' +
    'local function __wfc(o,n,t) local c=o:FindFirstChild(n) local s=tick() while c==nil and not (t and t~=0 and math.floor((tick()-s)/t)~=0) do wait() c=o:FindFirstChild(n) end return c end;' +
    'local function __pac(pl,f) local d={} for _,p in ipairs(pl:GetPlayers()) do d[p]=1 spawn(function() f(p) end) end ' +
    'return pl.PlayerAdded:connect(function(p) if d[p] then d[p]=nil return end return f(p) end) end;' +
    'local function __cac(o) for _,c in pairs(o:GetChildren()) do c:Remove() end end;' +
    // Later events (RemoteEvent/RemoteFunction/BindableEvent/BindableFunction, loaded as Models): one process, so a registry shared through _G
    // keeps each object's signals and invoke handlers; handlers run in their own threads like the later engine's.
    'local __E=_G.__rbxE if not __E then __E={} _G.__rbxE=__E end ' +
    'local function __ev(o) local r=__E[o] if not r then r={} __E[o]=r end return r end ' +
    'local function __evs(o,k) local r=__ev(o) local s=r[k] if not s then local l={} s={l=l} ' +
    'function s.connect(_,f) local c={} l[c]=f return {disconnect=function() l[c]=nil end,Disconnect=function() l[c]=nil end} end s.Connect=s.connect ' +
    'function s.wait(self) local a local c=self:connect(function(...) a=a or {n=select([[#]],...),...} end) while not a do wait() end c.disconnect() return unpack(a,1,a.n) end s.Wait=s.wait r[k]=s end return s end ' +
    'local function __fire(s,...) local a={n=select([[#]],...),...} for _,f in pairs(s.l) do spawn(function() f(unpack(a,1,a.n)) end) end end ' +
    'local function __tl(_,...) return ... end ' +
    'local function __evm(o,k,...) local r=__ev(o) local P=game.Players.LocalPlayer ' +
    'if k==[[FireServer]] then __fire(__evs(o,[[OnServerEvent]]),P,...) elseif k==[[FireClient]] then __fire(__evs(o,[[OnClientEvent]]),__tl(...)) ' +
    'elseif k==[[FireAllClients]] then __fire(__evs(o,[[OnClientEvent]]),...) elseif k==[[Fire]] then __fire(__evs(o,[[Event]]),...) ' +
    'elseif k==[[InvokeServer]] then local f=r.OnServerInvoke if f then return f(P,...) end elseif k==[[InvokeClient]] then local f=r.OnClientInvoke if f then return f(__tl(...)) end ' +
    'elseif k==[[Invoke]] then local f=r.OnInvoke if f then return f(...) end end end;' +
    // Humanoid:MoveTo(pos[,part]) (later) -> the 2008 WalkToPoint/WalkToPart properties; Model:MoveTo(pos) is unchanged.
    // Model:MoveTo is also restricted for 2008 scripts: shift every part so the centre of the parts' bounding box lands on the point (ground/overlap avoidance of the later MoveTo is not reproduced).
    'local function __mvm(o,p) if pcall(function() o:MoveTo(p) end) then return end local lo,hi ' +
    'local function w(x) for _,c in ipairs(x:GetChildren()) do if __isa(c,[[BasePart]]) then local q=c.Position lo=lo and Vector3.new(math.min(lo.x,q.x),math.min(lo.y,q.y),math.min(lo.z,q.z)) or q hi=hi and Vector3.new(math.max(hi.x,q.x),math.max(hi.y,q.y),math.max(hi.z,q.z)) or q end w(c) end end w(o) ' +
    'if not lo then return end local d=p-(lo+hi)*0.5 local function m(x) for _,c in ipairs(x:GetChildren()) do if __isa(c,[[BasePart]]) then c.CFrame=c.CFrame+d end m(c) end end m(o) end;' +
    'local function __mvto(o,p,part) if o.className==[[Humanoid]] then if part then o.WalkToPart=part end o.WalkToPoint=p else __mvm(o,p) end end;' +
    // Player.CharacterAdded (later) -> the 2008 Changed event on the Character property; :wait() returns the current character, else waits for the next one.
    'local function __ca(p,f) local last=p.Character if last then spawn(function() f(last) end) end return p.Changed:connect(function(k) local c=p.Character if k==[[Character]] and c and c~=last then last=c f(c) end end) end;' +
    'local function __caw(p) local c=p.Character local r=__ev(p) if c and r.lc~=c then r.lc=c return c end repeat wait() c=p.Character until c and r.lc~=c r.lc=c return c end;' +
    'local function __rp(o,k,d) local ok,v=pcall(function() return o[k] end) if ok then return v end return d end;' +
    // Part:GetMass (later) -> volume (the pre-material 2008 density is 1); a Model sums its parts.
    'local function __mass(o) local m=0 if __isa(o,[[BasePart]]) then local z=o.Size m=z.x*z.y*z.z end for _,c in ipairs(o:GetChildren()) do m=m+__mass(c) end return m end;' +
    'local function __ffcc(o,c) for _,x in ipairs(o:GetChildren()) do if __isa(x,c) then return x end end end;' +
    // BadgeService (later): the 2008 engine has none. Awards go to _G.rcAwardBadge, which only the game server's startup
    // script defines (serverLua), so solo play and clients record nothing. UserHasBadge only knows this session's awards.
    'local __bs=_G.rcBadges if not __bs then local got={} __bs={IsDisabled=function() return false end,IsLegal=function() return true end,' +
    'UserHasBadge=function(_,u,b) return got[tostring(u)..[[:]]..tostring(b)]==true end,' +
    'AwardBadge=function(_,u,b) local f=_G.rcAwardBadge if not (f and f(u,b)) then return false end got[tostring(u)..[[:]]..tostring(b)]=true return true end} _G.rcBadges=__bs end ' +
    'local __nop;local function __debris(o,t) delay(t or 10,function() pcall(function() o:Remove() end) end) end;';
  const OBJ = String.raw`(?<![\w.:])([A-Za-z_]\w*(?:\.[A-Za-z_]\w*|\[[^\]\n]*\]|\((?:[^()\n]|\([^()\n]*\))*\)|:[A-Za-z_]\w*\((?:[^()\n]|\([^()\n]*\))*\))*)`;   // a.b[c]:M(x).d
  const PROP_DEFAULTS = {WalkSpeed: '16', JumpPower: '50', HipHeight: '0', FogEnd: '100000', FogStart: '0', Pitch: '1', PlaybackSpeed: '1', TimePosition: '0', Playing: 'false', FieldOfView: '70', ClockTime: '14', MaxSpeed: '0', Throttle: '0', Steer: '0', MaxDistance: '10000', Gravity: '196.2'};
  // Later Instance:WaitForChild / waitForChild(name[,timeout]) -> prelude __wfc: call form, string-call form ('x' / "x"), the
  // x.WaitForChild(obj,name) dot-call, and chains (a:WaitForChild'x':WaitForChild'y'; applied 3 times so the inner call is rewritten first).
  const STR = String.raw`('[^'\n]*'|"[^"\n]*"|&quot;(?:(?!&quot;)[^\n])*&quot;)`;
  const WFC_RULES = [
    [new RegExp(OBJ + String.raw`\s*:\s*[Ww]aitForChild\s*\(`, 'g'), '__wfc($1,'],
    [new RegExp(OBJ + String.raw`\s*:\s*[Ww]aitForChild\s*` + STR, 'g'), '__wfc($1,$2)'],
    [new RegExp(OBJ + String.raw`\.WaitForChild\s*\(`, 'g'), '__wfc('],
  ];
  const SCRIPT_RULES = [
    [/\b[Gg]ame\s*(?:\.\s*BadgeService\b|:\s*(?:[Gg]et[Ss]ervice|service)\s*(?:\(\s*)?(?:"|&quot;|'|&apos;)BadgeService(?:"|&quot;|'|&apos;)(?:\s*\))?)/g, '__bs'],
    [/\b[Gg]ame\s*\.\s*(?:PlaceId|placeId|CreatorId|creatorId|PlaceVersion|GameId|JobId)\b/g, '0'],
    [/\b[Gg]ame\s*(?:\.\s*Debris|:\s*(?:[Gg]et[Ss]ervice|service)\s*\(\s*(?:"|&quot;|')Debris(?:"|&quot;|')\s*\))\s*:\s*AddItem\s*\(/g, '__debris('],
    // Players.PlayerAdded:connect(f): later servers run scripts before the player joins; here the solo Player already exists, so f also runs for existing players (once).
    [new RegExp(OBJ + String.raw`\.PlayerAdded\s*:\s*[Cc]onnect\s*\(`, 'g'), '__pac($1,'],
    [new RegExp(OBJ + String.raw`\s*:\s*IsA\s*\(`, 'g'), '__isa($1,'],
    [new RegExp(OBJ + String.raw`\s*:\s*IsA\s*` + STR, 'g'), '__isa($1,$2)'],   // x:IsA'Part' string-call form
    [new RegExp(OBJ + String.raw`\s*:\s*ClearAllChildren\s*\(\s*\)`, 'g'), '__cac($1)'],
    // Properties 2008 lacks: writes become no-ops (the value is still evaluated), common reads return the later default,
    // and the later capitalised spellings of 2008 properties map back (MaxForce -> maxForce).
    [new RegExp(OBJ + String.raw`\s*\.(?:WalkSpeed|JumpPower|HipHeight|AutoRotate|PlatformStand|BreakJointsOnDeath|DisplayDistanceType|NameOcclusion|HealthDisplayDistance|NameDisplayDistance|Material|Pitch|PlaybackSpeed|TimePosition|Playing|MaxDistance|RollOffMode|EmitterSize|FogEnd|FogStart|FogColor|OutdoorAmbient|GlobalShadows|ClockTime|Shadows|FieldOfView|CameraMode|CameraMaxZoomDistance|CameraMinZoomDistance|CharacterAutoLoads|CanLoadCharacterAppearance|ResetOnSpawn|RiseVelocity|Heat|SecondaryColor|Opacity|SparkleColor|LocalTransparencyModifier|DestroyJointRadiusPercent|ExplosionType|TargetFilter|MouseIconEnabled|MouseBehavior|CastShadow|Massless|CanTouch|CanQuery|CustomPhysicalProperties|CollisionGroup|MaxSpeed|TurnSpeed|Throttle|Steer|Torque|Range|Faces|Axes|Gravity)\s*=(?!=)`, 'g'), '__nop ='],
    [new RegExp(OBJ + String.raw`\.(WalkSpeed|JumpPower|HipHeight|FogEnd|FogStart|Pitch|PlaybackSpeed|TimePosition|Playing|FieldOfView|ClockTime|MaxSpeed|Throttle|Steer|MaxDistance|Gravity)\b(?!\s*\()`, 'g'), (m, o, k) => '__rp(' + o + ',[[' + k + ']],' + PROP_DEFAULTS[k] + ')'],
    [/\.MaxForce\b/g, '.maxForce'], [/\.MaxTorque\b/g, '.maxTorque'], [/\.AngularVelocity\b/g, '.angularvelocity'],
    [/\bEnum\.(?:Material|Font|FontSize|TextXAlignment|TextYAlignment|ExplosionType|CameraMode|HumanoidStateType|EasingStyle|EasingDirection|KeyCode|UserInputType|SizeConstraint|ScaleType|SortOrder|FillDirection|HorizontalAlignment|VerticalAlignment|ZIndexBehavior|RollOffMode|PoseEasingStyle|PoseEasingDirection)\.[A-Za-z_]\w*/g, 'nil'],   // later enums 2008 lacks
    [new RegExp(OBJ + String.raw`\s*\.\s*CharacterAdded\s*:\s*[Cc]onnect\s*\(`, 'g'), '__ca($1,'],
    [new RegExp(OBJ + String.raw`\s*\.\s*CharacterAdded\s*:\s*[Ww]ait\s*\(\s*\)`, 'g'), '__caw($1)'],
    // Later event API -> prelude registry (see __evm/__evs): obj:FireServer(...) etc., obj.OnServerEvent:connect(f), obj.OnServerInvoke = f.
    [new RegExp(OBJ + String.raw`\s*:\s*(FireServer|FireClient|FireAllClients|InvokeServer|InvokeClient|Fire|Invoke)\s*\(\s*\)`, 'g'), '__evm($1,[[$2]])'],
    [new RegExp(OBJ + String.raw`\s*:\s*(FireServer|FireClient|FireAllClients|InvokeServer|InvokeClient|Fire|Invoke)\s*\(`, 'g'), '__evm($1,[[$2]],'],
    [new RegExp(OBJ + String.raw`\s*\.\s*(OnServerEvent|OnClientEvent|Event)\s*:`, 'g'), '__evs($1,[[$2]]):'],
    [new RegExp(OBJ + String.raw`\s*\.\s*(OnServerInvoke|OnClientInvoke|OnInvoke)\s*=(?!=)`, 'g'), '__ev($1).$2 ='],
    [/\bInstance\s*\.\s*new\s*\(\s*("|'|&quot;)(?:Folder|Configuration|RemoteEvent|RemoteFunction|BindableEvent|BindableFunction)\1/g, 'Instance.new($1Model$1'],   // classes 2008 scripts cannot create
    [/:\s*Connect\s*\(/g, ':connect('], [/:\s*Disconnect\s*\(/g, ':disconnect('], [/:\s*Wait\s*\(/g, ':wait('],   // later capitalised signal API; 2008 only has connect/disconnect/wait
    [new RegExp(OBJ + String.raw`\s*:\s*[Gg]et[Mm]ass\s*\(\s*\)`, 'g'), '__mass($1)'],
    [new RegExp(OBJ + String.raw`\s*:\s*FindFirstChild(?:OfClass|WhichIsA)\s*\(`, 'g'), '__ffcc($1,'],   // later FindFirstChildOfClass / WhichIsA
    [new RegExp(OBJ + String.raw`\s*:\s*MoveTo\s*\(`, 'g'), '__mvto($1,'],   // Humanoid:MoveTo is not scriptable in 2008 (security context); use WalkToPoint
    [new RegExp(OBJ + String.raw`\s*\.\s*[Ff]ormFactor\s*=(?!=)\s*(?:(?:"|'|&quot;)Custom(?:"|'|&quot;)|3\b|Enum\s*\.\s*FormFactor\s*\.\s*Custom\b)`, 'g'), '__nop = 0'],   // FormFactor Custom (3) does not exist in 2008; sizes are free-form there anyway
    [/:\s*[Dd]estroy\s*\(\s*\)/g, ':Remove()'],
    [/\b[Gg]ame\s*(?:\.\s*(?:ReplicatedStorage|ServerStorage|ReplicatedFirst)\b|:\s*(?:[Gg]et[Ss]ervice|service)\s*\(\s*(?:"|&quot;|')(?:ReplicatedStorage|ServerStorage|ReplicatedFirst)(?:"|&quot;|')\s*\))/g, 'game.Lighting'],
    [/\b[Gg]ame\s*(?:\.\s*ServerScriptService\b|:\s*(?:[Gg]et[Ss]ervice|service)\s*\(\s*(?:"|&quot;|')ServerScriptService(?:"|&quot;|')\s*\))/g, 'game.Workspace'],
    [/\.ClassName\b/g, '.className'],
    [/\.Archivable\b/g, '.archivable'],
  ];
  // Classes newer places use that 2008 lacks: the loader drops unknown Items with their children, so remap each to its
  // nearest 2008 class (wedges keep their look through a Wedge SpecialMesh child, MeshType 2 = WEDGE_MESH).
  // Storage services merge into Lighting (the 2008-era storage spot); script references are rewritten to match.
  const MESH = (t) => '<Item class="SpecialMesh"><Properties><token name="MeshType">' + t + '</token></Properties></Item>';
  const CLASS_RULES = [
    [/<Item class="(?:WedgePart)"( referent="[^"]*")?>([\s\S]*?<\/Properties>)/g, '<Item class="Part"$1>$2' + MESH(2)],
    [/<Item class="(?:TrussPart|CornerWedgePart|UnionOperation|MeshPart|Platform|SkateboardPlatform|PartOperation|NegateOperation)"/g, '<Item class="Part"'],
    [/<Item class="VehicleSeat"/g, '<Item class="Seat"'],
    [/<Item class="(?:Folder|Configuration|RemoteEvent|RemoteFunction|BindableEvent|BindableFunction)"/g, '<Item class="Model"'],   // events live in the prelude registry keyed by the Model
    [/<Item class="Motor6D"/g, '<Item class="Motor"'],
    [/<Item class="ManualWeld"/g, '<Item class="Weld"'],
    [/<Item class="BlockMesh"( referent="[^"]*")?>\s*<Properties>/g, '<Item class="SpecialMesh"$1><Properties><token name="MeshType">6</token>'],
    [/<Item class="FileMesh"( referent="[^"]*")?>\s*<Properties>/g, '<Item class="SpecialMesh"$1><Properties><token name="MeshType">5</token>'],
    [/<Item class="(?:ReplicatedStorage|ServerStorage|ReplicatedFirst)"( referent="[^"]*")?>(\s*<Properties>[\s\S]*?)<string name="Name">\w+<\/string>/g, '<Item class="Lighting"$1>$2'],
    [/<Item class="ServerScriptService"( referent="[^"]*")?>(\s*<Properties>[\s\S]*?)<string name="Name">\w+<\/string>/g, '<Item class="Workspace"$1>$2'],
  ];
  // A `while true do` loop whose body never waits/yields never gives control back: scripts run synchronously inside the wasm
  // load/step, so one such loop (a 'Debris' lag-remover pasted 36x into a place) freezes the tab forever. Give each such loop a
  // one-step yield. Block-aware (function/if/do/repeat .. end/until), skips comments and strings; loops that wait are untouched.
  const YIELD_RE = /\b(?:wait|Wait|yield|Yield|sleep)\b/;
  const LOOP_TOK = /--\[(=*)\[[\s\S]*?\]\1\]|--[^\n]*|\[(=*)\[[\s\S]*?\]\2\]|"(?:\.|[^"\\n])*"|'(?:\.|[^'\\n])*'|\b(?:while\s+(?:true|1)\s+do|function|if|do|repeat|end|until)\b/g;
  function yieldLoops(src) {
    if (!/\bwhile\s+(?:true|1)\s+do\b/.test(src)) return src;
    const toks = [...src.matchAll(LOOP_TOK)].filter((m) => m[0][0] !== '-' && m[0][0] !== '[' && m[0][0] !== '"' && m[0][0] !== "'");
    const ins = [];
    for (let i = 0; i < toks.length; i++) {
      if (!/^while/.test(toks[i][0])) continue;
      const start = toks[i].index + toks[i][0].length;
      let depth = 1, j = i + 1;
      for (; j < toks.length && depth; j++) { const t = toks[j][0]; depth += /^(?:function|if|do|repeat|while)/.test(t) ? 1 : /^(?:end|until)$/.test(t) ? -1 : 0; }
      const end = depth ? src.length : toks[j - 1].index;
      if (!YIELD_RE.test(src.slice(start, end))) ins.push(start);
    }
    for (let k = ins.length - 1; k >= 0; k--) src = src.slice(0, ins[k]) + ' wait()' + src.slice(ins[k]);
    return src;
  }
  // One Source text -> patched Source (shared by place XML scripts and linked scripts/N.lua).
  function compatLua(src) {
    // The 2008 ContentId classifier does not recognize rbxassetid://. Rewrite
    // the scheme even when a script appends the numeric ID at runtime.
    src = src.replace(/rbxassetid:\/\//gi, 'rbxasset://../../../shareddata/assets/');
    src = yieldLoops(src);
    for (let k = 0; k < 3; k++) for (const [re, to] of WFC_RULES) src = src.replace(re, to);
    for (const [re, to] of SCRIPT_RULES) src = src.replace(re, to);
    return SCRIPT_PRELUDE + (/^[ \t]*--/.test(src) ? '\n' : '') + src;   // a leading comment would swallow the glued prelude
  }
  function compatScripts(u8) {
    let text = new TextDecoder('utf-8').decode(u8);
    text = text.replace(/rbxassetid:\/\//gi, 'rbxasset://../../../shareddata/assets/');
    for (const [re, to] of CLASS_RULES) text = text.replace(re, to);
    let n = 0;
    const out = text.replace(/(<(ProtectedString|string) name="[Ss]ource">)([\s\S]*?)(<\/\2>)/g, (m, a, tag, src, b) => {
      if (src.startsWith(SCRIPT_PRELUDE)) return m;   // already patched (a Studio document saved from the engine)
      src = yieldLoops(src);
      for (let k = 0; k < 3; k++) for (const [re, to] of WFC_RULES) src = src.replace(re, to);
      for (const [re, to] of SCRIPT_RULES) src = src.replace(re, to);
      n++; return a + SCRIPT_PRELUDE + src + b;
    });
    console.log(`[compat] patched ${n} scripts`);
    return new TextEncoder().encode(out);
  }
  function cdataToText(u8) {
    const open = [60, 33, 91, 67, 68, 65, 84, 65, 91];   // <![CDATA[
    const at = (i, pat) => pat.every((b, k) => u8[i + k] === b);
    let i = u8.indexOf(60), last = 0; const out = [];
    while (i !== -1) {
      if (at(i, open)) {
        let j = i + 9;
        while (j < u8.length && !(u8[j] === 93 && u8[j + 1] === 93 && u8[j + 2] === 62)) j++;
        out.push(u8.subarray(last, i));
        const esc = [];
        for (let k = i + 9; k < j; k++) { const c = u8[k]; if (c === 38) esc.push(38, 97, 109, 112, 59); else if (c === 60) esc.push(38, 108, 116, 59); else if (c === 62) esc.push(38, 103, 116, 59); else esc.push(c); }
        out.push(Uint8Array.from(esc));
        last = Math.min(j + 3, u8.length);
        i = u8.indexOf(60, last);
      } else i = u8.indexOf(60, i + 1);
    }
    if (!out.length) return u8;
    out.push(u8.subarray(last));
    const r = new Uint8Array(out.reduce((n, a) => n + a.length, 0));
    for (let o = 0, k = 0; k < out.length; o += out[k].length, k++) r.set(out[k], o);
    return r;
  }


  // The 2008 game-server startup script, shared by mp_server.cjs (Node) and host_worker.js (a browser tab hosting a game),
  // so both servers run exactly the same Lua: start NetworkServer on port, give every joining Player a character, run the world.
  // edit: Team Create (no characters, RunService stays stopped); jointless: anchor loose parts (JOINT_RE found no joint items).
  // badgeNonce (mp_server.cjs only): defines _G.rcAwardBadge, which reports '[rcbadge] <nonce> <peer port> <badge id>'.
  // Place scripts may not call Replicator:GetPlayer (security context), so this startup script's own ChildAdded handler
  // notes each player's peer port. userIds are client-chosen: two players with the awarded userId get nothing.
  function badgeLua(nonce) {
    return "do local say = print local sent, ports = {}, {} game:GetService('Players').ChildAdded:connect(function(p) for i = 1, 40 do " +
      "for _, r in ipairs(game:GetService('NetworkServer'):GetChildren()) do local ok, x = pcall(function() return r:GetPlayer() end) " +
      "if ok and x == p then ports[p] = string.match(tostring(r.Name), ':(%d+)$') return end end wait(0.25) end end) " +
      "_G.rcAwardBadge = function(userId, badgeId) userId = tonumber(userId) badgeId = tonumber(badgeId) if not userId or not badgeId then return false end " +
      "local port, hits = nil, 0 for _, p in ipairs(game:GetService('Players'):GetChildren()) do if p.userId == userId then port = ports[p] hits = hits + 1 end end " +
      "if hits ~= 1 or not port then return false end local k = port .. ':' .. badgeId if not sent[k] then sent[k] = true say('[rcbadge] " + nonce + " ' .. port .. ' ' .. string.format('%.0f', badgeId)) end return true end end\n";
  }
  const BADGE_RE = /\[rcbadge\] ([0-9a-f]{32}) (\d{1,5}) (\d{1,20})$/;
  function serverLua(port, edit, jointless, badgeNonce) {
    return (
    // Class descriptors register when a class is first built here (no static initializers in the browser build), and a
    // peer's dictionary entry (ID_DICTIONARIES) only resolves for descriptors this process already has.
    `for _, n in ipairs({'Backpack','Timer','Hat','Tool','HopperBin','Humanoid','Part','Model','Camera','Sound','Script','LocalScript','StringValue','IntValue','BoolValue','NumberValue','ObjectValue','Decal','Texture','SpecialMesh','BlockMesh','CylinderMesh','Fire','Smoke','Sparkles','Seat','SpawnLocation','Weld','Motor','Hint','Message','Team','BodyGyro','BodyPosition','BodyVelocity','BodyForce','Shirt','Pants','Explosion','ForceField','Flag','FlagStand','Platform','Skateboard','Handle','Snap','Glue','VehicleSeat','Folder','Rotate','RotateP','RotateV','VelocityMotor','SkateboardPlatform','SkateboardController','Dialog','DialogChoice','Status','IntConstrainedValue','DoubleConstrainedValue','CustomEvent','CustomEventReceiver','CFrameValue','Vector3Value','BrickColorValue','RayValue','Color3Value','Hopper','Backpack','CharacterMesh','FileMesh','SelectionBox','SelectionSphere','Selector','SurfaceSelection','ArcHandles','Handles','Pose','Light','PointLight','SpotLight','Camera','Compass','LocalScript','Accoutrement','ClickDetector','RocketPropulsion','BodyAngularVelocity','BodyThrust','Fire','PartPairLasso','Sky','Cheat','ModuleScript'}) do pcall(function() local o = Instance.new(n) local c = o.Name end) end\n` +
    // Public-host hardening (compat, Lua level; the engine units stay native): Lua 5.1 runs __gc only on userdata, which scripts can
    // only create with newproxy, so newproxy is removed; precompiled chunks (first byte ESC) are refused by loadstring/load.
    "_G.newproxy = false local ls = loadstring _G.loadstring = function(s, n) if type(s) == 'string' and s:sub(1, 1) == string.char(27) then return nil, 'bytecode is not allowed' end return ls(s, n) end _G.load = function(f, n) local t = {} for piece in f do t[#t + 1] = piece end return _G.loadstring(table.concat(t), n) end\n" +
    (jointless ? "pcall(function() local function a(o) for _, c in ipairs(o:GetChildren()) do local k = c.className if k == 'Part' or k == 'Seat' or k == 'SpawnLocation' then c.Anchored = true end if k ~= 'Tool' and k ~= 'HopperBin' and not c:FindFirstChild('Humanoid') then a(c) end end end a(game.Workspace) end)\n" : '') +
    (badgeNonce && !edit ? badgeLua(badgeNonce) : '') +
    `game:GetService('NetworkServer'):Start(${port})\n` + (edit ? '' :
    // Novetus script2008M.lua CSServer PlayerAdded loop: load the character, then respawn 5 s after it dies or is removed.
    // SpawnerService::SpawnPlayer drops every player at the pad's exact centre; two characters dropped on the same point
    // interpenetrate and the physics throws one out of the world (it dies, then respawns on the pad, again on top of the
    // other). Each spawn is therefore offset by a few studs on the pad (MoveTo) so characters never start overlapping.
    "local function bodyColors(p) local a = p.CharacterAppearance:match('bodycolors/([%d%-]+)%.rbxm') if a then print('[rcbc] ' .. a) end end\n" +
    "local function spawn(p) bodyColors(p) p:LoadCharacter() local c = p.Character local t = c and c:FindFirstChild('Torso') if t then local a, r = math.random() * 6.2832, 4 + math.random() * 4 c:MoveTo(t.Position + Vector3.new(math.cos(a) * r, 0, math.sin(a) * r)) end end\n" +
    "game:GetService('Players').ChildAdded:connect(function(p) wait(0.5) spawn(p) while p.Parent do wait(0.5) local c = p.Character if c and ((c:FindFirstChild('Humanoid') and c.Humanoid.Health <= 0) or c.Parent == nil) then wait(5) if p.Parent then spawn(p) end end end end)\n" +
    "game:GetService('RunService'):Run()\n"));
  }
  // Join.ashx put Asset/BodyColors.ashx?userId=N in Player.CharacterAppearance; loadCharacterAppearance 00495380 parents the BodyColors
  // item to the character like a shirt or hat. spec names the six BrickColor numbers (head, left arm, right arm, torso, left leg, right
  // leg); this is the document BodyColors.ashx returned, written by the server when serverLua prints '[rcbc] <spec>'.
  const BODYCOLORS_RE = /\[rcbc\] (\d{1,4}(?:-\d{1,4}){5})$/;
  function bodyColorsRbxm(spec) {
    const c = spec.split('-').map(Number), n = ['HeadColor', 'LeftArmColor', 'RightArmColor', 'TorsoColor', 'LeftLegColor', 'RightLegColor'];
    return '<roblox version="4">\n<Item class="BodyColors" referent="RBX0">\n<Properties>\n' +
      n.map((k, i) => `<int name="${k}">${c[i]}</int>\n`).join('') + '<string name="Name">Body Colors</string>\n</Properties>\n</Item>\n</roblox>\n';
  }

  const JOINT_RE = /class="(Snap|Weld|Glue|Motor|Motor6D|Rotate|RotateP|RotateV|VelocityMotor|ManualWeld|ManualGlue)"/;
  // Modern constraint joints (post-2016 places): the 2008 engine cannot use them, so their loose parts must be anchored instead. Old XML places with no joint items at all (e.g. Crossroads) rely on surface joints from Workspace:MakeJoints and must NOT be anchored.
  const MODERN_JOINT_RE = /class="(WeldConstraint|HingeConstraint|SpringConstraint|RopeConstraint|PrismaticConstraint|RevoluteConstraint|RigidConstraint)"/;
  return { SCRIPT_PRELUDE, WFC_RULES, SCRIPT_RULES, CLASS_RULES, compatLua, compatScripts, cdataToText, JOINT_RE, MODERN_JOINT_RE, serverLua, BADGE_RE, bodyColorsRbxm, BODYCOLORS_RE };
});
