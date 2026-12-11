// =============================================================================
// StopgapServiceLookups2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/StopgapServiceLookups2008.cpp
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

#include "v8datamodel/UserController.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/GeometryService.h"
#include "util/RunStateOwner.h"

extern "C" RBX::ControllerService* __fastcall fn_0045de20(const RBX::ServiceProvider* self, int)
{
    return self->create<RBX::ControllerService>();
}

extern "C" RBX::Lighting* __fastcall fn_004b3380(const RBX::ServiceProvider* self, int)
{
    return self->find<RBX::Lighting>();
}

extern "C" RBX::RunService* __fastcall fn_00452c80(const RBX::ServiceProvider* self)
{
    return self->find<RBX::RunService>();
}

extern "C" RBX::GeometryService* __fastcall fn_006447b0(const RBX::ServiceProvider* self)
{
    return self->find<RBX::GeometryService>();
}

extern "C" RBX::ControllerService* fn_005a3330(const RBX::Instance* context)
{
    return RBX::ServiceProvider::create<RBX::ControllerService>(context);
}
