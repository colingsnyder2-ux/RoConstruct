// =============================================================================
// AutoRecover_005e22c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_005e22c0.cpp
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

#include "v8datamodel/Lighting2008.h"

extern "C" char g_0097a900[];   // PropertyDescriptor for ColorShift_Top
extern "C" void __fastcall fn_005e1f00(void* signal, int unusedEdx, void* retBuf, bool arg);
extern "C" int fn_004651c0(int a1);

namespace RBX
{

// INFERRED: minimal declaration of RunService (header not available).
class RunService
{
public:
    void invalidateRunViews();
};

namespace {
// INFERRED: access helper to reach the protected SignalDescriptor::findSignalInstance.
struct SignalDescAccess : public Reflection::SignalDescriptor
{
    typedef Reflection::SignalInstance* (Reflection::SignalDescriptor::*FindFn)(const Reflection::SignalSource*) const;
    static FindFn find() { return &SignalDescAccess::findSignalInstance; }
};
}

// INFERRED: the binary writes the ColorShift_Top group (+0x270), not ambientTop (+0x228).
void Lighting::setAmbientTop(G3D::Color3 value)
{
    if (colorShiftTop != value)
    {
        colorShiftTop = value;

        raisePropertyChanged(
            *reinterpret_cast<const Reflection::PropertyDescriptor*>(g_0097a900));

        // INFERRED: inlined fireLightingChanged(false)
        const Reflection::SignalSource* source = this;
        const Reflection::SignalDescriptor& desc = event_LightingChanged;
        Reflection::SignalInstance* inst = (desc.*SignalDescAccess::find())(source);
        if (inst)
        {
            char retBuf;
            fn_005e1f00((char*)inst + 0x10, 0, &retBuf, false);
        }

        RunService* runService = (RunService*)fn_004651c0((int)this);
        if (runService)
            runService->invalidateRunViews();
    }
}

}
