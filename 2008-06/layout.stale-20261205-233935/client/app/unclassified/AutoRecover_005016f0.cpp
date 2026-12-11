// =============================================================================
// AutoRecover_005016f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005016f0.cpp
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

#include <string>
#include <G3D/RegistryUtil.h>

extern "C" void fn_005014b0(unsigned int n);
extern "C" void fn_00501520(unsigned int n);

namespace RBX { namespace Render {

__int64 GetCyclesDifference(void (*fn)(unsigned int), unsigned int n);

int getCPUSpeed()
{
    int speed;
    bool ok;
    {
        std::string key("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\~MHz");
        ok = G3D::RegistryUtil::readInt32(key, speed);
    }

    if (ok && speed > 300)
        return speed;

    // INFERRED: fallback measurement of cycle count difference between two delay loops
    __int64 a = 0;
    __int64 b = 0;
    for (int i = 0; i < 2; ++i)
    {
        a += GetCyclesDifference(fn_005014b0, 50);
        b += GetCyclesDifference(fn_00501520, 50);
    }

    // INFERRED: result kept as a 64-bit value (explains the dead high-word store in the original)
    __int64 mhz = (a - b) / 2;
    mhz = mhz / 50;
    mhz = mhz / 1000;

    if (mhz < 100 || mhz > 50000)
    {
        // INFERRED: default of 1400 MHz when the measurement is out of range
        mhz = 1400;
    }
    return (int)mhz;
}

} }
