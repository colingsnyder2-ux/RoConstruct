"""Textually locate the recovered source units that mention a missing link symbol.

The strict link only tells us symbol names. Candidate units are recovered as
small ranges, so several files may cover one class. This scans
rebuild/2008-06/native-classes/*.cpp once and scores each file by how many
still-undefined symbols it names, which gives the next probe batch.

Usage: python rebuild/2008-06/wasm-client/find_source_definers.py [--top N]
"""
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / 'work/wasm-client/datamodel-probe'
SOURCES = ROOT / 'rebuild/2008-06/native-classes'


def missing_symbols(exploratory=False):
    all_native = '--all-native' in sys.argv[1:]
    suffix = '-all-native' if all_native else ''
    log = OUT / ('link' + suffix + ('-exploratory.log' if exploratory else '.log'))
    text = log.read_text(errors='replace')
    return sorted({m.group(1).strip() for m in re.finditer(r'undefined symbol: (.+)', text)})


def search_tokens(symbol):
    name = symbol
    for prefix in ('non-virtual thunk to ', 'virtual thunk to ', 'typeinfo for ', 'vtable for '):
        if name.startswith(prefix):
            name = name[len(prefix):]
            break
    # Template arguments never contain parentheses, so the first '(' opens the
    # parameter list of the member/function name we want.
    head = name.split('(')[0].strip()
    head = head.replace('std::__2::', 'std').replace(' ', '')
    if head.startswith('RBX::'):
        head = head[len('RBX::'):]
    tokens = {head}
    parts = head.split('::')
    if len(parts) >= 2:
        tokens.add('::'.join(parts[-2:]))
    # vtable/typeinfo stand for the class; look for its declaration/definition.
    if symbol.startswith(('typeinfo for ', 'vtable for ')):
        tokens.add('class ' + parts[-1])
    return {t for t in tokens if len(t) >= 5}


def main():
    top = 25
    argv = sys.argv[1:]
    if '--top' in argv:
        top = int(argv[argv.index('--top') + 1])
    symbols = missing_symbols('--exploratory' in sys.argv[1:])
    wanted = {}
    for symbol in symbols:
        for token in search_tokens(symbol):
            wanted.setdefault(token, []).append(symbol)

    scores = defaultdict(set)
    covered_tokens = set()
    for source in SOURCES.glob('*.cpp'):
        text = source.read_text(errors='replace')
        if text.count('::') < 1:
            continue
        for token, owners in wanted.items():
            if token in text:
                scores[source.name].update(owners)
                covered_tokens.add(token)

    if '--uncovered' in argv:
        uncovered = sorted({symbol for token, owners in wanted.items()
                            if token not in covered_tokens for symbol in owners})
        print(f'symbols with no textual source candidate: {len(uncovered)}')
        for symbol in uncovered:
            print(symbol)
        return

    if '--unbuilt' in argv:
        out = ROOT / 'work/wasm-client/datamodel-probe'
        scores = {name: owners for name, owners in scores.items()
                  if not (out / (Path(name).stem + '.o')).is_file()}
    if '--no-failed-log' in argv:
        out = ROOT / 'work/wasm-client/datamodel-probe'
        scores = {name: owners for name, owners in scores.items()
                  if not (out / (Path(name).stem + '.log')).is_file()
                  or 'error:' not in (out / (Path(name).stem + '.log')).read_text(errors='replace')}

    print(f'undefined symbols: {len(symbols)}')
    print(f'source units mentioning at least one: {len(scores)}')
    print()
    for name, owners in sorted(scores.items(), key=lambda kv: (-len(kv[1]), kv[0]))[:top]:
        print(f'{len(owners):4}  {name}')
    print()
    if '--all' in argv:
        print('all candidate units (one per line):')
        for name, owners in sorted(scores.items(), key=lambda kv: (-len(kv[1]), kv[0])):
            print(f'{len(owners):4}  {name}')


if __name__ == '__main__':
    main()
