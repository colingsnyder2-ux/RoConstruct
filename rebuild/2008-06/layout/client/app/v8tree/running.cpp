// =============================================================================
// AutoRecover_006448f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/AutoRecover_006448f0.cpp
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

#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/GeometryService.h"
#include "util/Object.h"

namespace RBX
{
    extern template boost::shared_ptr<GeometryService> Creatable<Instance>::create<GeometryService>();
}

// INFERRED: unknown callees and once_flag global mapped from 006448f0 disassembly
extern "C" RBX::GeometryService* __fastcall fn_006447b0(const RBX::ServiceProvider* self);
extern "C" void __cdecl fn_00643d00(void);
extern "C" size_t __cdecl fn_006434f0(void);
extern "C" boost::once_flag g_0097d5e8;

extern "C" RBX::GeometryService* __fastcall fn_006448f0(const RBX::ServiceProvider* self, int unusedEdx)
{
    RBX::GeometryService* service = fn_006447b0(self);
    if (service == NULL)
    {
        boost::shared_ptr<RBX::GeometryService> value = RBX::Creatable<RBX::Instance>::create<RBX::GeometryService>();
        service = value.get();
        boost::call_once(&fn_00643d00, g_0097d5e8);
        size_t index = fn_006434f0();
        self->serviceArray[index] = value;
        service->setParent(const_cast<RBX::ServiceProvider*>(self));
    }
    return service;
}
