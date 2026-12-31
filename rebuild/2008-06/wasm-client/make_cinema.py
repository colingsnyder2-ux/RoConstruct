# py make_cinema.py <out.rbxl> : "Movie Theatre", a small cinema whose screen is the shared screen (surf.cjs).
# Screen position for surf_config.json "screens": SCREEN below. Audience faces -z. You spawn in the lobby (+z).
import copy, sys, math
import xml.etree.ElementTree as ET
from pathlib import Path
from xml.sax.saxutils import escape

SCREEN = {'x': 0, 'y': 10.5, 'z': -31, 'w': 26, 'h': 14.625}
BLACK, DGREY, GREY, LGREY, RED, DRED, BROWN, DBROWN, YELLOW, GOLD, ORANGE, BLUE, NAVY, WHITE, GREEN, SAND = \
    26, 199, 194, 208, 21, 154, 192, 217, 24, 106, 106, 23, 140, 1, 28, 5
items, doors = [], []
placed = []   # (lo, hi, color) of the upright blocks so far, to keep their faces off each other's planes


def unfight(c, size, color):
    """Where a face would share a plane with an earlier, differently coloured face (z-fighting), push this one out."""
    lo, hi = [c[i] - size[i] / 2 for i in range(3)], [c[i] + size[i] / 2 for i in range(3)]
    for _ in range(4):
        moved = False
        for a in range(3):
            for face, d in ((lo, -1), (hi, 1)):
                if any(col != color and abs(face[a] - (plo if d < 0 else phi)[a]) < 0.045
                       and all(min(hi[b], phi[b]) - max(lo[b], plo[b]) > 0.01 for b in range(3) if b != a) for plo, phi, col in placed):
                    face[a] += d * 0.06
                    moved = True
        if not moved:
            break
    placed.append((lo, hi, color))
    return [round((lo[i] + hi[i]) / 2, 3) for i in range(3)], [round(hi[i] - lo[i], 3) for i in range(3)]



def cf(x, y, z, yaw=0):
    c, s = round(math.cos(math.radians(yaw)), 6), round(math.sin(math.radians(yaw)), 6)
    return ''.join(f'<{k}>{v}</{k}>' for k, v in zip('X Y Z R00 R01 R02 R10 R11 R12 R20 R21 R22'.split(), (x, y, z, c, 0, s, 0, 1, 0, -s, 0, c)))


def part(name, x, y, z, sx, sy, sz, color, cls='Part', solid=True, shape=1, yaw=0, alpha=0, parent=None, anchored=True):
    """x, y, z = centre."""
    if shape == 1 and not yaw and anchored:
        (x, y, z), (sx, sy, sz) = unfight((x, y, z), (sx, sy, sz), color)
    surf = ''.join(f'<token name="{f}Surface">0</token>' for f in ('Top', 'Bottom', 'Left', 'Right', 'Front', 'Back'))
    (items if parent is None else parent).append(
        f'<Item class="{cls}" referent="RBX{len(items) + len(doors) + 10}"><Properties><string name="Name">{name}</string><CoordinateFrame name="CFrame">{cf(x, y, z, yaw)}</CoordinateFrame>'
        f'<int name="BrickColor">{color}</int><token name="shape">{shape}</token><token name="FormFactor">0</token><Vector3 name="size"><X>{sx}</X><Y>{sy}</Y><Z>{sz}</Z></Vector3>'
        f'<bool name="Anchored">{str(anchored).lower()}</bool><bool name="Locked">{str(anchored).lower()}</bool><bool name="CanCollide">{str(solid).lower()}</bool><float name="Transparency">{alpha}</float>{surf}</Properties></Item>')


def block(name, x0, x1, y0, y1, z0, z1, color, **kw):
    """By extents."""
    part(name, (x0 + x1) / 2, (y0 + y1) / 2, (z0 + z1) / 2, x1 - x0, y1 - y0, z1 - z0, color, **kw)


FONT = {'C': '111100100100111', 'I': '111010010010111', 'N': '1000111001101011001110001', 'E': '111100110100111', 'M': '1000111011101011000110001',
        'A': '010101111101101', 'O': '111101101101111', 'P': '111101111100100', 'W': '101101111111101', 'S': '111100111001111'}


