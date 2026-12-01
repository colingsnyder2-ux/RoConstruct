#include "CMemberTreeView.h"
#include "reflection/property.h"
#include "reflection/function.h"
#include "reflection/signal.h"
#include "reflection/enumconverter.h"
#include "reflection/Metadata.h"
#include "AuthoringSettings.h"
#include <boost/bind.hpp>
#include <boost/ref.hpp>
#include <algorithm>

// 004352a0: CMemberTreeView::addProperty
// The original tests the bIsPublic bit inline (test byte ptr [ebp + 0x10], 1 at 0043536d).
// PropertyDescriptor has bIsPublic at offset 0x10 (bit 0 of a byte).
// INFERRED: inline bit test to match binary codegen.
void CMemberTreeView::addProperty(const RBX::Reflection::PropertyDescriptor* descriptor)
{
    if (!showInherited && &descriptor->owner != current)
        return;
    RBX::Reflection::Metadata::Member* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor);
    if (metadata) {
        AuthoringSettings& settings = AuthoringSettings::singleton();
        if (metadata->unknown_131 && !settings.showDepricatedObjects)
            return;
        if (metadata->unknown_132 && !settings.showPreliminaryObjects)
            return;
        if (!metadata->unknown_130)
            return;
    }
    // INFERRED: original tests bIsPublic bit inline at descriptor+0x10 (bit 0)
    // PropertyDescriptor layout: MemberDescriptor base + bitfields (bIsPublic at bit 0 of byte at offset 0x10)
    const unsigned char* descriptorBytes = reinterpret_cast<const unsigned char*>(descriptor);
    if (!(descriptorBytes[0x10] & 1))
        return;
    HTREEITEM item = GetTreeCtrl().InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, descriptor->name.c_str(), 6, 6, 0, 0, 0, TVI_ROOT, TVI_LAST);
    GetTreeCtrl().SetItem(item, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)descriptor);
    setItemStyle(item, metadata);
}

// 00435860: PARKED - Binary evidence shows this is CDeclarationView::showDescriptor, not a CMemberTreeView member.
// Evidence:
// - RTTI at 00435860 references FunctionDescriptor, PropertyDescriptor, SignalDescriptor, EnumDescriptor::Item, ClassDescriptor (dynamic_cast targets)
// - CMemberTreeView::OnSelChanged (00435e70) loads declarationView from +0xb0 and calls 00435860 on it
// - CDeclarationView.h declares showDescriptor at 00435860
// - CDeclarationView.cpp implementation at 00435860 is byte-exact matched (47 exact in prove.py)
// - CMemberTreeView.h has no member at 00435860; gap between addFunction (00435680) and showClass (00435c80)
// 
// Per task assignment, a provisional CMemberTreeView member was attempted but cannot match the binary
// because the binary function belongs to CDeclarationView. Parked after 1 variant (class membership mismatch).
//
// void CMemberTreeView::sub_00435860(const RBX::Reflection::Descriptor* descriptor)
// {
//     // Implementation would mirror CDeclarationView::showDescriptor but as CMemberTreeView member
//     // calling declarationView->setContent(...). However, the binary function at 00435860 IS
//     // CDeclarationView::showDescriptor, so no CMemberTreeView variant can match its bytes.
// }

// 0070df10 (5 bytes): `jmp ?GetThisClass@CControlBar@@SGPAUCRuntimeClass@@XZ`.
// Original assembly (roc native-asm 2008-06 0070df10):
//     0070df10  jmp 0x7bc814  ; MFC ?GetThisClass@CControlBar@@SGPAUCRuntimeClass@@XZ
// This is the MFC base-getter pattern already documented for CChildFrame.h:8
// ("base getter 00412ae0 = jmp CMDIChildWnd::GetThisClass"): a GetRuntimeClass
// override whose whole body tail-jumps to the base class's static GetThisClass.
// The wrapper's destructor name (??1CControlCustomization@CXTPStatusBar@@UAE@XZ)
// is an INFERRED label and is inconsistent with a jmp to a static getter; it is
// not claimed. INFERRED: function name sub_0070df10; identity is carried by the
// jump relocation to the proven MFC target. No class/struct/union/extern is
// defined here (owner rule).
#include <afxwin.h>
#include <afxext.h>

