// =============================================================================
// Inferred_006174e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/AddrRange_00616000-00617fff.cpp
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

// INFERRED: sub_006174e0 (placeholder name for 006174e0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include "v8datamodel/Selection.h"
#include "util/Name.h"

namespace RBX
{

Selection* sub_006174e0(Instance* p)
{
    while (p) {
        if (ServiceProvider* q = dynamic_cast<ServiceProvider*>(p))
            return q->find<Selection>();
        p = p->parent;
    }
    return 0;
}

}
