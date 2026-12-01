#undef _RELEASEASSERT
// Stats::Item::createChildItem: create an Item, name it, parent it to this.
// Mirrors the 2007 donor body; 2008 disassembly shows create<Item>, string(name) temp,
// Instance::setName via vtable slot 1 (+4), then setParent(this).
#include "stats/Stats.h"

RBX::Stats::Item* RBX::Stats::Item::createChildItem(const char* name)
{
    boost::shared_ptr<Item> item = RBX::Creatable<RBX::Instance>::create<Item>();
    item->setName(name);
    item->setParent(this);
    return item.get();
}

// ProfilingItem (global namespace, RTTI 00839f0c) is recovered in native-classes/StatsService.cpp, the unit that owns
// the original range 005c8e50..005ca365: constructor 005c9f70, update 005c9fe0, getTimes 005c9440 (not exact yet),
// Creatable<Instance>::create<ProfilingItem> 005ca1c0, Item::createBoundChildItem 005ca240 and the GetTimes
// descriptor initializer 007f5cb0. This file held an earlier, non-compiling duplicate of that class (undeclared
// Bucket / Reflection names, placement-new into Tuple) together with duplicate template instantiations; it no longer
// defines anything, so the bodies have a single provider.

// INFERRED: the disassembly is truncated at 0x5f0445, so this draft covers only the
// prologue, the cache check, the format detection and the first image setup.
// The signature, the argument layout and the GImage handling are guesses.
#include <string>

bool isCachedFileCurrent(const std::string& cachedFile, const std::string& sourceFile);

extern "C" int __fastcall fn_0050e260(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0050e280(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
extern "C" int fn_0050ad90(int a1, int a2, int a3, int a4);

// INFERRED: opaque stand-in for G3D::GImage; layout is not known from the visible code
struct GImageOpaque {
    void* vtbl;
    int pad[8];
    int width;
    int height;
};

extern "C" int fn_005ef840(std::string* outPath, const std::string& cachedFile, const std::string& sourceFile)
{
    // INFERRED: arg order and meaning from the stack offsets
    std::string key = sourceFile + "0xdecafbad";
    if (isCachedFileCurrent(key, cachedFile)) {
        new (outPath) std::string(key);
        return 1;
    }
    // The remaining body is not visible. It detects the format from the mime type
    // (png/jpeg/tga/bmp), loads a GImage, and if it is 585x559 builds a 408x408 RGBA
    // image from many pasteSubImage and rotated-copy calls (fn_0050e280).
    return 0;
}

// INFERRED: no headers available for BoundProp<TextureId,1>; layout from disassembly only.
// Target is a dynamic atexit destructor with no linkable class-member name, so use the fn_ convention.
#include <new>

struct PropObj {
    const void* vtbl;   // +0x00
    char pad[0x1c - 4];
    void* owned;        // +0x1c, deleted in dtor
};

extern PropObj g_0097b128;          // RBX::Sky::prop_SkyRt
extern const char g_0080b730[];     // base descriptor vtable

extern "C" void fn_007ffe90(void)
{
    if (g_0097b128.owned)
        operator delete(g_0097b128.owned);
    g_0097b128.vtbl = g_0080b730;
}

extern "C" char g_0083fd8c[];
extern "C" char g_00840034[];
extern "C" char g_0097b11c[];
// INFERRED: layout and helper roles taken from the byte-exact analog; types are guesses.

extern "C" void fn_00557330(void (*fn)(), long* flag);
extern "C" void* fn_005ed5c0();
extern "C" void* fn_0059c7f0();
extern "C" int fn_006a0920(int a1);

struct Local_005ee120;
extern "C" Local_005ee120* __fastcall fn_0056c650(Local_005ee120* self, int unusedEdx,
                                                   void* classDesc, void* type,
                                                   unsigned int a, unsigned int b,
                                                   unsigned int flags);

extern "C" void fn_005ed620();

struct Local_Binding_005ee120 {
    unsigned int vtable;
    unsigned int getter;
    unsigned int setter;
};

struct Local_005ee120 {
    unsigned int vtable;
    unsigned int data[5];
    void* descriptor;
    Local_Binding_005ee120* binding;
};

extern "C" Local_005ee120* __fastcall fn_005ee120(Local_005ee120* self, int unusedEdx,
                                                   unsigned int a, unsigned int b,
                                                   unsigned int getter, unsigned int setter,
                                                   unsigned int flags)
{
    fn_00557330(fn_005ed620, reinterpret_cast<long*>(g_0097b11c));
    void* type = fn_005ed5c0();
    void* cls = fn_0059c7f0();
    fn_0056c650(self, 0, cls, type, a, b, flags);
    self->descriptor = type;
    self->vtable = (unsigned)g_00840034;
    Local_Binding_005ee120* bind =
        reinterpret_cast<Local_Binding_005ee120*>(fn_006a0920(12));
    if (bind) {
        bind->vtable = (unsigned)g_0083fd8c;
        bind->getter = getter;
        bind->setter = setter;
    }
    self->binding = bind;
    return self;
}

// INFERRED: BoundProp<TextureId,1> layout from disassembly: object at 0x97b414,
// owned pointer at +0x18, vtable pointer at +0 reset to base descriptor vtable (0x80b730).
// INFERRED: owned type has an empty non-trivial dtor, so delete keeps its null check.
extern "C" char g_vtbl_0080b730[];

struct OwnedValue {
    int v;
    ~OwnedValue() {}
};

struct BoundPropTextureIdLayout {
    void* vtbl;
    int pad[5];
    OwnedValue* owned;
};

BoundPropTextureIdLayout prop_SkyRt;

// dynamic atexit destructor for Sky::prop_SkyRt
extern "C" void fn_007ffc30(void)
{
    delete prop_SkyRt.owned;
    prop_SkyRt.vtbl = g_vtbl_0080b730;
}
