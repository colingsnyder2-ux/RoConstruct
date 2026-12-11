// =============================================================================
// AutoRecover_0067cc00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0067cc00.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <algorithm>

// INFERRED: 8-byte element ordered by the float at +4 (fld dword [e+4]); the
// callee name says double*, but the compares are 32-bit float loads.
struct Elem {
    int a;
    float key;
};

struct ElemPair {
    Elem* first;
    Elem* second;
};

static inline bool lessE(const Elem& x, const Elem& y) { return x.key < y.key; }

extern "C" void fn_0067ca50(Elem* a, Elem* b, Elem* c); // ?$_Median@PAN@std@@YAXPAN00@Z

// std::_Unguarded_partition(first, last) with hidden pair return (cdecl).
extern "C" ElemPair fn_0067cc00(Elem* first, Elem* last)
{
    Elem* mid = first + (last - first) / 2;
    fn_0067ca50(first, mid, last - 1);

    Elem* pfirst = mid;
    Elem* plast = pfirst + 1;

    while (first < pfirst && !lessE(*(pfirst - 1), *mid) && !lessE(*mid, *(pfirst - 1)))
        --pfirst;
    while (plast < last && !lessE(*plast, *mid) && !lessE(*mid, *plast))
        ++plast;

    Elem* gfirst = plast;
    Elem* glast = pfirst;

    for (;;) {
        for (; gfirst < last; ++gfirst) {
            if (lessE(*mid, *gfirst))
                continue;
            if (lessE(*gfirst, *mid))
                break;
            std::iter_swap(plast, gfirst);
            ++plast;
        }
        for (; first < glast; --glast) {
            if (lessE(*(glast - 1), *mid))
                continue;
            if (lessE(*mid, *(glast - 1)))
                break;
            --pfirst;
            std::iter_swap(pfirst, glast - 1);
        }
        if (glast == first && gfirst == last) {
            ElemPair r = { pfirst, plast };
            return r;
        }
        if (glast == first) {
            if (plast != gfirst)
                std::iter_swap(pfirst, plast);
            ++plast;
            std::iter_swap(pfirst, gfirst);
            ++pfirst;
            ++gfirst;
        } else if (gfirst == last) {
            --glast;
            --pfirst;
            std::iter_swap(glast, pfirst);
            std::iter_swap(pfirst, --plast);
        } else {
            std::iter_swap(gfirst, --glast);
            ++gfirst;
        }
    }
}
