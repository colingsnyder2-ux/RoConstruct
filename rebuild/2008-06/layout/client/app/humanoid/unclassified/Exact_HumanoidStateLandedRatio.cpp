// =============================================================================
// Exact_HumanoidStateLandedRatio.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/unclassified/Exact_HumanoidStateLandedRatio.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "humanoid/HumanoidState.h"

namespace RBX
{
namespace HUMAN
{

__declspec(noinline) float HumanoidState::getRatio() const
{
    // INFERRED: placeholder helper for 006439b0; kept non-constant to force a call.
    volatile float value = 0.0f;
    return value;
}

bool HumanoidState::tipped() const
{
    if (getRatio() < 0.85f)
        return true;
    return false;
}

bool HumanoidState::upright() const
{
    if (getRatio() > 0.9f)
        return true;
    return false;
}

}
}
