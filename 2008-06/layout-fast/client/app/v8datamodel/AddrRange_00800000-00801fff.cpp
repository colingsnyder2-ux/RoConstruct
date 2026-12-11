// INFERRED: headers not shown; minimal local layout. Member at +0x1c is a heap pointer freed in the dtor, then the base vtable is restored.
namespace RBX {
class TextureId {};
namespace Reflection {
class PropDescriptorBase {
public:
    int pad[6]; // INFERRED: fills offsets 4..0x1b
    virtual ~PropDescriptorBase() {}
    virtual void anchor();
};
void PropDescriptorBase::anchor() {}
template <class T, int N>
class BoundProp : public PropDescriptorBase {
public:
    char* owned; // INFERRED: offset 0x1c, freed in dtor
    ~BoundProp() { delete owned; }
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// INFERRED: no Sky.h / BoundProp header shown, so layout is local: vptr, 0x18 bytes of base fields, owned pointer at +0x1c.
// INFERRED: the dtor deletes the owned pointer, then resets the vptr to the base vtable (inlined base dtor).
struct PropDescriptorBase {
    int pad[6];
    virtual ~PropDescriptorBase() {}
};

struct BoundPropTextureId : PropDescriptorBase {
    void* owned;
    virtual ~BoundPropTextureId() {
        if (owned)
            operator delete(owned);
    }
};

static BoundPropTextureId prop_SkyRt;

extern "C" void fn_00800210()
{
    prop_SkyRt.~BoundPropTextureId();
}
