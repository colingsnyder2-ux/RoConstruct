// =============================================================================
// AutoRecover_006347a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006347a0.cpp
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
