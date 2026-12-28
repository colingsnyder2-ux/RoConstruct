"""missing.py TAG: shipped functions that have no counterpart in the gate build TAG: address, size, callers, best-guess file (docs/function-map.json), nearest function of ours.
A counterpart is a linked function paired with that address, or one with the same bytes once addresses are masked."""
import bisect, collections, json, re, struct, sys; sys.path[:0] = ['work/native-client/layout']
import exact; from addrmap import load, R
TAG = sys.argv[1]; G = R / 'out/one-build/srcgate' / TAG
S, O = exact.EXE, load(G / 'srcgate.exe'); CS = exact.CS


def functions(im, starts):
    end = im[3]
    for a, b in zip(starts, starts[1:] + [end]): yield a, bytes(im[0][a - im[1]:min(b, a + 60000) - im[1]]).rstrip(b'\xcc')


def key(im, a, b):
    out = []
    for i in CS.disasm(b, a):
        t = re.sub(r'0x[0-9a-f]{6,8}', 'A', i.op_str)
        out.append(i.mnemonic + (' A' if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x') else ' ' + t))
    return '\n'.join(out)


fm = json.loads((R / 'docs/function-map.json').read_text(encoding='utf-8'))
rows = {a: fm['files'][f] for a, _, f, _ in fm['functions']}
names = collections.defaultdict(list)
for l in open(G / 'srcgate.map', errors='ignore'):
    m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s', l)
    if m and not m[1].startswith("__catch$"): names[int(m[2], 16)].append(m[1])
linked = {n for v in names.values() for n in v}
have = {int(v, 16) for k, v in exact.ADDR.items() if k in linked}
keys = {key(O, a, b): a for a, b in functions(O, sorted(names))}
bags = [(k.count('\n') + 1, collections.Counter(k.split('\n')), a) for k, a in keys.items()]


def nearest(k):
    n, c = k.count('\n') + 1, collections.Counter(k.split('\n'))
    s, a = max(((2 * sum((c & d).values()) / (n + m), a) for m, d, a in bags if .7 * n <= m <= 1.4 * n), default=(0, 0))
    return '%d%% %s' % (100 * s, names[a][0][:110] if a else '')


starts = sorted(a for a in rows if S[2] <= a < S[3]); text = bytes(S[0][S[2] - S[1]:S[3] - S[1]]); calls = collections.defaultdict(set)
for i in range(len(text) - 5):
    if text[i] in (0xe8, 0xe9):
        t = S[2] + i + 5 + struct.unpack_from('<i', text, i + 1)[0]
        if t in rows: calls[t].add(starts[bisect.bisect(starts, S[2] + i) - 1])
def ours(k):      # the recorded range may run on into an unlisted function: a prefix of it that is a whole body of ours counts
    k = k.split('\n'); return any('\n'.join(k[:i + 1]) in keys for i, l in enumerate(k) if l.startswith(('ret', 'jmp')) and i > 5 or i == len(k) - 1)


gone = [(a, b) for a, b in functions(S, starts) if a not in have and not ours(key(S, a, b))]; ga = {a for a, _ in gone}
for a, b in gone: print('%06x' % a, len(b), 'from ' + ' '.join('%06x%s' % (c, '*' if c in ga else '') for c in sorted(calls[a])[:4]) if calls[a] else 'no caller', rows[a], nearest(key(S, a, b)), sep='\t')
print(len(starts), 'shipped functions,', len(gone), 'without counterpart,', sum(len(b) for _, b in gone), 'bytes', file=sys.stderr)
