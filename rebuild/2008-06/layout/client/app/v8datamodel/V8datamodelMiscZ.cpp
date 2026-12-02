// =============================================================================
// V8datamodelMiscZ.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscZ.cpp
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

#include "v8datamodel/PartInstance.h"
#include "util/Math.h"

namespace RBX {
inline const G3D::Vector3& PartInstance::getPartSizeXml() const { return primitive.getGeometry()->getGridSize(); }
inline const G3D::CoordinateFrame& PartInstance::getCoordinateFrame() const { return primitive.getCoordinateFrame(); }
// 0059e150
bool PartInstance::resize(NormalId normal,int amount) {
 if(amount==0)return false;
 G3D::Vector3 oldSize=getPartSizeXml();
 const G3D::CoordinateFrame& current=getCoordinateFrame();
 G3D::CoordinateFrame oldFrame=current;
 G3D::Vector3 ui;
 G3D::Vector3 delta;
 float sign=normal<3?1.0f:-1.0f;
 if(partType==Part::BLOCK_PART)delta[normal%3]=static_cast<float>(amount);
 else delta=G3D::Vector3(static_cast<float>(amount),static_cast<float>(amount),static_cast<float>(amount));
 ui=oldSize; switch(formFactor) {case BRICK:ui.y*=5.0f/6.0f;break;case PLATE:ui.y*=2.5f;break;}
 G3D::Vector3 newUiSize=ui+delta;
 G3D::Vector3 convertedSize=uiToXmlSize(newUiSize);
 G3D::Vector3 t;
 {G3D::Vector3 xmlDelta=convertedSize-oldSize; t=oldFrame.vectorToWorldSpace(xmlDelta)*0.5f*sign; t+=oldFrame.translation;}
 G3D::CoordinateFrame desired(oldFrame.rotation,t);
 setCoordinateFrame(desired);
 {G3D::Vector3 finalSize=uiToXmlSize(newUiSize); setPartSizeXml(finalSize);}
 safeMove(); // 0059e33e calls 0059b4f0 ?safeMove@PartInstance@RBX@@AAEXXZ (not join 00598c90)
 if(Math::fuzzyEq(getCoordinateFrame(),desired,0.00001f,0.00001f))return true;
 setCoordinateFrame(oldFrame); setPartSizeXml(oldSize); return false;
}
}

#include <intrin.h>

extern "C" void* fn_006a0920(unsigned size);
extern "C" int g_00832bcc[]; // vtable of GetSet (0x832bcc)

struct Local_0059a7c0 {
    const void* vtbl;
    int pad4; // INFERRED: untouched slot
    int f8, fC, f10;
    int pad14; // INFERRED: untouched slot
    int f18, f1C, f20;
    int pad24; // INFERRED: size 0x28
};

// INFERRED: original is a static cdecl (ret ptr + 6 stack dwords, plain ret) that the ABI
// checker wants as fastcall(self, edx). Stack args are read relative to the return address.
extern "C" Local_0059a7c0** __fastcall fn_0059a7c0(Local_0059a7c0** self, int unusedEdx)
{
    int* args = (int*)_AddressOfReturnAddress() + 1;
    Local_0059a7c0** ret = (Local_0059a7c0**)args[0];
    Local_0059a7c0* p = 0;
    Local_0059a7c0* mem = (Local_0059a7c0*)fn_006a0920(0x28);
    if (mem) {
        mem->vtbl = g_00832bcc;
        mem->f8 = args[1];
        mem->fC = args[2];
        mem->f10 = args[3];
        mem->f18 = args[4];
        mem->f1C = args[5];
        mem->f20 = args[6];
        p = mem;
    }
    *ret = p;
    return ret;
}
