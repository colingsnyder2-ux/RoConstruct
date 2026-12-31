"""Render-parity scene set. Each scene = Lua body + camera; the SAME Lua string runs in the original 2008 client
and in the wasm client (Workspace is cleared first, Shadow/Bevels forced On, camera pinned every frame).
Only properties that exist in 2008 are used (Lighting: TimeOfDay, GeographicLatitude, ShadowColor, Brightness,
ColorShift_Top/Bottom, Ambient; the 2008 client has no fog / OutdoorAmbient)."""

HEAD = """
local R = settings().Rendering R.Shadow = Enum.Shadow.On R.Bevels = Enum.Bevels.On
local W = game.Workspace
for _, c in ipairs(W:GetChildren()) do if c.className ~= 'Camera' then c:Remove() end end
local L = game.Lighting
local function C3(r, g, b) return Color3.new(r, g, b) end
local function P(x, y, z, sx, sy, sz, col, kind)
  local p = Instance.new(kind or 'Part') p.Size = Vector3.new(sx, sy, sz) p.Position = Vector3.new(x, y, z)
  p.Anchored = true p.BrickColor = BrickColor.new(col or 194) p.Parent = W return p
end
local function GROUND(col) return P(0, -0.5, 0, 80, 1, 80, col or 194) end
"""

HELPERS = """
local R = settings().Rendering R.Shadow = Enum.Shadow.On R.Bevels = Enum.Bevels.On
local W = game.Workspace
local L = game.Lighting
local function C3(r, g, b) return Color3.new(r, g, b) end
local function CLEAR() for _, c in ipairs(W:GetChildren()) do if c.className ~= 'Camera' then c:Remove() end end end
local function P(x, y, z, sx, sy, sz, col, kind)
  local p = Instance.new(kind or 'Part') p.Size = Vector3.new(sx, sy, sz) p.Position = Vector3.new(x, y, z)
  p.Anchored = true p.BrickColor = BrickColor.new(col or 194) p.Parent = W return p
end
local function GROUND(col) return P(0, -0.5, 0, 80, 1, 80, col or 194) end
"""

def pin(eye, focus):
    e = ', '.join(map(str, eye)); f = ', '.join(map(str, focus))
    return (f"local cam = W.CurrentCamera cam.CameraType = Enum.CameraType.Fixed "
            f"while true do cam.CoordinateFrame = CFrame.new(Vector3.new({e}), Vector3.new({f})) "
            f"cam.Focus = CFrame.new(Vector3.new({f})) wait() end")

def lua(body, eye, focus):
    return ' '.join((HEAD + body + '\n' + pin(eye, focus)).split())

SCENES = {}
def scene(name, eye, focus, body): SCENES[name] = dict(name=name, eye=eye, focus=focus, lua=lua(body, eye, focus), group='blank', body=' '.join(('CLEAR() ' + body).split()))

