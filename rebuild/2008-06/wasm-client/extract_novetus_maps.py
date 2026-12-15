"""Decompress the Novetus map pack (<novetus>/data/maps/**/*.rbxl[.bz2]) into work/wasm-client/extra-games/<folder>/<name>.rbxl
for stage_games.py. <folder> is the year (2006/2006E -> 2006) or 'Novetus' for undated maps (stage_games dates those by assets).
The source dir is untrusted data: files are only read and decompressed.  usage: python extract_novetus_maps.py <maps dir>"""
import bz2, re, sys
from pathlib import Path

OUT = Path(__file__).resolve().parents[3] / 'work/wasm-client/extra-games'
src = Path(sys.argv[1])
n = 0
for f in sorted(src.rglob('*')):
    name = f.name
    if not f.is_file() or not (name.endswith('.rbxl.bz2') or name.endswith('.rbxl')):
        continue
    if name.endswith('.rbxl') and f.with_name(name + '.bz2').is_file():
        continue   # the .bz2 copy wins
    top = f.relative_to(src).parts[0]
    folder = top if re.fullmatch(r'20\d\d', top) else 'Novetus'
    data = bz2.decompress(f.read_bytes()) if name.endswith('.bz2') else f.read_bytes()
    stem = name[:-len('.rbxl.bz2')] if name.endswith('.bz2') else name[:-5]
    dst = OUT / folder / (stem + '.rbxl')
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_bytes(data)
    n += 1
print(f'{n} maps -> {OUT}')
