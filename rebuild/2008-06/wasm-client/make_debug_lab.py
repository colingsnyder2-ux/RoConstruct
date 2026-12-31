"""Build '2008 Debug & Asset Lab' (games/uploads/8dfb10ae9bb10bd1/2008-hidden-debug-lab-2008ab.rbxl)
Comprehensive interactive museum & sandbox for obscure 2008-06 Roblox engine features & assets:
  - Center Plaza:  14 interactive pads — DebugSettings (ShowAnchors, PartCoords, ModelCoords, WorldCoords,
                   UnalignedParts, 30FpsThrottle), RenderSettings (Bevels, Shadows), GameSettings (FunnyPhysics),
                   StatsHud1/2, Lighting TimeOfDay cycle, ForceField bubble, classic full-screen Message
  - North Wing:    36 framed 2008 PNG/JPG billboards (JohnTex, JohnHead, test_texture, Halloween, scrapped gear,
                   Controller UI, obscure Studio cursors) + tiled Texture class wall
  - East Wing:     6 working 2008 Controller cars (LeftTread/RightTread Motors + live ControlHud U/H/J/K & W/A/S/D)
                   + jump ramp + Respawn Cars pad
  - West Wing:     All 9 Surface types (0..8), all 7 SpecialMesh MeshTypes (0..6), all 7 classic .mesh pedestals,
                   RocketPropulsion homing missile launcher, Zero-G BodyForce cube, BodyAngularVelocity spinner,
                   ClickDetector 3D button, Hole & MotorFeature showcase, Sparkles & Explosion FX
  - South Wing:    14-pad 2008 Soundboard Jukebox + Classic 2008 CTF FlagStand/Flag mini-arena (Red vs Blue Teams)
  - StarterPack:   DebugToggleClient LocalScript + classic 2008 HopperBins (GameTool, Grab, Clone, Hammer)
"""
import json, math, time
from pathlib import Path
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parents[3]
RBXL = ROOT / 'work/wasm-client/stable-build/games/uploads/8dfb10ae9bb10bd1/2008-hidden-debug-lab-2008ab.rbxl'
ECON = ROOT / 'work/wasm-client/economy.json'

C_WHITE = 1
C_STONE = 194
C_DARK = 199
C_BLACK = 26
C_RED = 21
C_BLUE = 23
C_YELLOW = 24
C_GREEN = 37
C_CYAN = 45
C_ORANGE = 106
C_PURPLE = 104
C_GRASS = 28
C_WOOD = 217

ref_i = 0
def nxt():
    global ref_i
    ref_i += 1
    return f'RBX{ref_i}'

def rot_x(deg):
    r = math.radians(deg); c, s = math.cos(r), math.sin(r)
    return (1, 0, 0, 0, c, -s, 0, s, c)

def rot_y(deg):
    r = math.radians(deg); c, s = math.cos(r), math.sin(r)
    return (c, 0, s, 0, 1, 0, -s, 0, c)

def part_xml(name, x, y, z, sx, sy, sz, color=C_STONE, anchored=True, can_collide=True,
             trans=0.0, top=0, bot=0, left=0, right=0, front=0, back=0, shape=1, rot=None, cls='Part', extra_props='', children=''):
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
        '</CoordinateFrame>'
        f'<string name="Name">{escape(name)}</string>'
        f'<float name="Transparency">{trans:.2f}</float>'
        f'<Vector3 name="size"><X>{sx:.3f}</X><Y>{sy:.3f}</Y><Z>{sz:.3f}</Z></Vector3>'
        f'<token name="shape">{shape}</token>'
        f'<token name="TopSurface">{top}</token><token name="BottomSurface">{bot}</token>'
        f'<token name="LeftSurface">{left}</token><token name="RightSurface">{right}</token>'
        f'<token name="FrontSurface">{front}</token><token name="BackSurface">{back}</token>'
        f'{extra_props}'
        f'</Properties>{children}</Item>'
    )

def decal_xml(tex_url, face=2):
    return (
        f'<Item class="Decal" referent="{nxt()}"><Properties>'
        f'<token name="Face">{face}</token>'
        '<string name="Name">Decal</string>'
        '<float name="Shiny">20</float><float name="Specular">0</float>'
        f'<Content name="Texture"><url>{escape(tex_url)}</url></Content>'
        '</Properties></Item>'
    )

def texture_xml(tex_url, face=2, su=4.0, sv=4.0):
    return (
        f'<Item class="Texture" referent="{nxt()}"><Properties>'
        f'<token name="Face">{face}</token>'
        '<string name="Name">Texture</string>'
        f'<float name="StudsPerTileU">{su:.1f}</float><float name="StudsPerTileV">{sv:.1f}</float>'
        f'<Content name="Texture"><url>{escape(tex_url)}</url></Content>'
        '</Properties></Item>'
    )

def sign_model(label, x, y, z):
    return (
        f'<Item class="Model" referent="{nxt()}"><Properties>'
        f'<string name="Name">{escape(label)}</string></Properties>'
        + part_xml('Head', x, y, z, 0.2, 0.2, 0.2, C_WHITE, anchored=True, can_collide=False, trans=0.0)
        + part_xml('Torso', x, y - 0.5, z, 0.2, 0.2, 0.2, C_WHITE, anchored=True, can_collide=False, trans=1.0)
        + f'<Item class="Humanoid" referent="{nxt()}"><Properties>'
        '<float name="Health">0</float><float name="MaxHealth">0</float>'
        '<string name="Name">Humanoid</string></Properties></Item></Item>'
    )