IDS = [1, 5, 9, 11, 18, 21, 23, 24, 26, 28, 37, 45, 102, 104, 105, 106, 119, 194, 199, 217]
scene('basic', (14, 10, 16), (0, 2, 0), """
GROUND() P(0, 2, 0, 4, 4, 4, 21) P(6, 1.5, 2, 3, 3, 3, 23) P(-6, 1, 3, 2, 2, 2, 24)
""")
scene('colors', (0, 14, 26), (0, 1.5, 0), "GROUND(199) for i, id in ipairs({%s}) do P(-19 + ((i - 1) %% 10) * 4, 1.5, (i > 10) and 4 or -4, 3, 3, 3, id) end" % ','.join(map(str, IDS)))
scene('shapes', (10, 10, 22), (0, 2, 0), """
GROUND(26)
P(-9, 2, 0, 4, 4, 4, 21)
local b = P(-3, 2, 0, 4, 4, 4, 23) b.Shape = Enum.PartType.Ball
local c = P(3, 2, 0, 4, 4, 4, 24) c.Shape = Enum.PartType.Cylinder
local w = P(9, 2, 0, 4, 4, 4, 37) local m = Instance.new('SpecialMesh') m.MeshType = Enum.MeshType.Wedge m.Parent = w
local h = P(15, 2, 0, 4, 4, 4, 104) local hm = Instance.new('SpecialMesh') hm.MeshType = Enum.MeshType.Head hm.Parent = h
local t = P(-15, 2, 0, 4, 4, 4, 105) local tm = Instance.new('SpecialMesh') tm.MeshType = Enum.MeshType.Torso tm.Parent = t
""")
scene('surfaces', (7, 7, 11), (0, 2, 0), """
GROUND()
local s = {Enum.SurfaceType.Studs, Enum.SurfaceType.Inlet, Enum.SurfaceType.Smooth, Enum.SurfaceType.Weld, Enum.SurfaceType.Glue}
for i = 1, 5 do local p = P(-10 + (i - 1) * 4, 2, 0, 3, 3, 3, 194) p.TopSurface = s[i] p.FrontSurface = s[i] p.RightSurface = s[i] end
""")
scene('transparency', (0, 8, 20), (0, 2, 0), """
GROUND(1)
P(0, 3, -4, 30, 6, 1, 21)
for i, t in ipairs({0, 0.25, 0.5, 0.75}) do local p = P(-9 + (i - 1) * 6, 2, 0, 4, 4, 4, 23) p.Transparency = t end
for i, r in ipairs({0.25, 0.5, 1}) do local p = P(-9 + (i - 1) * 6, 2, 7, 4, 4, 4, 24) p.Reflectance = r end
""")
scene('bevel_close', (6, 4.5, 8), (0, 1.5, 0), """
GROUND(194)
P(0, 1, 0, 6, 2, 6, 21) P(0, 3.5, 0, 2, 3, 2, 23) P(-7, 0.5, 0, 6, 1, 3, 24)
""")
scene('shadow_noon', (22, 14, 26), (0, 4, 0), """
L.TimeOfDay = '14:00:00' GROUND(194) P(0, 4, 0, 4, 8, 4, 21) P(8, 2, -3, 4, 4, 4, 23) P(-8, 1, 5, 6, 2, 6, 24)
""")
scene('shadow_low', (22, 12, 26), (0, 3, 0), """
L.TimeOfDay = '17:30:00' GROUND(194) P(0, 4, 0, 4, 8, 4, 21) P(8, 2, -3, 4, 4, 4, 23) P(-8, 1, 5, 6, 2, 6, 24)
""")
_obj = "GROUND(194) P(0, 4, 0, 4, 8, 4, 21) P(8, 2, -3, 4, 4, 4, 23) P(-8, 1, 5, 6, 2, 6, 24)"
for tag, tod in (('0000', '00:00:00'), ('0600', '06:00:00'), ('1000', '10:00:00'), ('1800', '18:00:00')):
    scene('tod_' + tag, (22, 12, 26), (0, 3, 0), f"L.TimeOfDay = '{tod}' " + _obj)
scene('lat_60', (22, 12, 26), (0, 3, 0), "L.GeographicLatitude = 60 L.TimeOfDay = '12:00:00' " + _obj)
scene('amb_dark', (22, 12, 26), (0, 3, 0), "L.Ambient = C3(0.1, 0.1, 0.1) " + _obj)
scene('amb_bright', (22, 12, 26), (0, 3, 0), "L.Ambient = C3(0.8, 0.8, 0.8) " + _obj)
scene('amb_color', (22, 12, 26), (0, 3, 0), "L.Ambient = C3(0.6, 0.2, 0.2) " + _obj)
scene('bright_low', (22, 12, 26), (0, 3, 0), "L.Brightness = 0.2 " + _obj)
scene('bright_high', (22, 12, 26), (0, 3, 0), "L.Brightness = 1.8 " + _obj)
scene('shadowcolor', (22, 12, 26), (0, 3, 0), "L.ShadowColor = C3(0.9, 0.5, 0.5) L.TimeOfDay = '14:00:00' " + _obj)
scene('shift_top', (22, 12, 26), (0, 3, 0), "L.ColorShift_Top = C3(0.9, 0.4, 0.1) " + _obj)
scene('shift_bottom', (22, 12, 26), (0, 3, 0), "L.ColorShift_Bottom = C3(0.1, 0.4, 0.9) " + _obj)
scene('sky_up', (0, 3, 20), (0, 40, 0), "GROUND(194) P(0, 4, 0, 4, 8, 4, 21)")
scene('sky_horizon', (0, 6, 30), (0, 12, 0), "GROUND(1) P(0, 4, 0, 4, 8, 4, 21)")
scene('stack', (26, 16, 30), (0, 6, 0), """
GROUND(37)
for x = -3, 3 do for z = -3, 3 do for y = 0, 2 do if (x + z + y) % 2 == 0 then P(x * 3.2, 1 + y * 2.2, z * 3.2, 3, 2, 3, IDS_[(x * 7 + z * 3 + y * 5) % 8 + 1]) end end end end
""".replace('IDS_', '({21, 23, 24, 106, 119, 104, 217, 199})'))
scene('thin_overlap', (8, 7, 10), (0, 1, 0), """
GROUND(194) P(0, 0.3, 0, 8, 0.6, 8, 21) P(0, 0.35, 0, 8, 0.6, 8, 23) P(3, 0.5, 0, 0.4, 1, 10, 24)
""")
# Real maps: Workspace is NOT cleared; `map` = file under stable-build/maps, mesh asset ids staged for the original (see orig_capture).
import re as _re, pathlib as _pl
_MAPDIR = _pl.Path(__file__).resolve().parents[4] / 'work/wasm-client/stable-build/maps'
def mapscene(name, file, off=(25, 20, 40), spawn=None):
    t = (_MAPDIR / file).read_text('latin1')
    if spawn is None:
        m = _re.search(r'class="SpawnLocation".{0,1500}?<CoordinateFrame name="CFrame">\s*<X>([-\d.e]+)</X>\s*<Y>([-\d.e]+)</Y>\s*<Z>([-\d.e]+)</Z>', t, _re.S)
        spawn = tuple(float(v) for v in m.groups())
    eye = tuple(round(spawn[k] + off[k], 2) for k in range(3))
    body = "local R = settings().Rendering R.Shadow = Enum.Shadow.On R.Bevels = Enum.Bevels.On local W = game.Workspace"
    SCENES[name] = dict(name=name, map=file, eye=eye, focus=spawn, lua=lua(body, eye, spawn))
