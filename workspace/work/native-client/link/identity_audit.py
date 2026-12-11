"""Static identity audit of work/2008-06/identity-registry.json (seconds, no link).
Factory-like entries: find `push SIZE; call malloc/new; ... mov ecx,eax; call CTOR`, name CTOR's class
(registry ctor name > rtti-func-names > last vtable written in ctor body), compare with the class in the
entry's name. Also flags duplicate names and vtable-slot owner conflicts.
Out: identity-audit.tsv, identity-audit-dups.tsv, identity-audit-slots.tsv, identity-fixes.json
"""
import json, re, sys, collections
from pathlib import Path
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
H = Path(__file__).resolve().parent
ROOT = H.parents[2]
REG = json.load(open(ROOT/'work/2008-06/identity-registry.json'))
clients = json.load(open(ROOT/'clients/clients.json'))['2008-06'] if 'clients' not in json.load(open(ROOT/'clients/clients.json')) else json.load(open(ROOT/'clients/clients.json'))['clients']['2008-06']
pe = pefile.PE(str(ROOT/'clients/2008-06'/clients['exe']), fast_load=True)
BASE = pe.OPTIONAL_HEADER.ImageBase
cs = Cs(CS_ARCH_X86, CS_MODE_32); cs.detail = False
def rd(va, n):
    try: return pe.get_data(va-BASE, n)
    except Exception: return b''
