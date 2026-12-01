// =============================================================================
// AutoRecover_00448fd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/AutoRecover_00448fd0.cpp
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

#include "CRenderSettings.h"
#include "v8tree/Instance.h"

// INFERRED: global property descriptor at 0x0096d464 (MaxShadingQuality); the type is abstract, so it is declared as raw storage and cast.
extern "C" char g_prop_0096d464[];
// INFERRED: float constant at 0x008163a4, upper clamp bound.
extern const float kShadingQualityUpper;

// INFERRED: unnamed setter; clamps value to [minShadingQuality, upper] and raises change.
extern "C" void __fastcall fn_00448fd0(CRenderSettings* self, int unusedEdx, float value)
{
    float* minQ = (float*)((char*)self + 0x144);
    float* maxQ = (float*)((char*)self + 0x148);

    if (value < *minQ)
        self->setMinShadingQuality(value);

    const float* p = (*minQ < value) ? &value : minQ;
    float v = *p;
    const float* q = (v < kShadingQualityUpper) ? &v : &kShadingQualityUpper;

    if (*maxQ != *q) {
        *maxQ = *q;
        ((RBX::Instance*)self)->raisePropertyChanged(*(RBX::Reflection::PropertyDescriptor*)g_prop_0096d464);
    }
}