mapscene('map_teapots', '2007l-dodge-the-teapots-of-doom.rbxl')

# Isolation scenes: ground only, different colours / view angles
for _n, _c in (('grey', 194), ('red', 21), ('white', 1), ('black', 26), ('green', 37)):
    scene('gnd_' + _n, (14, 10, 16), (0, 0, 0), f"GROUND({_c})")
scene('gnd_top', (0, 30, 0.01), (0, 0, 0), "GROUND(194)")
scene('gnd_low', (0, 2, 30), (0, 0, 0), "GROUND(194)")

# ---- Everything place (rc_all): decals, textures, decal on mesh, mesh + mesh texture, special meshes, colours, materials ----
_PL = _pl.Path(__file__).resolve().parents[4] / 'work/render-parity/places'
_CF = '<CoordinateFrame name="CFrame"><X>%s</X><Y>%s</Y><Z>%s</Z><R00>1</R00><R01>0</R01><R02>0</R02><R10>0</R10><R11>1</R11><R12>0</R12><R20>0</R20><R21>0</R21><R22>1</R22></CoordinateFrame>'
_n = [0]
def _ref():
    _n[0] += 1; return 'RBX%d' % _n[0]
def _part(name, pos, size, col=194, kids='', transp=0, refl=0, top=0, shape=1):
    return (f'<Item class="Part" referent="{_ref()}"><Properties><bool name="Anchored">true</bool><int name="BrickColor">{col}</int>' + _CF % pos +
            f'<token name="FormFactor">1</token><string name="Name">{name}</string><float name="Transparency">{transp}</float><float name="Reflectance">{refl}</float>'
            f'<token name="TopSurface">{top}</token><token name="shape">{shape}</token><Vector3 name="size"><X>{size[0]}</X><Y>{size[1]}</Y><Z>{size[2]}</Z></Vector3></Properties>{kids}</Item>')
def _decal(face, tex, cls='Decal', extra=''):
    return (f'<Item class="{cls}" referent="{_ref()}"><Properties><token name="Face">{face}</token><string name="Name">D</string>'
            f'<Content name="Texture"><url>{tex}</url></Content>{extra}</Properties></Item>')
def _mesh(mtype, url=None, scale=(1, 1, 1), tex=None):
    u = f'<Content name="MeshId"><url>{url}</url></Content>' if url else '<Content name="MeshId"><null></null></Content>'
    t = f'<Content name="TextureId"><url>{tex}</url></Content>' if tex else '<Content name="TextureId"><null></null></Content>'
    return (f'<Item class="SpecialMesh" referent="{_ref()}"><Properties>{u}<token name="MeshType">{mtype}</token><string name="Name">Mesh</string>'
            f'<Vector3 name="Scale"><X>{scale[0]}</X><Y>{scale[1]}</Y><Z>{scale[2]}</Z></Vector3>{t}<Vector3 name="VertexColor"><X>1</X><Y>1</Y><Z>1</Z></Vector3></Properties></Item>')