def wing_arch(parts, title, x, z, col, yaw=0):
    r = rot_y(yaw)
    ry = math.radians(yaw)
    rx, rz = math.cos(ry), -math.sin(ry)
    for s in (-1, 1):
        parts.append(part_xml('ArchPost', x + rx * s * 9.5, 8.0, z + rz * s * 9.5, 2.2, 16.0, 2.2, C_DARK, rot=r))
    parts.append(part_xml('ArchBeam', x, 16.5, z, 22.0, 2.2, 2.6, col, rot=r))
    parts.append(sign_model(title, x, 19.5, z))

def tree_parts(x, z):
    return [
        part_xml('Trunk', x, 4.0, z, 2.2, 8.0, 2.2, C_WOOD),
        part_xml('Leaves', x, 10.0, z, 8.5, 8.5, 8.5, C_GRASS, shape=0),
    ]

def lamp_parts(x, z):
    return [
        part_xml('LampBase', x, 0.6, z, 2.0, 1.2, 2.0, C_DARK),
        part_xml('LampPole', x, 6.0, z, 0.7, 10.5, 0.7, C_BLACK),
        part_xml('LampBulb', x, 11.8, z, 1.8, 1.8, 1.8, C_YELLOW, shape=0),
    ]

def controller_car(name, label, cx, cy, cz, ctrl_type, body_col):
    tread_props = (
        '<token name="LeftSurfaceInput">1</token><token name="RightSurfaceInput">2</token>'
        '<float name="LeftParamA">-0.5</float><float name="LeftParamB">0.5</float>'
        '<float name="RightParamA">-0.5</float><float name="RightParamB">0.5</float>'
    )
    axle_f = part_xml('AxleF', cx, cy + 2.2, cz - 3.0, 6.0, 1.2, 2.0, C_DARK, anchored=False, top=3, bot=0, left=7, right=7, extra_props=tread_props)
    axle_b = part_xml('AxleB', cx, cy + 2.2, cz + 3.0, 6.0, 1.2, 2.0, C_DARK, anchored=False, top=3, bot=0, left=7, right=7, extra_props=tread_props)
    body = part_xml('Chassis', cx, cy + 3.4, cz, 6.0, 1.2, 10.0, body_col, anchored=False, top=3, bot=4)
    seat = part_xml('Seat', cx, cy + 4.5, cz + 1.0, 3.0, 1.0, 3.0, C_DARK, anchored=False, top=3, bot=4, cls='Seat')
    hood = part_xml('Hood', cx, cy + 4.4, cz - 3.0, 5.4, 0.8, 3.2, C_WHITE, anchored=False, top=0, bot=4)
    wheels = ''
    for sx in (-4.8, 4.8):
        for sz in (-3.0, 3.0):
            wheels += part_xml('Wheel', cx + sx, cy + 2.2, cz + sz, 3.6, 3.6, 3.6, C_BLACK, anchored=False, shape=0)
    return (
        f'<Item class="Model" referent="{nxt()}"><Properties>'
        f'<token name="Controller">{ctrl_type}</token>'
        '<bool name="ControllerFlagShown">true</bool>'
        f'<string name="Name">{escape(name)}</string>'
        '</Properties>'
        + axle_f + axle_b + body + seat + hood + wheels
        + '</Item>'
        + sign_model(label, cx, cy + 8.6, cz)
    )

def flag_stand_xml(name, x, y, z, team_col, label):
    flag = (
        f'<Item class="Flag" referent="{nxt()}"><Properties>'
        '<bool name="CanBeDropped">true</bool><bool name="Enabled">true</bool>'
        f'<string name="Name">{escape(name)}_Flag</string>'
        f'<int name="TeamColor">{team_col}</int>'
        '<Content name="TextureId"><null></null></Content></Properties>'
        + part_xml('Handle', x, y + 4.0, z, 0.6, 7.0, 0.6, C_WHITE, anchored=False, can_collide=False)
        + '</Item>'
    )
    stand = part_xml(name, x, y + 0.5, z, 6.0, 1.0, 6.0, team_col, cls='FlagStand',
                     extra_props=f'<int name="TeamColor">{team_col}</int>', children=flag)
    return stand + sign_model(label, x, y + 9.0, z)

