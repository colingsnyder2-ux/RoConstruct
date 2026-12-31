"""Build 'Classic Script Builder Archive' blank baseplate + 50-script authentic 2009-2014 archive JSON."""
import json, time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
UPLOAD_DIR = ROOT / 'work/wasm-client/stable-build/games/uploads/8dfb10ae9bb10bd1'
RBXL = UPLOAD_DIR / 'classic-script-builder-archive-5b2009.rbxl'
ARCHIVE_JSON = UPLOAD_DIR / 'sb_archive_scripts.json'
ECON = ROOT / 'work/wasm-client/economy.json'
SRC_DIR = Path(r'C:\Users\colin\.gemini\antigravity\brain\0de68140-04cc-4912-8cbe-faa45773aa0e\scratch\sb_archive')

# (id, name, filename, cat, year, author, tip)
CATALOG = [
    # Iconic Weapons & Tools (Wayback / Pastebin / bob371)
    ('warhammer_3000k', 'Warhammer 3000k (Warhammar)', 'Warhammer_3000k.lua', 'Weapons', '2011', 'xSoulStealerx',
     'Equip Warhammar HopperBin! Click to swing/combo, press Q/E/R/F/Z/X/C/V/G for shockwaves, spin, rest & rage slams!'),
    ('xsoul_scythe', "xSoulStealerx Scythe 'o Dead", 'xSoul_Scythe_o_Dead.lua', 'Weapons', '2011', 'xSoulStealerx',
     "xSoulStealerx's original 2011 Scythe 'o Dead! Spawns the classic violet/black scythe model!"),
    ('death_red_scythe', 'Death Red Scythe', 'Death_Red_Scythe.lua', 'Weapons', '2012', 'Pastebin Archive',
     'Equip HopperBin! Click to slash; press Z/X/C/V/Q/E/F for scythe combos & shockwaves!'),
    ('doom_scythe', 'Doom Scythe', 'Doom_Scythe.lua', 'Weapons', '2011', 'eletronix',
     'Classic 2011 DoomScythe! Spawns the classic dark scythe weapon!'),
    ('phantom_scythe', 'Phantom Scythe', 'Phantom_Scythe.lua', 'Weapons', '2012', 'Legacy Archive',
     'Classic Phantom Scythe! Gives 3 HopperBins for soul slashes & abilities!'),
    ('purple_huge_scythe', 'Purple Huge Scythe', 'Purple_Huge_Scythe.lua', 'Weapons', '2012', 'Legacy Archive',
     'Giant Purple Scythe! Gives HopperBins — press Z/X/C/V/Q/E for massive combos!'),
    ('rwby_scythe', 'RWBY Crescent Scythe', 'RWBY_Scythe.lua', 'Weapons', '2013', 'Legacy Archive',
     'Classic RWBY Crescent Rose sniper-scythe! Equip HopperBins & press Z/X/C/V/Q/E!'),
    ('lua_hammer', 'Lua Hammer', 'Lua_Hammer.lua', 'Weapons', '2011', 'Legacy Archive',
     'Massive classic Lua Hammer! Equip HopperBin & click to smash!'),
    ('rocket_hammer', 'Rocket Hammer', 'Rocket_Hammer.lua', 'Weapons', '2011', 'Legacy Archive',
     'Jet-powered Rocket Hammer! Spawns the classic rocket hammer rig!'),
    ('pwn_hammer', 'Pwn Hammer', 'Pwn_Hammer.lua', 'Weapons', '2011', 'Legacy Archive',
     'Classic Pwn Hammer! Equip HopperBin & click to crush!'),
    ('lazor_classic', 'Classic LAZOR!', 'Lazor_Classic.lua', 'Weapons', '2011', 'Legacy Archive',
     'Classic SB LAZOR! Equip LAZOR HopperBin & click to fire giant laser beams!'),
    ('blue_lua_staff', 'Blue Lua Staff', 'Blue_Lua_Staff.lua', 'Weapons', '2011', 'Legacy Archive',
     'Classic Blue Lua Staff! Equip HopperBin & click/keys to cast spells!'),
    ('crystal_staff', 'Crystal Staff', 'Crystal_Staff.lua', 'Weapons', '2011', 'Keptin Archive',
     'Glowing 48-part Crystal Staff! Equip HopperBin & click/keys to cast!'),
    ('crystal_sword', 'Crystal Lance & Shield', 'Crystal_Sword.lua', 'Weapons', '2011', 'Keptin Archive',
     'Giant glowing Crystal Lance + purple Crystal Shield! Equip Crystal Lance HopperBin & click/keys!'),
    ('demon_staff', 'Demon Staff', 'Demon_Staff.lua', 'Weapons', '2011', 'Keptin Archive',
     'Classic 26-part Demon Staff! Equip HopperBin & click/keys!'),
    ('phoenix_sword', 'Epic Phoenix Sword', 'Phoenix_Sword.lua', 'Weapons', '2012', 'Keptin Archive',
     'Fiery Phoenix Sword! Equip HopperBin & click/keys!'),
    ('chainsaw', 'Chainsaw', 'Chainsaw.lua', 'Weapons', '2011', 'Keptin Archive',
     'Classic Chainsaw! Equip HopperBin & click to rev & slice!'),
    ('claws', 'Razor Claws', 'Claws.lua', 'Weapons', '2011', 'Keptin Archive',
     'Classic Razor Claws! Equip HopperBin & click to slash!'),
    ('db_shotgun', 'Double Barrel Shotgun', 'DB_Shotgun.lua', 'Weapons', '2011', 'Keptin Archive',
     '34-part Double Barrel Shotgun! Equip HopperBin & click to blast!'),
    ('air_bending', 'Air Bending', 'Air_Bending.lua', 'Effects', '2011', 'Keptin Archive',
     'Avatar Air Bending! Equip HopperBin & click/keys to launch air blasts!'),
    ('artillery_beacon', 'Artillery Beacon', 'Artillery_Beacon.lua', 'Effects', '2011', 'Keptin Archive',
     'Calls down orbital artillery strikes where you click!'),
    ('astronaut', 'Astronaut Suit', 'Astronaut.lua', 'Morphs', '2011', 'Keptin Archive',
     'Classic 2011 Astronaut spacesuit morph!'),
    ('rdm_lightsaber', 'RDM Lightsaber', 'RDM_Lightsaber.lua', 'Weapons', '2011', 'N3RCHY Archive',
     'Classic glowing Lightsaber! Equip HopperBin & click to duel!'),
    ('cframe_scythe', 'Malecoda Scythe (CFrame)', 'CFrame_Scythe.lua', 'Weapons', '2012', 'Malecoda Archive',
     'Gives Malecoda Scythe Tool in Backpack! Equip & click to swing; try Q/E/R/F keys!'),
    ('zeus_staff', 'Zeus Staff', 'Zeus_Staff.lua', 'Weapons', '2011', 'Pastebin Archive',
     'Equip HopperBin! Click anywhere to summon lightning strikes & energy blasts!'),
    ('epic_sword', 'Epic Sword', 'Epic_Sword.lua', 'Weapons', '2012', 'Pastebin Archive',
     'Equip HopperBin! Click to slash; press Z/X/C/V/Q/E for sword abilities!'),
    ('death_sword', 'Death Sword', 'Death_Sword.lua', 'Weapons', '2012', 'Pastebin Archive',
     'Equip HopperBin! Click to slash; press Z/X/C/V/Q/E for dark blade attacks!'),
    ('gun_blade', '2011 Gun Blade', '2011_Gun_Blade.lua', 'Weapons', '2011', 'bob371 Archive',
     'Classic VSB Gun Blade weapon! Equip HopperBin and click/press keys to slash & shoot!'),
    ('tazer', '2011 Tazer', '2011_Tazer.lua', 'Weapons', '2011', 'bob371 Archive',
     'Equip HopperBin & click to fire electric tazer bolts!'),
    ('ninja_stick', '2012 Ninja Stick', '2012_Ninja_Stick.lua', 'Weapons', '2012', 'bob371 Archive',
     'Equip HopperBin! Click & press Z/X/C/V/Q/E for bo-staff martial arts moves!'),
    ('assassin_v1', '2009 Assassin V1', '2009_Assassin_V1.lua', 'Weapons', '2009', 'bob371 Archive',
     'Classic 2009 Assassin hidden-blade kit! Equip HopperBin to strike!'),
    ('torch_ns', '2011 Torch', '2011_Torch_NS.lua', 'Weapons', '2011', 'bob371 Archive',
     'Classic flaming torch weapon! Equip HopperBin to swing & light up the map!'),
    ('fire_can', '2011 Fire Can', '2011_Fire_Can.lua', 'Weapons', '2011', 'bob371 Archive',
     'Classic flamethrower/fire can! Equip HopperBin and click to spray fire!'),
    ('cane', '2014 Cane', '2014_Cane.lua', 'Weapons', '2014', 'bob371 Archive',
     'Classic gentleman cane weapon! Equip HopperBin and click/keys to swing!'),

    # Orbs & Companions
    ('camball', 'CamBall (Pastebin Kw6VCmcr)', 'CamBall.lua', 'Orbs', '2011', 'Pastebin Kw6VCmcr',
     'Classic CamBall! Chat commands: color/red, size/3, explode, reset! Orbits your camera!'),
    ('ttx_orb', 'TTX Orb', 'TTX_Orb.lua', 'Orbs', '2012', 'Script-Builder',
     'Classic TTX Orb! Follows your character and responds to chat commands!'),
    ('r_orb_shielder', 'R Orb Shielder', 'R_Orb_Shielder.lua', 'Orbs', '2012', 'Pastebin Archive',
     'Orbiting shielder orb! Equip HopperBin & click/keys to fire energy shields & beams!'),
    ('rolling_light_ball', 'Rolling Light Ball', 'Rolling_Light_Ball.lua', 'Orbs', '2012', 'Pastebin Archive',
     'Turns you into a glowing rolling energy sphere! Move with WASD!'),
    ('crystal_ball', '2011 Crystal Ball', '2011_Crystal_Ball.lua', 'Orbs', '2011', 'bob371 Archive',
     'Spawns a floating mystical crystal orb around your character!'),
    ('cmd_droid', '2010 CMD Droid', '2010_CMD_Droid.lua', 'Orbs', '2010', 'bob371 Archive',
     'Floating command droid companion! Follows you and reacts to chat commands!'),

    # Morphs & Suits
    ('yoshi_morph', '2009 Yoshi Morph', '2009_Yoshi_Morph.lua', 'Morphs', '2009', 'bob371 Archive',
     'Classic 44-part Yoshi character morph! Click Reset Char to return to normal.'),
    ('suit_mm', '2009 Red M&M Morph', '2009_Suit_MM.lua', 'Morphs', '2009', 'bob371 Archive',
     'Classic 33-part Red M&M character morph! Click Reset Char to undo.'),
    ('kenny_morph', '2009 Kenny Morph', '2009_Kenny_Morph.lua', 'Morphs', '2009', 'bob371 Archive',
     'Classic orange parka Kenny morph! Click Reset Char to undo.'),
    ('puppy_morph', '2009 Puppy Morph', '2009_Puppy_Morph.lua', 'Morphs', '2009', 'bob371 Archive',
     'Classic dog morph! Walk around & try chatting!'),
    ('table_morph', '2009 Walking Talking Table', '2009_Table_Morph.lua', 'Morphs', '2009', 'bob371 Archive',
     'Turns your character into a giant walking wooden table!'),
    ('eminem_morph', '2009 Eminem Morph', '2009_Eminem_Morph.lua', 'Morphs', '2009', 'bob371 Archive',
     'Classic 2009 Eminem character morph!'),
    ('crocodile_morph', '2009 Crocodile Morph', '2009_Crocodile_Morph.lua', 'Morphs', '2009', 'bob371 Archive',
     'Massive multi-part 2009 Crocodile morph!'),
    ('alien_suit', '2009 Alien Morph', '2009_Alien.lua', 'Morphs', '2009', 'bob371 Archive',
     'Classic 2009 Alien morph & abilities!'),
    ('iron_man', '2010 Iron Man Suit', '2010_Iron_Man.lua', 'Morphs', '2010', 'bob371 Archive',
     'Classic 2010 Iron Man armor suit! Equip HopperBin to fly & fire repulsors!'),
    ('anim_armor', '2011 Animated Armor', '2011_Animated_Armor.lua', 'Morphs', '2011', 'bob371 Archive',
     'Classic 2011 knight armor morph!'),
    ('monkey_robot', '2011 Monkey Robot', '2011_Monkey_Robot.lua', 'Morphs', '2011', 'bob371 Archive',
     'Classic 2011 mechanical monkey robot morph!'),
    ('headless_man', '2011 Headless Man', '2011_Headless_Man.lua', 'Morphs', '2011', 'bob371 Archive',
     'Classic headless character script!'),
    ('op_wings', 'OP Wings', 'OP_Wings.lua', 'Morphs', '2012', 'Pastebin Archive',
     'Animated angel/demon wings attached to your back! Equip HopperBin to fly!'),
    ('wings_2014', '2014 Wings', '2014_Wings.lua', 'Morphs', '2014', 'bob371 Archive',
     'Animated wings attached to your torso!'),
    ('spider_2014', '2014 Spider Morph', '2014_Spider.lua', 'Morphs', '2014', 'bob371 Archive',
     'Giant multi-legged spider morph!'),
    ('amulet_2014', '2014 Amulet', '2014_Amulet.lua', 'Morphs', '2014', 'bob371 Archive',
     'Glowing amulet accessory & powers!'),

    # Effects & Fun Toys
    ('trail_ghost', '2009 Trail Ghost', '2009_Trail_Ghost.lua', 'Effects', '2009', 'bob371 Archive',
     'Walk around to leave translucent ghost afterimages behind you!'),
    ('epic_path', '2009 Epic Path', '2009_Epic_Path.lua', 'Effects', '2009', 'bob371 Archive',
     'Walk or jump anywhere to generate a glowing sky bridge under your feet!'),
    ('bouncy_ball', '2011 Bouncy Ball', '2011_Bouncy_Ball.lua', 'Effects', '2011', 'bob371 Archive',
     'Spawns a super-bouncy physics sphere to kick around!'),
    ('char_slingshot', '2010 Character Slingshot', '2010_Character_Slingshot.lua', 'Effects', '2010', 'bob371 Archive',
     'Equip HopperBin & click to launch yourself like a slingshot!'),
    ('smoke_suitcase', '2010 Smoke Screen Suitcase', '2010_Smoke_Suitcase.lua', 'Effects', '2010', 'bob371 Archive',
     'Equip HopperBin to deploy a spy smoke-screen suitcase!'),
    ('lazor_eyes', 'Lazor Eyes', 'Lazor_Eyes.lua', 'Effects', '2011', 'Legacy Archive',
     'Classic Lazor Eyes! Fires twin laser beams straight from your eyes!'),
    ('jarred_mech', 'Jarred Mech', 'Jarred_Mech.lua', 'Morphs', '2012', 'jarredbcv',
     'Giant pilotable classic Roblox Mech suit!'),
    ('mech_dragon', 'Mechanic Dragon', 'Mech_Dragon.lua', 'Builds', '2012', 'Legacy Archive',
     'Spawns a classic mechanical dragon!'),
    ('breakneck_v2', '2010 BreakNeck V2', '2010_BreakNeck_V2.lua', 'Effects', '2010', 'bob371 Archive',
     'Classic 2010 ragdoll/head-twist comedy script!'),

    # Builds, Vehicles & Turrets
    ('drums_2010', '2010 Drum Kit', '2010_Drums.lua', 'Builds', '2010', 'bob371 Archive',
     'Spawns a full procedural classic Roblox drum kit on the baseplate!'),
    ('wheel_chair', '2010 Wheel Chair', '2010_Wheel_Chair.lua', 'Builds', '2010', 'bob371 Archive',
     'Spawns a classic Roblox wheelchair rig right next to you!'),
    ('hover_chair', 'Hover Chair', 'Hover_Chair.lua', 'Builds', '2012', 'Pastebin Archive',
     'Spawns a flying hover chair! Sit & use WASD to cruise around!'),
    ('train_script', 'Train Script', 'Train_Script.lua', 'Builds', '2012', 'krystalburger',
     'Classic runaway train script!'),
    ('house3', '2010 House 3', '2010_House3.lua', 'Builds', '2010', 'bob371 Archive',
     'Procedurally builds a classic 2010 Roblox house on the baseplate!'),
    ('house4', '2010 House 4', '2010_House4.lua', 'Builds', '2010', 'bob371 Archive',
     'Procedurally builds a classic 2010 multi-room house!'),
    ('turret_v1', '2010 Turret V1', '2010_Turret_V1.lua', 'Builds', '2010', 'bob371 Archive',
     'Spawns a classic automated defense turret!'),
    ('turret_v2', '2010 Turret V2', '2010_Turret_V2.lua', 'Builds', '2010', 'bob371 Archive',
     'Upgraded 2010 automated defense turret!'),
    ('range_turret', '2010 Range Turret', '2010_Range_Turret.lua', 'Builds', '2010', 'bob371 Archive',
     'Long-range classic 2010 sentry turret!'),
]