def _all_place(meshurl):
    _n[0] = 0
    FACE, SPAWN = 'rbxasset://textures/face.png', 'rbxasset://textures/SpawnLocation.png'
    p = [_part('Ground', (0, -0.5, 0), (90, 1, 60), 194)]
    # back row: decals on faces, Texture tiling, tower
    p.append(_part('DecalFront', (-16, 3, -6), (5, 5, 5), 21, _decal(5, FACE) + _decal(1, SPAWN)))
    p.append(_part('DecalSides', (-8, 3, -6), (5, 5, 5), 23, _decal(0, FACE) + _decal(3, FACE) + _decal(5, SPAWN)))
    p.append(_part('Textured', (0, 3, -6), (5, 5, 5), 24, _decal(5, SPAWN, 'Texture', '<float name="StudsPerTileU">2</float><float name="StudsPerTileV">2</float>') + _decal(1, FACE, 'Texture', '<float name="StudsPerTileU">5</float><float name="StudsPerTileV">5</float>')))
    p.append(_part('Tower', (10, 6, -8), (3, 12, 3), 1))
    p.append(_part('Trans', (16, 3, -6), (5, 5, 5), 23, transp=0.5))
    # middle row: special meshes
    for k, (mt, col) in enumerate(((3, 21), (4, 23), (2, 24), (1, 37), (6, 104))):
        p.append(_part('M%d' % mt, (-16 + k * 8, 2.5, 4), (4, 4, 4), col, _mesh(mt)))
    # front row: teapots (mesh scale 0.1: ~12 wide); plain, decal-on-mesh, mesh texture, reflective
    p.append(_part('Teapot', (-14, 3, 14), (4, 4, 4), 21, _mesh(5, meshurl, (0.1, 0.1, 0.1))))
    p.append(_part('TeapotDecal', (0, 3, 14), (4, 4, 4), 1, _mesh(5, meshurl, (0.1, 0.1, 0.1)) + _decal(5, FACE) + _decal(1, SPAWN)))
    p.append(_part('TeapotTex', (14, 3, 14), (4, 4, 4), 1, _mesh(5, meshurl, (0.1, 0.1, 0.1), SPAWN)))
    p.append(_part('Refl', (28, 2, 14), (4, 4, 4), 194, refl=0.6))
    p.append(_part('Inlet', (28, 2, 4), (4, 4, 4), 119, top=4))
    return '<roblox version="4"><Item class="Workspace" referent="RBX0"><Properties><string name="Name">Workspace</string></Properties>' + ''.join(p) + '</Item></roblox>'
def _write_places():
    _PL.mkdir(parents=True, exist_ok=True)
    for tag, url in (('orig', 'rbxasset://fonts/rcmesh_1029523'), ('wasm', 'rbxasset://../../../shareddata/assets/1029523')):
        (_PL / f'rc_all_{tag}.rbxl').write_text(_all_place(url))
_write_places()
def ascene(name, body, eye=(8, 16, 46), focus=(6, 2, 6)):
    lb = "local R = settings().Rendering R.Shadow = Enum.Shadow.On R.Bevels = Enum.Bevels.On local W = game.Workspace local L = game.Lighting local function C3(r, g, b) return Color3.new(r, g, b) end pcall(function() for _, p in ipairs(game.Players:GetPlayers()) do if p.Character then p.Character:Remove() end end end) "
    SCENES[name] = dict(name=name, map='rc_all', eye=eye, focus=focus, lua=' '.join((lb + body + '\n' + pin(eye, focus)).split()), group='all', body=' '.join(body.split()))
ascene('all_default', '')
ascene('all_tod0600', "L.TimeOfDay = '06:00:00'")
ascene('all_tod1800', "L.TimeOfDay = '18:00:00'")
ascene('all_tod0000', "L.TimeOfDay = '00:00:00'")
ascene('all_amb_dark', 'L.Ambient = C3(0.1, 0.1, 0.1)')
ascene('all_amb_bright', 'L.Ambient = C3(0.8, 0.8, 0.8)')
ascene('all_bright_high', 'L.Brightness = 1.8')
ascene('all_shift', 'L.ColorShift_Top = C3(0.9, 0.4, 0.1) L.ColorShift_Bottom = C3(0.1, 0.4, 0.9)')
ascene('all_shadowcolor', "L.ShadowColor = C3(0.9, 0.5, 0.5)")
ascene('all_front_teapots', '', (0, 5, 34), (0, 3, 14))

