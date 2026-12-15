"""Map undefined symbols in the strict DataModel link to the probe objects that define them.

Reads work/wasm-client/datamodel-probe/link.log and every compiled .o in that
directory, then reports, per still-undefined symbol, which object already
defines it. Objects whose source is not in sources.json are the candidate units
to add next; the report is sorted by how many missing symbols each unit fixes.

Usage: python rebuild/2008-06/wasm-client/find_definers.py [--all]
"""
import json
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
OUT = ROOT / 'work/wasm-client/datamodel-probe'
LOG = OUT / 'link.log'


def find_nm():
    for candidate in (ROOT / 'tools/emsdk/upstream/bin/llvm-nm.exe',):
        if candidate.is_file():
            return candidate
    hits = list((ROOT / 'tools/emsdk').rglob('llvm-nm.exe'))
    if not hits:
        raise SystemExit('llvm-nm.exe not found under tools/emsdk')
    return hits[0]


def undefined_symbols(exploratory=False):
    log = OUT / ('link-exploratory.log' if exploratory else 'link.log')
    text = log.read_text(errors='replace')
    return {m.group(1).strip() for m in re.finditer(r'undefined symbol: (.+)', text)}


def defined_symbols(nm, obj):
    result = subprocess.run([str(nm), '-C', '--defined-only', str(obj)],
                            capture_output=True, text=True, errors='replace')
    if result.returncode != 0:
        raise SystemExit(f'llvm-nm failed on {obj}: {result.stderr.strip()}')
    names = set()
    for line in result.stdout.splitlines():
        parts = line.split(' ', 2)
        if len(parts) == 3 and len(parts[1]) == 1 and parts[1] in 'TtDdBbRrWwVvGgSs':
            names.add(parts[2].strip())
    return names


def parse_nm_output(output):
    symbols_by_object = defaultdict(set)
    for line in output.splitlines():
        path, separator, entry = line.partition(': ')
        if not separator:
            continue
        parts = entry.split(None, 2)
        if len(parts) == 3 and len(parts[1]) == 1 and parts[1] in 'TtDdBbRrWwVvGgSs':
            symbols_by_object[Path(path).stem].add(parts[2].strip())
    return symbols_by_object


def defined_symbols_by_object(nm, objects, batch_size=128):
    result_by_object = defaultdict(set)
    for start in range(0, len(objects), batch_size):
        batch = objects[start:start + batch_size]
        result = subprocess.run([str(nm), '-C', '--defined-only', '-A', *map(str, batch)],
                                capture_output=True, text=True, errors='replace')
        if result.returncode != 0:
            raise SystemExit('llvm-nm failed: ' + result.stderr.strip())
        for name, symbols in parse_nm_output(result.stdout).items():
            result_by_object[name].update(symbols)
    return result_by_object


def main():
    manifest = json.loads((HERE / 'sources.json').read_text())
    current = {Path(name).stem for key in
               ('sources', 'recovered_wasm_sources', 'boost_thread_sources', 'boost_signals_sources', 'browser_sources', 'source_reuse_sources', 'client_source_sources')
               for name in manifest[key]}
    nm = find_nm()
    missing = undefined_symbols('--exploratory' in sys.argv[1:])
    show_all = '--all' in sys.argv[1:]

    objects = [obj for obj in sorted(OUT.glob('*.o')) if obj.stem not in current]
    object_symbols = defined_symbols_by_object(nm, objects)
    definers = defaultdict(list)
    for obj_name, names in object_symbols.items():
        for name in names:
            if name in missing:
                definers[name].append(obj_name + '.o')

    by_unit = defaultdict(list)
    unresolved = []
    for name in sorted(missing):
        objs = definers.get(name)
        if not objs:
            unresolved.append(name)
        else:
            by_unit[objs[0]].extend([name] * 1)

    print(f'undefined in link.log: {len(missing)}')
    print(f'defined by a unit outside sources.json: {len(missing) - len(unresolved)}')
    print(f'no definer among compiled objects: {len(unresolved)}')
    print()
    print('candidate units (missing symbols each one defines):')
    for obj, names in sorted(by_unit.items(), key=lambda kv: -len(kv[1])):
        print(f'{len(names):4}  {obj}')
    if show_all:
        print()
        print('units -> symbols:')
        for obj, names in sorted(by_unit.items(), key=lambda kv: -len(kv[1])):
            print(f'== {obj}')
            for name in sorted(set(names)):
                print('   ' + name)
    print()
    print('no compiled object defines these (need new source or compat shim):')
    groups = Counter()
    for name in unresolved:
        key = name
        m = re.match(r'RBX::Reflection::(\w+)<', name)
        if m:
            key = 'RBX::Reflection::' + m.group(1) + '<...>'
        elif name.startswith('typeinfo for '):
            key = 'typeinfo for ...'
        elif name.startswith('vtable for '):
            key = 'vtable for ...'
        elif '(' in name:
            key = name.split('(')[0]
        groups[key] += 1
    for key, count in groups.most_common():
        print(f'{count:4}  {key}')


if __name__ == '__main__':
    main()
