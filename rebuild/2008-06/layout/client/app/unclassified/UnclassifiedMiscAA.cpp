// Original 004db7c0: real Workspace descendant -> native render chunk registration.
#include "RenderLib/ViewNew2008.h"
#include "ViewG3D2008/ViewG3D2008.h"
#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Decal.h"

namespace RBX { namespace ViewNew {
void ViewRbxGfx::onWorkspaceDescendentAdded(boost::shared_ptr<Instance> descendent)
{
    if (PartInstance* part=dynamic_cast<PartInstance*>(descendent.get())) {
        new Part(shared_from(part),this);
        return;
    }
    PartInstance* parent=dynamic_cast<PartInstance*>(descendent->getParent());
    if (parent) {
        if (RBX::Texture* texture=dynamic_cast<RBX::Texture*>(descendent.get())) {
            new Texture(texture,parent,this);
            return;
        }
    }
    if (RBX::Decal* decal=dynamic_cast<RBX::Decal*>(descendent.get()))
        new Decal(decal,dynamic_cast<PartInstance*>(decal->getParent()),this);
}
} }

// 004db7c0: ViewG3D vtable 00826e04 slot 8. The identity registry names the folded (ICF) body
// ?onWorkspaceDescendentAdded@ViewG3D@ViewNew@RBX@@EAEXV?$shared_ptr@VInstance@RBX@@@boost@@@Z; the ViewRbxGfx copy above
// is the byte-identical sibling in vtable 00826c70 slot 8 (same `ret 8`, new 0xf0 Part 004ebcc0 / Texture 004eafd0 /
// Decal 004eae10 with `this` as the ViewBase*).
// Batch 36: follows the 2007 client's shape (openrbx RenderLibNew/View.cpp View::onWorkspaceDescendentAdded 0050b7e0:
// `if (part) .. else { .. Texture: return; .. Decal: return; }`, 2008 moves the Decal test out of the parent branch and
// passes pointers), 536 B against 541 B. The Part branch (inlined ~shared_ptr, private `ret 8`) now matches. Remaining:
// the shared out-of-line ~shared_ptr tail (00600660) is laid out after the Texture branch (target: after the Decal ctor
// call, 004db9b8, with Texture `jmp`ing forward) and the Decal-null test jumps to the inline Part-path exit (target: to the
// out-of-line tail). Rejected batch 36: the same shape without the Decal `return` (548 B, the original layout) and with a
// trailing `return;` at the end of the else block (548 B).
// Earlier NEAR MISS (parked after 3 trials): the previous shape compiled to 548 B against 541 B. The target gives the Part branch its own
// epilogue (inlined ~shared_ptr of the shared_from temporary and of `descendent`, `ret 8` at 004db8e3) while the Texture
// branch `jmp`s to the shared tail 004db9b8 (out-of-line ~shared_ptr 00600660); this spelling puts the private epilogue on
// the Texture branch instead. Rejected: if/else nesting with no returns (513 B, all branches share the tail); early Part
// return followed by an `if (parent && texture) .. else if (decal)` chain (513 B).
namespace RBX { namespace ViewNew {
void ViewG3D::onWorkspaceDescendentAdded(boost::shared_ptr<Instance> descendent)
{
    PartInstance* part=dynamic_cast<PartInstance*>(descendent.get());
    if (part) {
        new Part(shared_from(part),this);
    }
    else {
        if (PartInstance* parentPart=dynamic_cast<PartInstance*>(descendent->getParent())) {
            RBX::Texture* texture=dynamic_cast<RBX::Texture*>(descendent.get());
            if (texture) {
                new Texture(texture,parentPart,this);
                return;
            }
        }
        RBX::Decal* decal=dynamic_cast<RBX::Decal*>(descendent.get());
        if (decal) {
            new Decal(decal,dynamic_cast<PartInstance*>(decal->getParent()),this);
            return;
        }
    }
}
} }

// INFERRED: static BoundProp<TextureId,1> RBX::Sky::prop_SkyRt atexit destructor.
// Frees heap pointer at 0x97c818 (operator delete), then stores vtable 0x80b730 at 0x97c800.
extern "C" void __cdecl fn_006a067a(void* p);

struct BoundPropTextureIdSkyRt {
    void* vtable;
    char pad[0x18 - 4];
    void* heapPtr;
};

extern "C" BoundPropTextureIdSkyRt g_0097c800;
extern "C" char g_0080b730[];

extern "C" void fn_008005b0(void)
{
    if (g_0097c800.heapPtr)
        fn_006a067a(g_0097c800.heapPtr);
    g_0097c800.vtable = g_0080b730;
}

// INFERRED: no class headers were available, so the layout is described only by raw offsets.

extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, char* a, char* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

// INFERRED: type_info of the enum type lives at 0x95203c
extern "C" char g_0095203c[];
// INFERRED: vtable of the BinType enum descriptor
extern "C" char g_0083aeb4[];