# ---- Lighting property sweep on the everything place (defaults: Ambient 127, Brightness 1, ColorShift 0, ShadowColor 178,178,183, Lat 41.7) ----
def _c(r, g, b): return 'C3(%s, %s, %s)' % (r / 255, g / 255, b / 255)
for _v in (0, 64, 200, 255): ascene(f'lt_amb_{_v}', f'L.Ambient = {_c(_v, _v, _v)}')
ascene('lt_amb_red', f'L.Ambient = {_c(255, 60, 60)}'); ascene('lt_amb_blue', f'L.Ambient = {_c(60, 60, 255)}')
for _v in (0, 0.5, 2, 3): ascene(f'lt_bri_{str(_v).replace(".", "p")}', f'L.Brightness = {_v}')
for _k, _col in (('red', (255, 0, 0)), ('green', (0, 255, 0)), ('blue', (0, 0, 255)), ('white', (255, 255, 255))):
    ascene(f'lt_top_{_k}', f'L.ColorShift_Top = {_c(*_col)}'); ascene(f'lt_bot_{_k}', f'L.ColorShift_Bottom = {_c(*_col)}')
for _k, _col in (('black', (0, 0, 0)), ('white', (255, 255, 255)), ('red', (255, 0, 0)), ('dark', (60, 60, 70))):
    ascene(f'lt_shd_{_k}', f'L.ShadowColor = {_c(*_col)}')
for _v in (0, 23.5, 70, 90, -41.7): ascene(f'lt_lat_{str(_v).replace(".", "p").replace("-", "m")}', f"L.GeographicLatitude = {_v} L.TimeOfDay = '16:00:00'")
for _h in ('03:00:00', '05:30:00', '08:00:00', '12:00:00', '15:00:00', '17:00:00', '19:00:00', '21:00:00'): ascene('lt_tod_' + _h[:2] + _h[3:5], f"L.TimeOfDay = '{_h}'")
ascene('lt_combo_dusk', f"L.TimeOfDay = '18:30:00' L.Ambient = {_c(90, 70, 110)} L.ShadowColor = {_c(120, 100, 140)} L.ColorShift_Top = {_c(80, 40, 20)} L.Brightness = 0.8")
ascene('lt_combo_neon', f"L.TimeOfDay = '12:00:00' L.Ambient = {_c(0, 200, 120)} L.ColorShift_Bottom = {_c(200, 0, 120)} L.Brightness = 1.5")

def master(names, T=1.2, reset=('Ambient','Brightness','ColorShift_Top','ColorShift_Bottom','ShadowColor','GeographicLatitude','TimeOfDay')):
    """One Lua script that walks the scenes in a single live session (identical for both clients). Slot 0 = full-screen red sync marker."""
    sc = [SCENES[n] for n in names]
    out = [HELPERS, "pcall(function() for _, p in ipairs(game.Players:GetPlayers()) do if p.Character then p.Character:Remove() end end end)",
           "local D = {} for _, k in ipairs({%s}) do D[k] = L[k] end" % ','.join(repr(r) for r in reset),
           "local S = {}"]
    for x in sc:
        out.append("S[#S + 1] = {%s, %s, function() %s end}" % ('{%s}' % ','.join(map(str, x['eye'])), '{%s}' % ','.join(map(str, x['focus'])), x['body']))
    out.append(f"""
local cam = W.CurrentCamera cam.CameraType = Enum.CameraType.Fixed
local function AIM(e, f) cam.CoordinateFrame = CFrame.new(Vector3.new(e[1], e[2], e[3]), Vector3.new(f[1], f[2], f[3])) cam.Focus = CFrame.new(Vector3.new(f[1], f[2], f[3])) end
local mk = Instance.new('Part') mk.Anchored = true mk.Size = Vector3.new(400, 400, 4) mk.Position = Vector3.new(0, 100, 0) mk.BrickColor = BrickColor.new(21) mk.TopSurface = Enum.SurfaceType.Smooth mk.BottomSurface = Enum.SurfaceType.Smooth mk.Parent = W
local E, F = {{0, 100, 20}}, {{0, 100, 0}}
local t0, base = tick(), 4
local i = 0
while true do
  local slot = math.floor((tick() - t0 - base) / {T})
  if slot >= 0 and slot + 1 > i and i <= #S then
    if i == 0 then mk:Remove() end
    i = slot + 1 if i > #S then i = #S + 1 end
    local sc = S[i]
    if sc then for k, v in pairs(D) do L[k] = v end sc[3]() E, F = sc[1], sc[2] end
  end
  AIM(E, F) wait()
end""")
    return ' '.join('\n'.join(out).split())

