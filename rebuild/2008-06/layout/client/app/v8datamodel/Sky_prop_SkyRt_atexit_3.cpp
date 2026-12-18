// INFERRED: minimal layout model of BoundProp<TextureId,1> static object.
struct PropBase {
    virtual ~PropBase() {}
    char pad[0x14];
};

struct BoundPropLayout : PropBase {
    void* owned; // at +0x18 (0x979ea4 - 0x979e8c)
    virtual ~BoundPropLayout() {
        if (owned)
            ::operator delete(owned);
    }
};

extern BoundPropLayout g_00979e8c;

// INFERRED: dynamic atexit destructor of Sky::prop_SkyRt
extern "C" void fn_007ff010(void)
{
    g_00979e8c.BoundPropLayout::~BoundPropLayout();
}


struct BoundPropTextureId : PropBase {
    int* owned; // INFERRED: offset 0x18 (global 0x97b240 minus 0x97b228)
    ~BoundPropTextureId() { if (owned) delete owned; }
};

BoundPropTextureId prop_SkyRt;

extern "C" void __cdecl fn_007ffe50(void)
{
    prop_SkyRt.~BoundPropTextureId();
}

// INFERRED: no headers given; layout reconstructed from disassembly only.
// Base (vptr 0x80b730, 0x14 bytes of members) then a derived member at +0x18
// whose destructor deletes a heap pointer. The derived vptr store is dead, so
// only the base vptr store survives, after the delete.
namespace RBX {
struct TextureId {};
namespace Reflection {
struct DescriptorBase {
    int pad[5]; // INFERRED: fills +4..+0x18
    virtual ~DescriptorBase() {}
};
struct OwnedPtr {
    char* p;
    ~OwnedPtr() { delete p; }
};
template <class T, int N>
struct BoundProp : DescriptorBase {
    OwnedPtr owned; // INFERRED: member at +0x18 deleted in dtor
    BoundProp() { owned.p = 0; }
    ~BoundProp() {}
};
} // namespace Reflection
struct Sky {
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
} // namespace RBX