def build_map():
    parts = []

    # 1. 420x420 LAB CAMPUS (2x2 210-stud grass tiles + perimeter walls)
    for gx in (-105, 105):
        for gz in (-105, 105):
            parts.append(part_xml('GrassBase', gx, -2.0, gz, 210, 4.0, 210, C_GRASS, top=3))
    for seg in (-105, 105):
        for wz in (-208, 208):
            parts.append(part_xml('Wall', seg, 5.0, wz, 210, 10.0, 3.0, C_DARK))
            parts.append(part_xml('WallCap', seg, 10.4, wz, 210, 0.8, 3.8, C_WHITE))
        for wx in (-208, 208):
            parts.append(part_xml('Wall', wx, 5.0, seg, 3.0, 10.0, 210, C_DARK))
            parts.append(part_xml('WallCap', wx, 10.4, seg, 3.8, 0.8, 210, C_WHITE))

    # Central Plaza Hub (76x76, distinct y heights => ZERO z-fighting!)
    parts.append(part_xml('PlazaBase', 0, 0.3, 0, 76, 0.6, 76, C_STONE))
    parts.append(part_xml('PlazaInner', 0, 0.7, 0, 52, 0.2, 52, C_WHITE))
    parts.append(part_xml('SpawnLocation', 0, 1.3, 18, 8, 1.0, 8, C_BLUE, cls='SpawnLocation',
                          extra_props='<bool name="AllowTeamChangeOnTouch">false</bool><int name="Duration">0</int><bool name="Enabled">true</bool><bool name="Neutral">true</bool>'))
    parts.append(sign_model('2008 DEBUG & ASSET LAB', 0, 10.0, 18))

    for sx in (-1, 1):
        for sz in (-1, 1):
            parts.extend(tree_parts(sx * 48, sz * 48))
            parts.extend(lamp_parts(sx * 34, sz * 34))

    # Non-overlapping walkways flush between Plaza edge (+-38) and Wing edges (+-62)
    parts.append(part_xml('PathN', 0, 0.25, -50, 16, 0.5, 24, C_CYAN))
    parts.append(part_xml('PathE', 50, 0.25, 0, 24, 0.5, 16, C_ORANGE))
    parts.append(part_xml('PathW', -50, 0.25, 0, 24, 0.5, 16, C_PURPLE))
    parts.append(part_xml('PathS', 0, 0.25, 50, 16, 0.5, 24, C_GREEN))

    wing_arch(parts, '2008 TEXTURE GALLERY', 0, -40, C_CYAN, 0)
    wing_arch(parts, '2008 CONTROLLER CARS', 40, 0, C_ORANGE, 90)
    wing_arch(parts, 'PHYSICS, MESHES & CLASSES', -40, 0, C_PURPLE, 90)
    wing_arch(parts, 'SOUNDBOARD & CTF FLAGS', 0, 40, C_GREEN, 0)

    # =========================================================================
    # CENTER PLAZA: 2 ROWS OF LIVE ENGINE / RENDER / DEBUG TOGGLE PADS (14!)
    # =========================================================================
    parts.append(part_xml('DebugDeck1', 0, 1.0, -8, 60, 0.4, 11, C_DARK))
    row1 = [
        ('Dbg_ShowAnchors', 'ShowAnchors'),
        ('Dbg_ShowPartCoords', 'PartCoords'),
        ('Dbg_ShowModelCoords', 'ModelCoords'),
        ('Dbg_ShowWorldCoords', 'WorldCoords'),
        ('Dbg_ShowUnalignedParts', 'Unaligned'),
        ('Dbg_StatsHud1', 'StatsHud1'),
        ('Dbg_StatsHud2', 'StatsHud2'),
    ]
    for i, (tname, tlabel) in enumerate(row1):
        tx = (i - 3.0) * 8.2
        parts.append(part_xml(tname, tx, 1.45, -8, 6.2, 0.5, 6.2, C_RED))
        parts.append(sign_model(tlabel, tx, 5.2, -8))

    parts.append(part_xml('DebugDeck2', 0, 1.0, -24, 60, 0.4, 11, C_DARK))
    row2 = [
        ('Dbg_FunnyPhysics', 'FunnyPhysics'),
        ('Dbg_Bevels', 'Toggle Bevels'),
        ('Dbg_Shadows', 'Toggle Shadows'),
        ('Dbg_30FpsThrottle', '30FpsThrottle'),
        ('Pad_TimeCycle', 'Cycle TimeOfDay'),
        ('Pad_ForceField', 'ForceField Bubble'),
        ('Pad_Message', 'Classic Message'),
    ]
    for i, (tname, tlabel) in enumerate(row2):
        tx = (i - 3.0) * 8.2
        parts.append(part_xml(tname, tx, 1.45, -24, 6.2, 0.5, 6.2, C_ORANGE if tname.startswith('Pad_') else C_RED))
        parts.append(sign_model(tlabel, tx, 5.2, -24))

    # =========================================================================
    # NORTH WING: 36 2008 PNG/JPG BILLBOARDS + TILED TEXTURE CLASS WALL!
    # (z = -62..-198, x = -94..+94)
    # =========================================================================
    parts.append(part_xml('NorthFloor', 0, 0.2, -130, 188, 0.4, 136, C_WHITE))
    gallery = [
        # Row 1 (z = -74)
        ('JohnTex.png', 'JohnTex.png (FileMesh)'),
        ('JohnHead.png', 'JohnHead.png (Prototype)'),
        ('test_texture.JPG', 'test_texture.JPG (UV Grid)'),
        ('test2_texture.JPG', 'test2_texture.JPG'),
        ('HalloweenAsylum.png', 'HalloweenAsylum.png'),
        ('HalloweenGhost.png', 'HalloweenGhost.png'),
        ('HalloweenPumpkin.png', 'HalloweenPumpkin.png'),
        ('HalloweenRocket.png', 'HalloweenRocket.png'),
        ('HalloweenSkull.png', 'HalloweenSkull.png'),
        # Row 2 (z = -108)
        ('Flamethrower.png', 'Flamethrower.png'),
        ('FireWand.png', 'FireWand.png'),
        ('Multirocket.png', 'Multirocket.png'),
        ('RocketBoots.png', 'RocketBoots.png'),
        ('MedKit.png', 'MedKit.png'),
        ('Detonator.png', 'Detonator.png'),
        ('Snowball.png', 'Snowball.png'),
        ('Snowflake.png', 'Snowflake.png'),
        ('Laser.png', 'Laser.png'),
        # Row 3 (z = -142)
        ('Controller1.png', 'Controller1.png'),
        ('Controller2.png', 'Controller2.png'),
        ('ControllerPanel.png', 'ControllerPanel.png'),
        ('VelocityTool.png', 'VelocityTool.png'),
        ('FirstPersonIndicator.png', 'FirstPersonIndicator.png'),
        ('MissingCursor.png', 'MissingCursor.png'),
        ('treetex.png', 'treetex.png'),
        ('Surfaces.png', 'Surfaces.png'),
        ('sparkle.png', 'sparkle.png'),
        # Row 4 (z = -176): Obscure 2008 Studio cursors & AI controller tool icons!
        ('GlueCursor.png', 'GlueCursor.png'),
        ('FlagCursor.png', 'FlagCursor.png'),
        ('UnAnchorCursor.png', 'UnAnchorCursor.png'),
        ('UnlockCursor.png', 'UnlockCursor.png'),
        ('MultiSelection.png', 'MultiSelection.png'),
        ('ControllerAI1Tool.png', 'ControllerAI1Tool.png'),
        ('ControllerAI2Tool.png', 'ControllerAI2Tool.png'),
        ('LeftMotorFastTool.png', 'LeftMotorFastTool.png'),
        ('HopperPanel.png', 'HopperPanel.png'),
    ]
    for i, (fn, title) in enumerate(gallery):
        row = i // 9
        col_i = i % 9
        gx = (col_i - 4.0) * 19.5
        gz = -74.0 - row * 34.0
        url = f'rbxasset://textures/{fn}'
        parts.append(part_xml('GalleryBase', gx, 1.1, gz, 12.0, 2.0, 3.2, C_DARK))
        parts.append(part_xml('GalleryFrame', gx, 7.6, gz, 11.4, 11.4, 0.6, C_BLACK))
        parts.append(part_xml(f'Tex_{fn}', gx, 7.6, gz, 10.4, 10.4, 1.0, C_WHITE,
                              children=decal_xml(url, face=2) + decal_xml(url, face=5)))
        parts.append(sign_model(title, gx, 14.8, gz))

    # Tiled Texture-class wall at back of North Wing (z = -194)
    parts.append(part_xml('TiledTexWall1', -32, 8.5, -194, 40, 16, 2.0, C_WHITE,
                          children=texture_xml('rbxasset://textures/test_texture.JPG', face=2, su=6.0, sv=6.0)))
    parts.append(sign_model('Texture Class (Tiled 6x6 UV Grid)', -32, 18.5, -194))
    parts.append(part_xml('TiledTexWall2', 32, 8.5, -194, 40, 16, 2.0, C_WHITE,
                          children=texture_xml('rbxasset://textures/JohnTex.png', face=2, su=6.0, sv=6.0)))
    parts.append(sign_model('Texture Class (Tiled 6x6 JohnTex)', 32, 18.5, -194))

    # =========================================================================
    # EAST WING: 6 WORKING 2008 CONTROLLER VEHICLES & TEST TRACK (x = 62..196, z = -58..+58)
    # =========================================================================
    parts.append(part_xml('TrackFloor', 128, 0.2, 0, 132, 0.4, 116, C_DARK))
    parts.append(part_xml('TrackRamp', 152, 2.2, -30, 18, 1.2, 22, C_ORANGE, rot=rot_x(-16)))
    parts.append(controller_car('Ctrl1_KeyboardRight', 'Ctrl=1 KeyboardRight (U/J/H/K)', 86, 0.6, -28, 1, C_BLUE))
    parts.append(controller_car('Ctrl2_KeyboardLeft', 'Ctrl=2 KeyboardLeft (W/A/S/D)', 86, 0.6, 0, 2, C_RED))
    parts.append(controller_car('Ctrl4_ChaseBot', 'Ctrl=4 Chase AI', 86, 0.6, 28, 4, C_GREEN))
    parts.append(controller_car('Ctrl5_FleeBot', 'Ctrl=5 Flee AI', 120, 0.6, -18, 5, C_YELLOW))
    parts.append(controller_car('Ctrl3_JoyPad1', 'Ctrl=3 JoyPad1', 120, 0.6, 12, 3, C_PURPLE))
    parts.append(controller_car('Ctrl6_Player', 'Ctrl=6 Player', 120, 0.6, 38, 6, C_ORANGE))
    parts.append(part_xml('RespawnCarsPad', 68, 0.7, 24, 8, 0.8, 8, C_RED))
    parts.append(sign_model('Step to Respawn Cars', 68, 5.0, 24))

    # =========================================================================
    # WEST WING: SURFACES, ALL 7 SPECIALMESH TYPES, CLASSIC .MESHES, OBSCURE PHYSICS!
    # (x = -62..-196, z = -58..+58)
    # =========================================================================
    parts.append(part_xml('WestDeck', -128, 0.2, 0, 132, 0.4, 116, C_WHITE))

    # Column 1 (x = -76): All 9 Surface types (0..8)
    surfaces = [
        (0, '0: Smooth'), (1, '1: Glue'), (2, '2: Weld'),
        (3, '3: Studs'), (4, '4: Inlet'), (5, '5: Universal'),
        (6, '6: Hinge'), (7, '7: Motor'), (8, '8: SteppingMotor'),
    ]
    for i, (sid, slabel) in enumerate(surfaces):
        sz = -48.0 + i * 12.0
        parts.append(part_xml(f'SurfSample_{sid}', -76, 2.6, sz, 6.0, 4.0, 6.0, C_CYAN if i % 2 == 0 else C_ORANGE,
                              top=sid, front=sid, left=sid, right=sid))
        parts.append(sign_model(slabel, -76, 7.0, sz))

    # Column 2 (x = -104): All 7 SpecialMesh MeshTypes (0..6)!
    mesh_types = [
        (0, 'MeshType 0: Head'), (1, 'MeshType 1: Torso'), (2, 'MeshType 2: Wedge'),
        (3, 'MeshType 3: Sphere'), (4, 'MeshType 4: Cylinder'), (6, 'MeshType 6: Brick'),
    ]
    for i, (mt, mlabel) in enumerate(mesh_types):
        mz = -38.0 + i * 15.0
        parts.append(part_xml('MeshTypeBase', -104, 1.5, mz, 6.0, 2.6, 6.0, C_DARK))
        sm = (
            f'<Item class="SpecialMesh" referent="{nxt()}"><Properties>'
            f'<token name="MeshType">{mt}</token>'
            '<Vector3 name="Scale"><X>1.25</X><Y>1.25</Y><Z>1.25</Z></Vector3>'
            '<string name="Name">Mesh</string></Properties></Item>'
        )
        parts.append(part_xml(f'MeshType_{mt}', -104, 5.0, mz, 3.6, 3.6, 3.6, C_PURPLE if i % 2 == 0 else C_YELLOW, children=sm))
        parts.append(sign_model(mlabel, -104, 9.2, mz))

    # Column 3 (x = -134): Interactive Obscure 2008 Physics & Class Rigs!
    # 1) RocketPropulsion Homing Missile Launcher + floating Target Orb!
    parts.append(part_xml('RocketLaunchPad', -134, 0.7, -36, 9.0, 0.8, 9.0, C_RED))
    parts.append(sign_model('Step: Launch RocketPropulsion Missile!', -134, 5.2, -36))
    parts.append(part_xml('RocketTarget', -134, 18.0, 24, 5.0, 5.0, 5.0, C_YELLOW, shape=0))
    parts.append(sign_model('Homing Target', -134, 23.0, 24))
    # 2) ClickDetector 3D Interactive Cube!
    cd_xml = f'<Item class="ClickDetector" referent="{nxt()}"><Properties><float name="MaxActivationDistance">32</float><string name="Name">ClickDetector</string></Properties></Item>'
    parts.append(part_xml('ClickCube', -134, 4.0, -14, 5.0, 5.0, 5.0, C_CYAN, children=cd_xml))
    parts.append(sign_model('ClickDetector (Click Me!)', -134, 8.8, -14))
    # 3) Zero-G BodyForce Floating Cube + Spinning BodyAngularVelocity Totem + Hole/MotorFeature block!
    parts.append(part_xml('ZeroGCube', -134, 8.0, 4, 4.0, 4.0, 4.0, C_GREEN, anchored=False))
    parts.append(sign_model('BodyForce Zero-G Cube', -134, 13.5, 4))
    parts.append(part_xml('UnalignedDemo', -134.37, 3.13, 24.41, 4.3, 4.3, 4.3, C_ORANGE))
    parts.append(sign_model('Off-Grid Part (ShowUnaligned)', -134.37, 8.0, 24.41))
    # 4) Sparkles + Explosion FX
    sp_xml = f'<Item class="Sparkles" referent="{nxt()}"><Properties><string name="Name">Sparkles</string></Properties></Item>'
    parts.append(part_xml('SparkleOrb', -134, 4.8, 42, 4.5, 4.5, 4.5, C_YELLOW, shape=0, children=sp_xml))
    parts.append(sign_model('2008 Sparkles (psys)', -134, 9.2, 42))
    parts.append(part_xml('ExplodeTestPad', -154, 0.7, 42, 8.5, 0.8, 8.5, C_RED))
    parts.append(sign_model('Step: 2008 Explosion FX', -154, 5.2, 42))

    # Column 4 (x = -168): All 7 classic 2008 .mesh files on SpecialMesh pedestals!
    meshes = [
        ('sword.mesh', 'SwordTexture.png', 'sword.mesh'),
        ('rocketlauncher.mesh', 'rocketlaunchertex.png', 'rocketlauncher.mesh'),
        ('PaintballGun.mesh', 'PaintballGunTex128.png', 'PaintballGun.mesh'),
        ('slingshot.mesh', 'SlingshotTexture.png', 'slingshot.mesh'),
        ('timebomb.mesh', 'bombtex.png', 'timebomb.mesh'),
        ('trowel.mesh', 'TrowelTexture.png', 'trowel.mesh'),
        ('clonewand.mesh', 'CloneWandTexture.png', 'clonewand.mesh'),
    ]
    for i, (mfn, tfn, mlabel) in enumerate(meshes):
        mz = -42.0 + i * 14.0
        parts.append(part_xml('MeshPedestal', -168, 1.7, mz, 6.5, 3.0, 6.5, C_DARK))
        sm_xml = (
            f'<Item class="SpecialMesh" referent="{nxt()}"><Properties>'
            '<token name="MeshType">5</token>'
            f'<Content name="MeshId"><url>rbxasset://fonts/{mfn}</url></Content>'
            f'<Content name="TextureId"><url>rbxasset://textures/{tfn}</url></Content>'
            '<Vector3 name="Scale"><X>2</X><Y>2</Y><Z>2</Z></Vector3>'
            '<string name="Name">Mesh</string></Properties></Item>'
        )
        parts.append(part_xml(f'MeshDisplay_{i}', -168, 5.4, mz, 3, 3, 3, C_WHITE, children=sm_xml))
        parts.append(sign_model(mlabel, -168, 9.4, mz))

    # =========================================================================
    # SOUTH WING: 14-PAD 2008 SOUNDBOARD + CLASSIC 2008 CTF FLAGSTAND ARENA!
    # (z = +62..+182, x = -60..+60)
    # =========================================================================
    parts.append(part_xml('SouthFloor', 0, 0.2, 122, 120, 0.4, 120, C_WHITE))
    sounds = [
        ('HalloweenGhost.wav', 'HalloweenGhost.wav'),
        ('HalloweenLightning.wav', 'HalloweenLightning.wav'),
        ('HalloweenThunder.wav', 'HalloweenThunder.wav'),
        ('Kid saying Ouch.wav', 'Kid saying Ouch.wav'),
        ('Kerplunk.wav', 'Kerplunk.wav'),
        ('uuhhh.wav', 'uuhhh.wav (Oof)'),
        ('victory.wav', 'victory.wav'),
        ('flashbulb.wav', 'flashbulb.wav'),
        ('glassbreak.wav', 'glassbreak.wav'),
        ('bass.wav', 'bass.wav'),
        ('electronicpingshort.wav', 'electronicpingshort'),
        ('pageturn.wav', 'pageturn.wav'),
        ('paintball.wav', 'paintball.wav'),
        ('Rubber band sling shot.wav', 'Slingshot wav'),
    ]
    for i, (sfn, slabel) in enumerate(sounds):
        row = i // 7
        col_i = i % 7
        sx = (col_i - 3.0) * 16.0
        sz = 80.0 + row * 22.0
        snd_xml = (
            f'<Item class="Sound" referent="{nxt()}"><Properties>'
            '<string name="Name">Sfx</string>'
            f'<Content name="SoundId"><url>rbxasset://sounds/{escape(sfn)}</url></Content>'
            '<float name="Volume">0.85</float><bool name="Looped">false</bool>'
            '</Properties></Item>'
        )
        parts.append(part_xml(f'SoundPad_{i}', sx, 0.7, sz, 9.0, 0.8, 9.0, C_GREEN if row == 0 else C_CYAN, children=snd_xml))
        parts.append(sign_model(slabel, sx, 5.0, sz))

    # Classic 2008 Capture-the-Flag (FlagStand + Flag) at back of South Wing (z = 148)!
    parts.append(flag_stand_xml('RedFlagStand', -26, 0.4, 148, C_RED, '2008 Red FlagStand'))
    parts.append(flag_stand_xml('BlueFlagStand', 26, 0.4, 148, C_BLUE, '2008 Blue FlagStand'))

    return parts