_mk = "local mk = Instance.new('Part') mk.Anchored = true mk.Size = Vector3.new(400, 400, 4) mk.Position = Vector3.new(0, 100, 0) mk.BrickColor = BrickColor.new(21) mk.Parent = game.Workspace wait(3) mk:Remove() "
SCENES['dbg_mk'] = dict(SCENES['basic'], name='dbg_mk', lua=_mk + SCENES['basic']['lua'], group='dbg')

def masters(only=None, T=1.5):
    out = {}
    for g in ('blank', 'all'):
        names = [n for n, v in SCENES.items() if v.get('group') == g and (not only or n in only)]
        if names: out[g] = dict(names=names, T=T, lua=master(names, T), map='rc_all' if g == 'all' else None)
    return out

# ---- Face-brightness isolation: one white cube in the sky (no receiver => no shadow), three visible faces ----
for _n, _b in (('default', ''), ('amb0', 'L.Ambient = C3(0, 0, 0)'), ('bri0', 'L.Brightness = 0'), ('amb0bri0', 'L.Ambient = C3(0, 0, 0) L.Brightness = 0'),
               ('night', "L.TimeOfDay = '00:00:00'"), ('noon', "L.TimeOfDay = '12:00:00'"), ('csb', 'L.ColorShift_Bottom = C3(1, 0, 0) L.ColorShift_Top = C3(0, 0, 1)')):
    scene('face_' + _n, (11, 24, 11), (0, 20, 0), _b + " P(0, 20, 0, 6, 6, 6, 1)")

# ---- Does lit-ground brightness depend on the number of (distant) shadow casters? ----
for _k in (0, 1, 4, 16, 40):
    scene(f'cast_{_k}', (-10, 18, 14), (-10, 0, 0), "GROUND(194) for i = 1, %d do P(28 + (i %% 4) * 3, 1.5, -30 + math.floor(i / 4) * 3, 2, 3, 2, 21) end" % _k)

for _n, _b in (('shoff1', "settings().Rendering.Shadow = Enum.Shadow.Off"), ('shoff0', "settings().Rendering.Shadow = Enum.Shadow.Off")):
    scene('cast_' + _n, (-10, 18, 14), (-10, 0, 0), "GROUND(194) " + _b + (" P(28, 1.5, -30, 2, 3, 2, 21)" if _n.endswith('1') else ""))

scene('shoff_boxes', (-10, 18, 14), (-10, 0, 0), "GROUND(194) settings().Rendering.Shadow = Enum.Shadow.Off P(-14, 3, -6, 4, 6, 4, 21) P(-6, 2, -8, 3, 4, 3, 23)")
scene('shon_boxes', (-10, 18, 14), (-10, 0, 0), "GROUND(194) settings().Rendering.Shadow = Enum.Shadow.On P(-14, 3, -6, 4, 6, 4, 21) P(-6, 2, -8, 3, 4, 3, 23)")

_V = {'far': "P(28, 600, -30, 2, 3, 2, 21)", 'tiny': "P(28, 1.5, -30, 0.3, 0.3, 0.3, 21)", 'inv': "local q = P(28, 1.5, -30, 2, 3, 2, 21) q.Transparency = 1",
      'two': "P(28, 1.5, -30, 2, 3, 2, 21) P(31, 1.5, -30, 2, 3, 2, 21)", 'near': "P(-10, 1.5, 0, 2, 3, 2, 21)", 'flat': "P(28, 0.6, -30, 6, 0.2, 6, 21)"}
for _k, _b in _V.items():
    scene('cv_' + _k, (-10, 18, 14), (-10, 0, 0), "GROUND(194) " + _b)

for _k, _b in {'gbig': "P(0, -0.5, 0, 400, 1, 400, 194)", 'gthick': "P(0, -4, 0, 80, 8, 80, 194)", 'gtwo': "P(-20, -0.5, 0, 40, 1, 80, 194) P(20, -0.5, 0, 40, 1, 80, 194)",
               'gmsg': "GROUND(194) local m = Instance.new('Message') m.Text = 'x' m.Parent = game.Workspace", 'gmodel': "GROUND(194) local m = Instance.new('Model') m.Parent = game.Workspace",
               'gred': "P(0, -0.5, 0, 80, 1, 80, 21)", 'gsm': "P(0, -0.5, 0, 20, 1, 20, 194)"}.items():
    scene('gv_' + _k, (-10, 18, 14), (-10, 0, 0), _b)
