"""Behaviour-parity pilot: same Lua + place on original and rebuilt exe, diff markers.

    python work/donorfree-route/parity_demo.py [scene ...]     (default: reflection physics semantics)

Each report is a delay()-spawned thread calling error('tag|value'); log line is
`Error:   Doc script:N: tag|value`. Writes parity-demo/report.json + summary.md.
Add a scene: append to SCENES (name, lua, timeout_s). Scenes run serially, orig then ours.
"""
import json, re, subprocess, sys, time
from pathlib import Path
from walk_test import crash_window

H = Path(__file__).resolve().parent
ROOT = H.parents[1]
LOGDIR = Path.home() / 'AppData' / 'Local' / 'Roblox' / 'logs'
ORIG = H / 'run' / 'RobloxOrig.exe'
OURS = ROOT / 'out/one-build/run/dev-datafix-20261205-playsolo9.exe'
PLACE = ROOT / 'out/one-build/extracted-zip-maps/map-2006e-bulding-room__map.rbxl'
OUT = H / 'parity-demo'

PRE = r"""
local n = 0
local function R(t, tag, s)
  delay(t, function() error(tag .. '|' .. tostring(s):gsub('[\r\n]+', ' ')) end)
end
local function N(v) if type(v) == 'number' then return math.floor(v * 100 + 0.5) / 100 end return v end
local function V(v)
  if type(v) == 'number' then return tostring(N(v)) end
  local s = tostring(v)
  s = s:gsub('function: %x+', 'function: ADDR'):gsub('table: %x+', 'table: ADDR'):gsub('userdata: %x+', 'userdata: ADDR')
  return (s:gsub('%-?%d+%.?%d*e?[%+%-]?%d*', function(x) return tostring(N(tonumber(x) or x)) end))
end
game:GetService('RunService'):Run()
"""
END = "R(%s, 'ZZ_END', 'done')\n"

REFLECT = PRE + r"""
local classes = {'Part','Model','Humanoid','Script','Sound','Decal','SpawnLocation','BodyGyro'}
local props = {'Name','className','Archivable','Parent','Size','Position','CFrame','Anchored','CanCollide','Transparency',
 'Reflectance','BrickColor','Locked','Velocity','RotVelocity','Elasticity','Friction','TopSurface','BottomSurface',
 'LeftSurface','FrontSurface','Shape','formFactor','Health','MaxHealth','WalkSpeed','Jump','Sit','Disabled','SoundId',
 'Volume','Pitch','Looped','Playing','Texture','Face','Neutral','Duration','TeamColor','AllowTeamChangeOnTouch',
 'MaxTorque','P','D','cframe','Source','PrimaryPart','Torso','FloorMaterial','Controller','Material'}
table.sort(props)
for i, c in ipairs(classes) do
  local o = Instance.new(c)
  local t = {}
  for _, p in ipairs(props) do
    local ok, v = pcall(function() return o[p] end)
    t[#t + 1] = p .. '=' .. (ok and V(v) or ('ERR:' .. V(v)))
  end
  R(0.2 * i, 'refl.' .. c, o.className .. ' :: ' .. table.concat(t, '; '))
end
""" + END % '3'

PHYS = PRE + r"""
for i = 1, 5 do
  local p = Instance.new('Part')
  p.Size = Vector3.new(2, 2, 2)
  p.Anchored = false
  p.Position = Vector3.new(i * 6, 10 + i * 10, 0)
  p.Parent = workspace
  delay(4 + 0.1 * i, function()
    error('phys.part' .. i .. '|pos=' .. V(p.Position) .. ' vel=' .. V(p.Velocity) .. ' rot=' .. V(p.RotVelocity))
  end)
end
""" + END % '5'