BLANK_BASEPLATE_XML = """<roblox xmlns:xmime="http://www.w3.org/2005/05/xmlmime" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xsi:noNamespaceSchemaLocation="http://www.roblox.com/roblox.xsd" version="4">
\t<External>null</External>
\t<External>nil</External>
\t<Item class="Workspace" referent="RBX0">
\t\t<Properties>
\t\t\t<string name="Name">Workspace</string>
\t\t</Properties>
\t\t<Item class="Part" referent="RBX1">
\t\t\t<Properties>
\t\t\t\t<bool name="Anchored">true</bool>
\t\t\t\t<int name="BrickColor">28</int>
\t\t\t\t<bool name="CanCollide">true</bool>
\t\t\t\t<CoordinateFrame name="CFrame">
\t\t\t\t\t<X>0</X><Y>0</Y><Z>0</Z>
\t\t\t\t\t<R00>1</R00><R01>0</R01><R02>0</R02>
\t\t\t\t\t<R10>0</R10><R11>1</R11><R12>0</R12>
\t\t\t\t\t<R20>0</R20><R21>0</R21><R22>1</R22>
\t\t\t\t</CoordinateFrame>
\t\t\t\t<bool name="Locked">true</bool>
\t\t\t\t<string name="Name">Base</string>
\t\t\t\t<Vector3 name="size"><X>256</X><Y>2</Y><Z>256</Z></Vector3>
\t\t\t\t<token name="TopSurface">3</token>
\t\t\t\t<token name="BottomSurface">0</token>
\t\t\t\t<token name="LeftSurface">0</token>
\t\t\t\t<token name="RightSurface">0</token>
\t\t\t\t<token name="FrontSurface">0</token>
\t\t\t\t<token name="BackSurface">0</token>
\t\t\t</Properties>
\t\t</Item>
\t\t<Item class="SpawnLocation" referent="RBX2">
\t\t\t<Properties>
\t\t\t\t<bool name="Anchored">true</bool>
\t\t\t\t<int name="BrickColor">194</int>
\t\t\t\t<bool name="CanCollide">true</bool>
\t\t\t\t<CoordinateFrame name="CFrame">
\t\t\t\t\t<X>0</X><Y>1.5</Y><Z>0</Z>
\t\t\t\t\t<R00>1</R00><R01>0</R01><R02>0</R02>
\t\t\t\t\t<R10>0</R10><R11>1</R11><R12>0</R12>
\t\t\t\t\t<R20>0</R20><R21>0</R21><R22>1</R22>
\t\t\t\t</CoordinateFrame>
\t\t\t\t<int name="Duration">0</int>
\t\t\t\t<bool name="Locked">true</bool>
\t\t\t\t<string name="Name">SpawnLocation</string>
\t\t\t\t<Vector3 name="size"><X>6</X><Y>1</Y><Z>6</Z></Vector3>
\t\t\t\t<token name="TopSurface">3</token>
\t\t\t\t<token name="BottomSurface">0</token>
\t\t\t</Properties>
\t\t</Item>
\t</Item>
\t<Item class="Lighting" referent="RBX3">
\t\t<Properties>
\t\t\t<string name="Name">Lighting</string>
\t\t\t<float name="Brightness">1</float>
\t\t\t<string name="TimeOfDay">14:00:00</string>
\t\t</Properties>
\t</Item>
\t<Item class="StarterPack" referent="RBX4">
\t\t<Properties>
\t\t\t<string name="Name">StarterPack</string>
\t\t</Properties>
\t</Item>
</roblox>
"""

