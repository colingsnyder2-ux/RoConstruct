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

extern "C" char g_00810618[];

// INFERRED: the mangled target name (?attach@EventHandler@@QAEPAU1@UTriple@@I@Z) names a struct EventHandler
// and a struct Triple, and the real EventHandler header has no attach() member. So both types are declared
// locally, mirroring the verified analog, to produce the exact __thiscall member symbol.
struct Triple {
    unsigned int a, b, c;
};

// 0060a2f0: RBX::StringConverter<G3D::CoordinateFrame>::convertToValue
// INFERRED: takes one stack pointer argument and returns bool.
extern "C" bool __cdecl fn_0060a2f0(Triple* value);

struct EventHandler {
    void* state;
    unsigned int reserved;
    Triple payload;

    EventHandler* attach(Triple value, unsigned int unused);
};

EventHandler* EventHandler::attach(Triple value, unsigned int unused)
{
    Triple local = value;
    state = 0;

    if (!fn_0060a2f0(&local)) {
        Triple* destination = &payload;
        if (destination)
            *destination = local;
        state = reinterpret_cast<void*>(g_00810618);
        return this;
    }

    state = 0;
    return this;
}

struct Flag
{
    bool value;
};

// INFERRED: unknown global whose address is stored into *destination (vtable/type-info like object).
extern "C" char g_0092e9b8[];

// INFERRED: the call site pushes four stack args and the caller cleans up
// (add esp, 0x10 with no ecx setup), so this is declared __cdecl even though
// the suggested declaration says __thiscall/__fastcall.
extern "C" int __cdecl fn_0042b550(const void* source, void* destination, int operation, Flag flag);

// INFERRED: the target is a functor-manager style routine (source, destination, operation).
extern "C" void __cdecl fn_0042b870(const void* source, void* destination, int operation)
{
    if (operation != 3)
    {
        Flag flag = { false };
        fn_0042b550(source, destination, operation, flag);
    }
    else
    {
        *static_cast<const void**>(destination) = g_0092e9b8;
    }
}

#include <new>

extern "C" int __fastcall fn_0048dc30(void* self, int unusedEdx, int a1);

struct Local_0048dca0 {
    char pad[0x28];
    // INFERRED: holder copy-ctor, 0x28-byte object; 0x6a0920 is the global operator new
    __forceinline Local_0048dca0(const void* held) { fn_0048dc30(this, 0, (int)held); }
};

// boost::any::holder<boost::function<void(shared_ptr<Instance>)>>::clone
extern "C" Local_0048dca0* __fastcall fn_0048dca0(char* self, int unusedEdx)
{
    return new Local_0048dca0(self + 8);
}

namespace G3D {
// INFERRED: minimal Vector2 layout (x, y floats) from the [eax]/[eax+4] accesses
class Vector2 {
public:
    float x, y;
    static const Vector2& zero();
};
}

extern "C" void fn_004692f0(const G3D::Vector2* a, G3D::Vector2* b, G3D::Vector2* c)
{
    // INFERRED: arg roles from stack slots esp+4, esp+8, esp+0xc
    const G3D::Vector2& z = G3D::Vector2::zero();
    b->x = z.x;
    b->y = z.y;
    c->x = a->x + c->x;
    c->y = a->y + c->y;
}

// INFERRED: the 256-dword table at 0x96dff0 is followed directly by the
// init flag at 0x96e3f0, so a struct is used to keep that layout.
static struct KeyMapData {
    int table[256];
    unsigned char inited;
} g_keyMap;

// INFERRED: the target takes one int key, builds the lazily initialised
// key-code translation table on first call, and returns table[key].
extern "C" int fn_00469360(int key)
{
    if (!g_keyMap.inited) {
        int* t = g_keyMap.table;
        for (int i = 0; i < 256; ++i)
            t[i] = 0;
        t[1] = 0x1b;
        t[2] = 0x31; t[3] = 0x32; t[4] = 0x33; t[5] = 0x34; t[6] = 0x35;
        t[7] = 0x36; t[8] = 0x37; t[9] = 0x38; t[10] = 0x39; t[11] = 0x30;
        t[12] = 0x2d; t[13] = 0x3d; t[14] = 8; t[15] = 9;
        t[16] = 0x71; t[17] = 0x77; t[18] = 0x65; t[19] = 0x72; t[20] = 0x74;
        t[21] = 0x79; t[22] = 0x75; t[23] = 0x69; t[24] = 0x6f; t[25] = 0x70;
        t[26] = 0x5b; t[27] = 0x5d; t[28] = 0xd; t[29] = 0x132;
        t[30] = 0x61; t[31] = 0x73; t[32] = 0x64; t[33] = 0x66; t[34] = 0x67;
        t[35] = 0x68; t[36] = 0x6a; t[37] = 0x6b; t[38] = 0x6c; t[39] = 0x3b;
        t[40] = 0x27; t[41] = 0x60; t[42] = 0x130;
        t[43] = 0x5c;
        t[86] = 0x5c;
        t[44] = 0x7a; t[45] = 0x78; t[46] = 0x63; t[47] = 0x76; t[48] = 0x62;
        t[49] = 0x6e; t[50] = 0x6d; t[51] = 0x2c; t[52] = 0x2e; t[53] = 0x2f;
        t[54] = 0x12f; t[55] = 0x10c; t[56] = 0x134; t[57] = 0x20; t[58] = 0x12d;
        t[59] = 0x11a; t[60] = 0x11b; t[61] = 0x11c; t[62] = 0x11d; t[63] = 0x11e;
        t[64] = 0x11f; t[65] = 0x120; t[66] = 0x121; t[67] = 0x122; t[68] = 0x123;
        t[69] = 0x12c; t[70] = 0x12e; t[71] = 0x107; t[72] = 0x108; t[73] = 0x109;
        t[74] = 0x10d; t[75] = 0x104; t[76] = 0x105; t[77] = 0x106; t[78] = 0x10e;
        t[79] = 0x101; t[80] = 0x102; t[81] = 0x103; t[82] = 0x100; t[83] = 0x10a;
        t[87] = 0x124; t[88] = 0x125;
        t[100] = 0x126; t[101] = 0x127; t[102] = 0x128;
        t[141] = 0x110;
        t[156] = 0x10f; t[157] = 0x131;
        t[181] = 0x10b;
        t[183] = 0x13d; t[184] = 0x133;
        t[197] = 0x13;
        t[199] = 0x116; t[200] = 0x111; t[201] = 0x118;
        t[203] = 0x114;
        t[205] = 0x113;
        t[207] = 0x117; t[208] = 0x112; t[209] = 0x119; t[210] = 0x115;
        t[211] = 0x7f;
        t[219] = 0x136; t[220] = 0x135; t[221] = 0x13f;
        int result = t[key];
        g_keyMap.inited = 1;
        return result;
    }
    return g_keyMap.table[key];
}

// INFERRED: arg type unknown; raw byte offsets used, flag bits all test 0x80.
extern "C" unsigned int fn_00469f50(const unsigned char* p)
{
    unsigned int r = 0;
    if (p[0x2a] & 0x80) r = 1;
    if (p[0x36] & 0x80) r |= 2;
    if (p[0x1d] & 0x80) r |= 0x40;
    if (p[0x9d] & 0x80) r |= 0x80;
    unsigned char m = p[0x38] & 0x80;
    if (m) r |= 0x100;
    if (m) r |= 0x200;
    return r;
}