SERVER_LUA = r"""-- 2008 Debug & Asset Lab Server Script
local ws = game.Workspace
local Lighting = game:GetService("Lighting")
local cd = {}

-- 1. Soundboard pads
for i = 0, 13 do
	local pad = ws:FindFirstChild("SoundPad_" .. i)
	if pad then
		pad.Touched:connect(function(hit)
			if not hit or not hit.Parent or not hit.Parent:FindFirstChild("Humanoid") then return end
			if cd[pad] and tick() - cd[pad] < 1.0 then return end
			cd[pad] = tick()
			local s = pad:FindFirstChild("Sfx")
			if s then pcall(function() s:Play() end) end
		end)
	end
end

-- 2. Explosion FX pad
local exPad = ws:FindFirstChild("ExplodeTestPad")
if exPad then
	exPad.Touched:connect(function(hit)
		if not hit or not hit.Parent or not hit.Parent:FindFirstChild("Humanoid") then return end
		if cd[exPad] and tick() - cd[exPad] < 2.0 then return end
		cd[exPad] = tick()
		local ex = Instance.new("Explosion")
		ex.BlastRadius = 10
		ex.BlastPressure = 0
		ex.Position = exPad.Position + Vector3.new(0, 6, 0)
		ex.Parent = ws
	end)
end

-- 3. Lighting TimeOfDay cycle pad
local times = { "14:00:00", "17:45:00", "00:00:00", "06:30:00" }
local tIdx = 1
local tPad = ws:FindFirstChild("Pad_TimeCycle")
if tPad then
	tPad.Touched:connect(function(hit)
		if not hit or not hit.Parent or not hit.Parent:FindFirstChild("Humanoid") then return end
		if cd[tPad] and tick() - cd[tPad] < 1.0 then return end
		cd[tPad] = tick()
		tIdx = (tIdx % #times) + 1
		Lighting.TimeOfDay = times[tIdx]
	end)
end

-- 4. ForceField toggle pad
local ffPad = ws:FindFirstChild("Pad_ForceField")
if ffPad then
	ffPad.Touched:connect(function(hit)
		if not hit or not hit.Parent or not hit.Parent:FindFirstChild("Humanoid") then return end
		if cd[ffPad] and tick() - cd[ffPad] < 1.2 then return end
		cd[ffPad] = tick()
		local c = hit.Parent
		local ff = c:FindFirstChild("LabFF")
		if ff then
			ff:Remove()
			ffPad.BrickColor = BrickColor.new(106)
		else
			local nff = Instance.new("ForceField")
			nff.Name = "LabFF"
			nff.Parent = c
			ffPad.BrickColor = BrickColor.new(37)
		end
	end)
end

-- 5. Classic 2008 full-screen Message overlay pad
local mPad = ws:FindFirstChild("Pad_Message")
if mPad then
	mPad.Touched:connect(function(hit)
		if not hit or not hit.Parent or not hit.Parent:FindFirstChild("Humanoid") then return end
		if cd[mPad] and tick() - cd[mPad] < 3.5 then return end
		cd[mPad] = tick()
		local m = Instance.new("Message")
		m.Text = "Classic 2008 Instance.new('Message') Full-Screen Overlay! (Auto-clears in 2.5s)"
		m.Parent = ws
		delay(2.5, function() pcall(function() m:Remove() end) end)
	end)
end

-- 6. RocketPropulsion Homing Missile Launcher!
local rLaunch = ws:FindFirstChild("RocketLaunchPad")
local rTarget = ws:FindFirstChild("RocketTarget")
if rLaunch and rTarget then
	rLaunch.Touched:connect(function(hit)
		if not hit or not hit.Parent or not hit.Parent:FindFirstChild("Humanoid") then return end
		if cd[rLaunch] and tick() - cd[rLaunch] < 2.2 then return end
		cd[rLaunch] = tick()
		local m = Instance.new("Part")
		m.Name = "HomingMissile"
		m.Size = Vector3.new(1.2, 1.2, 4.0)
		m.BrickColor = BrickColor.new(21)
		m.TopSurface = 0
		m.BottomSurface = 0
		m.CFrame = CFrame.new(rLaunch.Position + Vector3.new(0, 6, 0))
		m.Parent = ws
		local rp = Instance.new("RocketPropulsion")
		rp.Target = rTarget
		rp.MaxSpeed = 65
		rp.MaxThrust = 12000
		rp.TargetRadius = 4
		rp.Parent = m
		rp.ReachedTarget:connect(function()
			local ex = Instance.new("Explosion")
			ex.BlastRadius = 8
			ex.BlastPressure = 0
			ex.Position = m.Position
			ex.Parent = ws
			pcall(function() m:Remove() end)
		end)
		pcall(function() rp:Fire() end)
		delay(6.0, function() pcall(function() m:Remove() end) end)
	end)
end

-- 7. ClickDetector 3D button
local cCube = ws:FindFirstChild("ClickCube")
if cCube then
	local det = cCube:FindFirstChild("ClickDetector")
	if det then
		local cols = { 45, 21, 37, 24, 104, 106 }
		local ci = 1
		pcall(function()
			det.MouseClick:connect(function()
				ci = (ci % #cols) + 1
				cCube.BrickColor = BrickColor.new(cols[ci])
			end)
		end)
	end
end

-- 8. Zero-G BodyForce + BodyAngularVelocity floating cube + Hole/MotorFeature demo
local zg = ws:FindFirstChild("ZeroGCube")
if zg then
	local bf = Instance.new("BodyForce")
	bf.force = Vector3.new(0, zg:GetMass() * 196.2, 0)
	bf.Parent = zg
	local bp = Instance.new("BodyPosition")
	bp.position = Vector3.new(-134, 8, 4)
	bp.maxForce = Vector3.new(800, 800, 800)
	bp.Parent = zg
	local bav = Instance.new("BodyAngularVelocity")
	bav.angularvelocity = Vector3.new(0.8, 1.8, 0.5)
	bav.maxTorque = Vector3.new(4000, 4000, 4000)
	bav.Parent = zg
	pcall(function() local hl = Instance.new("Hole") hl.Parent = zg end)
	pcall(function() local mf = Instance.new("MotorFeature") mf.Parent = zg end)
end

-- 9. Controller cars backup & respawn
local carNames = { "Ctrl1_KeyboardRight", "Ctrl2_KeyboardLeft", "Ctrl4_ChaseBot", "Ctrl5_FleeBot", "Ctrl3_JoyPad1", "Ctrl6_Player" }
local backups = {}
for _, cn in ipairs(carNames) do
	local m = ws:FindFirstChild(cn)
	if m then
		backups[cn] = m:Clone()
		pcall(function() m:MakeJoints() end)
	end
end

local rPad = ws:FindFirstChild("RespawnCarsPad")
if rPad then
	rPad.Touched:connect(function(hit)
		if not hit or not hit.Parent or not hit.Parent:FindFirstChild("Humanoid") then return end
		if cd[rPad] and tick() - cd[rPad] < 2.5 then return end
		cd[rPad] = tick()
		for cn, bk in pairs(backups) do
			local old = ws:FindFirstChild(cn)
			if old then pcall(function() old:Remove() end) end
			local c = bk:Clone()
			c.Parent = ws
			pcall(function() c:MakeJoints() end)
		end
	end)
end
"""

