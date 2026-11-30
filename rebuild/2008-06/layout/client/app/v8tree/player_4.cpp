// =============================================================================
// Inferred_00491ef0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Inferred_00491ef0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_00491ef0 (placeholder name for 00491ef0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8tree/Service.h"
#include "v8tree/Instance.h"
#include "util/Name.h"

namespace RBX
{

class ControllerService;

ControllerService* sub_00491ef0(Instance* p)
{
    while (p) {
        if (ServiceProvider* q = dynamic_cast<ServiceProvider*>(p))
            return q->find<ControllerService>();
        p = p->getParent();
    }
    return 0;
}

}