// INFERRED: 0x18-byte container (head node pointer at +0, size-like fields at +0xc..+0x14)
static inline void initContainer(char* base)
{
    int* node = (int*)fn_006a0920(4);
    int head;
    if (node != 0) {
        *node = (int)base;
        head = (int)node;
    } else {
        head = 0;
    }
    *(int*)base = head;
    *(int*)(base + 0x0c) = 0;
    *(int*)(base + 0x10) = 0;
    *(int*)(base + 0x14) = 0;
}

extern "C" void* __fastcall fn_005d0140(void* self, int unusedEdx)
{
    char* p = (char*)self;
    char a, b;

    fn_0056c590(self, 0, "BinType", (const void*)g_0095203c);
    *(void**)p = (void*)g_0083aeb4; // INFERRED: vtable of the BinType descriptor
    fn_00446110(p + 0x30, 0, &b, &a);
    fn_00446110(p + 0x50, 0, &b, &a);
    initContainer(p + 0x70);
    initContainer(p + 0x88);
    initContainer(p + 0xa0);
    initContainer(p + 0xb8);
    initContainer(p + 0xd0);

    fn_0064d530(self, 0, 0, "Script");
    fn_0064d530(self, 0, 1, "GameTool");
    fn_0064d530(self, 0, 2, "Grab");
    fn_0064d530(self, 0, 3, "Clone");
    fn_0064d530(self, 0, 4, "Hammer");
    fn_0064d530(self, 0, 5, "Slingshot");
    fn_0064d530(self, 0, 6, "Rocket");
    fn_0064d530(self, 0, 7, "Laser");
    return self;
}

#include <stdlib.h>

#pragma pointers_to_members(full_generality, multiple_inheritance)

// INFERRED: multiple-inheritance class so &C::m is an 8-byte member pointer (ptr, adj),
// which gives the push order name, "Data", ptr, adj, 0, 5 seen in the original.
struct B1 { virtual void a(); };
struct B2 { virtual void b(); };
struct C : B1, B2 { void m(); };

// INFERRED: thiscall member helper standing in for fn_0049aa60 (object at 0x970388).
// A member call leaves edx untouched, as the original does.
struct Obj { void run(const char* name, const char* type, void (C::*fn)(), int a, int b); };

extern Obj g_00970388; // INFERRED: global object at 0x970388
extern "C" void fn_007fb7c0();

extern "C" void fn_007f1830()
{
    g_00970388.run("LocalPlayer", "Data", &C::m, 0, 5); // INFERRED: &C::m is the function at 0x48a660
    atexit(fn_007fb7c0);
}

// INFERRED: static BoundProp layout: vptr at +0, heap-owned pointer at +0x18
extern "C" void* g_00979cd4;
extern "C" void* g_00979cbc;

// INFERRED: vtable address of the base class (0x80b730) written back by the dtor
extern "C" char g_0080b730[];

extern "C" void fn_007feef0(void)
{
    void* p = g_00979cd4;
    if (p) {
        operator delete(p);
    }
    g_00979cbc = (void*)g_0080b730;
}

// INFERRED: this looks like boost::iostreams stream_buffer<basic_null_device<char,output>>
// close-style code. The function calls vtable slot 15 (+0x3c) with 1, then with 2,
// each inside try/catch(...) { }. It then clears a flag byte at +0x44 and zeroes the
// dword at +0x58. The class layout below is a guess.
struct NullStreamBuf
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void close_impl(int which); // vtable + 0x3c

    char pad[0x44 - sizeof(void*)];
    volatile char flag;     // +0x44
    char pad2[0x58 - 0x45];
    int field58;            // +0x58
};

extern "C" void __fastcall fn_005f3d80(NullStreamBuf* self, int unusedEdx)
{
    // INFERRED: two independent try/catch(...) blocks, then state reset
    try
    {
        self->close_impl(1);
    }
    catch (...)
    {
    }
    try
    {
        self->close_impl(2);
    }
    catch (...)
    {
    }
    if (self->flag)
        self->flag = 0;
    self->field58 = 0;
}

// INFERRED: Likely boost::iostreams indirect_streambuf::close() (from filtering_stream).
// The visible code calls virtual slot 0x3c with argument 1 inside a try block.
// Everything after that jump is not in the excerpt. It is reconstructed as close(out)
// in a second try block, then a reset of an optional member and of a flags word.
// The class layout is a guess.

struct OptStorage005f7510 {
    char data[0x58];
    bool initialized; // object +0x98
};

struct FnObj005f7510 {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void closeSide(int which); // vtable offset 0x3c
    char pad[0x40 - 4];
    OptStorage005f7510 opt;            // +0x40
    char pad2[0xb0 - 0x40 - sizeof(OptStorage005f7510)];
    int flags;                         // +0xb0
};

extern "C" void __fastcall fn_005f7510(FnObj005f7510* self, int unusedEdx)
{
    try {
        self->closeSide(1);
    } catch (...) {
    }
    // INFERRED: the remainder of the function is not visible in the disassembly excerpt.
    try {
        self->closeSide(2);
    } catch (...) {
    }
    // INFERRED: reset of the optional member (storage assumed trivially destructible).
    if (self->opt.initialized) {
        self->opt.initialized = false;
    }
    self->flags = 0;
}