def sign(text, x, y, z, color, px=1, depth=1):
    """Block letters centred on x, bottom row at y, readable from +z."""
    widths = [len(FONT[ch]) // 5 for ch in text]
    left = x - (sum(widths) + len(text) - 1) * px / 2
    for ch, w in zip(text, widths):
        for row in range(5):
            run = 0
            for col in range(w + 1):   # merge horizontal runs: fewer parts
                if col < w and FONT[ch][row * w + col] == '1':
                    run += 1
                elif run:
                    x0 = left + (col - run) * px
                    block('Letter', x0, x0 + run * px, y + (4 - row) * px, y + (5 - row) * px, z, z + depth, color, solid=False)
                    run = 0
        left += (w + 1) * px


# ---- floors. Theatre x -24..24, z -32..24. Rows step UP toward the back (and the lobby), one stud each.
block('Lawn', -144, 144, -2, -1, -120, 144, 141)
block('PitFloor', -24, 24, -1, 0, -32, -4, DBROWN)
for i, (z0, z1) in enumerate(((-4, 4), (4, 12), (12, 24))):
    block('Tier', -24, 24, -1, i + 1, z0, z1, DBROWN)
# aisle carpet and its steps
for y, z0, z1 in ((0, -24, -4), (1, -4, 4), (2, 4, 12), (3, 12, 24)):
    block('Carpet', -4, 4, y, y + 0.2, z0, z1, DRED, solid=False)
    for x in (-4.3, 4.3):   # aisle lights
        for z in range(z0 + 1, z1, 3):
            part('AisleLight', x, y + 0.25, z, 0.6, 0.5, 0.6, YELLOW, solid=False)
# little stage under the screen
block('Stage', -18, 18, 0, 2, -32, -27, DGREY)
block('StageLip', -18, 18, 2, 2.3, -27.4, -27, GOLD, solid=False)
for x in range(-15, 16, 5):
    part('FootLight', x, 2.4, -27.7, 1, 0.8, 0.8, YELLOW, solid=False)

# ---- walls (the screen wall is behind the screen the server adds)
block('ScreenWall', -25, 25, 0, 27, -34, -32, BLACK)
block('ScreenFrameTop', -14, 14, 18, 19, -32, -31.2, GOLD)
block('ScreenFrameBottom', -14, 14, 2, 3, -32, -31.2, GOLD)
for x in (-14, 13):
    block('ScreenFrameSide', x, x + 1, 3, 18, -32, -31.2, GOLD)
for side in (-1, 1):
    # curtains: pleats of two reds at two depths, gathered by a gold tie
    for i in range(7):
        x = side * (16 + i * 1.25)
        part('Curtain', x, 13, -30.6 + (i % 2) * 0.6, 1.3, 26, 1.2, RED if i % 2 else DRED, solid=False)
    part('Tie', side * 19.7, 9, -29.3, 9, 0.6, 0.6, GOLD, solid=False)
    # side walls with wainscot, pilasters and sconces
    block('SideWall', min(side * 24, side * 25), max(side * 24, side * 25), 0, 27, -32, 24, DGREY)
    block('Wainscot', min(side * 23.6, side * 24), max(side * 23.6, side * 24), 0, 6, -32, 24, DBROWN, solid=False)
    block('Rail', min(side * 23.3, side * 24), max(side * 23.3, side * 24), 6, 6.5, -32, 24, GOLD, solid=False)
    for z in (-22, -10, 2, 14):
        part('Pilaster', side * 23.5, 13.5, z, 1, 27, 2, BROWN)
        part('SconceArm', side * 22.8, 11, z, 0.6, 0.6, 0.6, GOLD, solid=False)
        part('SconceShade', side * 22.4, 12, z, 1.2, 1.6, 1.2, ORANGE, solid=False)
        part('SconceFlame', side * 22.4, 13.2, z, 0.8, 0.8, 0.8, YELLOW, shape=0, solid=False)
for i in range(32):   # scalloped valance over the screen
    x = -23.25 + i * 1.5
    part('Valance', x, 24 - (i % 2) * 0.4, -30.2, 1.5, 4 + (i % 2) * 0.8, 1, RED if i % 2 else DRED, solid=False)
block('ValanceTrim', -24, 24, 26, 27, -31, -29.6, GOLD, solid=False)
# ceiling with beams (keeps the room dim) + rooftop lounge deck & back fire-escape ladder
block('Ceiling', -25, 25, 27, 28, -34, 24, BLACK)
for z in (-22, -10, 2, 14):
    block('Beam', -24, 24, 26, 27, z - 1, z + 1, DBROWN, solid=False)
# rooftop perimeter railing (gap at x -14..-10 on z=-34 for the back ladder)
block('RoofRailS', -25, 25, 28, 30.8, 23.2, 24, DGREY)
block('RoofRailW', -25, -24.2, 28, 30.8, -34, 23.2, DGREY)
block('RoofRailE', 24.2, 25, 28, 30.8, -34, 23.2, DGREY)
block('RoofRailN1', -25, -14.5, 28, 30.8, -34, -33.2, DGREY)
block('RoofRailN2', -9.5, 25, 28, 30.8, -34, -33.2, DGREY)
# climbable fire-escape ladder on the back wall of the cinema (x=-12, z=-34.5, y 1..28)
for side_x in (-13.3, -10.7):
    block('LadderRail', side_x - 0.2, side_x + 0.2, 0, 29, -34.8, -34.2, DGREY)
for ry in range(1, 29):
    block('LadderRung', -13.1, -10.9, ry * 1.0 - 0.2, ry * 1.0 + 0.2, -34.8, -34.2, GREY)

# ---- seats: four rows, three each side of the aisle
for y, z in ((0, -15), (1, 0), (2, 8), (3, 16)):
    for side in (-1, 1):
        for i in range(3):
            x = side * (7 + i * 5)
            part('Seat', x, y + 0.5, z, 3, 1, 3, RED, cls='Seat')
            part('SeatBack', x, y + 1.75, z + 2, 3, 2.5, 1, RED, solid=False)
            part('SeatTop', x, y + 3.2, z + 2, 3.2, 0.4, 1.2, DRED, solid=False)
        for i in range(4):
            x = side * (4.5 + i * 5)
            part('Armrest', x, y + 1.2, z + 0.5, 1, 2.4, 3.6, DBROWN, solid=False)
            part('CupHolder', x, y + 2.6, z - 0.8, 0.8, 0.4, 0.8, BLACK, solid=False)

# ---- wall between lobby and theatre (z 24..25), doorway x -6..6, floor y 3
FL = 3
block('Lobby', -24, 24, -1, FL, 24, 46, SAND)
for side in (-1, 1):
    block('MidWall', min(side * 6, side * 25), max(side * 6, side * 25), 0, 27, 24, 25, DRED)
    block('MidWallBase', min(side * 6, side * 24), max(side * 6, side * 24), FL, FL + 3, 25, 25.3, DBROWN, solid=False)
    block('MidWallRail', min(side * 6, side * 24), max(side * 6, side * 24), FL + 3, FL + 3.4, 25, 25.5, GOLD, solid=False)
    block('Jamb', min(side * 6, side * 7), max(side * 6, side * 7), FL, FL + 11, 23.6, 25.4, GOLD)
block('Lintel', -6, 6, FL + 10, 27, 24, 25, DRED)
block('LintelTrim', -7, 7, FL + 10, FL + 11, 23.6, 25.4, GOLD)
# hinged doors, two leaves (swung open into the theatre by the script)
for n, side in (('DoorL', -1), ('DoorR', 1)):
    leaf = []
    part('Leaf', side * 3, FL + 5, 24.5, 6, 10, 0.8, BROWN, parent=leaf)
    for dz in (-0.5, 0.5):
        part('Panel', side * 3, FL + 7.2, 24.5 + dz, 3.6, 3.6, 0.2, DBROWN, solid=False, parent=leaf)
        part('Panel', side * 3, FL + 2.8, 24.5 + dz, 3.6, 3.6, 0.2, DBROWN, solid=False, parent=leaf)
        part('Window', side * 3, FL + 7.2, 24.5 + dz * 1.3, 1.8, 1.8, 0.2, YELLOW, shape=1, solid=False, parent=leaf)
        part('Handle', side * 0.9, FL + 4.8, 24.5 + dz * 1.6, 0.5, 2, 0.5, GOLD, solid=False, parent=leaf)
    doors.append(f'<Item class="Model" referent="RBXM{n}"><Properties><string name="Name">{n}</string></Properties>{"".join(leaf)}</Item>')

# ---- projector booth over the doors, inside the theatre
block('BoothFloor', -7, 7, 17, 18, 19, 24, DBROWN)
block('BoothFront', -7, 7, 18, 19.5, 19, 19.6, DGREY)
block('BoothTop', -7, 7, 23, 24, 19, 24, DBROWN)
for x in (-7, -2.5, 1.5, 6):
    block('BoothPost', x, x + 1, 19.5, 23, 19, 19.6, DGREY)
block('BoothTrim', -7, 7, 17, 17.5, 18.6, 19, GOLD, solid=False)
block('Projector', -1.5, 1.5, 18, 21, 20.5, 23.5, BLACK)
part('Lens', 0, 19.8, 20, 1.2, 1.2, 1.4, GREY, solid=False)
part('LensGlow', 0, 19.8, 19.2, 0.7, 0.7, 0.3, WHITE, solid=False)
for dx in (-0.9, 0.9):
    part('Reel', dx, 21.9, 22.5, 0.4, 1.8, 1.8, DGREY, solid=False)
for x in (-14, 14):   # exit signs
    part('ExitSign', x, FL + 12, 23.8, 4, 1.4, 0.4, GREEN, solid=False)

# ---- lobby front (spawn side)
block('Runner', -4, 4, FL + 0.1, FL + 0.25, 25, 46, RED, solid=False)

for side in (-1, 1):
    block('LobbyWall', min(side * 24, side * 25), max(side * 24, side * 25), FL, FL + 14, 25, 46, DGREY)
    block('LobbyRail', min(side * 23.4, side * 24), max(side * 23.4, side * 24), FL + 3, FL + 3.4, 25, 46, GOLD, solid=False)
    for z, art in ((30, BLUE), (38, GREEN)):   # posters
        x = side * 23.8
        part('PosterFrame', x, FL + 8.5, z, 0.3, 7, 5, GOLD, solid=False)
        part('Poster', x - side * 0.2, FL + 8.5, z, 0.3, 6.2, 4.2, art, solid=False)
    # front facade: low walls and two pillars, the entrance stays open
    block('Facade', min(side * 9, side * 25), max(side * 9, side * 25), FL, FL + 6, 46, 47, DRED)
    block('FacadeCap', min(side * 9, side * 25), max(side * 9, side * 25), FL + 6, FL + 6.6, 45.8, 47.2, GOLD)
    part('Pillar', side * 10, FL + 6, 46.5, 2, 18, 2, BROWN)
    # rope queue posts
    for z in (33, 39):
        part('Post', side * 8, FL + 1.6, z, 0.6, 3.2, 0.6, GOLD)
        part('PostCap', side * 8, FL + 3.5, z, 0.9, 0.9, 0.9, GOLD, shape=0, solid=False)
    part('Rope', side * 8, FL + 2.8, 36, 0.3, 0.3, 6, RED, solid=False)
block('MarqueeBoard', -13, 13, FL + 10, FL + 17, 46, 47, BLACK, solid=False)
block('MarqueeRoof', -14, 14, FL + 17, FL + 18, 45, 49, DRED, solid=False)
sign('CINEMA', 0, FL + 11, 47, YELLOW)
# pavement and steps down to it (grass split around cinema & parking lot so none enters the theatre)
block('FrontGrassF', -70, 70, -1, 0, 46, 64, 28)
block('FrontGrassW', -70, -25, -1, 0, -34, 46, 28)
block('FrontGrassE', 25, 70, -1, 0, -34, 46, 28)
block('FrontGrassBW', -70, -54, -1, 0, -52, -34, 28)
block('FrontGrassBE', 54, 70, -1, 0, -52, -34, 28)
block('Walk', -8, 8, -1, 0.04, 46, 64, LGREY)
# ---- loop road & sidewalks going all the way around the cinema block
# inner sidewalks (bordering the cinema block x -70..70, z -52..64)
block('PavementS', -78, 78, -1, 0, 64, 72, GREY)
block('PavementN', -78, 78, -1, 0, -60, -52, GREY)
block('PavementW', -78, -70, -1, 0, -52, 64, GREY)
block('PavementE', 70, 78, -1, 0, -52, 64, GREY)
# outer sidewalks (x -102..-94, 94..102; z -84..-76, 88..96)
block('FarWalkS', -102, 102, -1, 0, 88, 96, GREY)
block('FarWalkN', -102, 102, -1, 0, -84, -76, GREY)
block('FarWalkW', -102, -94, -1, 0, -76, 88, GREY)
block('FarWalkE', 94, 102, -1, 0, -76, 88, GREY)
# outer park/neighborhood grass surrounding the loop road
block('OuterGrassS', -142, 142, -1, 0, 96, 142, 28)
block('OuterGrassN', -142, 142, -1, 0, -118, -84, 28)
block('OuterGrassW', -142, -102, -1, 0, -84, 96, 28)
block('OuterGrassE', 102, 142, -1, 0, -84, 96, 28)
for i in range(3):
    block('Step', -9, 9, -1, FL - 1 - i, 46 + i * 2, 48 + i * 2, LGREY)
block('StreetCarpet', -4, 4, 0, 0.15, 52, 64, RED, solid=False)
for side in (-1, 1):
    for z in (53, 59, 65):
        part('Post', side * 5.5, 1.6, z, 0.6, 3.2, 0.6, GOLD)
        part('PostCap', side * 5.5, 3.5, z, 0.9, 0.9, 0.9, GOLD, shape=0, solid=False)
    block('Rope', min(side * 5.35, side * 5.65), max(side * 5.35, side * 5.65), 2.6, 2.9, 53, 65, DRED, solid=False)
    part('BenchSeat', side * 14, 1.5, 51.5, 6, 1, 2.2, BROWN, cls='Seat', yaw=180)
    block('BenchBack', min(side * 11, side * 17), max(side * 11, side * 17), 2.0, 4.1, 50.1, 50.5, BROWN, solid=False)
    for x in (11.5, 16.5):
        part('BenchLeg', side * x, 0.5, 51.5, 0.5, 1.0, 1.6, BLACK)
    part('Bulb', side * 10, FL + 3, 48, 1.2, 1.2, 1.2, YELLOW, shape=0, solid=False)
for i in range(14):
    for y in (FL + 10, FL + 17):
        part('Bulb', -13 + i * 2, y, 47.4, 0.7, 0.7, 0.7, YELLOW, shape=0, solid=False)
def street_lamp(x, z, dx=0, dz=0):
    """Classic hooded street lamp; (dx, dz) is the unit direction the overhanging arm points."""
    part('LampBase', x, 0.7, z, 1.6, 1.4, 1.6, DGREY)
    part('LampPost', x, 8.2, z, 0.65, 13.6, 0.65, BLACK)
    part('LampCap', x, 15.2, z, 0.9, 0.5, 0.9, DGREY, solid=False)
    if dx or dz:
        ax, az = x + dx * 1.8, z + dz * 1.8
        part('LampArm', ax, 14.8, az, 3.6 if dx else 0.45, 0.45, 3.6 if dz else 0.45, BLACK, solid=False)
        hx, hz = x + dx * 3.3, z + dz * 3.3
        part('LampHood', hx, 14.4, hz, 2.2, 0.5, 1.6 if dx else 2.2, DGREY, solid=False)
        part('LampGlass', hx, 13.85, hz, 1.8, 0.6, 1.2 if dx else 1.8, YELLOW, solid=False)
    else:
        part('LampHood', x, 15.8, z, 2.0, 0.5, 2.0, DGREY, solid=False)
        part('LampGlass', x, 15.0, z, 1.5, 1.1, 1.5, YELLOW, solid=False)


for side in (-1, 1):
    street_lamp(side * 16, 58, 0, 1)

# ---- loop road asphalt (four connected sides forming a full driveable/walkable ring)
block('RoadS', -94, 94, -1, -0.2, 72, 88, BLACK)
block('RoadN', -94, 94, -1, -0.2, -76, -60, BLACK)
block('RoadW', -94, -78, -1, -0.2, -60, 72, BLACK)
block('RoadE', 78, 94, -1, -0.2, -60, 72, BLACK)
for x in range(-76, 76, 16):
    if x + 7 < -6 or x > 6:   # none across the front crossing
        block('RoadLine', x, x + 7, -0.2, -0.1, 79.5, 80.5, YELLOW, solid=False)
        block('RoadLine', x, x + 7, -0.2, -0.1, -68.5, -67.5, YELLOW, solid=False)
for z in range(-56, 68, 16):
    block('RoadLine', -86.5, -85.5, -0.2, -0.1, z, z + 7, YELLOW, solid=False)
    block('RoadLine', 85.5, 86.5, -0.2, -0.1, z, z + 7, YELLOW, solid=False)
# kerbs & crosswalks
for z0, z1 in ((71, 72), (88, 89), (-61, -60), (-77, -76)):
    block('Kerb', -78, 78, -0.2, 0.35, z0, z1, LGREY, solid=False)
for x0, x1 in ((-79, -78), (-95, -94), (78, 79), (94, 95)):
    block('Kerb', x0, x1, -0.2, 0.35, -60, 72, LGREY, solid=False)
for x in range(-4, 5, 4):     # front & back crossings
    block('Crossing', x - 1, x + 1, -0.2, -0.08, 74, 86, WHITE, solid=False)
    block('Crossing', x - 1, x + 1, -0.2, -0.08, -74, -62, WHITE, solid=False)
for z in range(2, 11, 4):     # west & east mid-block crossings
    block('Crossing', -92, -80, -0.2, -0.08, z - 1, z + 1, WHITE, solid=False)
    block('Crossing', 80, 92, -0.2, -0.08, z - 1, z + 1, WHITE, solid=False)
# corner stop signs at all 4 intersections of the loop road
for sx, sz in ((-75, 69), (75, 69), (-75, -57), (75, -57)):
    part('SignPole', sx, 4.2, sz, 0.35, 8.4, 0.35, GREY)
    part('StopSign', sx, 8.6, sz, 2.2, 2.2, 0.3, RED, solid=False)
    part('StopRim', sx, 8.6, sz, 2.4, 2.4, 0.2, WHITE, solid=False)


def shop(x, z, w, h, color, trim, face):
    """A box 12 deep whose front is at z; face = +1 looks toward +z, -1 toward -z."""
    z_back = z - face * 12
    block('Shop', x - w / 2, x + w / 2, -1, h, min(z, z_back), max(z, z_back), color)
    # parapet cornice + roof cap + rooftop AC unit
    block('ShopCornice', x - w / 2 - 0.3, x + w / 2 + 0.3, h - 0.6, h, min(z + face * 0.4, z_back - face * 0.3), max(z + face * 0.4, z_back - face * 0.3), trim, solid=False)
    block('ShopRoof', x - w / 2 - 0.5, x + w / 2 + 0.5, h, h + 1, min(z + face, z_back - face * 0.5), max(z + face, z_back - face * 0.5), trim, solid=False)
    block('RoofAC', x + w / 5, x + w / 5 + 3.2, h + 1, h + 3.0, min(z - face * 4, z - face * 7), max(z - face * 4, z - face * 7), LGREY)
    # framed entrance door + doorknob + mat
    part('ShopDoorFrame', x, 3.3, z + face * 0.12, 4.6, 7.2, 0.3, trim, solid=False)
    part('ShopDoor', x, 3.1, z + face * 0.22, 3.8, 6.8, 0.3, DBROWN, solid=False)
    part('DoorKnob', x + 1.2, 3.0, z + face * 0.42, 0.35, 0.35, 0.35, GOLD, shape=0, solid=False)
    for dx in (-w / 3, w / 3):
        for y in (4.2, 11.2) if h > 13 else (4.2,):
            part('WinFrame', x + dx, y, z + face * 0.12, 4.6, 4.6, 0.3, trim, solid=False)
            part('ShopWindow', x + dx, y, z + face * 0.22, 3.8, 3.8, 0.3, YELLOW, solid=False)
            part('WinSill', x + dx, y - 2.3, z + face * 0.45, 4.8, 0.4, 0.7, trim, solid=False)
    for i in range(4):
        ax = x - w / 2 + 1 + i * ((w - 2) / 4)
        aw = (w - 2) / 4
        block('Awning', ax, ax + aw, 7.0, 7.7, min(z + face * 0.3, z + face * 3.1), max(z + face * 0.3, z + face * 3.1), WHITE if i % 2 else color, solid=False)


def house(x, z, w, d, wall_col, roof_col, face_x):
    """Classic 2008 neighborhood house with pitched roof, framed windows, walkway, bushes & porch."""
    x0, x1 = x - d / 2, x + d / 2
    z0, z1 = z - w / 2, z + w / 2
    block('HouseFoundation', x0 - 0.3, x1 + 0.3, 0, 0.9, z0 - 0.3, z1 + 0.3, GREY)
    block('HouseBody', x0, x1, 0.9, 12, z0, z1, wall_col)
    for step in range(4):
        ins = step * 1.4
        block('HouseRoof', x0 - 0.8 + ins, x1 + 0.8 - ins, 12 + step * 1.5, 13.5 + step * 1.5, z0 - 0.8, z1 + 0.8, roof_col)
    block('Chimney', x - 1.5, x + 1.5, 14, 20.5, z1 - 4, z1 - 1, DRED)
    block('ChimneyCap', x - 1.8, x + 1.8, 20.5, 21.1, z1 - 4.3, z1 - 0.7, DGREY, solid=False)
    fx = x1 if face_x > 0 else x0
    px0, px1 = (fx, fx + 4.5) if face_x > 0 else (fx - 4.5, fx)
    block('Porch', px0, px1, 0, 1.2, z0 + 2, z1 - 2, BROWN)
    # walkway connecting porch to sidewalk + small porch step
    wx0, wx1 = (fx + 4.5, fx + 8.5) if face_x > 0 else (fx - 8.5, fx - 4.5)
    block('HouseWalk', wx0, wx1, 0, 0.12, z - 2.0, z + 2.0, LGREY, solid=False)
    for pz in (z0 + 2.5, z1 - 2.5):
        part('PorchPost', fx + face_x * 4.0, 5.2, pz, 0.7, 8, 0.7, WHITE)
    block('PorchRoof', min(fx, fx + face_x * 4.8), max(fx, fx + face_x * 4.8), 9.2, 10.0, z0 + 1.5, z1 - 1.5, roof_col, solid=False)
    part('DoorFrame', fx + face_x * 0.12, 4.5, z, 0.3, 6.8, 4.2, WHITE, solid=False)
    part('HouseDoor', fx + face_x * 0.24, 4.4, z, 0.3, 6.4, 3.6, DBROWN, solid=False)
    part('DoorKnob', fx + face_x * 0.42, 4.2, z + 1.1, 0.35, 0.35, 0.35, GOLD, shape=0, solid=False)
    for dz in (-w / 3, w / 3):
        part('WinFrame', fx + face_x * 0.12, 6.2, z + dz, 0.3, 4.0, 4.0, WHITE, solid=False)
        part('HouseWindow', fx + face_x * 0.24, 6.2, z + dz, 0.3, 3.3, 3.3, YELLOW, solid=False)
        part('WinSill', fx + face_x * 0.42, 4.1, z + dz, 0.6, 0.35, 4.2, WHITE, solid=False)
        # front garden shrubs with little flowers
        part('Shrub', fx + face_x * 5.8, 1.0, z + dz, 2.2, 2.0, 3.2, 141)
        part('Flower', fx + face_x * 5.8, 2.15, z + dz, 0.6, 0.4, 0.6, RED if dz < 0 else YELLOW, solid=False)
    part('PorchBench', fx + face_x * 2.2, 1.8, z + w / 4, 2.0, 1.0, 4.2, BROWN, cls='Seat', yaw=-90 if face_x > 0 else 90)


def house_z(x, z, w, d, wall_col, roof_col, face_z):
    """Classic 2008 house facing +z (face_z=+1) or -z (face_z=-1)."""
    x0, x1 = x - w / 2, x + w / 2
    z0, z1 = z - d / 2, z + d / 2
    block('HouseFoundation', x0 - 0.3, x1 + 0.3, 0, 0.9, z0 - 0.3, z1 + 0.3, GREY)
    block('HouseBody', x0, x1, 0.9, 12, z0, z1, wall_col)
    for step in range(4):
        ins = step * 1.4
        block('HouseRoof', x0 - 0.8, x1 + 0.8, 12 + step * 1.5, 13.5 + step * 1.5, z0 - 0.8 + ins, z1 + 0.8 - ins, roof_col)
    block('Chimney', x1 - 4, x1 - 1, 14, 20.5, z - 1.5, z + 1.5, DRED)
    block('ChimneyCap', x1 - 4.3, x1 - 0.7, 20.5, 21.1, z - 1.8, z + 1.8, DGREY, solid=False)
    fz = z1 if face_z > 0 else z0
    pz0, pz1 = (fz, fz + 4.5) if face_z > 0 else (fz - 4.5, fz)
    block('Porch', x0 + 2, x1 - 2, 0, 1.2, pz0, pz1, BROWN)
    wz0, wz1 = (fz + 4.5, fz + 8.5) if face_z > 0 else (fz - 8.5, fz - 4.5)
    block('HouseWalk', x - 2.0, x + 2.0, 0, 0.12, wz0, wz1, LGREY, solid=False)
    for px in (x0 + 2.5, x1 - 2.5):
        part('PorchPost', px, 5.2, fz + face_z * 4.0, 0.7, 8, 0.7, WHITE)
    block('PorchRoof', x0 + 1.5, x1 - 1.5, 9.2, 10.0, min(fz, fz + face_z * 4.8), max(fz, fz + face_z * 4.8), roof_col, solid=False)
    part('DoorFrame', x, 4.5, fz + face_z * 0.12, 4.2, 6.8, 0.3, WHITE, solid=False)
    part('HouseDoor', x, 4.4, fz + face_z * 0.24, 3.6, 6.4, 0.3, DBROWN, solid=False)
    part('DoorKnob', x + 1.1, 4.2, fz + face_z * 0.42, 0.35, 0.35, 0.35, GOLD, shape=0, solid=False)
    for dx in (-w / 3, w / 3):
        part('WinFrame', x + dx, 6.2, fz + face_z * 0.12, 4.0, 4.0, 0.3, WHITE, solid=False)
        part('HouseWindow', x + dx, 6.2, fz + face_z * 0.24, 3.3, 3.3, 0.3, YELLOW, solid=False)
        part('WinSill', x + dx, 4.1, fz + face_z * 0.42, 4.2, 0.35, 0.6, WHITE, solid=False)
        part('Shrub', x + dx, 1.0, fz + face_z * 5.8, 3.2, 2.0, 2.2, 141)
        part('Flower', x + dx, 2.15, fz + face_z * 5.8, 0.6, 0.4, 0.6, RED if dx < 0 else YELLOW, solid=False)
    part('PorchBench', x + w / 4, 1.8, fz + face_z * 2.2, 4.2, 1.0, 2.0, BROWN, cls='Seat', yaw=180 if face_z > 0 else 0)


def tree(x, z, h=7, leaf_col=28):
    """Layered classic Roblox tree with planter bed, trunk, and 3-cluster leafy canopy."""
    part('TreeBed', x, 0.3, z, 3.2, 0.6, 3.2, DBROWN)
    part('Trunk', x, h / 2 + 0.5, z, 1.2, h, 1.2, BROWN)
    part('Leaves', x, h + 1.8, z, 5.4, 4.8, 5.4, leaf_col, shape=0, solid=False)
    part('Leaves', x - 1.5, h + 0.8, z + 0.9, 3.8, 3.6, 3.8, 141, shape=0, solid=False)
    part('Leaves', x + 1.5, h + 0.9, z - 0.8, 3.8, 3.6, 3.8, 37, shape=0, solid=False)


def car(x, z, body_col, yaw=90):
    """Classic blocky car with bumpers. yaw=90 faces -x, -90 faces +x, 0 faces -z, 180 faces +z."""
    if yaw in (90, -90):
        s = 1 if yaw == 90 else -1
        part('CarBody', x, 1.4, z, 4.6, 1.6, 9.2, body_col, yaw=yaw)
        part('CarHood', x - s * 2.5, 2.3, z, 4.4, 0.5, 3.2, body_col, yaw=yaw, solid=False)
        part('CarCab', x + s * 0.8, 3.1, z, 4.2, 1.8, 4.2, WHITE, alpha=0.35, yaw=yaw, solid=False)
        part('CarRoof', x + s * 0.8, 4.2, z, 4.4, 0.4, 4.4, body_col, yaw=yaw, solid=False)
        part('CarSeat', x + s * 0.6, 1.9, z, 2.4, 0.8, 2.4, DGREY, cls='Seat', yaw=yaw)
        for bx in (-4.75, 4.75):
            part('Bumper', x + bx, 0.85, z, 0.45, 0.55, 4.8, LGREY, solid=False)
        for dx in (-2.8, 2.8):
            for dz in (-2.3, 2.3):
                part('Wheel', x + dx, 0.9, z + dz, 1.8, 1.8, 1.0, BLACK, shape=0)
        for dz in (-1.5, 1.5):
            part('HeadLight', x - s * 4.65, 1.5, z + dz, 0.3, 0.7, 0.9, YELLOW, solid=False)
            part('TailLight', x + s * 4.65, 1.5, z + dz, 0.3, 0.7, 0.9, RED, solid=False)
    else:
        s = 1 if yaw == 0 else -1   # yaw=0: nose at -z, yaw=180: nose at +z
        part('CarBody', x, 1.4, z, 4.6, 1.6, 9.2, body_col, yaw=yaw)
        part('CarHood', x, 2.3, z - s * 2.5, 4.4, 0.5, 3.2, body_col, yaw=yaw, solid=False)
        part('CarCab', x, 3.1, z + s * 0.8, 4.2, 1.8, 4.2, WHITE, alpha=0.35, yaw=yaw, solid=False)
        part('CarRoof', x, 4.2, z + s * 0.8, 4.4, 0.4, 4.4, body_col, yaw=yaw, solid=False)
        part('CarSeat', x, 1.9, z + s * 0.6, 2.4, 0.8, 2.4, DGREY, cls='Seat', yaw=yaw)
        for bz in (-4.75, 4.75):
            part('Bumper', x, 0.85, z + bz, 4.8, 0.55, 0.45, LGREY, solid=False)
        for dx in (-2.3, 2.3):
            for dz in (-2.8, 2.8):
                part('Wheel', x + dx, 0.9, z + dz, 1.0, 1.8, 1.8, BLACK, shape=0)
        for dx in (-1.5, 1.5):
            part('HeadLight', x + dx, 1.5, z - s * 4.65, 0.9, 0.7, 0.3, YELLOW, solid=False)
            part('TailLight', x + dx, 1.5, z + s * 4.65, 0.9, 0.7, 0.3, RED, solid=False)


# ---- cinema parking lot right behind the theatre (x -54..54, z -52..-34)
block('ParkingLot', -54, 54, -1, -0.05, -52, -34, DGREY)
block('ParkingDrive', -8, 8, -1, -0.05, -60, -52, DGREY)   # driveway into North Road
for px in (-48, -36, -24, -12, 12, 24, 36, 48):
    block('StallLine', px - 0.25, px + 0.25, -0.05, 0.05, -46, -35, WHITE, solid=False)
for cx in (-42, -30, -18, 18, 30, 42):
    block('CurbStop', cx - 3.5, cx + 3.5, 0, 0.6, -36.2, -35.2, YELLOW)
# dumpster tucked neatly in the far east corner (outside the stalls) + parking lot lights + properly parked cars
block('Dumpster', 49, 53.5, 0, 3.6, -37.5, -34.2, 141)
block('DumpsterLid', 48.8, 53.7, 3.6, 4.0, -37.7, -34.2, BLACK, solid=False)
for lx in (-48, 48):
    street_lamp(lx, -50, 0, 1)
car(-42, -41.2, RED, yaw=180)
car(-18, -41.2, BLUE, yaw=0)
car(30, -41.2, YELLOW, yaw=180)
car(42, -41.2, GREEN, yaw=0)

def enterable_house(x, z, w, d, wall_col, roof_col, face_x):
    """Hollow walk-in 2008 house with open doorway, tiled floor, couch (Seat), table, TV & lamp."""
    x0, x1 = x - d / 2, x + d / 2
    z0, z1 = z - w / 2, z + w / 2
    t = 1.0
    block('HouseFloor', x0, x1, 0, 0.4, z0, z1, SAND)
    # 3 solid walls + front wall split around a 4.6-wide open doorway
    bx = x0 if face_x > 0 else x1 - t
    fx = x1 - t if face_x > 0 else x0
    block('HouseWallB', bx, bx + t, 0.4, 12, z0, z1, wall_col)
    block('HouseWallS', x0, x1, 0.4, 12, z0, z0 + t, wall_col)
    block('HouseWallN', x0, x1, 0.4, 12, z1 - t, z1, wall_col)
    block('HouseWallF1', fx, fx + t, 0.4, 12, z0, z - 2.3, wall_col)
    block('HouseWallF2', fx, fx + t, 0.4, 12, z + 2.3, z1, wall_col)
    block('HouseLintel', fx, fx + t, 7.6, 12, z - 2.3, z + 2.3, wall_col)
    for step in range(4):
        ins = step * 1.4
        block('HouseRoof', x0 - 0.8 + ins, x1 + 0.8 - ins, 12 + step * 1.5, 13.5 + step * 1.5, z0 - 0.8, z1 + 0.8, roof_col)
    block('Chimney', x - 1.5, x + 1.5, 14, 20, z1 - 4, z1 - 1, DRED)
    # porch
    efx = x1 if face_x > 0 else x0
    px0, px1 = (efx, efx + 4.5) if face_x > 0 else (efx - 4.5, efx)
    block('Porch', px0, px1, 0, 0.4, z0 + 2, z1 - 2, BROWN)
    for pz in (z0 + 2.5, z1 - 2.5):
        part('PorchPost', efx + face_x * 4.0, 4.8, pz, 0.7, 8.8, 0.7, WHITE)
    block('PorchRoof', min(efx, efx + face_x * 4.8), max(efx, efx + face_x * 4.8), 9.2, 10.0, z0 + 1.5, z1 - 1.5, roof_col, solid=False)
    for dz in (-w / 3, w / 3):
        part('HouseWindow', efx + face_x * 0.2, 6.2, z + dz, 0.4, 3.4, 3.4, YELLOW, solid=False)
    # interior furniture: rug, couch (Seat), coffee table, TV
    block('HouseRug', x - 3.5, x + 3.5, 0.4, 0.55, z - 4.5, z + 4.5, DRED, solid=False)
    cx = x - face_x * 3.8
    part('CouchSeat', cx, 1.3, z, 2.6, 1.0, 7.0, RED, cls='Seat', yaw=-90 if face_x > 0 else 90)
    block('CouchBack', cx - face_x * 1.5, cx - face_x * 0.9, 1.3, 3.8, z - 3.5, z + 3.5, DRED)
    block('CoffeeTable', x - 1.2, x + 1.2, 0.4, 2.0, z - 2.2, z + 2.2, BROWN)
    block('TVStand', x + face_x * 3.5, x + face_x * 5.2, 0.4, 2.4, z - 5.5, z - 1.5, DBROWN)
    block('TVBody', x + face_x * 3.7, x + face_x * 5.0, 2.4, 5.2, z - 5.0, z - 2.0, BLACK)
    block('TVScreen', x + face_x * 3.55, x + face_x * 3.7, 2.8, 4.8, z - 4.6, z - 2.4, 102, solid=False)


def enterable_diner(x, z):
    """Walk-in Corner Diner & Arcade across from the cinema (facing -z): booths, counter, jukebox, 3 arcade machines."""
    w, d, h = 24, 18, 13
    x0, x1, z0, z1 = x - w / 2, x + w / 2, z, z + d
    # checkered floor
    for ix in range(6):
        for iz in range(4):
            block('DinerTile', x0 + ix * 4, x0 + (ix + 1) * 4, 0, 0.3, z0 + iz * 4.5, z0 + (iz + 1) * 4.5, WHITE if (ix + iz) % 2 == 0 else BLACK)
    # 3 walls + front wall with wide open doorway (x-3..x+3)
    block('DinerWallB', x0, x1, 0.3, h, z1 - 1, z1, RED)
    block('DinerWallW', x0, x0 + 1, 0.3, h, z0, z1, RED)
    block('DinerWallE', x1 - 1, x1, 0.3, h, z0, z1, RED)
    block('DinerWallF1', x0, x - 3, 0.3, h, z0, z0 + 1, RED)
    block('DinerWallF2', x + 3, x1, 0.3, h, z0, z0 + 1, RED)
    block('DinerLintel', x - 3, x + 3, 8.2, h, z0, z0 + 1, RED)
    block('DinerRoof', x0 - 0.8, x1 + 0.8, h, h + 1.2, z0 - 1, z1 + 0.8, WHITE)
    block('DinerTrim', x0 - 1, x1 + 1, h - 0.5, h + 0.2, z0 - 1.2, z0, YELLOW, solid=False)
    for i in range(6):
        block('Awning', x0 + i * 4, x0 + (i + 1) * 4, 7.6, 8.4, z0 - 2.8, z0, WHITE if i % 2 else RED, solid=False)
    # diner booths (left side, x0+1.5..x0+7.5) with Seats
    for bz in (z0 + 4.5, z0 + 11.5):
        block('BoothTable', x0 + 2, x0 + 7, 0.3, 2.8, bz - 1.5, bz + 1.5, WHITE)
        part('BoothSeat1', x0 + 4.5, 1.2, bz - 2.6, 5.0, 1.0, 1.8, RED, cls='Seat', yaw=180)
        part('BoothSeat2', x0 + 4.5, 1.2, bz + 2.6, 5.0, 1.0, 1.8, RED, cls='Seat', yaw=0)
    # snack counter & stools (back-right)
    block('DinerCounter', x + 1, x1 - 2, 0.3, 3.4, z1 - 5.5, z1 - 4.0, WHITE)
    for sx in (x + 2.5, x + 5.5, x + 8.5):
        part('Stool', sx, 1.4, z1 - 6.8, 1.6, 0.8, 1.6, RED, cls='Seat', yaw=180)
    # jukebox (back-center)
    block('Jukebox', x - 2.5, x - 0.2, 0.3, 6.2, z1 - 3.2, z1 - 1.2, ORANGE)
    block('JukeGlow', x - 2.2, x - 0.5, 3.2, 5.4, z1 - 3.35, z1 - 3.2, YELLOW, solid=False)
    # 3 classic arcade cabinets along the east wall
    for az, col in ((z0 + 3.5, BLUE), (z0 + 7.2, GREEN), (z0 + 10.9, 104)):
        block('ArcadeCab', x1 - 3.6, x1 - 1.2, 0.3, 6.6, az - 1.3, az + 1.3, col)
        block('ArcadeScr', x1 - 3.75, x1 - 3.6, 3.6, 5.6, az - 0.9, az + 0.9, 102, solid=False)
        block('ArcadeDeck', x1 - 4.2, x1 - 3.6, 2.8, 3.3, az - 1.1, az + 1.1, BLACK)


# ---- neighborhood houses flanking the cinema on the inner block (front pair are enterable walk-in houses!)
house(-52, -12, 22, 16, SAND, DRED, -1)
enterable_house(-52, 26, 22, 16, WHITE, BLUE, -1)
house(52, -12, 22, 16, BLUE, BROWN, 1)
enterable_house(52, 26, 22, 16, YELLOW, DRED, 1)
for sx, sz in ((-35, -12), (-35, 26), (35, -12), (35, 26)):
    tree(sx, sz, 7)

# ---- south side across the street (z > 96): shops + enterable Corner Diner/Arcade (x=-26)
for x, w, h, color, trim in ((-82, 20, 15, BLUE, WHITE), (-54, 20, 16, RED, WHITE), (2, 20, 19, SAND, BROWN), (28, 18, 14, GREEN, WHITE), (54, 20, 17, DGREY, DRED), (82, 20, 15, SAND, BROWN)):
    shop(x, 96, w, h, color, trim, -1)
enterable_diner(-26, 96)

# ---- west side across the west road (x < -102): full row of neighborhood houses
for hz, wc, rc in ((-72, GREEN, BROWN), (-36, SAND, DRED), (0, BLUE, DGREY), (36, WHITE, BROWN), (72, RED, DGREY)):
    house(-118, hz, 22, 16, wc, rc, 1)
    tree(-107, hz - 16, 7)

# ---- east side across the east road (x > 102): full row of neighborhood houses
for hz, wc, rc in ((-72, SAND, BROWN), (-36, WHITE, DRED), (0, GREEN, DGREY), (36, RED, DGREY), (72, YELLOW, BROWN)):
    house(118, hz, 22, 16, wc, rc, -1)
    tree(107, hz - 16, 7)

# ---- north side behind the parking lot across the north road (z < -84): Swingset Park + Basketball Court enclosed by houses + back sidewalk
# houses flanking the swingset park & basketball court on North Road
for hx, wc, rc in ((-82, BLUE, WHITE), (-56, SAND, DRED), (76, RED, DGREY)):
    house_z(hx, -98, 22, 16, wc, rc, 1)
# fenced basketball court right next to the swingset park (x 16..58, z -113..-86) with loose basketballs & hoops
block('CourtFloor', 16, 58, -1, 0.15, -113, -86, DRED)
block('CourtLineM', 36.7, 37.3, 0.15, 0.22, -113, -86, WHITE, solid=False)
for cx0, cx1 in ((16, 25), (49, 58)):
    block('CourtKey', cx0, cx1, 0.15, 0.22, -104, -95, ORANGE, solid=False)
for fx0, fx1, fz0, fz1 in ((15.5, 58.5, -113.5, -113), (15.5, 32, -86, -85.5), (42, 58.5, -86, -85.5), (15.5, 16, -113, -86), (58, 58.5, -113, -86)):
    block('CourtFence', fx0, fx1, 0, 5.5, fz0, fz1, DGREY, alpha=0.45)
for hx, face, tag in ((17.5, 1, 'W'), (56.5, -1, 'E')):
    part('HoopPole', hx, 6.0, -99.5, 0.8, 12, 0.8, BLACK)
    part('Backboard', hx + face * 0.8, 11.5, -99.5, 0.5, 4.0, 6.0, WHITE)
    part('HoopRim_' + tag, hx + face * 2.2, 10.2, -99.5, 2.2, 0.4, 2.2, ORANGE, solid=False)
    part('HoopNet_' + tag, hx + face * 2.2, 9.2, -99.5, 1.6, 1.6, 1.6, WHITE, alpha=0.4, solid=False)
    part('HoopSensor_' + tag, hx + face * 2.2, 9.1, -99.5, 2.4, 1.2, 2.4, YELLOW, alpha=1.0, solid=False)
part('Basketball', 35, 2.0, -99.5, 2.2, 2.2, 2.2, ORANGE, shape=0, anchored=False)
part('Basketball', 39, 2.0, -96.0, 2.2, 2.2, 2.2, ORANGE, shape=0, anchored=False)
part('CourtBench', 37, 1.0, -111, 8.0, 1.0, 2.0, BROWN, cls='Seat', yaw=180)
# ball rack (walk up to grab the playable Basketball shooting tool!) + court scoreboard (5 pips per side)
block('Stand_Basketball', 27.5, 31.5, 0, 2.4, -112.2, -109.8, BLACK)
part('RackBall', 28.5, 3.2, -111, 1.8, 1.8, 1.8, ORANGE, shape=0, solid=False)
part('RackBall', 30.5, 3.2, -111, 1.8, 1.8, 1.8, ORANGE, shape=0, solid=False)
block('ScorePostL', 32.5, 33.1, 0, 8.5, -113.8, -113.2, BLACK)
block('ScorePostR', 40.9, 41.5, 0, 8.5, -113.8, -113.2, BLACK)
block('ScoreBoard', 32.0, 42.0, 6.2, 10.2, -113.8, -113.0, BLACK)
block('ScoreTagW', 32.6, 36.6, 9.1, 9.8, -113.0, -112.7, RED, solid=False)
block('ScoreTagE', 37.4, 41.4, 9.1, 9.8, -113.0, -112.7, BLUE, solid=False)
for i in range(5):
    part(f'PipW_{i + 1}', 33.0 + i * 0.85, 7.6, -112.85, 0.6, 0.9, 0.3, DGREY, solid=False)
    part(f'PipE_{i + 1}', 37.8 + i * 0.85, 7.6, -112.85, 0.6, 0.9, 0.3, DGREY, solid=False)
# swingset park enclosure (x -44..12, z -114..-84) with low fence, benches, trees
for x0, x1, z0, z1 in ((-44, -43, -114, -84), (11, 12, -114, -84)):
    block('ParkFence', x0, x1, 0, 2.4, z0, z1, WHITE)
for bx, bz, yaw in ((-40, -90, 0), (6, -90, 0), (-36, -111, 180), (2, -111, 180)):
    part('ParkBench', bx, 1.0, bz, 5.0, 1.0, 2.0, BROWN, cls='Seat', yaw=yaw)
for tx, tz in ((-40, -110), (7, -110), (-40, -87), (7, -87)):
    tree(tx, tz, 7)

# ---- street furniture, streetlights, and parked cars around the loop road
for side in (-1, 1):
    for x, z in ((27, 68), (54, 68), (13, 93), (44, 93), (68, 93)):
        tree(side * x, z, 6)
    part('BinBody', side * 20, 1.5, 69, 2, 3, 2, DGREY)
    part('BinLid', side * 20, 3.2, 69, 2.4, 0.4, 2.4, BLACK, solid=False)
part('Hydrant', 9, 1.1, 69.5, 1.2, 2.2, 1.2, RED)
part('HydrantCap', 9, 2.5, 69.5, 1.4, 0.6, 1.4, RED, solid=False)
part('HydrantArm', 9, 1.5, 69.5, 2.2, 0.6, 0.6, RED, solid=False)
block('MailBox', -11, -8.6, 0.8, 3.6, 68.6, 70.4, BLUE)
for x in (-10.6, -9.2):
    block('MailLeg', x, x + 0.3, 0, 0.8, 69.2, 69.8, BLACK, solid=False)
for lx, lz, dx, dz in (
    (-32, 90, 0, -1), (32, 90, 0, -1),
    (-74, 30, -1, 0), (-74, -20, -1, 0),
    (74, 30, 1, 0), (74, -20, 1, 0),
    (-32, -56, 0, -1), (32, -56, 0, -1),
    (-98, 6, 1, 0), (98, -20, -1, 0),
):
    street_lamp(lx, lz, dx, dz)
# working cantilevered traffic lights at the front crosswalk (arm extends over the road)
def traffic_light(x, z, arm_dz):
    """Mast pole on sidewalk with overhanging arm over road, yellow signal head, black visors, round R/Y/G lenses."""
    part('TrafficBase', x, 0.6, z, 1.5, 1.2, 1.5, DGREY)
    part('TrafficPole', x, 8.2, z, 0.7, 14.0, 0.7, DGREY)
    part('TrafficCap', x, 15.4, z, 0.9, 0.5, 0.9, BLACK, solid=False)
    # pedestrian signal box on pole
    part('PedBox', x, 7.6, z + arm_dz * 0.65, 1.2, 1.5, 0.7, BLACK, solid=False)
    part('PedGlow', x, 7.6, z + arm_dz * 1.05, 0.8, 0.9, 0.2, WHITE, solid=False)
    # overhanging mast arm extending 7 studs out over the road lane
    part('TrafficArm', x, 14.8, z + arm_dz * 3.5, 0.5, 0.5, 7.2, DGREY, solid=False)
    hz = z + arm_dz * 6.4
    part('SignalMount', x, 14.0, hz, 0.4, 1.2, 0.4, BLACK, solid=False)
    part('SignalBody', x, 11.4, hz, 1.7, 4.6, 1.4, YELLOW, solid=False)
    part('SignalFace', x, 11.4, hz, 1.9, 4.2, 1.0, BLACK, solid=False)
    for nm, ly, col in (('TL_Red', 12.8, RED), ('TL_Yellow', 11.4, DGREY), ('TL_Green', 10.0, DGREY)):
        for sx in (-0.95, 0.95):
            part(nm, x + sx, ly, hz, 0.55, 0.95, 0.95, col, shape=0, solid=False)
            part('Visor', x + sx * 1.15, ly + 0.5, hz, 0.6, 0.18, 1.05, BLACK, solid=False)


traffic_light(-12, 71, 1)
traffic_light(12, 89, -1)
# working sidewalk vending machines (BloxyCola & Popcorn — walk up to grab one!)
for vx, vz, item, col in ((-16, 69.5, 'BloxyCola', BLUE), (16, 69.5, 'Popcorn', RED)):
    block('Stand_' + item, vx - 1.6, vx + 1.6, 0, 6.2, vz - 1.2, vz + 1.2, col)
    block('VendingGlass', vx - 1.2, vx + 1.2, 2.4, 5.4, vz - 1.35, vz + 1.35, WHITE, alpha=0.3, solid=False)
    block('VendingSlot', vx - 1.0, vx + 1.0, 0.8, 1.8, vz - 1.35, vz + 1.35, BLACK, solid=False)
# classic red phone booth & bus stop shelter on the front sidewalks
block('PhoneBase', -34, -30.5, 0, 0.4, 67.5, 70.5, DGREY)
block('PhoneBack', -34, -30.5, 0.4, 7.6, 67.5, 68.1, RED)
block('PhoneSideL', -34, -33.4, 0.4, 7.6, 68.1, 70.5, RED)
block('PhoneSideR', -31.1, -30.5, 0.4, 7.6, 68.1, 70.5, RED)
block('PhoneGlass', -33.4, -31.1, 2.4, 6.8, 68.2, 70.3, WHITE, alpha=0.5, solid=False)
block('PhoneRoof', -34.3, -30.2, 7.6, 8.4, 67.2, 70.8, RED)
# bus stop shelter (east front sidewalk, x 34..46, z 66..70)
block('BusBack', 34, 46, 0, 7.6, 65.8, 66.4, DGREY)
block('BusGlass', 34.8, 45.2, 1.4, 7.0, 66.4, 66.7, 102, alpha=0.45, solid=False)
for bx in (34.2, 45.4):
    block('BusPost', bx, bx + 0.5, 0, 7.6, 69.2, 69.7, DGREY)
block('BusRoof', 33.4, 46.6, 7.6, 8.3, 65.2, 70.4, BLUE)
part('BusBench', 40, 1.2, 67.6, 8.0, 0.9, 2.0, BROWN, cls='Seat', yaw=180)
# cinema front flower gardens
def flower(x, z, petal_col, h=1.3):
    """Multi-petal classic Roblox flower: thin green stem, 2 side leaves, yellow center, 4 petals."""
    part('Stem', x, h / 2, z, 0.22, h, 0.22, 28, solid=False)
    part('Leaf', x + 0.32, h * 0.45, z, 0.48, 0.16, 0.24, 37, solid=False)
    part('Leaf', x - 0.32, h * 0.62, z, 0.48, 0.16, 0.24, 37, solid=False)
    y = h + 0.1
    part('Bud', x, y + 0.08, z, 0.44, 0.3, 0.44, YELLOW, solid=False)
    for dx, dz, sx, sz in ((0.44, 0, 0.52, 0.42), (-0.44, 0, 0.52, 0.42), (0, 0.44, 0.42, 0.52), (0, -0.44, 0.42, 0.52)):
        part('Petal', x + dx, y, z + dz, sx, 0.22, sz, petal_col, solid=False)


def bush(x, z):
    """Soft rounded garden shrub."""
    part('Bush', x, 1.1, z, 3.0, 2.2, 3.0, 141, shape=0)
    part('Bush', x + 1.2, 0.85, z + 0.7, 2.2, 1.7, 2.2, 28, shape=0, solid=False)
    part('Bush', x - 1.1, 0.9, z - 0.6, 2.1, 1.8, 2.1, 37, shape=0, solid=False)


for side in (-1, 1):
    # soft garden bushes & colorful multi-petal flowers across the open side lawns (z 36..62)
    for bx, bz in ((28, 49), (62, 58), (34, 60)):
        bush(side * bx, bz)
    GARDEN = (
        (23, 55, RED, 1.4), (25, 58, WHITE, 1.2), (22, 60, 104, 1.5), (27, 56, ORANGE, 1.3),
        (32, 53, 23, 1.4), (36, 55, RED, 1.2), (39, 52, WHITE, 1.5), (42, 57, 104, 1.3),
        (46, 54, ORANGE, 1.4), (49, 59, RED, 1.2), (53, 55, 23, 1.5), (56, 60, WHITE, 1.3),
        (59, 53, 104, 1.4), (64, 51, RED, 1.2), (44, 48, 23, 1.4), (50, 46, ORANGE, 1.3),
        (57, 45, WHITE, 1.5), (38, 44, RED, 1.3), (31, 42, 104, 1.2), (41, 61, ORANGE, 1.4),
    )
    for fx, fz, col, fh in GARDEN:
        flower(side * fx, fz, col, fh)

car(-32, 76, RED, yaw=90)
car(36, 84, BLUE, yaw=-90)
car(-40, -64, GREEN, yaw=90)

# concession stand (left): real gear from two 2008 places. Walk into a piece of the counter to take the item on it.
GAMES_ROOT = Path(__file__).resolve().parents[3] / 'work/wasm-client/stable-build/games'
GAMES = GAMES_ROOT / '2008'
BOWLING, HOTEL = 'blXhd_-_ROBLOX_Bowling_Alley', 'bobulator_-_(1)_Face_your_fears_-_Haunted_hotel'
SNACKS = (('BloxyCola', HOTEL, BLUE), ('Bloxiade', BOWLING, GREEN), ('Popcorn', BOWLING, RED))
tools, starter, trees = [], [], {}
for n, (item, game, color) in enumerate(SNACKS):
    if game not in trees:
        trees[game] = ET.parse(GAMES / f'{game}.rbxl').getroot()
    root = trees[game]
    tool = copy.deepcopy(next(i for i in root.iter('Item') if i.get('class') == 'Tool' and i.findtext("Properties/string[@name='Name']") == item))
    for e in tool.iter():   # referents must not collide between the source places and this one
        if e.get('referent'):
            e.set('referent', f'T{n}_{e.get("referent")}')
        if e.tag == 'Ref' and (e.text or 'null') != 'null':
            e.text = f'T{n}_{e.text}'
    tools.append(ET.tostring(tool, encoding='unicode', short_empty_elements=False))
    x = -20.5 + n * 3.4
    block('Stand_' + item, x, x + 3.2, FL, FL + 3.4, 33, 36, color)
    block('CounterTop', x, x + 3.2, FL + 3.4, FL + 4, 32.6, 36.4, WHITE)
    show = copy.deepcopy(next(i for i in tool.findall('Item') if i.findtext("Properties/string[@name='Name']") == 'Handle'))
    for child in show.findall('Item'):
        if not child.get('class').endswith('Mesh'):
            show.remove(child)
    show.set('referent', f'SHOW{n}')
    pr = show.find('Properties')
    pr.find("string[@name='Name']").text = 'Display'
    for tag, key, value in (('bool', 'Anchored', 'true'), ('bool', 'CanCollide', 'false'), ('bool', 'Locked', 'true')):
        e = pr.find(f"{tag}[@name='{key}']")
        (e if e is not None else ET.SubElement(pr, tag, name=key)).text = value
    frame = pr.find("CoordinateFrame[@name='CFrame']")
    for tag, v in zip('X Y Z R00 R01 R02 R10 R11 R12 R20 R21 R22'.split(), (x + 1.6, FL + 5.2, 34.5, 1, 0, 0, 0, 1, 0, 0, 0, 1)):
        frame.find(tag).text = str(v)
    items.append(ET.tostring(show, encoding='unicode', short_empty_elements=False))
# Playable Basketball Tool in Lighting (grab from court rack; click to shoot a parabolic arc at the hoop!)
BBALL_LUA = '''local tool = script.Parent
local debounce = false
tool.Activated:connect(function()
  if debounce then return end
  local char = tool.Parent
  local torso = char and char:FindFirstChild("Torso")
  local handle = tool:FindFirstChild("Handle")
  if not (torso and handle) then return end
  debounce = true
  -- Aim toward the nearest hoop in front of the player, or forward along their lookVector
  local look = torso.CFrame.lookVector
  local origin = handle.Position + Vector3.new(0, 1.5, 0)
  local bestTarget, bestDot = nil, 0.25
  for _, name in ipairs({"HoopRim_W", "HoopRim_E"}) do
    local rim = game.Workspace:FindFirstChild(name)
    if rim then
      local toRim = rim.Position - origin
      local dist = toRim.magnitude
      if dist < 55 then
        local d = Vector3.new(toRim.x, 0, toRim.z).unit:Dot(Vector3.new(look.x, 0, look.z).unit)
        if d > bestDot then bestDot = d bestTarget = rim.Position end
      end
    end
  end
  local b = Instance.new("Part")
  b.Name = "ShotBall"
  b.Shape = 0
  b.Size = Vector3.new(2.2, 2.2, 2.2)
  b.BrickColor = BrickColor.new(106)
  b.Elasticity = 0.85
  b.Friction = 0.4
  b.TopSurface = 0 b.BottomSurface = 0
  b.CFrame = CFrame.new(origin + look * 2.2)
  b.Parent = game.Workspace
  if bestTarget then
    local dx, dy, dz = bestTarget.x - b.Position.x, (bestTarget.y + 1.2) - b.Position.y, bestTarget.z - b.Position.z
    local horiz = math.sqrt(dx * dx + dz * dz)
    local t = math.max(0.55, math.min(1.35, horiz / 28))
    local g = 196.2
    b.Velocity = Vector3.new(dx / t, (dy + 0.5 * g * t * t) / t, dz / t)
  else
    b.Velocity = look * 38 + Vector3.new(0, 32, 0)
  end
  handle.Transparency = 1
  delay(12, function() pcall(function() b:Remove() end) end)
  wait(0.7)
  if handle and handle.Parent then handle.Transparency = 0 end
  debounce = false
end)
'''
bball_tool = (
    '<Item class="Tool" referent="BBALL_T0"><Properties><string name="Name">Basketball</string><bool name="CanBeDropped">false</bool></Properties>'
    '<Item class="Part" referent="BBALL_H0"><Properties><string name="Name">Handle</string><int name="BrickColor">106</int><token name="shape">0</token>'
    '<Vector3 name="size"><X>2.2</X><Y>2.2</Y><Z>2.2</Z></Vector3><bool name="CanCollide">false</bool></Properties></Item>'
    f'<Item class="Script" referent="BBALL_S0"><Properties><bool name="Disabled">false</bool><string name="Name">Shoot</string><string name="Source">{escape(BBALL_LUA)}</string></Properties></Item></Item>'
)
tools.append(bball_tool)

# Spin/Dance tool from Iron Cafe (2011) in StarterPack so every player spawns with it
iron_root = ET.parse(GAMES_ROOT / '2011/2011M_-_The_Iron_Cafe.rbxl').getroot()
dance = copy.deepcopy(next(i for i in iron_root.iter('Item') if i.get('class') == 'HopperBin' and i.findtext("Properties/string[@name='Name']") == 'Spin/Dance'))
for e in dance.iter():
    if e.get('referent'):
        e.set('referent', f'DANCE_{e.get("referent")}')
    if e.tag == 'Ref' and (e.text or 'null') != 'null':
        e.text = f'DANCE_{e.text}'
starter.append(ET.tostring(dance, encoding='unicode', short_empty_elements=False))

# Real Swingset ("Swingset by Weaselman50") from CrazyRobloxians Neighborhood (2010), adapted to 2008 Seat + BodyThrust
SWING_LUA = '''local seat = script.Parent
local thrust = seat:FindFirstChild("BodyThrust")
local RArmMotor = CFrame.new(1, 0.5, 0, 0, 0, 1, 0, 1, 0, -1, 0, 0)
local LArmMotor = CFrame.new(-1, 0.5, 0, 0, 0, -1, 0, 1, 0, 1, 0, 0)
local RArmSit = RArmMotor * CFrame.fromEulerAnglesXYZ(math.pi / 6, 0, math.pi / 2) + Vector3.new(0, 0.5, 0)
local LArmSit = LArmMotor * CFrame.fromEulerAnglesXYZ(math.pi / 6, 0, -math.pi / 2) + Vector3.new(0, 0.5, 0)
local rider = nil
seat.ChildAdded:connect(function(ch)
  if ch.Name ~= "SeatWeld" or not ch.Part1 then return end
  local char = ch.Part1.Parent
  rider = char
  pcall(function()
    char.Torso["Right Shoulder"].C0 = RArmSit
    char.Torso["Left Shoulder"].C0 = LArmSit
  end)
  local t = 0
  while rider == char and ch.Parent == seat do
    t = t + 0.1
    if thrust then thrust.force = Vector3.new(0, 0, 2200 * math.sin(t * 2.2)) end
    wait(0.1)
  end
  if thrust then thrust.force = Vector3.new(0, 0, 0) end
end)
seat.ChildRemoved:connect(function(ch)
  if ch.Name ~= "SeatWeld" then return end
  local char = rider
  rider = nil
  if thrust then thrust.force = Vector3.new(0, 0, 0) end
  if char and char:FindFirstChild("Torso") then
    pcall(function()
      char.Torso["Right Shoulder"].C0 = RArmMotor
      char.Torso["Left Shoulder"].C0 = LArmMotor
    end)
  end
end)
'''
nb_root = ET.parse(GAMES_ROOT / '2010/RealCrazyRobloxian_-_CrazyRobloxians_Neighborhood!.rbxl').getroot()
swingset = copy.deepcopy(next(i for i in nb_root.iter('Item') if i.get('class') == 'Model' and i.findtext("Properties/string[@name='Name']") == 'Swingset by Weaselman50'))
# Original bbox center X=120.5, bottom Y=116.4, center Z=45.0 -> place in North Park at (-16, 0, -99)
dx, dy, dz = -16.0 - 120.5, -116.4, -99.0 - 45.0
for e in swingset.iter():
    if e.get('referent'):
        e.set('referent', f'SWG_{e.get("referent")}')
    if e.tag == 'Ref' and (e.text or 'null') != 'null':
        e.text = f'SWG_{e.text}'
    if e.tag == 'CoordinateFrame' and e.get('name') in ('CFrame', 'ModelInPrimary'):
        e.find('X').text = str(round(float(e.findtext('X')) + dx, 3))
        e.find('Y').text = str(round(float(e.findtext('Y')) + dy, 3))
        e.find('Z').text = str(round(float(e.findtext('Z')) + dz, 3))
for vs in swingset.iter('Item'):
    if vs.get('class') == 'Part' and vs.findtext("Properties/bool[@name='Anchored']") == 'false':
        for cm in vs.findall('Item'):
            if cm.get('class') == 'CylinderMesh':
                cm.set('class', 'SpecialMesh')
                pr = cm.find('Properties')
                mt = pr.find("token[@name='MeshType']")
                (mt if mt is not None else ET.SubElement(pr, 'token', name='MeshType')).text = '1'
                sc = pr.find("Vector3[@name='Scale']")
                if sc is not None:
                    sc.find('X').text = '0.4'
                    sc.find('Z').text = '0.2'
    if vs.get('class') == 'VehicleSeat':
        vs.set('class', 'Seat')
        pr = vs.find('Properties')
        nm = pr.find("string[@name='Name']")
        if nm is not None:
            nm.text = 'SwingSeat'
        for bad in ('MaxSpeed', 'Torque', 'TurnSpeed', 'HeadsUpDisplay'):
            for el in list(pr):
                if el.get('name') == bad:
                    pr.remove(el)
        for ch in list(vs.findall('Item')):
            if ch.get('class') == 'LocalScript':
                vs.remove(ch)
            elif ch.get('class') == 'Script':
                src = ch.find("Properties/ProtectedString[@name='Source']")
                if src is None:
                    src = ch.find("Properties/string[@name='Source']")
                if src is not None:
                    src.text = SWING_LUA
doors.append(ET.tostring(swingset, encoding='unicode', short_empty_elements=False))
block('PopperBase', -19, -15, FL, FL + 4, 27, 30, DRED)
for x in (-19, -15.4):
    for z in (27, 29.6):
        block('PopperPost', x, x + 0.4, FL + 4, FL + 7, z, z + 0.4, GOLD, solid=False)
block('PopperRoof', -19.4, -14.6, FL + 7, FL + 7.8, 26.6, 30.4, RED, solid=False)
block('PopperCorn', -18.4, -15.6, FL + 4, FL + 5.6, 27.6, 29.4, YELLOW, solid=False)
# ticket booth (right)
block('TicketBase', 11, 19, FL, FL + 4, 33, 38, DRED)
block('TicketShelf', 10.6, 19.4, FL + 4, FL + 4.5, 32.6, 38.4, GOLD)
for x in (11, 18.4):
    for z in (33, 37.4):
        block('TicketPost', x, x + 0.6, FL + 4.5, FL + 9, z, z + 0.6, BROWN)
block('TicketRoof', 10.6, 19.4, FL + 9, FL + 10, 32.6, 38.4, DRED)
block('TicketSign', 12, 18, FL + 10, FL + 11.6, 37.4, 38, YELLOW, solid=False)
part('SpawnLocation', 0, -0.55, 60, 6, 1, 4, DRED, cls='SpawnLocation')

SCRIPT = '''-- swing the two doors open while anyone is near them
local function load(m, hinge)
  local parts = {}
  for _, p in ipairs(m:GetChildren()) do table.insert(parts, {p, hinge:toObjectSpace(p.CFrame)}) end
  return {hinge = hinge, parts = parts}
end
local L = load(game.Workspace.DoorL, CFrame.new(-6, 8, 24.5))
local R = load(game.Workspace.DoorR, CFrame.new(6, 8, 24.5))
local angle = 0
local function near()
  for _, pl in ipairs(game.Players:GetPlayers()) do
    local t = pl.Character and pl.Character:FindFirstChild("Torso")
    if t and math.abs(t.Position.x) < 9 and math.abs(t.Position.z - 24.5) < 9 then return true end
  end
  return false
end
while true do
  local target = near() and 1.7 or 0
  if math.abs(target - angle) > 0.01 then
    angle = angle + math.max(-0.17, math.min(0.17, target - angle))
    for _, d in ipairs({{L, angle}, {R, -angle}}) do
      local h = d[1].hinge * CFrame.fromEulerAnglesXYZ(0, d[2], 0)
      for _, e in ipairs(d[1].parts) do e[1].CFrame = h * e[2] end
    end
  end
  wait(0.05)
end
'''
DAY = '''-- day and night: a full day takes about 6 minutes, nights pass faster
local m = 14 * 60
while true do
  game.Lighting.TimeOfDay = string.format("%02d:%02d:00", math.floor(m / 60), m % 60)
  local night = m >= 18 * 60 or m < 6 * 60
  m = (m + (night and 12 or 3)) % 1440
  wait(1)
end
'''
day = f'<Item class="Script" referent="RBXS2"><Properties><bool name="Disabled">false</bool><string name="Name">DayNight</string><string name="Source">{escape(DAY)}</string></Properties></Item>'
EXTRA = '''-- marquee lights blink, traffic lights cycle, basketball hoop scoring, and concession/vending stands hand out items
local bulbs, tlR, tlY, tlG = {}, {}, {}, {}
local score = {W = 0, E = 0}
local scoredBalls = {}
local function updateScore(tag)
  score[tag] = (score[tag] % 5) + 1
  for i = 1, 5 do
    local pip = game.Workspace:FindFirstChild("Pip" .. tag .. "_" .. i)
    if pip then pip.BrickColor = BrickColor.new(i <= score[tag] and 24 or 199) end
  end
  local rim = game.Workspace:FindFirstChild("HoopRim_" .. tag)
  if rim then
    rim.BrickColor = BrickColor.new(28)
    local sp = Instance.new("Sparkles")
    sp.Parent = rim
    delay(1.2, function()
      pcall(function() sp:Remove() end)
      if rim then rim.BrickColor = BrickColor.new(106) end
    end)
  end
end
for _, p in ipairs(game.Workspace:getChildren()) do
  if p.Name == "Bulb" then table.insert(bulbs, p) end
  if p.Name == "TL_Red" then table.insert(tlR, p) end
  if p.Name == "TL_Yellow" then table.insert(tlY, p) end
  if p.Name == "TL_Green" then table.insert(tlG, p) end
  if p.Name == "HoopSensor_W" or p.Name == "HoopSensor_E" then
    local tag = string.sub(p.Name, 12)
    p.Touched:connect(function(hit)
      if (hit.Name == "ShotBall" or hit.Name == "Basketball") and not scoredBalls[hit] then
        scoredBalls[hit] = true
        updateScore(tag)
        delay(2, function() scoredBalls[hit] = nil end)
      end
    end)
  end
  if string.sub(p.Name, 1, 6) == "Stand_" then
    local item = string.sub(p.Name, 7)
    p.Touched:connect(function(hit)
      local pl = hit.Parent and game.Players:playerFromCharacter(hit.Parent)
      local bag = pl and pl:findFirstChild("Backpack")
      if bag and not bag:findFirstChild(item) and not hit.Parent:findFirstChild(item) then game.Lighting:findFirstChild(item):clone().Parent = bag end
    end)
  end
end
local tickN = 0
while true do
  tickN = tickN + 1
  local on = (tickN % 2) == 0
  for i, b in ipairs(bulbs) do b.BrickColor = BrickColor.new(((i % 2 == 0) == on) and 24 or 192) end
  local ph = tickN % 16   -- 0..6 green, 7..8 yellow, 9..15 red
  local cR, cY, cG = (ph >= 9) and 21 or 199, (ph == 7 or ph == 8) and 24 or 199, (ph < 7) and 28 or 199
  for _, p in ipairs(tlR) do p.BrickColor = BrickColor.new(cR) end
  for _, p in ipairs(tlY) do p.BrickColor = BrickColor.new(cY) end
  for _, p in ipairs(tlG) do p.BrickColor = BrickColor.new(cG) end
  wait(0.7)
end
'''
extra = f'<Item class="Script" referent="RBXS3"><Properties><bool name="Disabled">false</bool><string name="Name">Lights and snacks</string><string name="Source">{escape(EXTRA)}</string></Properties></Item>'
script = f'<Item class="Script" referent="RBXS1"><Properties><bool name="Disabled">false</bool><string name="Name">Doors</string><string name="Source">{escape(SCRIPT)}</string></Properties></Item>'
# Saved camera straight-on in front of the CINEMA marquee (for the place thumbnail)
cam = ('<Item class="Camera" referent="RBXCAM"><Properties><string name="Name">Camera</string><token name="CameraType">0</token>'
       f'<CoordinateFrame name="CoordinateFrame">{cf(0, 10.5, 76)}</CoordinateFrame>'
       f'<CoordinateFrame name="Focus">{cf(0, 10.5, 46)}</CoordinateFrame></Properties></Item>')
lighting = ('<Item class="Lighting" referent="RBX1"><Properties><string name="Name">Lighting</string><Color3 name="Ambient">4291465350</Color3>'
            '<float name="Brightness">1</float><Color3 name="ShadowColor">4289374890</Color3><string name="TimeOfDay">14:00:00</string></Properties>' + ''.join(tools) + '</Item>')
starter_pack = '<Item class="StarterPack" referent="RBXSP0"><Properties><string name="Name">StarterPack</string></Properties>' + ''.join(starter) + '</Item>'
xml = ('<roblox version="4">\n<Item class="Workspace" referent="RBX0"><Properties><string name="Name">Workspace</string><Ref name="CurrentCamera">RBXCAM</Ref></Properties>\n'
       + cam + '\n' + '\n'.join(items + doors) + '\n' + script + day + extra + f'\n</Item>\n{lighting}\n{starter_pack}\n</roblox>\n')
if __name__ == '__main__':
    Path(sys.argv[1]).write_text(xml, encoding='utf-8')
    print(len(items), 'parts', len(xml), 'bytes')
    fights = [(a, i, j) for a in range(3) for i, (l1, h1, c1) in enumerate(placed) for j, (l2, h2, c2) in enumerate(placed[:i]) if c1 != c2
              and (abs(h1[a] - h2[a]) < 0.02 or abs(l1[a] - l2[a]) < 0.02) and all(min(h1[b], h2[b]) - max(l1[b], l2[b]) > 0.01 for b in range(3) if b != a)]
    assert not fights, f'{len(fights)} coplanar faces left'