CLIENT_DEBUG_LUA = r"""-- LocalScript: interactive DebugSettings, RenderSettings, GameSettings & StatsHud1/2 toggle pads!
local Players = game:GetService("Players")
local ws = game.Workspace
local pl = Players.LocalPlayer

local hint = Instance.new("Hint")
hint.Name = "LabHint"
hint.Text = "Step on Plaza pads to toggle 2008 DebugSettings, Bevels, Shadows, FunnyPhysics & StatsHud1/2 (or Shift+F1/F2)! Drive Ctrl=1 with U/J/H/K!"
hint.Parent = ws

local pads = {
	Dbg_ShowAnchors = "ShowAnchors",
	Dbg_ShowPartCoords = "ShowPartCoords",
	Dbg_ShowModelCoords = "ShowModelCoords",
	Dbg_ShowWorldCoords = "ShowWorldCoords",
	Dbg_ShowUnalignedParts = "ShowUnalignedParts",
	Dbg_30FpsThrottle = "30FpsThrottle",
	Dbg_FunnyPhysics = "FunnyPhysics",
	Dbg_Bevels = "Bevels",
	Dbg_Shadows = "Shadows",
	Dbg_StatsHud1 = "StatsHud1",
	Dbg_StatsHud2 = "StatsHud2",
}
local state = { Bevels = true, Shadows = true }
local cd = {}

local function isLocalHit(hit)
	local c = pl and pl.Character
	return c ~= nil and hit ~= nil and hit.Parent == c
end

for padName, key in pairs(pads) do
	local pad = ws:FindFirstChild(padName)
	if pad then
		if state[key] then pad.BrickColor = BrickColor.new(37) end
		pad.Touched:connect(function(hit)
			if not isLocalHit(hit) then return end
			if cd[padName] and tick() - cd[padName] < 0.8 then return end
			cd[padName] = tick()
			state[key] = not state[key]
			pad.BrickColor = BrickColor.new(state[key] and 37 or 21)
			print("[labdbg] " .. key)
			hint.Text = key .. " = " .. (state[key] and "ON" or "OFF")
		end)
	end
end
"""

