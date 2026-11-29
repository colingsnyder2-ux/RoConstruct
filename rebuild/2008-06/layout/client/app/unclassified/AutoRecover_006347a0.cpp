// =============================================================================
// AutoRecover_006347a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006347a0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>
#include "reflection/signal.h"

namespace RBX
{
    class Instance;
    namespace Reflection
    {
        class PropertyDescriptor;
    }
}

// INFERRED: The target is a scalar deleting destructor for this signal instance.
struct Local_006347a0 : RBX::Reflection::TSignalDesc<
    void(boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*)>
{
    typedef TSignalInstance SignalInstance;
};

typedef Local_006347a0::SignalInstance Local_006347a0_Signal;

#pragma inline_depth(0)
extern "C" Local_006347a0_Signal* __fastcall fn_006347a0(
    Local_006347a0_Signal* self, int unusedEdx, unsigned int flags)
{
    self->Local_006347a0_Signal::~Local_006347a0_Signal();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
