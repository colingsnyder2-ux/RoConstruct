// INFERRED: no class headers were available, so every type below is a local
// minimal layout built from the disassembly's offsets. All class and member
// names are guesses except the mangled callees (PartInstance::getPartSizeXml
// and ReferenceCountedPointer<Texture>::setPointer).
#include <math.h>

namespace G3D {
class Vector3 {
public:
    float x, y, z;
};

class Texture;

template <class T>
class ReferenceCountedPointer {
    T* m_p;
    void setPointer(T* p);          // ?setPointer@...AAEXPAVTexture@2@@Z (private)
public:
    void assign(T* p) { setPointer(p); }
};
}

namespace RBX {
class PartInstance {
public:
    char pad[0x1dc];
    int shape;
    const G3D::Vector3& getPartSizeXml() const;
};
}

// INFERRED: the callers push 3 args and clean up 0xc bytes, so these are plain
// cdecl functions, not thiscall as the prompt's inferred declarations say.
extern "C" G3D::Texture* fn_004ef2b0(void* size, int a, void* b);
extern "C" G3D::Texture* fn_004edeb0(void* size, int a, void* b);
extern "C" G3D::Texture* fn_004eedb0(void* size, int a, void* b);
extern "C" G3D::Texture* fn_004ee3b0(void* size, int a, void* b);
extern "C" G3D::Texture* fn_004ef7b0(void* size, int a, void* b);
extern "C" G3D::Texture* fn_004ee8b0(void* size, int a, void* b);
extern "C" int __fastcall fn_004dc4e0(void* self, int unusedEdx, G3D::Texture* a1);

struct MeshInfo {           // INFERRED: object at self+0xd4
    char pad[0x130];
    int type;
    float scale[3];
};

struct TexInfo {            // INFERRED: object at self+0xd8
    char pad0[0x140];
    int v140;
    char pad1[0x16c - 0x144];
    char data[4];
};

struct PartView {           // INFERRED: class owning these members
    char pad0[0x1c];
    float radius;
    char pad1[0xbc - 0x20];
    RBX::PartInstance* part;
    char pad2[0xcc - 0xc0];
    G3D::ReferenceCountedPointer<G3D::Texture> tex;
    char pad3[4];
    MeshInfo* mesh;
    TexInfo* texInfo;
};

extern "C" void __fastcall fn_004f0540(PartView* self, int unusedEdx)
{
    if (!self->part)
        return;

    float size[3];
    const G3D::Vector3& s = self->part->getPartSizeXml();
    size[0] = s.x;
    size[1] = s.y;
    size[2] = s.z;

    MeshInfo* mesh = self->mesh;
    if (mesh) {
        size[0] *= mesh->scale[0];
        size[1] *= mesh->scale[1];
        size[2] *= mesh->scale[2];
    }

    if (!mesh) {
        TexInfo* ti = self->texInfo;
        switch (self->part->shape) {
        case 0:
            self->tex.assign(fn_004eedb0(size, ti->v140, ti->data));
            break;
        case 1:
            self->tex.assign(fn_004edeb0(size, ti->v140, ti->data));
            break;
        case 2:
            self->tex.assign(fn_004ef2b0(size, ti->v140, ti->data));
            break;
        default:
            break;
        }
    } else {
        TexInfo* ti = self->texInfo;
        G3D::Texture* t;
        switch (mesh->type) {
        case 0: t = fn_004ef7b0(size, ti->v140, ti->data); break;
        case 1: t = fn_004ee8b0(size, ti->v140, ti->data); break;
        case 2: t = fn_004ee3b0(size, ti->v140, ti->data); break;
        case 3: t = fn_004eedb0(size, ti->v140, ti->data); break;
        case 4: t = fn_004ef2b0(size, ti->v140, ti->data); break;
        case 6: t = fn_004edeb0(size, ti->v140, ti->data); break;
        default: goto done;
        }
        fn_004dc4e0(&self->tex, 0, t);
    }
done:
    // INFERRED: constants at 0x826fd0 (double, sqrt'd at runtime) and 0x819bac (float)
    static const double kSqrtArg = 3.0;
    static const float kScale = 0.5f;
    float a = fabsf(size[0]);
    float b = fabsf(size[1]);
    float c = fabsf(size[2]);
    float m = (a > b) ? a : b;
    m = (m > c) ? m : c;
    self->radius = (float)(sqrt(kSqrtArg) * m) * kScale;
}