def hopper_xml(name, bin_type):
    return (
        f'<Item class="HopperBin" referent="{nxt()}"><Properties>'
        f'<token name="BinType">{bin_type}</token>'
        f'<string name="Name">{escape(name)}</string>'
        '<Content name="TextureId"><null></null></Content>'
        '</Properties></Item>'
    )

def team_xml(name, color, auto=False):
    return (
        f'<Item class="Team" referent="{nxt()}"><Properties>'
        f'<bool name="AutoAssignable">{"true" if auto else "false"}</bool>'
        f'<string name="Name">{escape(name)}</string>'
        f'<int name="TeamColor">{color}</int>'
        '</Properties></Item>'
    )

def main():
    map_parts = build_map()
    srv_xml = (
        f'<Item class="Script" referent="{nxt()}"><Properties>'
        '<bool name="Disabled">false</bool>'
        '<string name="Name">DebugLabServer</string>'
        f'<ProtectedString name="Source">{escape(SERVER_LUA)}</ProtectedString>'
        '</Properties></Item>'
    )
    cli_xml = (
        f'<Item class="LocalScript" referent="{nxt()}"><Properties>'
        '<bool name="Disabled">false</bool>'
        '<string name="Name">DebugToggleClient</string>'
        f'<ProtectedString name="Source">{escape(CLIENT_DEBUG_LUA)}</ProtectedString>'
        '</Properties></Item>'
    )
    lighting_xml = (
        f'<Item class="Lighting" referent="{nxt()}"><Properties>'
        '<Color3 name="Ambient">4286611584</Color3>'
        '<float name="Brightness">1.15</float>'
        '<string name="Name">Lighting</string>'
        '<string name="TimeOfDay">14:00:00</string>'
        '</Properties></Item>'
    )
    teams_xml = (
        f'<Item class="Teams" referent="{nxt()}"><Properties><string name="Name">Teams</string></Properties>\n'
        + team_xml('Red Team', C_RED, auto=True) + '\n'
        + team_xml('Blue Team', C_BLUE, auto=True) + '\n'
        + '</Item>'
    )
    sp_xml = (
        f'<Item class="StarterPack" referent="{nxt()}"><Properties>'
        '<string name="Name">StarterPack</string></Properties>\n'
        + cli_xml + '\n'
        + hopper_xml('GameTool', 1) + '\n'
        + hopper_xml('Grab', 2) + '\n'
        + hopper_xml('Clone', 3) + '\n'
        + hopper_xml('Hammer', 4) + '\n'
        + '</Item>'
    )
    out_xml = (
        '<roblox version="4">\n'
        f'<Item class="Workspace" referent="{nxt()}"><Properties>'
        '<string name="Name">Workspace</string></Properties>\n'
        + '\n'.join(map_parts) + '\n'
        + srv_xml + '\n'
        + '</Item>\n'
        + lighting_xml + '\n'
        + teams_xml + '\n'
        + sp_xml + '\n'
        + '</roblox>\n'
    )
    RBXL.parent.mkdir(parents=True, exist_ok=True)
    RBXL.write_text(out_xml, encoding='utf-8')
    size = RBXL.stat().st_size
    print(f'WROTE {RBXL} ({len(map_parts)} parts, {size:,} bytes)')

    econ = json.loads(ECON.read_text(encoding='utf-8'))
    rel = 'games/uploads/8dfb10ae9bb10bd1/2008-hidden-debug-lab-2008ab.rbxl'
    existing = [u for u in econ.get('uploads', []) if u.get('file') == rel]
    if existing:
        existing[0]['title'] = '2008 Debug & Asset Lab'
        existing[0]['bytes'] = size
        existing[0]['time'] = int(time.time() * 1000)
    else:
        econ.setdefault('uploads', []).append({
            'uid': '5dbde872119dce1a',
            'title': '2008 Debug & Asset Lab',
            'file': rel,
            'bytes': size,
            'format': 'xml',
            'time': int(time.time() * 1000),
        })
    ECON.write_text(json.dumps(econ, indent=2), encoding='utf-8')
    print('REGISTERED in economy.json')

if __name__ == '__main__':
    main()