IAT = {}
pe.parse_data_directories([pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
for d in getattr(pe, 'DIRECTORY_ENTRY_IMPORT', []):
    for i in d.imports:
        if i.name: IAT[i.address] = i.name.decode()
ALLOC = {n for n in IAT.values() if n in ('malloc', '??2@YAPAXI@Z', '??2@YAPAXIABUnothrow_t@std@@@Z')}
tsv = lambda p: [l.rstrip('\n').split('\t') for l in open(p, encoding='utf-8')][1:]
VT = collections.defaultdict(set); VTCLS = {}
for vt, cls, slot, fn, _ in tsv(H/'rtti-vtables.tsv'):
    VTCLS[int(vt, 16)] = cls
FN = {int(r[0], 16): r for r in tsv(H/'rtti-func-names.tsv')}
VTSET = set(VTCLS)
def name(a): e = REG.get('%08x' % a); return e['name'] if e and not e['placeholder'] else None
def is_alloc(ins):
    if ins.mnemonic != 'call': return False
    if ins.op_str.startswith('dword ptr ['):
        try: return IAT.get(int(ins.op_str[11:-1], 16)) in ALLOC
        except ValueError: return False
    m = re.fullmatch(r'0x[0-9a-f]+', ins.op_str)
    return bool(m) and (name(int(ins.op_str, 16)) or '').startswith('??2@')
def body(a, lim=0x300):
    out = []
    for ins in cs.disasm(rd(a, lim), a):
        out.append(ins)
        if ins.mnemonic in ('ret',) and len(out) > 3: break
    return out
def ids(s): return set(re.findall(r'[A-Za-z_]\w*', re.sub(r'(?<![A-Za-z0-9_])[VU](?=[A-Za-z_])', '', s))) - {'RBX', 'boost', 'std', 'shared_ptr'}
def ctor_class(c):
    """-> (class string, how)"""
    n = name(c)
    if n and n.startswith('??0'): return re.split(r'QAE|QAG|AAE', n)[0][3:], 'ctor-name'
    if c in FN: return FN[c][1], 'rtti-fn'
    last = None
    for ins in body(c, 0x200):
        for m in re.finditer(r'0x[0-9a-f]{6,8}', ins.op_str):
            if ins.mnemonic == 'mov' and int(m.group(), 16) in VTSET: last = int(m.group(), 16)
    return (VTCLS[last], 'vtable-write') if last else (None, None)
def vt_class(c):
    last = None
    for ins in body(c, 0x200):
        for m in re.finditer(r'0x[0-9a-f]{6,8}', ins.op_str):
            if ins.mnemonic == 'mov' and int(m.group(), 16) in VTSET: last = int(m.group(), 16)
    return VTCLS.get(last)
def expected(n):
    m = re.search(r'\$create@V(\w+)@|FactoryProduct@V(\w+)@', n)
    return (m.group(1) or m.group(2)) if m else None
CREATE = re.compile(r'create|Create|Factory|clone|Clone|New')
rows = []; fixes = {}; cnt = collections.Counter()
for a, e in REG.items():
    n = e['name']
    if e['placeholder'] or e['kind'] != 'code' or not CREATE.search(n): continue
    va = int(a, 16); ins = body(va)
    size = ctor = None
    for i, x in enumerate(ins):
        if is_alloc(x):
            for p in ins[max(0, i-3):i]:
                if p.mnemonic == 'push' and p.op_str.startswith('0x'): size = int(p.op_str, 16)
            for j in range(i+1, len(ins)-1):
                if ins[j].mnemonic == 'mov' and ins[j].op_str in ('ecx, eax',) and ins[j+1].mnemonic == 'call' and re.fullmatch(r'0x[0-9a-f]+', ins[j+1].op_str):
                    ctor = int(ins[j+1].op_str, 16); break
            break
    if size is None: continue
    exp = expected(n); cls, how = ctor_class(ctor) if ctor else (None, None)
    if not exp: verdict = 'UNKNOWN'
    elif not cls: verdict = 'UNKNOWN'
    else: verdict = 'OK' if exp in ids(cls) else 'WRONG'
    pat = 'create<X>' if '$create@' in n else 'FactoryProduct' if 'FactoryProduct' in n else 'other'
    cnt[(pat, verdict)] += 1
    rows.append((a, n, cls or '', '%s ctor=%s' % (how, '%08x' % ctor if ctor else ''), hex(size), verdict, exp or ''))
    if verdict == 'WRONG' and how in ('ctor-name', 'vtable-write') and pat == 'create<X>':
        vt = vt_class(ctor); simple = cls.endswith('@@') and ('V%s@RBX@@' % exp) in n
        fixes[a] = {'proposed_name': n.replace('V%s@RBX@@' % exp, 'V' + cls) if simple else None,
                    'vtable_class_in_ctor': vt, 'strength': 'strong' if (vt is None or ids(vt) & ids(cls)) else 'CONFLICT-check',
                    'old': n, 'evidence_class': cls, 'ctor': '%08x' % ctor, 'size': hex(size), 'how': how, 'expected_product': exp,
                    'note': 'name product class does not match class constructed; corrected mangled name needs product class from ctor class'}
with open(H/'identity-audit.tsv', 'w', encoding='utf-8') as f:
    f.write('addr\tregistry_name\tevidence_class\tevidence\tsize\tverdict\tname_product\n')
    for r in rows: f.write('\t'.join(r)+'\n')
by = collections.defaultdict(list)
for a, e in REG.items():
    if not e['placeholder'] and e['kind'] == 'code': by[e['name']].append(a)
dups = {k: v for k, v in by.items() if len(v) > 1}
with open(H/'identity-audit-dups.tsv', 'w', encoding='utf-8') as f:
    f.write('n_addrs\taddrs\tname\n')
    for k, v in sorted(dups.items(), key=lambda x: -len(x[1])): f.write('%d\t%s\t%s\n' % (len(v), ','.join(v[:6]), k))
slots = []
for a, e in REG.items():
    va = int(a, 16)
    if e['placeholder'] or not e['owner_class'] or e['name_source'] in ('rtti', 'rtti-primary-vtable') or va not in FN: continue
    r = FN[va]; head = re.sub(r'<.*', '', e['owner_class']).split('::')[-1]
    if head and not any(head in c for c in r[4].split(',')) and int(r[3]) <= 3:
        slots.append((a, e['name'], e['owner_class'], r[1], r[3]))
with open(H/'identity-audit-slots.tsv', 'w', encoding='utf-8') as f:
    f.write('addr\tregistry_name\towner_class\trtti_class\tn_vtables\n')
    for s in slots: f.write('\t'.join(s)+'\n')
json.dump(fixes, open(H/'identity-fixes.json', 'w'), indent=1)
print('factory-like entries with alloc:', len(rows)); print(dict(cnt))
print('dup names:', len(dups), 'addrs in dups:', sum(map(len, dups.values())), '| slot conflicts:', len(slots), '| fixes:', len(fixes))
