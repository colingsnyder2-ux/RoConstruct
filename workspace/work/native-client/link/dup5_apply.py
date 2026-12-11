"""dup5_apply.py: apply dup5-layout.patch (12-06 edits: layout units stop defining natively-owned symbols) to the CURRENT pinned
layout snapshot by change-group (exact removed text -> dup5 comment), not by line context (the snapshot drifted from the tree the patch was cut on).
Groups whose text drifted are covered by FIXUPS (definition cut by line prefix + brace matching).
apply(outdir) -> {rel: (applied_groups, unmatched_groups, fixups_applied)}"""
from pathlib import Path
H = Path(__file__).resolve().parent; R = H.parents[2]
SNAP = R / 'rebuild/2008-06/layout-snapshot'; PATCH = H / 'dup5-layout.patch'
PG = 'client/win/PropGrid.cpp'; HP = 'client/app/v8datamodel/Hopper.cpp'
_X = 'void XItem<%s, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<%s> >::%s('
FIXUPS = [(PG, x) for x in (
    'EnumItem::EnumItem(const RBX::Reflection::EnumPropertyDescriptor*', 'void ScriptItem::update(', 'void RefItem::update(',
    _X % ('RBX::Soundscape::SoundId', 'RBX::Soundscape::SoundId', 'writeValue'),
    _X % ('RBX::TextureId', 'RBX::TextureId', 'update'), _X % ('RBX::TextureId', 'RBX::TextureId', 'writeValue'),
    _X % ('G3D::Vector3', 'G3D::Vector3', 'writeValue'))] + [(HP, x) for x in (
    'Reflection::PropDescriptor<BackpackItem, TextureId> desc_TextureId(', 'Reflection::EnumPropDescriptor<HopperBin, HopperBin::BinType> desc_BinType(',
    'const char sBackpackItem[] =', 'Reflection::EnumDesc<HopperBin::BinType>::EnumDesc()')] + [  # 12-07 oth: data defs (extern in native headers) + EnumDesc ctors defined by native units
    ('client/app/v8datamodel/BodyMovers.cpp', 'char %s[] =' % n) for n in ('sBodyPosition', 'sBodyVelocity', 'sBodyGyro', 'sBodyAngularVelocity', 'sBodyForce', 'sBodyThrust')] + [
    ('client/app/humanoid/Humanoid.cpp', 'char sHumanoid[] ='), ('client/network/Player.cpp', 'char sPlayer[] ='),
    ('client/app/v8datamodel/PartInstance.cpp', 'Reflection::EnumDesc<PartInstance::FormFactor>::EnumDesc()')]


def groups():
    cur = None; out = {}; g = None
    for ln in PATCH.read_bytes().decode('latin-1').replace('\r\n', '\n').split('\n'):
        if ln.startswith('+++ b/'):
            cur = ln[6:].split('layout/', 1)[1]; out[cur] = []; g = None; continue
        if cur is None or ln.startswith(('--- ', 'diff ', 'index ')):
            continue
        if ln.startswith('@@'):
            g = None; continue
        if ln[:1] in ('-', '+'):
            if g is None:
                g = ([], []); out[cur].append(g)
            g[0 if ln[0] == '-' else 1].append(ln[1:])
        else:
            g = None
    return out


def drop_def(t, prefix):
    """cut the definition starting at the line beginning with prefix (plus a template<> line before it) through its matching brace"""
    L = t.split('\n'); i = next((k for k, l in enumerate(L) if l.lstrip().startswith(prefix)), None)
    if i is None:
        return t, False
    j = i; depth = 0; seen = False
    while True:
        for c in L[j]:
            if c == '{':
                depth += 1; seen = True
            elif c == '}':
                depth -= 1
        if (seen and depth == 0) or (not seen and L[j].split('//')[0].rstrip().endswith(';')):
            break
        j += 1
    if i and L[i - 1].strip() == 'template<>':
        i -= 1
    return '\n'.join(L[:i] + ['// dup5: definition dropped here (defined by another native unit): ' + prefix[:80]] + L[j + 1:]), True


def apply(outdir, base=None):
    """base(rel) -> text to patch (default: the snapshot file); dup5_rebuild passes snapshot+native overlay text, as canonical compiles it"""
    res = {}
    for rel, gs in groups().items():
        t = base(rel) if base else (SNAP / rel).read_bytes().decode('latin-1'); crlf = '\r\n' in t; t = t.replace('\r\n', '\n')
        bad = []; n = 0; fx = 0
        for old, new in gs:
            o = '\n'.join(old) + '\n'; w = '\n'.join(new) + '\n' if new else ''
            if old and o in t:
                i = t.index(o); t = t[:i] + w + t[i + len(o):]; n += 1
            else:
                bad.append(old[0][:70] if old else 'pure-add')
        for r, pre in FIXUPS:
            if r == rel:
                t, ok = drop_def(t, pre); fx += ok
        p = Path(outdir) / rel; p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes((t.replace('\n', '\r\n') if crlf else t).encode('latin-1')); res[rel] = (n, bad, fx)
    return res


if __name__ == '__main__':
    import sys
    for k, v in apply(sys.argv[1]).items():
        print(k, v[0], 'unmatched', len(v[1]), 'fixups', v[2])
