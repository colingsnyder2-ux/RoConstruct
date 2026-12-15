"""Grow the strict DataModel link closure without hand-picking units.

Each round:
  1. link (link_datamodel.py) and read the undefined symbols from link.log;
  2. rank recovered sources by how many of those symbols they name textually;
  3. probe the best un-tried candidates one at a time;
  4. keep every candidate whose object really defines a missing symbol, and
     relink; repeats until the link passes or the budget runs out.

Units that introduce duplicate symbols are dropped and banned. State lives in
work/wasm-client/autoclosure-state.json so runs are resumable.

Usage: python rebuild/2008-06/wasm-client/autoclosure.py [--rounds N] [--per-round N] [--budget SECONDS]
"""
import json
import re
import subprocess
import sys
import time
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
OUT = ROOT / 'work/wasm-client/datamodel-probe'
SOURCES = ROOT / 'rebuild/2008-06/native-classes'
STATE = ROOT / 'work/wasm-client/autoclosure-state.json'
NM = next((ROOT / 'tools/emsdk').rglob('llvm-nm.exe'))


def load_state():
    if STATE.exists():
        return json.loads(STATE.read_text())
    return {'tried': [], 'banned': [], 'added': []}


def save_state(state):
    STATE.write_text(json.dumps(state, indent=2) + '\n')


def manifest():
    return json.loads((HERE / 'sources.json').read_text())


def save_manifest(data):
    (HERE / 'sources.json').write_text(json.dumps(data, indent=2) + '\n')


def link():
    result = subprocess.run([sys.executable, str(HERE / 'link_datamodel.py')],
                            capture_output=True, text=True, errors='replace')
    return result.returncode == 0, result.stdout + result.stderr


def undefined_symbols():
    log = OUT / 'link.log'
    if not log.exists():
        return set()
    text = log.read_text(errors='replace')
    return {m.group(1).strip() for m in re.finditer(r'undefined symbol: (.+)', text)}


def duplicate_units():
    """Objects reported as defining a duplicate symbol in the last link."""
    text = (OUT / 'link.log').read_text(errors='replace')
    units = set()
    for match in re.finditer(r'duplicate symbol: (.+)\n(?:>>> defined in .+\n)+', text):
        for line in match.group(0).splitlines():
            if '>>> defined in' in line:
                units.add(Path(line.split('>>> defined in')[1].strip().replace('\\\\', '\\')).stem)
    return units


def tokens_for(symbol):
    name = symbol
    for prefix in ('non-virtual thunk to ', 'virtual thunk to ', 'typeinfo for ', 'vtable for '):
        if name.startswith(prefix):
            name = name[len(prefix):]
            break
    head = name.split('(')[0].strip().replace('std::__2::', 'std').replace(' ', '')
    if head.startswith('RBX::'):
        head = head[len('RBX::'):]
    tokens = {head}
    parts = head.split('::')
    if len(parts) >= 2:
        tokens.add('::'.join(parts[-2:]))
    if symbol.startswith(('typeinfo for ', 'vtable for ')):
        tokens.add('class ' + parts[-1])
    return {t for t in tokens if len(t) >= 5}


def rank_candidates(missing, excluded):
    wanted = defaultdict(set)
    for symbol in missing:
        for token in tokens_for(symbol):
            wanted[token].add(symbol)
    scores = defaultdict(set)
    for source in SOURCES.glob('*.cpp'):
        if source.name in excluded or source.name.startswith('_tmp_'):
            continue
        text = source.read_text(errors='replace')
        if '::' not in text:
            continue
        for token, owners in wanted.items():
            if token in text:
                scores[source.name].update(owners)
    return sorted(scores.items(), key=lambda kv: (-len(kv[1]), kv[0]))


def probe(name):
    result = subprocess.run([sys.executable, str(HERE / 'probe_datamodel.py'), name],
                            capture_output=True, text=True, errors='replace')
    return result.returncode == 0


def defined_symbols(obj):
    result = subprocess.run([str(NM), '-C', '--defined-only', str(obj)],
                            capture_output=True, text=True, errors='replace')
    names = set()
    for line in result.stdout.splitlines():
        parts = line.split(' ', 2)
        if len(parts) == 3 and len(parts[1]) == 1 and parts[1] in 'TtDdBbRrWwVvGgSs':
            names.add(parts[2].strip())
    return names


def add_units(names):
    data = manifest()
    for name in names:
        if name not in data['sources']:
            data['sources'].append(name)
    save_manifest(data)


def drop_units(names):
    data = manifest()
    data['sources'] = [n for n in data['sources'] if n not in names]
    save_manifest(data)


def main():
    rounds, per_round, budget = 20, 8, 2700
    argv = sys.argv[1:]
    for flag, slot in (('--rounds', 'rounds'), ('--per-round', 'per_round'), ('--budget', 'budget')):
        if flag in argv:
            value = int(argv[argv.index(flag) + 1])
            if slot == 'rounds':
                rounds = value
            elif slot == 'per_round':
                per_round = value
            else:
                budget = value
    started = time.time()
    state = load_state()
    for round_index in range(1, rounds + 1):
        if time.time() - started > budget:
            print('budget exhausted')
            return 0
        ok, output = link()
        if ok:
            print(f'round {round_index}: LINK PASS')
            print(output.strip())
            return 0
        missing = undefined_symbols()
        print(f'round {round_index}: {len(missing)} undefined symbols')
        if not missing:
            return 0
        excluded = set(state['tried']) | set(state['banned'])
        candidates = rank_candidates(missing, excluded)
        if not candidates:
            print('no untried source names a missing symbol')
            return 1
        added = []
        for name, owners in candidates[:per_round]:
            if time.time() - started > budget:
                break
            state['tried'].append(name)
            save_state(state)
            if not probe(name):
                print(f'  FAIL {name}')
                continue
            obj = OUT / (Path(name).stem + '.o')
            hits = defined_symbols(obj) & missing
            if not hits:
                print(f'  pass {name}: defines none of the missing')
                continue
            print(f'  ADD  {name}: {len(hits)} missing symbols')
            added.append(name)
        if not added:
            print('nothing added this round')
            return 1
        add_units(added)
        state['added'].extend(added)
        save_state(state)
        ok, output = link()
        if ok:
            print('LINK PASS after adding ' + ', '.join(added))
            return 0
        duplicates = duplicate_units() & {Path(n).stem for n in added}
        if duplicates:
            guilty = [n for n in added if Path(n).stem in duplicates]
            print('  dropping duplicate definitions: ' + ', '.join(guilty))
            drop_units(guilty)
            state['banned'].extend(guilty)
            state['added'] = [n for n in state['added'] if n not in guilty]
            save_state(state)
    return 1


if __name__ == '__main__':
    raise SystemExit(main())
