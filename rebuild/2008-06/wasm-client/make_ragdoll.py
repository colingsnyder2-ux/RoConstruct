"""Rebuild Ragdoll Simulator (games/uploads/8dfb10ae9bb10bd1/ragdoll-simulator-eb4114.rbxl)
into a HUGE classic 2008 Ragdoll Park (640x640 enclosed island) with 4 massive buy-to-unlock levels
and 3D Humanoid nametags on every portal & shop pad:
  - West:  L1 Mega Staircase (Free, 145 steps -> y=300)
  - North: L2 Giant Plinko (250 pts, 104x225 -> y=218)
  - South: L3 Ragdoll Mountain (600 pts, 12-tier alpine peak -> y=362)
  - East:  L5 The Giant Blender (1000 pts, 128-stud octagonal pit -> y=73)
  - Center: Plaza + Working Shop Pavilion (Plating 200, Jetpack 300, 2x Points 400) + 4 Portals"""
import json, math, random, re, xml.etree.ElementTree as ET
from pathlib import Path
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parents[3]
RBXL = ROOT / 'work/wasm-client/stable-build/games/uploads/8dfb10ae9bb10bd1/ragdoll-simulator-eb4114.rbxl'
BACKUP = Path(r'C:\Users\colin\.gemini\antigravity\brain\0de68140-04cc-4912-8cbe-faa45773aa0e\scratch\ragdoll_backup.rbxl')

# Classic 2008 BrickColors
C_GRASS = 28
C_GRASS2 = 37
C_STONE = 194
C_DARK = 199
C_BLACK = 26
C_WHITE = 1
C_RED = 21
C_BLUE = 23
C_YELLOW = 24
C_ORANGE = 106
C_GREEN = 37
C_CYAN = 45
C_PURPLE = 104
C_WOOD = 217
C_SAND = 5
C_GLASS = 11
C_ROCK = 199
C_ROCK2 = 194
C_PINE = 141
C_SNOW = 1

ref_i = 0
def nxt():
    global ref_i
    ref_i += 1
    return f'RBX{ref_i}'

def rot_y(deg):
    r = math.radians(deg)
    c, s = math.cos(r), math.sin(r)
    return (c, 0, s, 0, 1, 0, -s, 0, c)

def rot_x(deg):
    r = math.radians(deg)
    c, s = math.cos(r), math.sin(r)
    return (1, 0, 0, 0, c, -s, 0, s, c)

def rot_z(deg):
    r = math.radians(deg)
    c, s = math.cos(r), math.sin(r)
    return (c, -s, 0, s, c, 0, 0, 0, 1)

def part_xml(name, x, y, z, sx, sy, sz, color=C_STONE, anchored=True, can_collide=True,
             trans=0.0, top=3, bot=4, shape=1, rot=None, cls='Part', extra_props=''):
    if rot is None:
        rot = (1, 0, 0, 0, 1, 0, 0, 0, 1)
    r00, r01, r02, r10, r11, r12, r20, r21, r22 = rot
    return (
        f'<Item class="{cls}" referent="{nxt()}"><Properties>'
        f'<bool name="Anchored">{"true" if anchored else "false"}</bool>'
        f'<int name="BrickColor">{color}</int>'
        f'<bool name="CanCollide">{"true" if can_collide else "false"}</bool>'
        f'<CoordinateFrame name="CFrame">'
        f'<X>{x:.3f}</X><Y>{y:.3f}</Y><Z>{z:.3f}</Z>'
        f'<R00>{r00:.5f}</R00><R01>{r01:.5f}</R01><R02>{r02:.5f}</R02>'
        f'<R10>{r10:.5f}</R10><R11>{r11:.5f}</R11><R12>{r12:.5f}</R12>'
        f'<R20>{r20:.5f}</R20><R21>{r21:.5f}</R21><R22>{r22:.5f}</R22>'
        f'</CoordinateFrame>'
        f'<string name="Name">{escape(name)}</string>'
        f'<float name="Transparency">{trans:.2f}</float>'
        f'<Vector3 name="size"><X>{sx:.3f}</X><Y>{sy:.3f}</Y><Z>{sz:.3f}</Z></Vector3>'
        f'<token name="shape">{shape}</token>'
        f'<token name="TopSurface">{top}</token>'
        f'<token name="BottomSurface">{bot}</token>'
        f'<token name="LeftSurface">0</token><token name="RightSurface">0</token>'
        f'<token name="FrontSurface">0</token><token name="BackSurface">0</token>'
        f'{extra_props}'
        f'</Properties></Item>'
    )

def spawn_xml(name, x, y, z, team_color, neutral=False):
    ex = (
        f'<bool name="AllowTeamChangeOnTouch">false</bool>'
        f'<int name="Duration">0</int>'
        f'<bool name="Enabled">true</bool>'
        f'<bool name="Neutral">{"true" if neutral else "false"}</bool>'
        f'<int name="TeamColor">{team_color}</int>'
    )
    return part_xml(name, x, y, z, 10, 1, 10, color=team_color, top=0, extra_props=ex, cls='SpawnLocation')

def sign_model(label, x, y, z):
    # Classic 2008 floating nametag with NO green healthbar (MaxHealth=0, Health=0 + tiny opaque Head + Torso)
    return (
        f'<Item class="Model" referent="{nxt()}"><Properties>'
        f'<string name="Name">{escape(label)}</string></Properties>'
        + part_xml('Head', x, y, z, 0.2, 0.2, 0.2, C_WHITE, anchored=True, can_collide=False, trans=0.0, top=0)
        + part_xml('Torso', x, y - 0.3, z, 0.2, 0.2, 0.2, C_WHITE, anchored=True, can_collide=False, trans=1.0, top=0)
        + f'<Item class="Humanoid" referent="{nxt()}"><Properties>'
        f'<float name="Health">0</float><float name="MaxHealth">0</float>'
        f'<string name="Name">Humanoid</string></Properties></Item>'
        + '</Item>'
    )

def tree_parts(cx, cz, y0=0.0, scale=1.0, pine=False):
    out = []
    th = 9.0 * scale
    out.append(part_xml('Trunk', cx, y0 + th/2, cz, 2.2*scale, th, 2.2*scale, C_WOOD, top=0))
    if pine:
        for i, (w, h, dy) in enumerate([(11.0, 5.5, 1.5), (8.2, 5.5, 6.2), (5.2, 4.8, 10.8)]):
            out.append(part_xml(f'Pine{i}', cx, y0 + th + dy*scale, cz, w*scale, h*scale, w*scale, C_PINE, top=0))
        out.append(part_xml('PineSnow', cx, y0 + th + 14.0*scale, cz, 3.2*scale, 2.0*scale, 3.2*scale, C_SNOW, top=0))
    else:
        out.append(part_xml('Leaves1', cx, y0 + th + 2.5*scale, cz, 9.5*scale, 7.5*scale, 9.5*scale, C_GRASS, top=0, shape=0))
        out.append(part_xml('Leaves2', cx + 2*scale, y0 + th + 4.8*scale, cz - 1.5*scale, 6.0*scale, 5.5*scale, 6.0*scale, C_GRASS2, top=0, shape=0))
    return out

def lamp_parts(cx, cz, y0=0.0):
    return [
        part_xml('LampBase', cx, y0 + 0.6, cz, 2.0, 1.2, 2.0, C_DARK, top=0),
        part_xml('LampPole', cx, y0 + 7.2, cz, 0.8, 12.0, 0.8, C_BLACK, top=0),
        part_xml('LampTop', cx, y0 + 13.8, cz, 2.2, 1.8, 2.2, C_YELLOW, top=0),
    ]

def flower_parts(cx, cz, col, y0=0.0):
    return [
        part_xml('FStem', cx, y0 + 0.45, cz, 0.25, 0.9, 0.25, C_GRASS2, can_collide=False, top=0),
        part_xml('FCenter', cx, y0 + 0.95, cz, 0.45, 0.25, 0.45, C_YELLOW, can_collide=False, top=0),
        part_xml('FPetal1', cx, y0 + 0.9, cz, 1.1, 0.2, 0.4, col, can_collide=False, top=0),
        part_xml('FPetal2', cx, y0 + 0.9, cz, 0.4, 0.2, 1.1, col, can_collide=False, top=0),
    ]

def bush_parts(cx, cz, y0=0.0, sc=1.0):
    return [
        part_xml('Bush1', cx, y0 + 1.4*sc, cz, 4.2*sc, 3.0*sc, 4.2*sc, C_GRASS, top=0, shape=0),
        part_xml('Bush2', cx + 1.5*sc, y0 + 1.1*sc, cz + 0.8*sc, 3.0*sc, 2.4*sc, 3.0*sc, C_GRASS2, top=0, shape=0),
    ]

def picnic_parts(cx, cz, ucol, y0=0.0):
    return [
        part_xml('PicnicTop', cx, y0 + 2.6, cz, 7.0, 0.6, 4.2, C_WOOD, top=0),
        part_xml('PicnicLeg1', cx - 2.4, y0 + 1.3, cz, 0.6, 2.6, 3.8, C_WOOD, top=0),
        part_xml('PicnicLeg2', cx + 2.4, y0 + 1.3, cz, 0.6, 2.6, 3.8, C_WOOD, top=0),
        part_xml('PicnicSeat1', cx, y0 + 1.4, cz - 3.2, 7.0, 0.5, 1.6, C_WOOD, top=0),
        part_xml('PicnicSeat2', cx, y0 + 1.4, cz + 3.2, 7.0, 0.5, 1.6, C_WOOD, top=0),
        part_xml('UmbPole', cx, y0 + 5.6, cz, 0.4, 6.0, 0.4, C_WHITE, top=0),
        part_xml('UmbCanopy', cx, y0 + 8.7, cz, 8.2, 0.6, 8.2, ucol, top=0),
    ]

def portal_arch(name, label, x, y, z, color, yaw=0):
    r = rot_y(yaw)
    def loc(lx, ly, lz):
        c, s = math.cos(math.radians(yaw)), math.sin(math.radians(yaw))
        return (x + lx*c + lz*s, y + ly, z - lx*s + lz*c)
    out = []
    px, py, pz = loc(0, 0.4, 0)
    out.append(part_xml(name, px, py, pz, 8.0, 0.8, 5.5, color, top=0, rot=r))
    for side in (-4.6, 4.6):
        px, py, pz = loc(side, 6.0, 0)
        out.append(part_xml('PortalPillar', px, py, pz, 1.8, 12.0, 2.2, C_DARK, top=0, rot=r))
    px, py, pz = loc(0, 12.6, 0)
    out.append(part_xml('PortalHeader', px, py, pz, 11.4, 2.0, 2.6, color, top=0, rot=r))
    px, py, pz = loc(0, 6.3, 0)
    out.append(part_xml('PortalGlow', px, py, pz, 7.2, 10.6, 0.5, color, can_collide=False, trans=0.52, top=0, rot=r))
    if label:
        out.append(sign_model(label, x, y + 8.5, z))
    return out

def score_ring(name, x, y, z, col, radius=10.0):
    t = 2.0
    span = radius * 2.0
    return [
        part_xml(name, x, y + radius, z, span + t, t, t, col, can_collide=False, top=0),
        part_xml(name, x, y - radius, z, span + t, t, t, col, can_collide=False, top=0),
        part_xml(name, x - radius, y, z, t, span - t, t, col, can_collide=False, top=0),
        part_xml(name, x + radius, y, z, t, span - t, t, col, can_collide=False, top=0),
    ]