SEM = PRE + r"""
local k = 0
local function Rn(tag, s) k = k + 1; R(1.5 + 0.1 * k, tag, s) end
local a, b = wait()
Rn('sem.wait', type(a) .. ',' .. type(b) .. ',' .. tostring(a ~= nil and a > 0) .. ',' .. tostring(b ~= nil and b > 0))
local a2, b2 = wait(0.1)
Rn('sem.wait01', type(a2) .. ',' .. type(b2))
local o = {}
Rn('sem.spawntype', type(spawn) .. ',' .. type(Spawn) .. ',' .. type(Delay) .. ',' .. type(delay))
delay(0, function() o[#o + 1] = 'delay0' end)
o[#o + 1] = 'main'
delay(1, function() Rn('sem.order', table.concat(o, ',')) end)
local m, p = Instance.new('Model'), Instance.new('Part')
p.Parent = m
local c = p:Clone()
local r = {}
r[#r + 1] = 'kids=' .. #m:GetChildren()
r[#r + 1] = 'find=' .. tostring(m:FindFirstChild('Part') == p)
r[#r + 1] = 'findNone=' .. tostring(m:FindFirstChild('x'))
r[#r + 1] = 'cloneParent=' .. tostring(c.Parent) .. ' cloneClass=' .. c.className .. ' same=' .. tostring(c == p)
p:Remove()
r[#r + 1] = 'afterRemoveParent=' .. tostring(p.Parent) .. ' kids=' .. #m:GetChildren()
r[#r + 1] = 'mParent=' .. tostring(m.Parent)
Rn('sem.hier', table.concat(r, '; '))
local e = {}
for _, f in ipairs({function() return Enum.Material end, function() return Enum.Material.Plastic end,
  function() return Enum.NormalId.Top end, function() return Enum.SurfaceType.Smooth end, function() return Enum.PartType end,
  function() return Vector3.new(1, 2, 3) end, function() return BrickColor.new('Bright red') end,
  function() return CFrame.new(1, 2, 3) end, function() return Color3.new(1, 0.5, 0) end, function() return workspace end,
  function() return Instance.new('Part') end}) do
  local ok, v = pcall(f); e[#e + 1] = tostring(ok) .. ':' .. V(v)
end
Rn('sem.tostring', table.concat(e, '; '))
local cases = {
  badcast = function() Instance.new('Humanoid'):MoveTo(Vector3.new(), workspace) end,
  errstr = function() error('boom') end,
  errstr0 = function() error('boom', 0) end,
  errtable = function() error({}) end,
  nilindex = function() local x = nil; x.y = 1 end,
  badclass = function() Instance.new('NoSuchClass') end,
  badmember = function() return workspace.NoSuchMember end,
  badassign = function() Instance.new('Part').Size = 5 end,
  badname = function() Instance.new('Part').Name = 5 end,
  readonly = function() Instance.new('Part').className = 'x' end,
  badcall = function() workspace:NoSuchMethod() end,
  badarith = function() return {} + 1 end,
}
local names = {}
for nm in pairs(cases) do names[#names + 1] = nm end
table.sort(names)
for _, nm in ipairs(names) do
  local ok, msg = pcall(cases[nm])
  Rn('sem.err.' .. nm, tostring(ok) .. ':' .. tostring(msg))
end
""" + END % '5'

SCENES = {'reflection': (REFLECT, 25), 'physics': (PHYS, 30), 'semantics': (SEM, 30)}


def run(exe, lua, timeout, tries=2):
    for i in range(tries):  # launches are flaky (slow start/stall): retry until ZZ_END
        got, crashed, secs = run1(exe, lua, timeout)
        if 'ZZ_END' in got:
            break
    return got, crashed, secs


def run1(exe, lua, timeout):
    before = set(LOGDIR.glob('log_*.txt'))
    t0 = time.time()
    proc = subprocess.Popen([str(exe), str(PLACE), '-script', lua], cwd=str(exe.parent),
                            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    got, crashed = {}, False
    while time.time() - t0 < timeout:
        time.sleep(0.5)
        for pth in set(LOGDIR.glob('log_*.txt')) - before:
            for l in pth.read_text(errors='replace').splitlines():
                m = re.search(r'Doc script:\d+: (\S+?)\|(.*)$', l)
                if m:
                    got[m.group(1)] = m.group(2).strip()
                elif 'Error:' in l and 'Doc script:' in l:
                    got['UNTAGGED'] = l.split('Doc script:')[1].strip()
        if 'ZZ_END' in got:
            break
        if proc.poll() is not None or crash_window(proc.pid):
            crashed = True
            break
    proc.kill()
    time.sleep(0.5)
    return got, crashed, round(time.time() - t0, 1)


def main():
    names = sys.argv[1:] or list(SCENES)
    OUT.mkdir(exist_ok=True)
    rep = {}
    for n in names:
        lua, to = SCENES[n]
        o, oc, ot = run(ORIG, lua, to)
        u, uc, ut = run(OURS, lua, to)
        tags = sorted(set(o) | set(u))
        diffs = {}
        for t in tags:
            if o.get(t) != u.get(t):
                diffs[t] = {'orig': o.get(t), 'ours': u.get(t)}
        # fine-grained for ';'-joined reports: list differing fields
        for t, d in diffs.items():
            if d['orig'] and d['ours'] and '; ' in d['orig']:
                of, uf = d['orig'].split('; '), d['ours'].split('; ')
                d['fields'] = [{'orig': a, 'ours': b} for a, b in zip(of, uf) if a != b]
        rep[n] = {'tags': len(tags), 'diff_tags': len(diffs), 'orig_crashed': oc, 'ours_crashed': uc,
                  'secs': {'orig': ot, 'ours': ut}, 'orig': o, 'ours': u, 'diffs': diffs}
        print(n, 'tags', len(tags), 'diffs', len(diffs), 'secs', ot, ut, 'crash', oc, uc)
    (OUT / 'report.json').write_text(json.dumps(rep, indent=1))
    md = ['# Parity demo (orig vs ours)\n']
    for n, r in rep.items():
        md.append('## %s: %d/%d tags differ (orig crash=%s ours crash=%s, %ss+%ss)\n' % (
            n, r['diff_tags'], r['tags'], r['orig_crashed'], r['ours_crashed'], r['secs']['orig'], r['secs']['ours']))
        for t, d in r['diffs'].items():
            if d.get('fields'):
                for f in d['fields'][:40]:
                    md.append('- %s: orig `%s` | ours `%s`' % (t, f['orig'], f['ours']))
            else:
                md.append('- %s: orig `%s` | ours `%s`' % (t, d['orig'], d['ours']))
        md.append('')
    (OUT / 'summary.md').write_text('\n'.join(md))


if __name__ == '__main__':
    main()
