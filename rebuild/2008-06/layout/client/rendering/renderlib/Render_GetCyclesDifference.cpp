// =============================================================================
// AutoRecover_00501400.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/AddrRange_00500000-00501fff.cpp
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

#include <intrin.h>

namespace RBX { namespace Render {

__int64 __cdecl GetCyclesDifference(void (__cdecl *func)(unsigned int), unsigned int arg)
{
    unsigned int startLo, startHi, endLo, endHi;
    __try
    {
        // INFERRED: timestamps kept in try-local 64-bit temporaries and split
        // into 32-bit halves only after the second rdtsc.
        unsigned __int64 s = __rdtsc();
        func(arg);
        unsigned __int64 e = __rdtsc();
        endHi = (unsigned int)(e >> 32);
        endLo = (unsigned int)e;
        startHi = (unsigned int)(s >> 32);
        startLo = (unsigned int)s;
    }
    __except (1)
    {
        // INFERRED: fault in func yields 0.
        return 0;
    }
    // INFERRED: the end-high term is a real multiply (__allmul); the start-high term is a shift.
    return (__int64)endHi * 4294967296LL
         - ((__int64)startHi << 32)
         - (__int64)startLo
         + (__int64)endLo;
}

} }