# Visually confirmed high-aura scripts (every single one screenshot-verified 3s after run/equip)
VERIFIED_IDS = {
    # Weapons (8 — all huge, detailed, visually confirmed in-hand/firing)
    'warhammer_3000k', 'lua_hammer', 'pwn_hammer', 'lazor_classic',
    'crystal_sword', 'phoenix_sword', 'chainsaw', 'db_shotgun',
    # Morphs & Suits (6 — all visually confirmed iconic morphs)
    'yoshi_morph', 'suit_mm', 'kenny_morph', 'crocodile_morph', 'anim_armor', 'headless_man',
    # Orbs & Companions (3 — visually confirmed floating/orbiting)
    'camball', 'rolling_light_ball', 'range_turret',
    # Effects & Fun Toys (4 — visually confirmed)
    'air_bending', 'trail_ghost', 'epic_path', 'bouncy_ball',
    # Builds & Rides (3 — visually confirmed)
    'hover_chair', 'house3', 'drums_2010',
}

def build():
    UPLOAD_DIR.mkdir(parents=True, exist_ok=True)
    RBXL.write_text(BLANK_BASEPLATE_XML, encoding='utf-8')
    items = []
    seen = set()
    for sid, name, fn, cat, year, author, tip in CATALOG:
        if sid not in VERIFIED_IDS:
            continue
        p = SRC_DIR / fn
        if not p.exists():
            print(f'SKIP missing: {fn}')
            continue
        code = p.read_text(encoding='utf-8', errors='replace')
        items.append({'id': sid, 'name': name, 'cat': cat, 'year': year, 'author': author, 'tip': tip, 'code': code})
        seen.add(sid)
    # Include visually-verified mined batches (_batch*_kept.json)
    for bf in sorted(SRC_DIR.glob('_batch*_kept.json')):
        for rec in json.loads(bf.read_text(encoding='utf-8')):
            if rec['id'] in seen: continue
            p = SRC_DIR / rec['fn']
            if not p.exists(): continue
            code = p.read_text(encoding='utf-8', errors='replace')
            items.append({'id': rec['id'], 'name': rec['name'], 'cat': rec['cat'], 'year': rec['year'], 'author': rec['author'], 'tip': rec['tip'], 'code': code})
            seen.add(rec['id'])
    ARCHIVE_JSON.write_text(json.dumps(items, ensure_ascii=False), encoding='utf-8')
    print(f'Wrote {RBXL} ({RBXL.stat().st_size} bytes) + {ARCHIVE_JSON} ({len(items)} scripts, {ARCHIVE_JSON.stat().st_size} bytes)')

    if ECON.exists():
        econ = json.loads(ECON.read_text(encoding='utf-8'))
        rel = 'games/uploads/8dfb10ae9bb10bd1/classic-script-builder-archive-5b2009.rbxl'
        for u in econ.get('uploads', []):
            if u.get('file') == rel:
                u['title'] = 'Banland Script Builder'
                u['desc'] = (
                    f'Blank Script Builder baseplate with an interactive Script Builder UI: '
                    f'create, run, stop, 2008-compat-fix, and publish persistent public scripts, plus '
                    f'{len(items)} authentic archived 2009-2014 scripts (Warhammer 3000k, Death Red Scythe, CamBall, Zeus Staff, Yoshi Morph & more).'
                )
                u['size'] = RBXL.stat().st_size
                u['updated'] = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
                break
        ECON.write_text(json.dumps(econ, indent=2), encoding='utf-8')
        print('Updated economy.json')

if __name__ == '__main__':
    build()