CRuntimeClass* sub_0070df10()
{
    return CControlBar::GetThisClass();
}

// INFERRED: RenderLib/Material2008.h pulls in OgreMaterial.h, which is not available here.
// To avoid including it I declare a minimal local AggregateChunk with the real
// member name; makeMesh is defined elsewhere (AggregateChunkBuild2008.cpp).
// Assumes makeMesh is non-virtual and not in a namespace.
class AggregateChunk {
public:
    void makeMesh();
};

// INFERRED: all the opaque helper types below are guesses; the symbol names in the
// disassembly comments do not match the real callees.
struct Pair2 { int a; int b; };

extern "C" unsigned dat_00942df8;
extern "C" int dat_00972890;

extern "C" unsigned __fastcall fn_00546320(void* self, int unusedEdx);
extern "C" const unsigned* fn_004fd410(const unsigned* a, const unsigned* b);

extern "C" int __fastcall fn_005528a0(void* self, int unusedEdx, int a1);
extern "C" Pair2* __fastcall fn_00540660(void* self, int unusedEdx, void* a1);
extern "C" Pair2* __fastcall fn_00540630(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00545da0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_00540780(void* self, int unusedEdx);
extern "C" void* __fastcall fn_00552bb0(void* self, int unusedEdx, int a1);
extern "C" char __fastcall fn_00541120(void* self, int unusedEdx);
extern "C" void* fn_006a0920(int a1);
extern "C" void* __fastcall fn_00551f30(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00540690(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00540530(void* self, int unusedEdx, void* a1);
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int __fastcall fn_00545e30(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_005404d0(void* self, int unusedEdx);

extern "C" int __fastcall fn_00541160(void* self, int unusedEdx);
extern "C" char __fastcall fn_00540f20(void* self, int unusedEdx, void* other);
extern "C" void* __fastcall fn_005462c0(void* self, int unusedEdx);
extern "C" int __fastcall fn_005411a0(void* self, int unusedEdx, void* other);
extern "C" int __fastcall fn_005410b0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540f50(void* self, int unusedEdx);
extern "C" int* __fastcall fn_00541180(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e6030(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00541100(void* self, int unusedEdx, void* a1);
extern "C" char* __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" int __fastcall fn_00502a70(void* self, int unusedEdx);
extern "C" int __fastcall fn_0071f210(void* self, int unusedEdx);
extern "C" int __fastcall fn_004d8320(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_004d7db0(void* self, int unusedEdx, void* a1);

extern "C" void __fastcall fn_0053fe10(char* self, int unusedEdx, void* sceneMgr, int a2, int a3)
{
    void* body = self + 0xc;

    if (fn_00546320(body, 0) * 4 < dat_00942df8)
        return;

    unsigned q = fn_00546320(body, 0) / dat_00942df8;
    unsigned one = 1;
    unsigned v = *fn_004fd410(&one, &q);

    char grid[0x30];
    fn_005528a0(grid, 0, (int)v);

    Pair2 tmpA, tmpB;
    Pair2* pMax = fn_00540660(body, 0, &tmpA);
    Pair2* pMin = fn_00540630(body, 0, &tmpB);
    fn_00545da0(grid, 0, pMin->a, pMin->b, pMax->a, pMax->b);
    fn_00540780(body, 0);

    void* cell = fn_00552bb0(grid, 0, 5);

    Pair2 cur, end;
    fn_00540630(cell, 0, &cur);
    fn_00540660(cell, 0, &end);

    for (;; fn_00541160(&cur, 0))
    {
        if (!fn_00540f20(&cur, 0, &end))
            break;

        Pair2 ib, ie;
        char* inner = (char*)fn_005462c0(&cur, 0) + 0xc;
        fn_00540630(inner, 0, &ib);
        inner = (char*)fn_005462c0(&cur, 0) + 0xc;
        fn_00540660(inner, 0, &ie);

        if (fn_005411a0(&ie, 0, &ib) < 4)
            continue;

        char chunkPtr[4];
        fn_005410b0(chunkPtr, 0);

        for (;; fn_00540f50(&ib, 0))
        {
            if (!fn_00540f20(&ib, 0, &ie))
                break;

            char item[4];
            fn_004e6030(item, 0, *fn_00541180(&ib, 0));

            if (!fn_00541120(chunkPtr, 0))
            {
                void* mem = fn_006a0920(0x108);
                void* obj = 0;
                if (mem)
                    obj = fn_00551f30(mem, 0, item);
                fn_00541100(chunkPtr, 0, obj);
            }

            fn_00540690(fn_00540e80(chunkPtr, 0) + 0xf0, 0, item);
            fn_00540530((char*)fn_0071f210(item, 0) + 0x20, 0, chunkPtr);
            dat_00972890 = dat_00972890 + 1;
            fn_004d8320(sceneMgr, 0, item);
            fn_00502a70(item, 0);
        }

        if (fn_00402410(chunkPtr, 0))
        {
            // INFERRED: AggregateChunk is the object held by the pointer.
            ((AggregateChunk*)fn_00540e80(chunkPtr, 0))->makeMesh();
            char copy[4];
            fn_00545e30(copy, 0, chunkPtr);
            fn_004d7db0(sceneMgr, 0, copy);
            fn_00502a70(copy, 0);
        }
        fn_00502a70(chunkPtr, 0);
    }

    fn_005404d0(grid, 0);
}

// INFERRED: no class header was provided. The object is a G3D::ReferenceCountedObject
// subclass with a DataStructures::RangeNode<unsigned int> member at +0xC.
// The base and member constructors are called through fn_ externs.

struct Fn00540390Object;

extern "C" void __fastcall fn_00472990(void* self, int unusedEdx); // G3D::ReferenceCountedObject::ReferenceCountedObject
extern "C" void __fastcall fn_007188c0(void* self, int unusedEdx); // DataStructures::RangeNode<unsigned int>::RangeNode
extern "C" int __fastcall fn_00540560(void* self, int unusedEdx);

// INFERRED: vtable of the derived class (unknown symbol), declared as an unknown global.
extern "C" void* g_0082cef0[];

extern "C" Fn00540390Object* __fastcall fn_00540390(Fn00540390Object* self, int unusedEdx)
{
    char* p = reinterpret_cast<char*>(self);
    fn_00472990(p, 0);
    fn_007188c0(p + 0xc, 0);
    *reinterpret_cast<void***>(p) = g_0082cef0;
    fn_00540560(p + 0xc, 0);
    return self;
}

// INFERRED: no class headers were provided, so the object is treated as an opaque
// pointer. It is a deleting-less destructor body for a class deriving from
// G3D::ReferenceCountedObject (primary base at +0) and RBX::IRenderable (at +0xc).
// INFERRED: fn_005405d0 is called with no stack args, unlike the 6-arg declaration
// given; the disassembly pushes nothing before the call.
extern "C" void __fastcall fn_005405d0(void* self, int unusedEdx);
// RBX::IRenderable::~IRenderable
extern "C" void __fastcall fn_0047d410(void* self, int unusedEdx);
// G3D::ReferenceCountedObject::~ReferenceCountedObject
extern "C" void __fastcall fn_007accf0(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540440(void* self, int unusedEdx)
{
    // INFERRED: the SEH/unwind state machine (1 -> 0 -> -1) from the original
    // is produced by the compiler from the nested destructor sequence; the
    // /EHsc frame itself is not reproduced explicitly here.
    char* p = static_cast<char*>(self);
    fn_005405d0(p + 0xc, 0);
    fn_0047d410(p + 0xc, 0);
    fn_007accf0(self, 0);
}

// INFERRED: the disassembly pushes no stack arguments before the call, so the callee is declared
// here with no stack args instead of the two the header hint lists. The return value is passed
// through, since eax is untouched after the call.
extern "C" int __fastcall fn_00540780(void* self, int unusedEdx);

extern "C" int __fastcall fn_005404b0(void* self, int unusedEdx)
{
    return fn_00540780((char*)self + 0xc, 0);
}
