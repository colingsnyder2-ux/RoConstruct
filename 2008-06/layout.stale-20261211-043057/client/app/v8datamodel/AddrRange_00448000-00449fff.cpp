#include "CRenderSettings.h"
#include "reflection/enumconverter.h"
#include <algorithm>

// INFERRED: field names are guesses. The 0x144/0x148 offsets come from the disassembly.
// The descriptor at 0x0096d448 is an unknown global, so it is declared as an extern.
extern "C" char g_0096d448[];

extern "C" void __fastcall fn_00448f40(CRenderSettings* self, int unusedEdx, float value)
{
    float* quality = (float*)((char*)self + 0x144);
    float* maxQuality = (float*)((char*)self + 0x148);

    if (value > *maxQuality)
        self->setMaxShadingQuality(value);

    float v = std::min(*maxQuality, value);
    v = std::max(0.0f, v);

    if (*quality != v) {
        *quality = v;
        ((RBX::Instance*)self)->raisePropertyChanged(
            *(RBX::Reflection::PropertyDescriptor*)g_0096d448);
    }
}

// 00448220: explicit instantiation of the class the body at 00448220 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>;
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::GraphicsMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::GraphicsMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::GraphicsMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::GraphicsMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::GraphicsMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::GraphicsMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
