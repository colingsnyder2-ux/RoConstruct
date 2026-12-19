// =============================================================================
// AutoRecover_00629ac0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AddrRange_00628000-00629fff.cpp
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

#include "v8datamodel/ClickDetector.h"
#include "Network/Players.h"

// INFERRED: unknown globals (property descriptor desc_FrontendMouseClick and signal descriptor event_MouseClick)
extern "C" char g_0097bf64[];
extern "C" char g_0097bf80[];

extern "C" void __fastcall fn_00629ac0(RBX::ClickDetector* self, int unusedEdx, RBX::PartInstance* part, float distance)
{
    float& maxActivationDistance = *reinterpret_cast<float*>(reinterpret_cast<char*>(self) + 0x144);
    bool& frontendMouseClick = *reinterpret_cast<bool*>(reinterpret_cast<char*>(self) + 0x148);
    if (distance < maxActivationDistance) {
        frontendMouseClick = !frontendMouseClick;
        self->raisePropertyChanged(
            *reinterpret_cast<const RBX::Reflection::PropertyDescriptor*>(g_0097bf64));
        if (RBX::Network::Players::backendProcessing(self, true)) {
            reinterpret_cast<RBX::Reflection::SignalDesc<RBX::ClickDetector, void(void)>*>(g_0097bf80)->fire(self);
        }
    }
}
