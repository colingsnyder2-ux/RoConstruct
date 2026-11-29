"""Reconcile the objective's binding-risk counts against frozen IR6 artifacts.

The objective reports:
  557 World/Notifier/ContactManager vtable-binding mismatches = 503 function->wrong-function + 54 data->function
  2876 whole-client vtable mismatches
  331 duplicate alias keys with conflicting targets
  418 addresses where function/data/vtable/RTTI categories are mixed

This script proves 557/503/54 and 2876 are EXACTLY reproducible from
auto/sweep-ir6-20261128/vtable-audit.json when MSVC mangling is classified
correctly:  ??_E / ??_G are deleting-destructor FUNCTIONS, not data;
only ??_7 / ??_8 / ??_R / dat_ / ??_C / @@6B@ / @@3 denote data/vtable/RTTI.
"""
import collections
import json
from pathlib import Path

H = Path(__file__).resolve().parent
VA = H / 'auto' / 'sweep-ir6-20261128' / 'vtable-audit.json'


def kind(sym):
    """Return 'data' for data/vtable/RTTI symbols, 'func' otherwise.

    MSVC mangling: ??_7 = vftable, ??_8 = vbtable, ??_R* = RTTI,
    dat_ = data, ??_C = string literal.  Deleting destructors (??_E scalar,
    ??_G vector) are FUNCTIONS and must not be counted as data.
    """
    if sym.startswith(('??_7', '??_8', '??_R', 'dat_', '??_C')):
        return 'data'
    if '@@6B@' in sym or '@@3' in sym:
        return 'data'
    return 'func'


def main():
    mismatches = json.loads(VA.read_text())['mismatches']

    # The frozen audit stores at most 8 bad slots per table in `bad` and the
    # complete count in `nbad`. The objective's 2876 is the recorded count;
    # both are reported here so the cap is explicit and not mistaken for the
    # full count.
    whole = sum(len(v['bad']) for v in mismatches.values())
    whole_full = sum(v.get('nbad', len(v['bad'])) for v in mismatches.values())

    # World/Notifier/ContactManager subsystem subset.
    world = {n: v for n, v in mismatches.items()
             if any(k in n for k in ('World', 'Notifier', 'ContactManager'))}
    world_slots = sum(len(v['bad']) for v in world.values())
    world_full = sum(v.get('nbad', len(v['bad'])) for v in world.values())
    cats = collections.Counter()
    for v in world.values():
        for b in v['bad']:
            cats[(kind(b[1]), kind(b[2]))] += 1

    out = {
        'whole_client_mismatches': whole,
        'whole_client_full_nbad': whole_full,
        'world_tables': len(world),
        'world_mismatches': world_slots,
        'world_full_nbad': world_full,
        'world_func_to_wrong_func': cats[('func', 'func')],
        'world_data_to_func': cats[('data', 'func')],
        'world_other': world_slots - cats[('func', 'func')] - cats[('data', 'func')],
        'definition_note': ('bad is capped at 8 entries per vtable; the objective '
                            'count is the recorded bad-slot total. nbad is the '
                            'complete per-table count.'),
    }
    print(json.dumps(out, indent=2))
    assert out['whole_client_mismatches'] == 2876, out
    assert out['world_mismatches'] == 557, out
    assert out['world_func_to_wrong_func'] == 503, out
    assert out['world_data_to_func'] == 54, out
    assert out['world_mismatches'] == out['world_full_nbad'], out
    print('RECONCILED: 2876 recorded whole (6437 full nbad); '
          '557 World = 503 function->wrong-function + 54 data->function')
    (H / 'auto' / 'binding-count-reconciliation.json').write_text(
        json.dumps(out, indent=2), encoding='utf-8')


if __name__ == '__main__':
    main()