def build_map():
    parts = []

    # 1. HUGE BASE ISLAND (640 x 640 via 2x2 320-stud tiles so <= 512-stud 2008 limit!) + TALL ENCLOSED PERIMETER
    for gx in (-160, 160):
        for gz in (-160, 160):
            parts.append(part_xml('Baseplate', gx, -2.0, gz, 320, 4.0, 320, C_GRASS, top=3))
    for seg in (-160, 160):
        for wz in (-318, 318):
            parts.append(part_xml('ParkWall', seg, 10.0, wz, 320, 20.0, 4, C_DARK, top=0))
            parts.append(part_xml('ParkCap', seg, 20.6, wz, 320, 1.2, 4.8, C_STONE, top=0))
            parts.append(part_xml('SkyBarrier', seg, 200.0, wz, 320, 360.0, 4, C_GLASS, trans=0.96, top=0))
        for wx in (-318, 318):
            parts.append(part_xml('ParkWall', wx, 10.0, seg, 4, 20.0, 316, C_DARK, top=0))
            parts.append(part_xml('ParkCap', wx, 20.6, seg, 4.8, 1.2, 316, C_STONE, top=0))
            parts.append(part_xml('SkyBarrier', wx, 200.0, seg, 4, 360.0, 316, C_GLASS, trans=0.96, top=0))

    # 2. SYMMETRICAL CENTRAL PLAZA (108x108 centered at (0,0) — 100% mirror-symmetrical!)
    parts.append(part_xml('PlazaFloor', 0, 0.25, 0, 108, 0.5, 108, C_STONE, top=0))
    parts.append(part_xml('PlazaInner', 0, 0.52, 0, 56, 0.08, 56, C_WHITE, top=0))
    parts.append(part_xml('PlazaAccentN', 0, 0.56, -30, 62, 0.1, 2.2, C_RED, top=0))
    parts.append(part_xml('PlazaAccentS', 0, 0.56, 30, 62, 0.1, 2.2, C_RED, top=0))
    parts.append(part_xml('PlazaAccentW', -30, 0.56, 0, 2.2, 0.1, 58, C_RED, top=0))
    parts.append(part_xml('PlazaAccentE', 30, 0.56, 0, 2.2, 0.1, 58, C_RED, top=0))
    # 4 Symmetrical corner stone balustrade railings (wide open entrances on N/S/E/W!)
    for sx in (-1, 1):
        for sz in (-1, 1):
            parts.append(part_xml('PlazaBalX', sx * 35, 1.8, sz * 53, 36, 2.6, 1.6, C_DARK, top=0))
            parts.append(part_xml('PlazaBalXCap', sx * 35, 3.3, sz * 53, 36.8, 0.6, 2.2, C_WHITE, top=0))
            parts.append(part_xml('PlazaBalZ', sx * 53, 1.8, sz * 35, 1.6, 2.6, 36, C_DARK, top=0))
            parts.append(part_xml('PlazaBalZCap', sx * 53, 3.3, sz * 35, 2.2, 0.6, 36.8, C_WHITE, top=0))
            parts.append(part_xml('PlazaPost', sx * 53, 2.8, sz * 53, 3.2, 4.6, 3.2, C_WHITE, top=0))
            parts.append(part_xml('PlazaPostCap', sx * 53, 5.4, sz * 53, 2.2, 1.6, 2.2, C_YELLOW, top=0, shape=0))
            # Symmetrical corner flower planters + benches + trees!
            parts.append(part_xml('Planter', sx * 44, 1.2, sz * 44, 8, 1.6, 8, C_WOOD, top=0))
            parts.extend(flower_parts(sx * 44 - 1.6, sz * 44 - 1.4, C_RED if sx < 0 else C_ORANGE, 2.0))
            parts.extend(flower_parts(sx * 44 + 1.6, sz * 44 + 1.4, C_YELLOW if sz < 0 else C_PURPLE, 2.0))
            parts.append(part_xml('PlazaBench', sx * 22, 1.3, sz * 22, 9, 0.9, 3.0, C_WOOD, top=0))
            parts.append(part_xml('PlazaBenchBack', sx * 22, 2.5, sz * 23.2, 9, 2.0, 0.5, C_WOOD, top=0))
    # Spawn dead-center South of Fountain facing North toward Fountain & all 4 Portals!
    parts.append(spawn_xml('SpawnPlaza', 0, 1.0, 20, C_WHITE, neutral=False))
    # Wide stone paths leading to all 4 huge levels
    parts.append(part_xml('PathWest', -66, 0.2, 0, 24, 0.4, 22, C_SAND, top=0))
    parts.append(part_xml('PathNorth', 0, 0.2, -66, 22, 0.4, 24, C_SAND, top=0))
    parts.append(part_xml('PathEast', 82, 0.2, 0, 56, 0.4, 22, C_SAND, top=0))
    parts.append(part_xml('PathSouth', 0, 0.2, 66, 22, 0.4, 24, C_SAND, top=0))

    # 3. SYMMETRICAL UPGRADE SHOP PAVILION (Centered on South side of Plaza: x = 0, z = +42!)
    parts.append(part_xml('ShopDeck', 0, 0.7, 42, 46, 0.4, 14, C_WOOD, top=0))
    for px in (-22, 22):
        for pz in (36, 48):
            parts.append(part_xml('ShopPost', px, 6.8, pz, 1.6, 11.8, 1.6, C_DARK, top=0))
    for s_i in range(8):
        ax = -21.0 + s_i * 6.0
        parts.append(part_xml(f'ShopAwning_{s_i}', ax, 13.2, 42, 6.0, 1.2, 16, C_RED if s_i % 2 == 0 else C_WHITE, top=0))
    parts.append(part_xml('ShopTrim', 0, 14.1, 42, 49, 0.6, 17, C_YELLOW, top=0))
    parts.append(part_xml('ShopBackWall', 0, 5.5, 48.2, 44, 9.0, 0.8, C_DARK, top=0))
    parts.append(part_xml('PropBomb', -15, 8.0, 47.2, 3.6, 3.6, 3.6, C_BLACK, top=0, shape=0))
    parts.append(part_xml('PropFuse', -15, 10.2, 47.2, 0.7, 1.4, 0.7, C_RED, top=0))
    parts.append(part_xml('PropFling1', -5, 8.2, 47.2, 1.8, 4.6, 1.8, C_ORANGE, top=0))
    parts.append(part_xml('PropFling2', -5, 10.6, 47.2, 2.8, 1.2, 2.8, C_YELLOW, top=0))
    parts.append(part_xml('PropGoreSaw', 5, 8.5, 47.2, 3.8, 3.8, 0.6, C_RED, top=0, rot=rot_z(45)))
    parts.append(part_xml('PropGoreCore', 5, 8.5, 47.0, 1.4, 1.4, 0.8, C_WHITE, top=0, shape=0))
    parts.append(part_xml('PropTrophyBase', 15, 6.8, 47.4, 3.0, 1.2, 1.2, C_DARK, top=0))
    parts.append(part_xml('PropTrophyCup', 15, 8.8, 47.4, 3.4, 3.2, 1.2, C_YELLOW, top=0))
    parts.append(part_xml('ShopExplode', -15, 1.15, 42, 7.2, 0.5, 7.2, C_RED, top=0))
    parts.append(part_xml('ShopSuperFling', -5, 1.15, 42, 7.2, 0.5, 7.2, C_ORANGE, top=0))
    parts.append(part_xml('ShopGore', 5, 1.15, 42, 7.2, 0.5, 7.2, 154, top=0))
    parts.append(part_xml('ShopDouble', 15, 1.15, 42, 7.2, 0.5, 7.2, C_YELLOW, top=0))
    parts.append(sign_model('Self-Destruct - 200 pts', -15, 5.2, 42))
    parts.append(sign_model('Super Fling - 400 pts', -5, 5.2, 42))
    parts.append(sign_model('3x Limb Tearoffs - 500 pts', 5, 5.2, 42))
    parts.append(sign_model('2x Points - 600 pts', 15, 5.2, 42))

    # 4 Symmetrical Plaza Flagpoles
    for fx, fz, fcol in [(-36, 44, C_RED), (36, 44, C_BLUE), (-36, -44, C_YELLOW), (36, -44, C_GREEN)]:
        parts.append(part_xml('FlagBase', fx, 1.0, fz, 3.0, 2.0, 3.0, C_DARK, top=0))
        parts.append(part_xml('FlagPole', fx, 14.0, fz, 0.8, 24.0, 0.8, C_WHITE, top=0))
        parts.append(part_xml('FlagBanner', fx + (4.0 if fx > 0 else -4.0), 23.0, fz, 7.5, 4.2, 0.4, fcol, top=0))

    # 4. ALL 4 LEVEL PORTALS SYMMETRICALLY CENTERED ON NORTH SIDE (z = -42, x = -21, -7, +7, +21!)
    parts.extend(portal_arch('Portal_L1', 'Stairs (FREE)', -21, 0.5, -42, C_RED, 0))
    parts.extend(portal_arch('Portal_L2', 'Plinko (250 pts)', -7, 0.5, -42, C_BLUE, 0))
    parts.extend(portal_arch('Portal_L3', 'Mountain (750 pts)', 7, 0.5, -42, C_GREEN, 0))
    parts.extend(portal_arch('Portal_L5', 'Blender (1500 pts)', 21, 0.5, -42, C_PURPLE, 0))

    # 5. DETAILED OCTAGONAL TIERED FOUNTAIN DEAD-CENTER AT (0, 0)!
    fcx, fcz = 0.0, 0.0
    parts.append(part_xml('FountainStep', fcx, 0.8, fcz, 24, 0.6, 24, C_DARK, top=0))
    parts.append(part_xml('FountainPoolBase', fcx, 1.25, fcz, 20, 0.5, 20, C_STONE, top=0))
    parts.append(part_xml('FountainWater', fcx, 2.1, fcz, 14.4, 1.1, 14.4, C_CYAN, can_collide=False, trans=0.32, top=0))
    parts.append(part_xml('FountainWaterDiag', fcx, 2.08, fcz, 14.4, 1.05, 14.4, C_CYAN, can_collide=False, trans=0.32, top=0, rot=rot_y(45)))
    for k in range(8):
        ang = k * 45.0
        rad = math.radians(ang)
        rx = fcx + 10.2 * math.cos(rad)
        rz = fcz + 10.2 * math.sin(rad)
        r = rot_y(-ang + 90.0)
        parts.append(part_xml(f'FountainWall_{k}', rx, 2.2, rz, 8.8, 2.2, 1.4, C_WHITE, top=0, rot=r))
        parts.append(part_xml(f'FountainLip_{k}', rx, 3.45, rz, 9.2, 0.5, 1.9, C_STONE, top=0, rot=r))
    # Multi-tier sculpted center pedestal + bowls + falling water curtains + FountainNozzle
    parts.append(part_xml('FountainPed1', fcx, 3.6, fcz, 5.4, 4.4, 5.4, C_WHITE, top=0))
    parts.append(part_xml('FountainBowl1', fcx, 6.2, fcz, 11.0, 1.1, 11.0, C_STONE, top=0))
    parts.append(part_xml('FountainWater1', fcx, 6.85, fcz, 9.6, 0.4, 9.6, C_CYAN, can_collide=False, trans=0.3, top=0))
    for dx, dz, sx, sz in [(0, -5.2, 7.0, 0.5), (0, 5.2, 7.0, 0.5), (-5.2, 0, 0.5, 7.0), (5.2, 0, 0.5, 7.0)]:
        parts.append(part_xml('FountainFall1', fcx + dx, 4.3, fcz + dz, sx, 4.4, sz, C_CYAN, can_collide=False, trans=0.42, top=0))
    parts.append(part_xml('FountainPed2', fcx, 8.6, fcz, 3.2, 4.0, 3.2, C_WHITE, top=0))
    parts.append(part_xml('FountainBowl2', fcx, 10.8, fcz, 6.4, 0.9, 6.4, C_STONE, top=0))
    parts.append(part_xml('FountainWater2', fcx, 11.35, fcz, 5.4, 0.35, 5.4, C_CYAN, can_collide=False, trans=0.3, top=0))
    parts.append(part_xml('FountainNozzle', fcx, 12.6, fcz, 1.6, 2.4, 1.6, C_DARK, top=0))
    parts.append(part_xml('FountainSpire', fcx, 14.0, fcz, 1.8, 1.8, 1.8, C_YELLOW, top=0, shape=0))
    parts.extend(score_ring('ScoreRing1', -32, 165, 0, C_YELLOW, 11))
    parts.extend(score_ring('ScoreRing2', -16, 105, 0, C_ORANGE, 11))
    parts.extend(score_ring('ScoreRing3', 0, 48, -4, C_RED, 11))

    # 6. LEVEL 1: HUGE MEGA STAIRCASE & DIVE TOWER (West, x: -64..-296, y: 0..292!)
    step_colors = [C_RED, C_ORANGE, C_YELLOW, C_GREEN, C_BLUE, C_PURPLE]
    n_steps = 145
    for i in range(n_steps):
        sx_pos = -64.0 - i * 1.6
        sy_pos = 1.0 + i * 2.0
        col = step_colors[(i // 6) % len(step_colors)]
        parts.append(part_xml(f'Step_{i}', sx_pos, sy_pos, 0, 2.4, 2.0, 36.0, col, top=0))
    for idx in (20, 45, 70, 95, 120, 144):
        px = -64.0 - idx * 1.6
        h = idx * 2.0
        for pz in (-16.0, 16.0):
            parts.append(part_xml('StairPillar', px, h / 2.0, pz, 4.0, h, 4.0, C_DARK, top=0))
    # Continuous tall sloped glass-and-steel guardrails along ENTIRE staircase (exact slope atan2(2.0, -1.6))
    slope_deg = -math.degrees(math.atan2(2.0, 1.6))   # -51.34 deg
    r_rail = rot_z(slope_deg)
    stair_len = math.hypot(n_steps * 1.6, n_steps * 2.0) + 6.0
    mid_x = -64.0 - (n_steps - 1) * 0.8
    mid_y = 1.0 + (n_steps - 1) * 1.0
    for pz in (-18.8, 18.8):
        # Tall 18-stud continuous glass retaining wall (keeps tumbling ragdolls on the stairs!)
        parts.append(part_xml('StairGlassWall', mid_x, mid_y + 10.0, pz, stair_len, 18.0, 1.4, C_GLASS, trans=0.58, top=0, rot=r_rail))
        # Solid steel base curb + bright yellow top handrail beam
        parts.append(part_xml('StairCurb', mid_x, mid_y + 1.5, pz, stair_len, 3.0, 2.0, C_DARK, top=0, rot=r_rail))
        parts.append(part_xml('StairTopRail', mid_x, mid_y + 19.2, pz, stair_len, 1.6, 2.2, C_YELLOW, top=0, rot=r_rail))
    # Heavy steel guardrail posts + glowing yellow beacon lamps every 16 steps
    for i in range(0, n_steps, 16):
        px = -64.0 - i * 1.6
        py = 1.0 + i * 2.0
        for pz in (-19.2, 19.2):
            parts.append(part_xml('StairRailPost', px, py + 10.0, pz, 2.4, 20.0, 2.4, C_DARK, top=0))
            parts.append(part_xml('StairBeacon', px, py + 21.0, pz, 2.6, 1.8, 2.6, C_YELLOW, top=0))
    # Bold red/white striped landing zone at bottom of stairs
    for zi in range(-15, 16, 6):
        parts.append(part_xml('StairLandingStripe', -52, 0.7, zi, 18, 0.8, 3.0, C_RED if (zi // 6) % 2 == 0 else C_WHITE, top=0))
    # 4 Spinning SweeperArms + dramatic overhead checkpoint arches along the Mega Staircase!
    for idx, step_i in enumerate((30, 65, 100, 130), 1):
        px = -64.0 - step_i * 1.6
        py = 3.5 + step_i * 2.0
        parts.append(part_xml(f'SweeperArm{idx}', px, py, 0, 32, 2.6, 2.6, C_RED if idx % 2 else C_YELLOW, top=0))
    for step_i, col in ((36, C_ORANGE), (72, C_CYAN), (108, C_YELLOW)):
        px = -64.0 - step_i * 1.6
        py = 1.0 + step_i * 2.0
        parts.append(part_xml('StairArchTop', px, py + 23.0, 0, 3.0, 3.0, 41.0, col, top=0))
        for pz in (-19.2, 19.2):
            parts.append(part_xml('StairArchCol', px, py + 12.0, pz, 3.0, 24.0, 3.0, C_DARK, top=0))

    # Huge Summit Platform (x = -318..-290, y = 291, z = -26..26)
    parts.append(part_xml('SummitDeck', -304, 291.0, 0, 28, 2.4, 52, C_DARK, top=0))
    parts.append(spawn_xml('SpawnTower', -300, 292.7, 0, C_RED, neutral=False))
    parts.append(part_xml('DiveBoard', -280, 292.4, 18, 22, 1.0, 6, C_ORANGE, top=0))
    parts.append(part_xml('SummitWallW', -317.5, 296.5, 0, 1.2, 9.0, 52, C_GLASS, trans=0.5, top=0))
    parts.append(part_xml('SummitWallN', -304, 296.5, -25.5, 28, 9.0, 1.2, C_GLASS, trans=0.5, top=0))
    parts.append(part_xml('SummitWallS', -304, 296.5, 25.5, 28, 9.0, 1.2, C_GLASS, trans=0.5, top=0))
    parts.extend(portal_arch('Portal_L0', 'Back to Plaza', -306, 292.2, -18, C_WHITE, 90))
    for sx_p in (-315, -293):
        for sz_p in (-23, 23):
            parts.append(part_xml('SummitTowerCol', sx_p, 145.0, sz_p, 5.0, 290.0, 5.0, C_DARK, top=0))

    # 7. LEVEL 2: HUGE GIANT PLINKO WALL (North: top meets PlinkoTopDeck at z=-201, y=213; bottom exits into PlinkoBin1..5 at z=-106!)
    tilt = -24.0
    rt = rot_x(tilt)
    sin_t, cos_t = math.sin(math.radians(tilt)), math.cos(math.radians(tilt))   # sin_t < 0, cos_t > 0
    board_cx, board_cy, board_cz = 0.0, 108.0, -154.0
    # Under rot_x(tilt): local (lx, ly, lz) -> world (lx, cy + ly*cos_t - lz*sin_t, cz + ly*sin_t + lz*cos_t)
    # Top (ly=+115): y = 108 + 105 = 213, z = -154 - 46.8 = -200.8  (flush with PlinkoTopDeck!)
    # Bot (ly=-115): y = 108 - 105 = 3,   z = -154 + 46.8 = -107.2  (exits straight into bins at z=-96!)
    parts.append(part_xml('PlinkoBack', board_cx, board_cy, board_cz, 106, 230, 3.0, C_DARK, top=0, rot=rt))
    # Clear glass cover 9 studs in front (+lz) of board, starting 12 studs below top so players drop right in!
    parts.append(part_xml('PlinkoGlass', board_cx, board_cy - 6*cos_t - 9.0*sin_t, board_cz - 6*sin_t + 9.0*cos_t, 106, 214, 1.2, C_GLASS, trans=0.72, top=0, rot=rt))
    for side in (-53.8, 53.8):
        parts.append(part_xml('PlinkoSide', side, board_cy - 4.5*sin_t, board_cz + 4.5*cos_t, 2.0, 230, 11.5, C_BLUE, top=0, rot=rt))
    # 16 staggered rows of big colorful Plinko bumper pegs protruding +4.5 in front (+lz) of PlinkoBack!
    peg_cols = [C_RED, C_YELLOW, C_GREEN, C_ORANGE, C_CYAN]
    for row in range(16):
        local_y = 94.0 - row * 12.2
        n_pegs = 8 if row % 2 == 0 else 7
        span = 88.0 if row % 2 == 0 else 76.0
        for j in range(n_pegs):
            lx = -span / 2.0 + (j * span / max(1, n_pegs - 1))
            py = board_cy + local_y * cos_t - 4.5 * sin_t
            pz = board_cz + local_y * sin_t + 4.5 * cos_t
            parts.append(part_xml(f'PlinkoPeg_{row}_{j}', lx, py, pz, 1.7, 1.7, 8.6, peg_cols[row % len(peg_cols)], top=0, rot=rt))
    # Plinko Top Drop Deck flush behind the top edge of PlinkoBack (y = 213, z = -222..-202)
    parts.append(part_xml('PlinkoTopDeck', 0, 213.0, -212, 106, 2.4, 20, C_BLUE, top=0))
    parts.append(spawn_xml('SpawnPlinkoTop', 0, 214.7, -212, C_BLUE, neutral=False))
    parts.append(part_xml('PlinkoBackRail', 0, 218.5, -221.5, 106, 9.0, 1.2, C_GLASS, trans=0.5, top=0))
    parts.extend(portal_arch('Portal_L0', 'Back to Plaza', -38, 214.2, -212, C_WHITE, 0))
    for px in (-50, 0, 50):
        parts.append(part_xml('PlinkoPillar', px, 106.0, -220, 5.0, 212.0, 5.0, C_DARK, top=0))
    # 5 huge glowing Plinko Scoring Bins right at the bottom exit of the chute (z = -106..-86)
    bin_colors = [C_RED, C_ORANGE, C_YELLOW, C_ORANGE, C_RED]
    bin_labels = ['25 pts', '50 pts', '150 JACKPOT!', '50 pts', '25 pts']
    for b in range(5):
        bx = -42.0 + b * 21.0
        parts.append(part_xml(f'PlinkoBin{b+1}', bx, 0.6, -96, 19.6, 0.8, 22, bin_colors[b], top=0))
        parts.append(sign_model(bin_labels[b], bx, 6.0, -96))
    for d in range(6):
        dx = -52.5 + d * 21.0
        parts.append(part_xml(f'PlinkoDiv{d}', dx, 6.0, -96, 1.4, 11.0, 22, C_WHITE, top=0))
    # Tall 36-stud anti-climb glass enclosure around Plinko bins & lower angled sides (impossible to climb or jump in!)
    parts.append(part_xml('PlinkoFrontFence', 0, 18.0, -84.5, 112.0, 36.0, 1.6, C_GLASS, trans=0.65, top=0))
    for sx in (-55.2, 55.2):
        parts.append(part_xml('PlinkoSideFence', sx, 28.0, -112.0, 1.6, 56.0, 56.0, C_GLASS, trans=0.65, top=0))

    # 8. LEVEL 3: COLOSSAL ALPINE RAGDOLL MOUNTAIN (Radial heightfield peak -> y = 460! Every column anchored to y=-4 => ZERO gaps!)
    rng = random.Random(200806)
    def mtn_height(x, z):
        # Main summit peak at (0, 286), plus two natural flanking alpine shoulder peaks!
        d_main = math.sqrt((x / 195.0) ** 2 + ((z - 286.0) / 185.0) ** 2)
        h_main = (max(0.0, 1.0 - d_main) ** 1.25) * 462.0
        d_w = math.sqrt(((x + 135.0) / 115.0) ** 2 + ((z - 252.0) / 130.0) ** 2)
        h_w = (max(0.0, 1.0 - d_w) ** 1.35) * 265.0
        d_e = math.sqrt(((x - 135.0) / 115.0) ** 2 + ((z - 256.0) / 130.0) ** 2)
        h_e = (max(0.0, 1.0 - d_e) ** 1.35) * 280.0
        # Organic ridge noise so it looks craggy, never flat or artificial
        n = 14.0 * math.sin(x * 0.045) * math.cos(z * 0.05) + 9.0 * math.cos((x + z) * 0.07)
        return max(h_main, h_w, h_e) + n

    # Solid overlapping heightfield rock columns (all <= 54 studs wide, buried to y = -4 => ZERO gaps!)
    col_i = 0
    for iz in range(8):
        z = 108.0 + iz * 26.0  # 108..290
        for ix in range(13):
            x = -204.0 + ix * 34.0  # -204..+204
            # Keep MountainPond clear in the lower-left foreground
            if -92.0 < x < -32.0 and z < 118.0:
                continue
            h = mtn_height(x, z)
            if h < 16.0:
                continue
            # Flatten summit plateau slightly around (0, 290) for SpawnMountain & Cabin
            if abs(x) < 26.0 and z > 266.0:
                h = 460.0
            # Natural alpine color bands: grass foothills -> granite cliffs -> snowcap
            if h < 68.0:
                col = C_GRASS if (ix + iz) % 3 != 0 else C_GRASS2
            elif h < 125.0:
                col = C_ROCK2 if (ix + iz) % 2 == 0 else C_WOOD
            elif h < 310.0:
                col = C_ROCK if (ix + iz) % 2 == 0 else C_ROCK2
            else:
                col = C_SNOW
            # Slight organic width/depth jitter with generous overlap (42x34 on 34x26 grid)
            cw = 42.0 + rng.uniform(-2.0, 3.0)
            cd = 34.0 + rng.uniform(-2.0, 3.0)
            parts.append(part_xml(f'MtnCol_{col_i}', x, (h - 4.0) / 2.0, z, cw, h + 4.0, cd, col, top=0))
            col_i += 1
            # Add a subtle gentle-tilted (-16 deg) cap rock on front-facing mid/upper columns so ragdolls tumble smoothly!
            if 48.0 < h < 440.0 and z < 268.0 and (ix + iz) % 2 == 0:
                cap_col = C_SNOW if h > 295.0 else (C_ROCK if h > 130.0 else C_ROCK2)
                parts.append(part_xml(f'MtnCap_{col_i}', x, h - 1.5, z - 6.0, cw * 0.85, 8.0, 22.0, cap_col, top=0, rot=rot_x(-16)))
                col_i += 1

    # Clustered natural rocks, boulders & snowdrifts across the mountain slopes & foothills
    for k in range(65):
        bx = rng.uniform(-205, 205)
        bz = rng.uniform(96, 276)
        if -92.0 < bx < -32.0 and bz < 122.0:
            continue
        bh_base = mtn_height(bx, bz)
        if bh_base < 10.0 or bh_base > 442.0:
            continue
        rw = rng.uniform(7, 18)
        rh = rng.uniform(5, 14)
        rd = rng.uniform(7, 16)
        rc = C_SNOW if bh_base > 305.0 else (C_CYAN if (bh_base > 260.0 and rng.random() < 0.14) else rng.choice([C_ROCK, C_ROCK2, C_DARK]))
        parts.append(part_xml(f'MtnRock_{k}', bx, bh_base + rh * 0.25, bz - 4.0, rw, rh, rd, rc, top=0, rot=rot_x(rng.uniform(-18, -6))))

    # Mountain Summit wooden ski-jump deck (y = 460, z = 290!)
    parts.append(part_xml('MtnSummitPad', 0, 458.0, 290, 44, 4.0, 40, C_SNOW, top=0))
    parts.append(spawn_xml('SpawnMountain', 0, 460.7, 292, C_GREEN, neutral=False))
    parts.append(part_xml('SkiJumpDeck', 0, 460.2, 266, 16, 1.4, 20, C_WOOD, top=0))
    parts.append(part_xml('SkiJumpRamp', 0, 457.5, 252, 16, 1.4, 18, C_ORANGE, top=0, rot=rot_x(-20)))
    parts.append(part_xml('LaunchPad_Mountain', 0, 458.2, 250, 12, 0.8, 8, C_YELLOW, top=0, rot=rot_x(-20)))
    parts.append(sign_model('Ski Jump Launch!', 0, 465.0, 252))
    parts.append(part_xml('MtnRailS', 0, 464.5, 309.0, 44, 9.0, 1.2, C_WOOD, top=0))
    parts.append(part_xml('MtnRailW', -21.5, 464.5, 290, 1.2, 9.0, 40, C_WOOD, top=0))
    parts.append(part_xml('MtnRailE', 21.5, 464.5, 290, 1.2, 9.0, 40, C_WOOD, top=0))
    parts.extend(portal_arch('Portal_L0', 'Back to Plaza', 14, 460.0, 292, C_WHITE, 180))
    # Cozy Alpine Ski Lodge Cabin on Mountain Summit!
    parts.append(part_xml('CabinBack', -10, 465.5, 305, 14, 10, 1.2, C_WOOD, top=0))
    parts.append(part_xml('CabinW', -16.4, 465.5, 300, 1.2, 10, 10, C_WOOD, top=0))
    parts.append(part_xml('CabinE', -3.6, 465.5, 300, 1.2, 10, 10, C_WOOD, top=0))
    parts.append(part_xml('CabinRoof1', -10, 471.5, 300, 16, 1.4, 12, C_RED, top=0))
    parts.append(part_xml('CabinRoof2', -10, 473.0, 300, 12, 1.4, 10, C_SNOW, top=0))
    parts.append(part_xml('CabinWin', -10, 465.5, 304.2, 5, 4, 0.4, C_YELLOW, top=0))
    # Alpine Pine Forests naturally placed at exact mountain height on lower & mid slopes!
    for (px, pz, sc) in [
        (-185, 130, 1.6), (185, 130, 1.6), (-145, 118, 1.5), (145, 118, 1.5),
        (-105, 122, 1.4), (105, 122, 1.4), (-170, 175, 1.5), (170, 175, 1.5),
        (-120, 168, 1.4), (120, 168, 1.4), (-85, 180, 1.3), (85, 180, 1.3),
        (-145, 225, 1.3), (145, 225, 1.3), (-72, 222, 1.2), (72, 222, 1.2),
        (-48, 245, 1.0), (48, 245, 1.0),
    ]:
        py = mtn_height(px, pz)
        parts.extend(tree_parts(px, pz, max(1.0, py), sc, pine=True))
    # Alpine Waterfall hugging exact mountain terrain contour down into Mountain Pond!
    wf_x = -62.0
    wf_zs = [212.0, 192.0, 172.0, 152.0, 132.0, 114.0, 98.0]
    prev_h = mtn_height(wf_x, wf_zs[0])
    # Rocky spring mouth at top of waterfall
    parts.append(part_xml('WaterfallSource', wf_x, prev_h + 1.0, wf_zs[0] + 4.0, 16.0, 4.0, 12.0, C_ROCK, top=0))
    for i in range(len(wf_zs) - 1):
        z0, z1 = wf_zs[i], wf_zs[i + 1]
        h0 = prev_h
        h1 = max(1.0, mtn_height(wf_x, z1)) if i < len(wf_zs) - 2 else 0.7
        # Horizontal water stream over the terrace ledge
        parts.append(part_xml(f'WaterfallFlow_{i}', wf_x, h0 + 0.6, (z0 + z1) * 0.5, 11.0, 1.4, abs(z0 - z1) + 4.0, C_CYAN, can_collide=False, trans=0.28, top=0))
        # Vertical cascade sheet dropping cleanly down the cliff face
        drop_h = max(4.0, h0 - h1 + 2.0)
        parts.append(part_xml(f'WaterfallDrop_{i}', wf_x, (h0 + h1) * 0.5, z1 + 1.5, 11.0, drop_h, 2.4, C_CYAN, can_collide=False, trans=0.3, top=0))
        # White frothy foam crest at each cascade base
        parts.append(part_xml(f'WaterfallFoam_{i}', wf_x, h1 + 0.9, z1 - 0.5, 12.5, 1.6, 5.0, C_WHITE, can_collide=False, trans=0.35, top=0))
        prev_h = h1
    # Natural rocky Mountain Pond + foamy splash basin at bottom
    parts.append(part_xml('MountainPond', wf_x, 0.35, 82, 46.0, 0.7, 34.0, C_CYAN, can_collide=False, trans=0.25, top=0))
    parts.append(part_xml('PondSplash', wf_x, 1.0, 96, 16.0, 1.6, 7.0, C_WHITE, can_collide=False, trans=0.32, top=0))
    for rx, rz, rw, rh, rd in [
        (-86, 82, 5, 3.2, 36), (-38, 82, 5, 3.2, 36), (-62, 64, 50, 2.8, 4.5),
        (-82, 68, 7, 4.5, 7), (-42, 68, 7, 4.2, 7), (-84, 94, 8, 5.5, 8), (-40, 94, 8, 5.0, 8),
    ]:
        parts.append(part_xml('PondRock', rx, rh * 0.5, rz, rw, rh, rd, C_ROCK2, top=0))

    # 2 huge ScoreRings floating down the alpine ski-jump drop!
    parts.extend(score_ring('ScoreRing4', 0, 360, 195, C_CYAN, 16))
    parts.extend(score_ring('ScoreRing5', 0, 200, 135, C_GREEN, 16))

    # 9. LEVEL 5: HUGE GIANT BLENDER PIT (East, center x = 186, z = 0, radius = 64, rim y = 72!)
    bcx, bcz = 186.0, 0.0
    parts.append(part_xml('BlenderFloor', bcx, 0.5, bcz, 132, 1.0, 132, C_DARK, top=0))
    for k in range(8):
        ang = k * 45.0
        rad = math.radians(ang)
        wx = bcx + 64.0 * math.cos(rad)
        wz = bcz + 64.0 * math.sin(rad)
        r = rot_y(-ang + 90.0)
        parts.append(part_xml(f'BlenderWallB_{k}', wx, 10.0, wz, 54.0, 20.0, 3.0, C_YELLOW if k % 2 == 0 else C_BLACK, top=0, rot=r))
        parts.append(part_xml(f'BlenderWallG_{k}', wx, 46.0, wz, 54.0, 52.0, 1.8, C_GLASS, trans=0.65, top=0, rot=r))
        rx = bcx + 69.5 * math.cos(rad)
        rz = bcz + 69.5 * math.sin(rad)
        parts.append(part_xml(f'BlenderRim_{k}', rx, 72.0, rz, 59.0, 2.0, 11.0, C_DARK, top=0, rot=r))
        # Outer safety railing around Blender catwalk so players don't fall off outside!
        ox = bcx + 74.5 * math.cos(rad)
        oz = bcz + 74.5 * math.sin(rad)
        parts.append(part_xml(f'BlenderOuterRail_{k}', ox, 76.0, oz, 62.0, 6.0, 1.0, C_GLASS, trans=0.55, top=0, rot=r))
    parts.append(spawn_xml('SpawnBlenderRim', bcx - 69.5, 73.5, 0, C_PURPLE, neutral=False))
    parts.extend(portal_arch('Portal_L0', 'Back to Plaza', bcx - 69.5, 73.0, -18, C_WHITE, 90))
    # Colossal Blender Base + 6 stacked tiers (12 spinning 52-stud Blades: y=8.5..48.5 at 30 deg steps!)
    parts.append(part_xml('BlenderBase', bcx, 2.5, bcz, 12.0, 3.0, 12.0, C_BLACK, anchored=True, top=0))
    parts.append(part_xml('BlenderHub', bcx, 28.5, bcz, 8.0, 48.0, 8.0, C_RED, anchored=False, top=0, bot=0))
    blade_cfg = [
        (8.5,  0.0,   C_RED,    C_YELLOW),
        (16.5, 30.0,  C_ORANGE, C_RED),
        (24.5, 60.0,  C_YELLOW, C_ORANGE),
        (32.5, 90.0,  C_RED,    C_YELLOW),
        (40.5, 120.0, C_ORANGE, C_RED),
        (48.5, 150.0, C_YELLOW, C_ORANGE),
    ]
    b_idx = 0
    for by, ang_deg, col_a, col_b in blade_cfg:
        rad = math.radians(ang_deg)
        dx, dz = 30.0 * math.cos(rad), 30.0 * math.sin(rad)
        r = rot_y(-ang_deg)
        b_idx += 1
        parts.append(part_xml(f'BlenderBlade{b_idx}', bcx + dx, by, bcz + dz, 52.0, 3.2, 5.0, col_a, anchored=False, top=0, bot=0, rot=r))
        b_idx += 1
        parts.append(part_xml(f'BlenderBlade{b_idx}', bcx - dx, by, bcz - dz, 52.0, 3.2, 5.0, col_b, anchored=False, top=0, bot=0, rot=r))
    # Industrial Gantry Crane Arch spanning over the Giant Blender pit!
    for gx in (bcx - 75, bcx + 75):
        parts.append(part_xml('BlenderGantryCol', gx, 52.0, 0, 5.0, 104.0, 5.0, C_YELLOW, top=0))
    parts.append(part_xml('BlenderGantryBeam', bcx, 104.0, 0, 156.0, 5.0, 5.0, C_BLACK, top=0))
    parts.append(part_xml('BlenderGantrySign', bcx, 108.5, 0, 44.0, 4.0, 6.0, C_RED, top=0))
    parts.append(part_xml('LaunchPad_BlenderOut', bcx - 46.0, 1.5, 22.0, 12.0, 1.0, 12.0, C_GREEN, top=0))
    parts.append(sign_model('Eject Out!', bcx - 46.0, 6.5, 22.0))

    # 10. PARK DETAILS: Picnic Tables, Bushes, Small Flowers, Rocks, Trees & Lamps (100% symmetrical around Plaza!)
    # A) Picnic Areas with colorful umbrellas on the park lawns
    for (px, pz, ucol) in [(-88, -76, C_RED), (-110, -96, C_BLUE), (88, -76, C_ORANGE), (112, -96, C_YELLOW), (-92, 62, C_GREEN), (96, 68, C_PURPLE)]:
        parts.extend(picnic_parts(px, pz, ucol, 0.0))
    # D) Lush Bushes & Small Multi-Petal Flower Clusters scattered across the park & around Mountain Pond!
    for (bx, bz, sc) in [
        (-62, -46, 1.1), (-78, -24, 1.0), (62, -46, 1.1), (78, -24, 1.0),
        (-64, 44, 1.2), (-84, 34, 1.0), (64, 44, 1.2), (84, 34, 1.0),
        (-130, -56, 1.3), (130, -56, 1.3), (-140, 56, 1.2), (140, 56, 1.2),
        (-74, 80, 1.1), (-18, 76, 1.0),
    ]:
        parts.extend(bush_parts(bx, bz, 0.0, sc))
    fcols = [C_RED, C_YELLOW, C_ORANGE, C_PURPLE, C_CYAN, C_WHITE]
    flower_spots = [
        (-60, -34), (-64, -38), (-58, -42), (-70, -64), (-74, -68), (-82, -52),
        (60, -34), (64, -38), (58, -42), (70, -64), (74, -68), (82, -52),
        (-60, 32), (-64, 36), (-72, 48), (-80, 52), (-32, 62), (-26, 66),
        (60, 32), (64, 36), (72, 48), (80, 52), (32, 62), (26, 66),
        (-112, -42), (-118, -48), (-124, -36), (112, -42), (118, -48), (124, -36),
        (-135, 38), (-142, 44), (135, 38), (142, 44), (-68, 92), (-24, 92),
        (-170, -120), (-164, -126), (170, -120), (164, -126),
    ]
    for idx, (fx, fz) in enumerate(flower_spots):
        parts.extend(flower_parts(fx, fz, fcols[idx % len(fcols)], 0.0))
    # Decorative Park Rock Clusters
    for (rx, rz, rs) in [(-148, -90, 6.0), (148, -90, 5.5), (-160, 48, 6.5), (160, 64, 6.0), (-26, 58, 4.0)]:
        parts.append(part_xml('ParkRock1', rx, rs * 0.4, rz, rs, rs * 0.8, rs * 0.9, C_ROCK2, top=0))
        parts.append(part_xml('ParkRock2', rx + rs * 0.65, rs * 0.25, rz + rs * 0.4, rs * 0.6, rs * 0.5, rs * 0.6, C_ROCK, top=0))

    # E) Park Trees & Streetlamps lining all 4 walkways
    for (tx, tz, sc) in [
        (-74, -72, 1.3), (-96, -54, 1.1), (78, -72, 1.3), (102, -60, 1.1),
        (-86, 68, 1.3), (-118, 92, 1.2), (90, 74, 1.3), (118, 96, 1.2),
        (-160, -140, 1.5), (160, -140, 1.5), (-220, -110, 1.4), (220, -110, 1.4),
        (-210, 95, 1.4), (210, 95, 1.4), (-46, -22, 0.9), (46, -22, 0.9),
    ]:
        parts.extend(tree_parts(tx, tz, 0.0, sc))
    for (lx, lz) in [
        (-50, -50), (50, -50), (-50, 50), (50, 50),
        (-56, -14), (-56, 14), (56, -14), (56, 14),
        (-14, -58), (14, -58), (-14, 58), (14, 58), (88, -14), (88, 14),
    ]:
        parts.extend(lamp_parts(lx, lz, 0.0))

    return parts

def main():
    src_path = BACKUP if BACKUP.exists() else RBXL
    raw = src_path.read_text('utf-8', errors='replace')
    raw = re.sub(r'&#(\d+);', lambda m: m.group(0) if int(m.group(1)) in (9,10,13) or int(m.group(1)) >= 32 else '', raw)
    raw = re.sub(r'&#x([0-9a-fA-F]+);', lambda m: m.group(0) if int(m.group(1),16) in (9,10,13) or int(m.group(1),16) >= 32 else '', raw)
    orig = ET.fromstring(raw)

    rg_server_src = ''
    templates_xml = ''
    starterpack_xml = ''
    sounds_xml = []
    ws_orig = None
    for it in orig:
        if it.tag != 'Item':
            continue
        cls = it.attrib.get('class')
        if cls == 'Workspace':
            ws_orig = it
        elif cls == 'StarterPack':
            starterpack_xml = ET.tostring(it, encoding='unicode', short_empty_elements=False)

    assert ws_orig is not None
    for ch in ws_orig:
        if ch.tag != 'Item':
            continue
        cls = ch.attrib.get('class')
        props = ch.find('Properties')
        nm = ''
        if props is not None:
            for p in props:
                if p.attrib.get('name') == 'Name':
                    nm = p.text or ''
        if cls == 'Script' and nm == 'RGServerMain':
            for p in props:
                if p.attrib.get('name') == 'Source':
                    rg_server_src = p.text or ''
        elif cls == 'Model' and nm == 'Templates':
            templates_xml = ET.tostring(ch, encoding='unicode', short_empty_elements=False)
        elif cls == 'Sound':
            sounds_xml.append(ET.tostring(ch, encoding='unicode', short_empty_elements=False))

    assert rg_server_src and starterpack_xml

    # 1. Wire LaunchPads
    pad_vel_new = """local PAD_VELOCITY = {
\tLaunchPad_Mountain = Vector3.new(0, 62, -105),
\tLaunchPad_BlenderOut = Vector3.new(-75, 115, 0),
}"""
    assert 'local PAD_VELOCITY = {}' in rg_server_src
    rg_server_src = rg_server_src.replace('local PAD_VELOCITY = {}', pad_vel_new, 1)

    # 2. Update LEVELS (scaled for 10x slower point gain), SHOP (destruction upgrades!), PLINKO_VALUES, FRACTURE_MIN, points, Paintball SFX, no Rocket SFX!
    old_levels = """local LEVELS = {
\tL0 = { pad = "SpawnTower", level = 0, cost = 0, title = "Summit Lobby" },
\tL1 = { pad = "SpawnTower", level = 1, cost = 0, title = "Massive Staircase" },
\tL2 = { pad = "SpawnPlinkoTop", level = 2, cost = 250, title = "Plinko" },
\tL5 = { pad = "SpawnBlenderRim", level = 5, cost = 1000, title = "The Blender" },
}"""
    new_levels = """local LEVELS = {
\tL0 = { pad = "SpawnPlaza", level = 0, cost = 0, title = "Central Plaza" },
\tL1 = { pad = "SpawnTower", level = 1, cost = 0, title = "Mega Staircase" },
\tL2 = { pad = "SpawnPlinkoTop", level = 2, cost = 250, title = "Giant Plinko" },
\tL3 = { pad = "SpawnMountain", level = 3, cost = 750, title = "Ragdoll Mountain" },
\tL5 = { pad = "SpawnBlenderRim", level = 4, cost = 1500, title = "The Blender" },
}
local unlocked = {}"""
    assert old_levels in rg_server_src
    rg_server_src = rg_server_src.replace(old_levels, new_levels, 1)

    # 10x less points + 2x less likely bone breaks (no breaks from simply falling over!)
    rg_server_src = rg_server_src.replace(
        'local FRACTURE_MIN = { Head = 35, Torso = 55 }',
        'local FRACTURE_MIN = { Head = 80, Torso = 90, ["Left Arm"] = 75, ["Right Arm"] = 75, ["Left Leg"] = 75, ["Right Leg"] = 75 }', 1)
    rg_server_src = rg_server_src.replace(
        'if rd ~= nil and rd.Value == true then\n\t\t\t\t\t\tpartLastHit[part] = now\n\t\t\t\t\t\tregisterFracture(player, char, partName, speed)',
        'if rd ~= nil and rd.Value == true then\n\t\t\t\t\t\tpartLastHit[part] = now\n\t\t\t\t\t\tif math.random() < 0.5 then registerFracture(player, char, partName, speed) end', 1)
    rg_server_src = rg_server_src.replace(
        'local pts = math.max(1, math.floor((speed - 20) * mult + 0.5))',
        'local pts = math.max(1, math.floor((speed - 55) * mult / 10 + 0.5))', 1)
    rg_server_src = rg_server_src.replace(
        'local PLINKO_VALUES = { PlinkoBin1 = 50, PlinkoBin2 = 100, PlinkoBin3 = 300, PlinkoBin4 = 100, PlinkoBin5 = 50 }',
        'local PLINKO_VALUES = { PlinkoBin1 = 25, PlinkoBin2 = 50, PlinkoBin3 = 150, PlinkoBin4 = 50, PlinkoBin5 = 25 }', 1)
    rg_server_src = rg_server_src.replace(
        'local pts = 150 * ((owned[pl] ~= nil and owned[pl].Double) and 2 or 1)',
        'local pts = 15 * ((owned[pl] ~= nil and owned[pl].Double) and 2 or 1)', 1)
    rg_server_src = rg_server_src.replace(
        'local pts = 300 * ((owned[pl] ~= nil and owned[pl].Double) and 2 or 1)',
        'local pts = 30 * ((owned[pl] ~= nil and owned[pl].Double) and 2 or 1)', 1)

    # Paintball gun SFX for breaking bones + disable Rocket whoosh SFX!
    rg_server_src = rg_server_src.replace(
        'makeSfx(torso, "CrackSfx", "rbxasset://sounds\\\\short spring sound.wav", 0.35, false)',
        'makeSfx(torso, "CrackSfx", "rbxasset://sounds\\\\paintball.wav", 0.65, false)')
    rg_server_src = rg_server_src.replace(
        'makeSfx(torso, "JetpackSfx", "rbxasset://sounds\\\\Rocket whoosh 01.wav", 0.5, true)',
        '-- JetpackSfx removed')

    # Replace Shop upgrades: Self-Destruct (40), Super Fling (80), Double Points (120)
    old_shop = """local SHOP = {
\tJetpack = { cost = 300, hint = "JETPACK" },
\tPlating = { cost = 200, hint = "PLATING (fall damage -50%)" },
\tDouble = { cost = 400, hint = "DOUBLE POINTS" },
}"""
    new_shop = """local SHOP = {
\tExplode = { cost = 200, hint = "SELF-DESTRUCT" },
\tSuperFling = { cost = 400, hint = "SUPER FLING" },
\tGore = { cost = 500, hint = "3X LIMB TEAROFFS" },
\tDouble = { cost = 600, hint = "2X POINTS" },
}"""
    assert old_shop in rg_server_src, 'SHOP anchor missing'
    rg_server_src = rg_server_src.replace(old_shop, new_shop, 1)

    old_jet_give = """\tif kind == "Jetpack" then
\t\tpcall(function()
\t\t\tlocal templates = workspace:FindFirstChild("Templates")
\t\t\tlocal tpl = templates ~= nil and findChild(templates, "Jetpack") or nil
\t\t\tlocal bp = findChild(player, "Backpack")
\t\t\tif tpl ~= nil and bp ~= nil then
\t\t\t\tlocal c = tpl:Clone()
\t\t\t\tc.Parent = bp
\t\t\tend
\t\tend)
\tend"""
    new_dest_give = """\tif kind == "Explode" or kind == "SuperFling" then
\t\tpcall(function()
\t\t\tlocal templates = workspace:FindFirstChild("Templates")
\t\t\tlocal tpl = templates ~= nil and findChild(templates, kind) or nil
\t\t\tlocal bp = findChild(player, "Backpack")
\t\t\tif tpl ~= nil and bp ~= nil and not findChild(bp, tpl.Name) then
\t\t\t\ttpl:Clone().Parent = bp
\t\t\tend
\t\tend)
\tend"""
    assert old_jet_give in rg_server_src, 'Jetpack give anchor missing'
    rg_server_src = rg_server_src.replace(old_jet_give, new_dest_give, 1)

    # Also re-give owned destruction tools on respawn!
    rg_server_src = rg_server_src.replace(
        '\t\t\twireFractures(player, player.Character)',
        '\t\t\twireFractures(player, player.Character)\n\t\t\tdelay(0.4, function() local o = owned[player] local tplF = workspace:FindFirstChild("Templates") local bp = findChild(player, "Backpack") if o and tplF and bp then for _, k in ipairs({"Explode","SuperFling"}) do if o[k] then local t = findChild(tplF, k) if t and not findChild(bp, t.Name) then t:Clone().Parent = bp end end end end end)', 1)

    old_pay = """\tif st.points.Value < cfg.cost then
\t\tsetHint("LOCKED: " .. cfg.title .. " needs " .. cfg.cost .. " points (you have " .. st.points.Value .. ")")
\t\treturn
\tend
\tst.points.Value = st.points.Value - cfg.cost"""
    new_pay = """\tif unlocked[player] == nil then unlocked[player] = {} end
\tif cfg.cost > 0 and not unlocked[player][levelName] then
\t\tif st.points.Value < cfg.cost then
\t\t\tsetHint("LOCKED: " .. cfg.title .. " needs " .. cfg.cost .. " points (you have " .. st.points.Value .. ")")
\t\t\treturn
\t\tend
\t\tst.points.Value = st.points.Value - cfg.cost
\t\tunlocked[player][levelName] = true
\t\tsetHint("UNLOCKED " .. cfg.title .. "!")
\tend"""
    assert old_pay in rg_server_src
    rg_server_src = rg_server_src.replace(old_pay, new_pay, 1)

    # 2b. Gate Plinko bin scoring so players must unlock L2 (prevents walking in from Plaza to farm points!)
    old_bin = """local function awardBin(pl, binName)
\tif plinkoLast[pl] ~= nil and tick() - plinkoLast[pl] < 3 then return end"""
    new_bin = """local function awardBin(pl, binName)
\tif unlocked[pl] == nil or not unlocked[pl].L2 then setHint("Unlock Giant Plinko (250 pts) to score in Plinko Bins!") return end
\tif plinkoLast[pl] ~= nil and tick() - plinkoLast[pl] < 3 then return end
\tdelay(0.15, function() local c = pl.Character local h = c and findChild(c, "Humanoid") if h and h.Health > 0 then h.Health = 0 pcall(function() c:BreakJoints() end) end end)"""
    assert old_bin in rg_server_src, 'awardBin anchor missing'
    rg_server_src = rg_server_src.replace(old_bin, new_bin, 1)

    # Rare limb break-off + classic 2008 Plate-formFactor studded blood (3x fewer parts, plates only)
    blood_helper = """local bloodPool = {}
local function addBloodPool(p, life)
\ttable.insert(bloodPool, p)
\twhile #bloodPool > 320 do
\t\tlocal old = table.remove(bloodPool, 1)
\t\tpcall(function() old.Parent = nil end)
\tend
\tdelay(life or 8, function() pcall(function() p.Parent = nil end) end)
end
local function splurtBlood(origin, char, count, baseVel)
\tlocal nDrop = count or 4
\tlocal bv = baseVel or Vector3.new(0, 0, 0)
\tfor i = 1, nDrop do
\t\tpcall(function()
\t\t\tlocal b = Instance.new("Part")
\t\t\tb.Name = "BloodDrop"
\t\t\tb.Shape = 1
\t\t\tif not trySet(b, "formFactor", 2) then trySet(b, "FormFactor", 2) end
\t\t\tb.Size = Vector3.new(0.5, 0.4, 0.5)
\t\t\tb.BrickColor = BrickColor.new(21)
\t\t\tb.TopSurface = 3
\t\t\tb.BottomSurface = 4
\t\t\tb.CanCollide = true
\t\t\ttrySet(b, "Elasticity", 0.25)
\t\t\tb.CFrame = CFrame.new(origin + Vector3.new((math.random()-0.5)*0.7, (math.random()-0.5)*0.7, (math.random()-0.5)*0.7))
\t\t\tb.Velocity = bv + Vector3.new(math.random(-20, 20), math.random(12, 32), math.random(-20, 20))
\t\t\tb.Parent = workspace
\t\t\taddBloodPool(b, 8)
\t\tend)
\tend
end
local function gushBlood(srcPart, char, secs, perTick)
\tspawn(function()
\t\tlocal tEnd = tick() + (secs or 4.5)
\t\twhile tick() < tEnd and srcPart ~= nil and srcPart.Parent ~= nil do
\t\t\tsplurtBlood(srcPart.Position, char, perTick or 3, tryGet(srcPart, "Velocity"))
\t\t\twait(0.09)
\t\tend
\tend)
end
local function trySeverLimb(player, char, partName, speed)
\tlocal hasGore = (owned[player] ~= nil and owned[player].Gore == true)
\tlocal minSpd = hasGore and 78 or 95
\tlocal chance = hasGore and 0.66 or 0.22
\tif speed >= 80 and speed < minSpd and math.random() < (hasGore and 0.6 or 0.35) then
\t\tlocal p = findChild(char, partName)
\t\tif p then gushBlood(p, char, 1.4, hasGore and 3 or 2) end
\t\treturn
\tend
\tif speed < minSpd or math.random() > chance then return end
\tif partName ~= "Left Arm" and partName ~= "Right Arm" and partName ~= "Left Leg" and partName ~= "Right Leg" then return end
\tlocal part = findChild(char, partName)
\tlocal torso = findChild(char, "Torso")
\tif part == nil or torso == nil then return end
\tif findChild(part, "Severed") ~= nil then return end
\tlocal tag = Instance.new("BoolValue")
\ttag.Name = "Severed"
\ttag.Value = true
\ttag.Parent = part
\t-- Detach any motor/rotate joint holding this limb
\tfor _, j in ipairs(torso:GetChildren()) do
\t\tpcall(function() if j.Part1 == part or j.Part0 == part then j.Parent = nil end end)
\tend
\tfor _, w in ipairs(char:GetChildren()) do
\t\tif w.Name == "RagdollSocket" then
\t\t\tfor _, j in ipairs(w:GetChildren()) do
\t\t\t\tpcall(function() if j.Part1 == part or j.Part0 == part then j.Parent = nil w.Parent = nil end end)
\t\t\tend
\t\tend
\tend
\tpcall(function() part.CanCollide = true part.Velocity = torso.Velocity + Vector3.new(math.random(-25, 25), 24, math.random(-25, 25)) end)
\tsplurtBlood(part.Position, char, hasGore and 12 or 8, torso.Velocity)
\tgushBlood(torso, char, hasGore and 5.5 or 4.5, hasGore and 4 or 3)
\tgushBlood(part, char, 2.8, 2)
\tsetHint(partName .. " RIPPED OFF!!")
end
local function registerFracture(player, char, partName, speed)"""
    assert 'local function registerFracture(player, char, partName, speed)' in rg_server_src
    rg_server_src = rg_server_src.replace('local function registerFracture(player, char, partName, speed)', blood_helper, 1)
    rg_server_src = rg_server_src.replace(
        '\tif part ~= nil then\n\t\tlocal orig = tryGet(part, "BrickColor")',
        '\ttrySeverLimb(player, char, partName, speed)\n\tif part ~= nil then\n\t\tlocal orig = tryGet(part, "BrickColor")', 1)

    # 3. Replace Motor Blender with 3x faster BodyPosition + BodyAngularVelocity + all 12 stacked blades!
    old_blades = 'for _, bn in ipairs({ "BlenderBlade1", "BlenderBlade2" }) do'
    new_blades = 'for _, bn in ipairs({ "BlenderBlade1", "BlenderBlade2", "BlenderBlade3", "BlenderBlade4", "BlenderBlade5", "BlenderBlade6", "BlenderBlade7", "BlenderBlade8", "BlenderBlade9", "BlenderBlade10", "BlenderBlade11", "BlenderBlade12" }) do'
    assert old_blades in rg_server_src, 'BlenderBlade list missing'
    rg_server_src = rg_server_src.replace(old_blades, new_blades, 1)

    old_motor = """\tlocal m = Instance.new("Motor")
\tm.Name = "BlenderSpin"
\tm.Part0 = base
\tm.Part1 = hub
\tlocal piv = CFrame.new(hub.Position) * (CFrame.Angles or CFrame.fromEulerAnglesXYZ)(math.pi / 2, 0, 0)
\tlocal ok0, c0 = pcall(function() return base.CFrame:inverse() * piv end)
\tif ok0 then m.C0 = c0 end
\tlocal ok1, c1 = pcall(function() return hub.CFrame:inverse() * piv end)
\tif ok1 then m.C1 = c1 end
\tfor _, n in ipairs({ "MaxVelocity", "maxVelocity" }) do
\t\tif trySet(m, n, 4) then break end
\tend
\tm.Parent = base
\tspawn(function()
\t\twhile hub.Parent ~= nil do
\t\t\tlocal t = tick() * 2.2
\t\t\tif not trySet(m, "DesiredAngle", t) then trySet(m, "desiredAngle", t) end
\t\t\twait()
\t\tend
\tend)"""
    new_motor = """\tlocal bp = Instance.new("BodyPosition")
\tbp.Name = "BlenderHold"
\tbp.position = hub.Position
\tbp.maxForce = Vector3.new(1e8, 1e8, 1e8)
\tbp.P = 80000
\tbp.D = 2500
\tbp.Parent = hub
\tlocal bav = Instance.new("BodyAngularVelocity")
\tbav.Name = "BlenderSpin"
\tbav.angularvelocity = Vector3.new(0, 5.2, 0)
\tbav.maxTorque = Vector3.new(1e8, 1e8, 1e8)
\tbav.P = 80000
\tbav.Parent = hub"""
    assert old_motor in rg_server_src, 'Blender Motor anchor missing'
    rg_server_src = rg_server_src.replace(old_motor, new_motor, 1)

    # 4. Remove all 4 Crash-Test Dummies (user requested removal)
    old_dummies = (
        'makeDummy("CrashDummyStairs", Vector3.new(-3050, 8, 0))\n'
        'makeDummy("CrashDummySummit", Vector3.new(2980, 3090, 40))\n'
        'makeDummy("CrashDummyPlinko", Vector3.new(-1500, 8, -880))\n'
        'makeDummy("CrashDummyBlender", Vector3.new(1200, 10, 910))'
    )
    assert old_dummies in rg_server_src
    rg_server_src = rg_server_src.replace(old_dummies, '-- Crash dummies removed', 1)

    # 4b. Fix multiplayer teleport-death in goLevel: update spawnTimes, use MoveTo (never breaks joints), clear velocity!
    old_golevel_tp = """\tpcall(function()
\t\tlocal c = player.Character
\t\tlocal t = c ~= nil and findChild(c, "Torso") or nil
\t\tif t ~= nil and pad ~= nil then
\t\t\tlocal d = (pad.Position + Vector3.new(0, 4, 0)) - t.CFrame.p
\t\t\tfor _, p in ipairs(c:GetChildren()) do
\t\t\t\tlocal ok = pcall(function() return p.Position end)
\t\t\t\tif ok then p.CFrame = p.CFrame + d end
\t\t\tend
\t\tend
\tend)"""
    new_golevel_tp = """\tspawnTimes[player] = tick()
\tpcall(function()
\t\tlocal c = player.Character
\t\tif c ~= nil and pad ~= nil then
\t\t\tc:MoveTo(pad.Position + Vector3.new(0, 4.5, 0))
\t\t\tlocal t = findChild(c, "Torso")
\t\t\tif t ~= nil then t.Velocity = Vector3.new(0, 0, 0) t.RotVelocity = Vector3.new(0, 0, 0) end
\t\tend
\tend)"""
    assert old_golevel_tp in rg_server_src, 'goLevel tp anchor missing'
    rg_server_src = rg_server_src.replace(old_golevel_tp, new_golevel_tp, 1)

    # 5. Die on hitting map edge, hitting ground/end of Stairs/Mountain (ONLY after actually being high up!), OR staying still while ragdolled for 5s
    edge_still_lua = """
-- Map edge kill + instant splat on Stairs/Mountain ground (requires wasHigh so MP portal teleport never kills!) + auto-respawn when ragdolled & still for 5s
spawn(function()
\tlocal stillAt = {}
\tlocal wasHigh = {}
\twhile true do
\t\twait(0.25)
\t\tfor _, pl in ipairs(Players:GetChildren()) do
\t\t\tlocal c = pl.Character
\t\t\tlocal h = c and findChild(c, "Humanoid")
\t\t\tlocal t = c and findChild(c, "Torso")
\t\t\tif h and t and h.Health > 0 then
\t\t\t\tlocal pos = t.Position
\t\t\t\tlocal age = tick() - (spawnTimes[pl] or 0)
\t\t\t\tlocal pAge = tick() - (portalLast[pl] or 0)
\t\t\t\tif age < 1.5 or pAge < 1.5 then wasHigh[pl] = nil end
\t\t\t\tif pos.y > 42 then wasHigh[pl] = true end
\t\t\t\tlocal tc = pl.TeamColor
\t\t\t\tlocal onStairsTeam = (tc == BrickColor.new(21))
\t\t\t\tlocal onMtnTeam = (tc == BrickColor.new(37))
\t\t\t\tlocal hitStairsEnd = onStairsTeam and wasHigh[pl] == true and age > 3.5 and pAge > 3.5 and pos.y < 10 and pos.x > -66
\t\t\t\tlocal hitMtnGround = onMtnTeam and wasHigh[pl] == true and age > 3.5 and pAge > 3.5 and pos.y < 14
\t\t\t\tif math.abs(pos.x) > 316 or math.abs(pos.z) > 316 or pos.y < -20 or hitStairsEnd or hitMtnGround then
\t\t\t\t\th.Health = 0
\t\t\t\t\tpcall(function() c:BreakJoints() end)
\t\t\t\t\tstillAt[pl] = nil
\t\t\t\t\twasHigh[pl] = nil
\t\t\t\telse
\t\t\t\t\tlocal rag = (findChild(c, "Ragdoll") ~= nil and findChild(c, "Ragdoll").className == "BoolValue" and findChild(c, "Ragdoll").Value == true) or (tryGet(h, "Sit") == true)
\t\t\t\t\tlocal spd = (tryGet(t, "Velocity") or Vector3.new(0,0,0)).magnitude
\t\t\t\t\tif rag and spd < 1.8 then
\t\t\t\t\t\tif stillAt[pl] == nil then stillAt[pl] = tick()
\t\t\t\t\t\telseif tick() - stillAt[pl] >= 5.0 then
\t\t\t\t\t\t\th.Health = 0
\t\t\t\t\t\t\tpcall(function() c:BreakJoints() end)
\t\t\t\t\t\t\tstillAt[pl] = nil
\t\t\t\t\t\t\twasHigh[pl] = nil
\t\t\t\t\t\tend
\t\t\t\t\telse
\t\t\t\t\t\tstillAt[pl] = nil
\t\t\t\t\tend
\t\t\t\tend
\t\t\telse
\t\t\t\tstillAt[pl] = nil
\t\t\t\twasHigh[pl] = nil
\t\t\tend
\t\tend
\tend
end)
-- Animated Fountain water droplets shooting out of FountainSpire!
spawn(function()
\tlocal nozzle = workspace:FindFirstChild("FountainSpire")
\tif nozzle == nil then return end
\twhile nozzle.Parent ~= nil do
\t\twait(0.22)
\t\tpcall(function()
\t\t\tlocal drop = Instance.new("Part")
\t\t\tdrop.Name = "FountainDrop"
\t\t\tdrop.Shape = 0
\t\t\tdrop.Size = Vector3.new(1.1, 1.1, 1.1)
\t\t\tdrop.BrickColor = BrickColor.new(45)
\t\t\tdrop.Transparency = 0.25
\t\t\tdrop.CanCollide = false
\t\t\tdrop.TopSurface = 0
\t\t\tdrop.BottomSurface = 0
\t\t\tdrop.CFrame = CFrame.new(nozzle.Position + Vector3.new(0, 1.2, 0))
\t\t\tlocal ang = math.random() * 6.283
\t\t\tlocal spd = 8 + math.random() * 6
\t\t\tdrop.Velocity = Vector3.new(math.cos(ang) * spd, 22 + math.random() * 8, math.sin(ang) * spd)
\t\t\tdrop.Parent = workspace
\t\t\tdelay(1.3, function() pcall(function() drop.Parent = nil end) end)
\t\tend)
\tend
end)
"""
    rg_server_src = rg_server_src + edge_still_lua

    rg_script_xml = (
        f'<Item class="Script" referent="{nxt()}"><Properties>'
        f'<bool name="Disabled">false</bool>'
        f'<string name="Name">RGServerMain</string>'
        f'<ProtectedString name="Source">{escape(rg_server_src)}</ProtectedString>'
        f'</Properties></Item>'
    )

    map_parts = build_map()
    lighting_xml = (
        f'<Item class="Lighting" referent="{nxt()}"><Properties>'
        f'<Color3 name="Ambient">4286611584</Color3>'
        f'<float name="Brightness">1.1</float>'
        f'<string name="Name">Lighting</string>'
        f'<string name="TimeOfDay">14:00:00</string>'
        f'</Properties></Item>'
    )

    # Upgrade StarterPack/Ragdoll/RGToolClient:
    # 1) Centered hip sockets (legs sit cleanly under Torso, no outward splay!) + calm damping
    # 2) Fix auto-ragdoll on respawn (tp == char + 1.2s spawn grace)
    # 3) Remove FallWhistle Rocket whoosh sound!
    old_hinge = """\t\t\t-- single free Rotate hinge at the same frames (calmest in probes)
\t\t\tlocal h1 = Instance.new("Rotate")
\t\t\th1.Name = rec.name
\t\t\th1.Part0 = rec.p0
\t\t\th1.Part1 = rec.p1
\t\t\th1.C0 = rec.c0
\t\t\th1.C1 = rec.c1
\t\t\th1.Parent = rec.p0
\t\t\trec.hinges = { h1 }"""
    new_hinge = """\t\t\t-- Calm 2-DOF ball-socket gimbal for arms and legs: centered hip pivot (no splayed legs) + light damping
\t\t\tlocal isLimb = (rec.name ~= "Neck")
\t\t\tpcall(function() rec.p1.RotVelocity = Vector3.new(0, 0, 0) end)
\t\t\tif isLimb then
\t\t\t\tlocal isHip = (rec.name == "Left Hip" or rec.name == "Right Hip")
\t\t\t\tlocal useC0 = rec.c0
\t\t\t\tif rec.name == "Left Hip" then useC0 = CFrame.new(-0.5, -1, 0)
\t\t\t\telseif rec.name == "Right Hip" then useC0 = CFrame.new(0.5, -1, 0) end
\t\t\t\tlocal worldPiv = rec.p0.CFrame * useC0
\t\t\t\tlocal bead = Instance.new("Part")
\t\t\t\tbead.Name = "RagdollSocket"
\t\t\t\tbead.Size = Vector3.new(0.4, 0.4, 0.4)
\t\t\t\tbead.Transparency = 1
\t\t\t\tbead.CanCollide = false
\t\t\t\tbead.TopSurface = 0
\t\t\t\tbead.BottomSurface = 0
\t\t\t\tbead.CFrame = worldPiv
\t\t\t\tbead.Velocity = rec.p0.Velocity
\t\t\t\tbead.RotVelocity = Vector3.new(0, 0, 0)
\t\t\t\tbead.Parent = char
\t\t\t\tlocal rot90 = (CFrame.Angles or CFrame.fromEulerAnglesXYZ)(0, math.pi / 2, 0)
\t\t\t\tlocal h1 = Instance.new("Rotate")
\t\t\t\th1.Name = rec.name .. "_X"
\t\t\t\th1.Part0 = rec.p0
\t\t\t\th1.Part1 = bead
\t\t\t\th1.C0 = useC0
\t\t\t\th1.C1 = CFrame.new()
\t\t\t\th1.Parent = rec.p0
\t\t\t\tlocal curC1 = isHip and CFrame.new(0, 1, 0) or rec.c1
\t\t\t\tif not isHip then pcall(function() curC1 = rec.p1.CFrame:inverse() * worldPiv end) end
\t\t\t\tlocal h2 = Instance.new("Rotate")
\t\t\t\th2.Name = rec.name .. "_Z"
\t\t\t\th2.Part0 = bead
\t\t\t\th2.Part1 = rec.p1
\t\t\t\th2.C0 = rot90
\t\t\t\th2.C1 = curC1 * rot90
\t\t\t\th2.Parent = bead
\t\t\t\tlocal damp = Instance.new("BodyAngularVelocity")
\t\t\t\tdamp.Name = "RagdollDamp"
\t\t\t\tdamp.angularvelocity = Vector3.new(0, 0, 0)
\t\t\t\tlocal mt = isHip and 360 or 220
\t\t\t\tdamp.maxTorque = Vector3.new(mt, mt, mt)
\t\t\t\tdamp.P = isHip and 35 or 22
\t\t\t\tdamp.Parent = rec.p1
\t\t\t\trec.hinges = { h1, h2, bead, damp }
\t\t\telse
\t\t\t\tlocal h1 = Instance.new("Rotate")
\t\t\t\th1.Name = rec.name
\t\t\t\th1.Part0 = rec.p0
\t\t\t\th1.Part1 = rec.p1
\t\t\t\th1.C0 = rec.c0
\t\t\t\th1.C1 = rec.c1
\t\t\t\th1.Parent = rec.p0
\t\t\t\trec.hinges = { h1 }
\t\t\tend"""
    assert old_hinge in starterpack_xml, 'RGToolClient hinge anchor missing'
    starterpack_xml = starterpack_xml.replace(old_hinge, new_hinge, 1)

    # Fix stuck-limb ragdoll glitch on get-up: snap Motor C0/C1 cleanly to original rec.c0/rec.c1 (no broken blendFrame) & skip Severed limbs!
    old_restore = """\t\t\trec.obj.Part0 = rec.p0
\t\t\trec.obj.Part1 = rec.p1
\t\t\tif rec.c1 ~= nil then rec.obj.C1 = rec.c1 end
\t\t\tlocal adj = nil
\t\t\tlocal ok = pcall(function() adj = rec.p0.CFrame:inverse() * rec.p1.CFrame * rec.c1 end)
\t\t\tif ok and adj ~= nil then rec.obj.C0 = adj else adj = rec.c0 end
\t\t\trec.obj.Parent = rec.p0
\t\t\tlocal maxVel = rec.maxVel
\t\t\tif maxVel ~= nil then
\t\t\t\ttrySet(rec.obj, "MaxVelocity", maxVel)
\t\t\t\ttrySet(rec.obj, "maxVelocity", maxVel)
\t\t\tend
\t\t\titems[#items + 1] = { obj = rec.obj, from = adj, to = rec.c0 }"""
    new_restore = """\t\t\tif rec.p1 ~= nil and findChild(rec.p1, "Severed") == nil then
\t\t\t\trec.obj.Part0 = rec.p0
\t\t\t\trec.obj.Part1 = rec.p1
\t\t\t\tif rec.c0 ~= nil then rec.obj.C0 = rec.c0 end
\t\t\t\tif rec.c1 ~= nil then rec.obj.C1 = rec.c1 end
\t\t\t\ttrySet(rec.obj, "DesiredAngle", 0)
\t\t\t\ttrySet(rec.obj, "CurrentAngle", 0)
\t\t\t\trec.obj.Parent = rec.p0
\t\t\t\tlocal maxVel = rec.maxVel
\t\t\t\tif maxVel ~= nil then
\t\t\t\t\ttrySet(rec.obj, "MaxVelocity", maxVel)
\t\t\t\t\ttrySet(rec.obj, "maxVelocity", maxVel)
\t\t\t\tend
\t\t\tend"""
    assert old_restore in starterpack_xml, 'RGToolClient restore anchor missing'
    starterpack_xml = starterpack_xml.replace(old_restore, new_restore, 1)

    # Fix multiplayer ragdoll fling while keeping smooth limb collision: parent RagdollCollider inside char (not workspace!)
    old_coll = """\t\t\tcol.CFrame = limb.part.CFrame
\t\t\tcol.Parent = workspace"""
    new_coll = """\t\t\tcol.CFrame = limb.part.CFrame
\t\t\tcol.Parent = char"""
    assert old_coll in starterpack_xml, 'RGToolClient collider parent anchor missing'
    starterpack_xml = starterpack_xml.replace(old_coll, new_coll, 1)

    # Fix auto-ragdoll on respawn: check tp == char + 1.2s spawn grace
    old_eq = """\t\t\t\tboundChar = char
\t\t\t\tragdoll = false
\t\t\t\tequipHeld = false
\t\t\t\tgetup = nil
\t\t\t\trig = scanRig(char)
\t\t\tend
\t\t\tif rig == nil then rig = scanRig(char) end
\t\t\tif rig ~= nil then
\t\t\t\tlocal tp = Tool.Parent
\t\t\t\tif tp ~= nil and tp.className == "Model" then
\t\t\t\t\tequipHeld = true   -- equipped/selected (any item class)"""
    new_eq = """\t\t\t\tboundChar = char
\t\t\t\tragdoll = false
\t\t\t\tequipHeld = false
\t\t\t\tgetup = nil
\t\t\t\t_G.__RG_SPAWN = tick()
\t\t\t\trig = scanRig(char)
\t\t\t\tlocal bp0 = findChild(player, "Backpack")
\t\t\t\tif bp0 ~= nil and Tool.Parent == char then pcall(function() Tool.Parent = bp0 end) end
\t\t\tend
\t\t\tif rig == nil then rig = scanRig(char) end
\t\t\tif rig ~= nil then
\t\t\t\tlocal tp = Tool.Parent
\t\t\t\tif _G.__RG_SPAWN ~= nil and tick() - _G.__RG_SPAWN &lt; 1.2 then
\t\t\t\t\tequipHeld = false
\t\t\t\telseif tp == char or (_G.__RG_FORCE_RAG ~= nil and tick() &lt; _G.__RG_FORCE_RAG) or findChild(char, "SuperFling") ~= nil or findChild(char, "Explode") ~= nil then
\t\t\t\t\tequipHeld = true   -- equipped on current live character (or kept active during SuperFling/Explode)"""
    assert old_eq in starterpack_xml, 'RGToolClient equip anchor missing'
    starterpack_xml = starterpack_xml.replace(old_eq, new_eq, 1)

    # Disable FallWhistle rocket whoosh sound
    assert 'Rocket whoosh 01.wav' in starterpack_xml, 'FallWhistle anchor missing'
    starterpack_xml = starterpack_xml.replace('trySet(wsfx, "Volume", 0.45)', 'trySet(wsfx, "Volume", 0)', 1)
    starterpack_xml = starterpack_xml.replace('wsfx.SoundId = "rbxasset://sounds\\\\Rocket whoosh 01.wav"', 'wsfx.SoundId = ""', 1)

    # Helper: reliable 2008 Tool (polling Tool.Parent == char, same pattern as RGToolClient!)
    def make_tool_xml(name, src_lua):
        return (
            f'<Item class="Tool" referent="{nxt()}"><Properties>'
            '<bool name="CanBeDropped">false</bool>'
            '<bool name="Enabled">true</bool>'
            f'<string name="Name">{escape(name)}</string>'
            '<Content name="TextureId"><null></null></Content>'
            '</Properties>'
            + part_xml('Handle', 0, 0, 0, 0.2, 0.2, 0.2, C_WHITE, anchored=False, can_collide=False, trans=1.0, top=0, bot=0)
            + f'<Item class="LocalScript" referent="{nxt()}"><Properties>'
            '<bool name="Disabled">false</bool>'
            f'<string name="Name">{escape(name)}Client</string>'
            f'<ProtectedString name="Source">{escape(src_lua)}</ProtectedString>'
            '</Properties></Item></Item>'
        )

    explode_lua = (
        'local tool = script.Parent\n'
        'local pl = game:GetService("Players").LocalPlayer\n'
        'local last = 0\n'
        'while tool.Parent ~= nil do\n'
        '  wait(0.1)\n'
        '  local c = pl and pl.Character\n'
        '  if c and tool.Parent == c and tick() - last > 2.5 then\n'
        '    last = tick()\n'
        '    local t = c:FindFirstChild("Torso")\n'
        '    if t then\n'
        '      local ex = Instance.new("Explosion")\n'
        '      ex.BlastRadius = 18\n'
        '      ex.BlastPressure = 900000\n'
        '      ex.Position = t.Position - Vector3.new(0, 2, 0)\n'
        '      ex.Parent = workspace\n'
        '      local bv = Instance.new("BodyVelocity")\n'
        '      bv.velocity = Vector3.new(math.random(-60, 60), 120, math.random(-60, 60))\n'
        '      bv.maxForce = Vector3.new(500000, 500000, 500000)\n'
        '      bv.Parent = t\n'
        '      delay(0.3, function() pcall(function() bv.Parent = nil end) end)\n'
        '    end\n'
        '    local bp = pl:FindFirstChild("Backpack")\n'
        '    if bp then pcall(function() tool.Parent = bp end) end\n'
        '  end\n'
        'end\n'
    )
    fling_lua = (
        'local tool = script.Parent\n'
        'local pl = game:GetService("Players").LocalPlayer\n'
        'local last = 0\n'
        'while tool.Parent ~= nil do\n'
        '  wait(0.05)\n'
        '  local c = pl and pl.Character\n'
        '  if c and tool.Parent == c and tick() - last > 2.0 then\n'
        '    last = tick()\n'
        '    _G.__RG_FORCE_RAG = tick() + 0.8\n'
        '    local t = c:FindFirstChild("Torso")\n'
        '    if t then\n'
        '      local cam = workspace.CurrentCamera\n'
        '      local lv = (cam and cam.CoordinateFrame.lookVector) or t.CFrame.lookVector\n'
        '      local flat = Vector3.new(lv.x, 0, lv.z)\n'
        '      if flat.magnitude > 0.05 then lv = flat.unit else lv = t.CFrame.lookVector end\n'
        '      local bv = Instance.new("BodyVelocity")\n'
        '      bv.velocity = lv * 135 + Vector3.new(0, 95, 0)\n'
        '      bv.maxForce = Vector3.new(600000, 600000, 600000)\n'
        '      bv.Parent = t\n'
        '      delay(0.35, function() pcall(function() bv.Parent = nil end) end)\n'
        '    end\n'
        '    local bp = pl:FindFirstChild("Backpack")\n'
        '    if bp then\n'
        '      pcall(function() tool.Parent = bp end)\n'
        '      local rg = bp:FindFirstChild("Ragdoll")\n'
        '      if rg then pcall(function() rg.Parent = c end) end\n'
        '    end\n'
        '  end\n'
        'end\n'
    )
    templates_xml = (
        f'<Item class="Model" referent="{nxt()}"><Properties><string name="Name">Templates</string></Properties>\n'
        + make_tool_xml('Explode', explode_lua) + '\n'
        + make_tool_xml('SuperFling', fling_lua) + '\n'
        + '</Item>'
    )

    reset_lua = (
        'local tool = script.Parent\n'
        'local pl = game:GetService("Players").LocalPlayer\n'
        'while tool.Parent ~= nil do\n'
        '  wait(0.1)\n'
        '  local c = pl and pl.Character\n'
        '  if c and tool.Parent == c then\n'
        '    local h = c:FindFirstChild("Humanoid")\n'
        '    if h then h.Health = 0 end\n'
        '    pcall(function() c:BreakJoints() end)\n'
        '    wait(1.0)\n'
        '  end\n'
        'end\n'
    )
    reset_bin_xml = make_tool_xml('Reset', reset_lua)
    starterpack_xml = starterpack_xml.strip()
    assert starterpack_xml.endswith('</Item>'), 'unexpected StarterPack end'
    starterpack_xml = starterpack_xml[:-7] + '\n' + reset_bin_xml + '\n</Item>'

    def team_xml(name, color, auto=False):
        return (
            f'<Item class="Team" referent="{nxt()}"><Properties>'
            f'<bool name="AutoAssignable">{"true" if auto else "false"}</bool>'
            f'<string name="Name">{escape(name)}</string>'
            f'<int name="TeamColor">{color}</int>'
            '</Properties></Item>'
        )
    teams_xml = (
        f'<Item class="Teams" referent="{nxt()}"><Properties><string name="Name">Teams</string></Properties>\n'
        + team_xml('Central Plaza', C_WHITE, auto=True) + '\n'
        + team_xml('Mega Staircase', C_RED) + '\n'
        + team_xml('Giant Plinko', C_BLUE) + '\n'
        + team_xml('Ragdoll Mountain', C_GREEN) + '\n'
        + team_xml('The Blender', C_PURPLE) + '\n'
        + '</Item>'
    )

    out_xml = (
        '<roblox version="4">\n'
        f'<Item class="Workspace" referent="{nxt()}"><Properties>'
        '<string name="Name">Workspace</string>'
        '</Properties>\n'
        + '\n'.join(map_parts) + '\n'
        + templates_xml + '\n'
        + '\n'.join(sounds_xml) + '\n'
        + rg_script_xml + '\n'
        + '</Item>\n'
        + lighting_xml + '\n'
        + teams_xml + '\n'
        + starterpack_xml + '\n'
        + '</roblox>\n'
    )

    RBXL.write_text(out_xml, encoding='utf-8')
    econ_p = ROOT / 'work/wasm-client/economy.json'
    econ = json.loads(econ_p.read_text('utf-8'))
    for u in econ.get('uploads', []):
        if u.get('file') == 'games/uploads/8dfb10ae9bb10bd1/ragdoll-simulator-eb4114.rbxl':
            u['bytes'] = RBXL.stat().st_size
            u['time'] = int(__import__('time').time() * 1000)
    econ_p.write_text(json.dumps(econ, indent=1), encoding='utf-8')
    print(f'WROTE {RBXL} ({len(map_parts)} parts, {len(out_xml):,} bytes)')

if __name__ == '__main__':
    main()