// INFERRED: minimal local declaration of RBX::Name; no header path was shown.
namespace RBX {
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: global at 0x96ee18 holds the pointer to the declared Name (LDraw2RobloxMap).
extern const RBX::Name* g_0096ee18;

extern "C" void fn_007efb40()
{
    g_0096ee18 = &RBX::Name::declare("LDraw2RobloxMap", -1);
}


// INFERRED: the global is a const reference to a Name, which gives the dynamic initializer
// ??__Etag_schema_version@@YAXXZ. It stores the pointer returned by declare into 0x96ee1c.
const RBX::Name& tag_schema_version = RBX::Name::declare("schema_version", -1);


// INFERRED: the global is a reference, so the initializer stores the returned pointer.
static const RBX::Name& tag_color_map = RBX::Name::declare("color_map", -1);


// INFERRED: the global is a reference to a Name; the initializer stores the address returned by declare("color", -1).
const RBX::Name& tag_color = RBX::Name::declare("color", -1);

// INFERRED: this is a boost::signals connect() wrapper that forwards to
// signal_base_impl::connect_slot(slot_any, name_any, shared_ptr<data_t>, at).
// Boost types are modelled as opaque structs because no headers were available.

struct SigConnection {          // returned through the hidden pointer (arg1)
    int pad0;
    int body;
    int count;
    char controlling;
};

struct SlotData {
    char pad[8];
    int  func;                  // +8: function being wrapped
};

struct SlotBase {               // boost::signals::detail::slot_base
    struct Data { char pad[0x1c]; } *dummy;
};

struct SlotObj {
    char* data;                 // shared_ptr<data_t>::px, checked at +0x1c
};

struct SpCountBase {
    virtual void dispose() = 0;
    virtual void destroy() = 0;
};

struct SharedPtrInt {
    int*         px;
    SpCountBase* pn;
};

struct AnyHolder {
    struct Placeholder { virtual ~Placeholder() {} } *content;
};

struct SignalImpl;

struct SignalOwner {
    SignalImpl* impl;
};

extern "C" void* __cdecl fn_006a0920(unsigned size);
extern "C" void  __fastcall fn_0042a800(void* sharedCount, int unusedEdx, int* p);
extern "C" void  __cdecl fn_0047d410(void* sp, void* a, void* b);
extern "C" void  __fastcall fn_0042b220(void* anyOut, int unusedEdx, void* func);
extern "C" void  __fastcall fn_004915b0(void* slot, int unusedEdx, void* retSharedPtr);
extern "C" void  __fastcall fn_0056a900(SignalImpl* self, int unusedEdx,
                                        SigConnection* result, void* slotAny,
                                        void* nameAny, void* dataPtr0, void* dataPtr1,
                                        int at);

extern "C" SigConnection* __fastcall fn_0042b400(SignalOwner* self, int unusedEdx,
                                                 SigConnection* result, int* group,
                                                 SlotObj* slot, int at)
{
    char* d = slot->data;
    if (d == 0 || *(int*)(d + 8) == 0) {
        result->body = 0;
        result->count = 0;
        result->controlling = 0;
        return result;
    }

    int* raw = (int*)fn_006a0920(4);
    if (raw) {
        *raw = *group;
    }

    SharedPtrInt nameSp;
    nameSp.px = raw;
    fn_0042a800(&nameSp.pn, 0, raw);
    fn_0047d410(&nameSp, raw, raw);

    AnyHolder slotAny;
    fn_0042b220(&slotAny, 0, (char*)slot + 8);

    struct { void* px; void* pn; } data;
    fn_004915b0(slot, 0, &data);

    fn_0056a900(self->impl, 0, result, &slotAny, &nameSp, data.px, data.pn, at);

    if (slotAny.content) {
        delete slotAny.content;
    }

    if (nameSp.pn) {
        nameSp.pn->dispose();
        nameSp.pn->destroy();
    }
    return result;
}
