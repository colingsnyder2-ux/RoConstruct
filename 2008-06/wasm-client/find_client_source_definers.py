"""Rank original client-tree sources that mention current strict-link gaps."""
import collections
import re
from pathlib import Path

import find_source_definers

ROOT = Path(__file__).resolve().parents[3]
LOG = ROOT / 'work/wasm-client/datamodel-probe' / ('link-all-native.log' if '--all-native' in __import__('sys').argv[1:] else 'link.log')
TREES = (ROOT / 'tools/rbxgs/Client/App', ROOT / 'tools/openrbx/Client/App',
         ROOT / 'tools/openrbx-snapshot-20261101/Client/App')

text = LOG.read_text(errors='replace')
missing = sorted({m.group(1).strip() for m in re.finditer(r'undefined symbol: (.+)', text)})
wanted = {}
for symbol in missing:
    for token in find_source_definers.search_tokens(symbol):
        wanted.setdefault(token, set()).add(symbol)

scores = collections.defaultdict(set)
for tree in TREES:
    if not tree.is_dir():
        continue
    for source in tree.rglob('*.cpp'):
        body = source.read_text(errors='replace')
        for token, symbols in wanted.items():
            if token in body:
                scores[source].update(symbols)

ranked = sorted(scores.items(), key=lambda pair: (-len(pair[1]), str(pair[0])))
print(f'undefined symbols: {len(missing)}')
print(f'original-client source units mentioning gaps: {len(ranked)}')
for source, symbols in ranked[:80]:
    print(f'{len(symbols):4}  {source.relative_to(ROOT)}')
