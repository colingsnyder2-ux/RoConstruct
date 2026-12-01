#include <vector>

// INFERRED: Ogre::Vector3 is three floats (12-byte stride in the disassembly)
namespace Ogre { struct Vector3 { float x, y, z; }; }

// std::vector<Ogre::Vector3>::reserve(size_t) instance (MSVC 2008 layout: proxy at +4, first at +0xc)
extern "C" void __fastcall fn_004dd7d0(std::vector<Ogre::Vector3>* self, int unusedEdx, unsigned int n)
{
    self->reserve(n);
}

// INFERRED: the CRT header did not declare this, so declare the imported function directly.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layout of a std::map node (MSVC 2008 _Tree_nod) and of the tree itself.
struct TreeNode {
    TreeNode* left;    // +0
    TreeNode* parent;  // +4
    TreeNode* right;   // +8
    char key[0x28];    // +0xC  (value_type, key is first member)
    char color;        // +0x34
    char isnil;        // +0x35
};

// INFERRED: checked iterator = { proxy, node }
struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct TreePair {
    TreeIter first;
    int second;
};

struct TreeObj {
    void* proxy;       // +0
    int pad4;          // +4
    int comp;          // +8 (comparator, address used as 'this')
    char pad[0x0C];
    TreeNode* head;    // +0x18
    unsigned size;     // +0x1C
};

extern "C" int __fastcall fn_004dcdd0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_004dc430(void* self, int unusedEdx, int a1, int a2);
extern "C" TreePair* __fastcall fn_004dd610(void* self, int unusedEdx, TreePair* out, const void* val);
extern "C" void __fastcall fn_0066ff20(TreeIter* self, int unusedEdx);               // _Dec
extern "C" void __fastcall fn_00409f60(TreeIter* self, int unusedEdx);               // _Inc
extern "C" char __fastcall fn_005ecca0(TreeIter* self, int unusedEdx, TreeIter* o);  // operator==

static inline bool Less(TreeObj* t, const void* a, const void* b)
{
    return fn_004dc430((char*)t + 8, 0, (int)a, (int)b) & 0xFF ? true : false;
}

extern "C" TreeIter* __fastcall fn_004dd9a0(TreeObj* self, int unusedEdx, TreeIter* ret,
                                            void* wproxy, TreeNode* wnode, const void* val)
{
    if (self->size == 0) {
        fn_004dcdd0(self, 0, (int)ret, 1, (int)self->head, (int)val);
        return ret;
    }

    TreeNode* begin = self->head->left;
    if (wproxy == 0 || wproxy != self->proxy)
        _invalid_parameter_noinfo();

    if (wnode == begin) {
        // try before begin
        if (Less(self, val, &wnode->key)) {
            fn_004dcdd0(self, 0, (int)ret, 1, (int)wnode, (int)val);
            return ret;
        }
    } else {
        TreeNode* head = self->head;
        if (wproxy == 0 || wproxy != self->proxy)
            _invalid_parameter_noinfo();

        if (wnode == head) {
            // append at end
            TreeNode* rmost = self->head->right;
            if (Less(self, &rmost->key, val)) {
                fn_004dcdd0(self, 0, (int)ret, 0, (int)rmost, (int)val);
                return ret;
            }
        } else {
            if (Less(self, val, &wnode->key)) {
                TreeIter before;
                before.proxy = wproxy;
                before.node = wnode;
                fn_0066ff20(&before, 0);
                if (Less(self, &before.node->key, val)) {
                    if (before.node->right->isnil) {
                        fn_004dcdd0(self, 0, (int)ret, 0, (int)before.node, (int)val);
                        return ret;
                    } else {
                        fn_004dcdd0(self, 0, (int)ret, 1, (int)wnode, (int)val);
                        return ret;
                    }
                }
            }
            // try after
            if (Less(self, &wnode->key, val)) {
                TreeIter after;
                TreeIter endIt;
                after.proxy = wproxy;
                after.node = wnode;
                endIt.node = self->head;
                endIt.proxy = self->proxy;
                fn_00409f60(&after, 0);
                if ((fn_005ecca0(&after, 0, &endIt) & 0xFF) ||
                    Less(self, val, &after.node->key)) {
                    if (wnode->right->isnil) {
                        fn_004dcdd0(self, 0, (int)ret, 0, (int)wnode, (int)val);
                        return ret;
                    } else {
                        fn_004dcdd0(self, 0, (int)ret, 1, (int)after.node, (int)val);
                        return ret;
                    }
                }
            }
        }
    }

    // fall back to plain insert(val).first
    TreePair tmp;
    TreePair* p = fn_004dd610(self, 0, &tmp, val);
    ret->proxy = p->first.proxy;
    ret->node = p->first.node;
    return ret;
}

// INFERRED: std::vector<Ogre::Vector3>::insert(iterator, const Vector3&) with checked iterators.
// Layout inferred from disassembly: [0]=proxy/container, [0xc]=_Myfirst, [0x10]=_Mylast.
struct Vec3 { float x, y, z; };

struct CheckedIter {
    void* container;
    Vec3* ptr;
};

struct Vec3Vector {
    void* proxy;
    int pad[2];
    Vec3* first;
    Vec3* last;
};

extern "C" void __fastcall fn_004ddbc0(Vec3Vector* self, int unusedEdx, void* a1, Vec3* a2, int count, const Vec3* val);

extern "C" CheckedIter* __fastcall fn_004de100(Vec3Vector* self, int unusedEdx,
                                               CheckedIter* ret, void* where0,
                                               Vec3* where1, const Vec3* val)
{
    int off;
    if (((self->last - self->first)) == 0)
        off = 0;
    else
        off = (int)(where1 - self->first);
    fn_004ddbc0(self, 0, where0, where1, 1, val);
    Vec3* p = self->first + off;
    ret->container = self->proxy;
    ret->ptr = p;
    return ret;
}

struct Local_00407ef0_Manager {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void release() = 0;
};

struct Local_00407ef0_Interface {
    virtual void __stdcall slot0() = 0;
    virtual void __stdcall slot1() = 0;
    virtual unsigned long __stdcall release() = 0;
};

void __cdecl operator delete(void*);

// INFERRED: layout from the disassembly; vtable addresses stored as raw dwords
struct Local_00407ef0 {
    unsigned long table0;
    unsigned long table4;
    unsigned long field8;
    unsigned long table12;
    Local_00407ef0_Interface* field16;
    unsigned long table20;
    unsigned long field24;
};

// INFERRED: global at 0x0096C268 is a pointer to a manager object
extern Local_00407ef0_Manager* g_0096C268;

extern "C" Local_00407ef0* __fastcall fn_00407ef0(Local_00407ef0* self, int unusedEdx, unsigned int flags)
{
    self->table0 = 0x0080B58C;
    self->table4 = 0x0080B574;
    self->table12 = 0x0080B558;
    self->table20 = 0x0080B50C;
    self->field24 = 0xC0000001;

    g_0096C268->release();

    if (self->field16)
        self->field16->release();

    if (flags & 1)
        operator delete(self);

    return self;
}

struct _GUID;

namespace ATL {
class CComTypeInfoHolder {
public:
    long GetIDsOfNames(const _GUID& riid, wchar_t** rgszNames, unsigned int cNames,
                       unsigned long lcid, long* rgdispid);
};
}

// INFERRED: unknown global CComTypeInfoHolder instance at 0x00928bd8
extern "C" ATL::CComTypeInfoHolder g_00928bd8;

// INFERRED: first argument is unused; the remaining five are forwarded to
// the static CComTypeInfoHolder instance.
extern "C" long __stdcall fn_00408150(void* unused,
                                      const _GUID* riid,
                                      wchar_t** rgszNames,
                                      unsigned int cNames,
                                      unsigned long lcid,
                                      long* rgdispid)
{
    return g_00928bd8.GetIDsOfNames(*riid, rgszNames, cNames, lcid, rgdispid);
}

// INFERRED: layout and vtable constants taken from the server-verified analog; real class unknown.
struct Local_0040f280_Iface
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
};

struct Local_0040f280
{
    unsigned int table0;
    unsigned int table4;
    volatile unsigned int table8;
    unsigned int valueC;
    unsigned int value10;
    unsigned int table14;
    unsigned int value18;
    volatile unsigned short value1C;
};

extern "C" Local_0040f280_Iface* g_0096c268;

extern "C" Local_0040f280* __fastcall fn_0040f280(Local_0040f280* self, int unusedEdx, int arg)
{
    self->value18 = 0;
    self->value10 = 0;
    self->valueC = 0;
    self->table8 = 0x80D388;
    self->value1C = 0;
    self->table0 = 0x80D638;
    self->table4 = 0x80D620;
    self->table8 = 0x80D5FC;
    self->table14 = 0x80D5D4;
    g_0096c268->slot1();
    return self;
}

extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

// INFERRED: local stand-ins; layout from the disassembly and the server 100% analog.
struct S;

struct Ref {
    virtual void reserved();
    virtual void dispose();
    virtual void destroy();

    volatile long strong;
    volatile long weak;

    void release()
    {
        if (_InterlockedDecrement(&strong) == 0) {
            dispose();
            if (_InterlockedDecrement(&weak) == 0)
                destroy();
        }
    }
};

struct RefSlot {
    Ref* value;
    RefSlot& operator=(const RefSlot&); // shared_count::operator=
};

struct Pair {
    Ref* value;
    RefSlot owner;
    ~Pair()
    {
        if (owner.value)
            owner.value->release();
    }
};

struct Entry {
    Ref* value;
    RefSlot owner;
};

struct S {
    char padding[0x19c];
    Entry* first;
    Entry* last;

    Ref* existing(); // fn_0045dce0 (thiscall)
};

// C++ linkage on purpose: extern "C" callees are nothrow under /EHsc and the
// original has an EH frame (state 0 while the shared_ptr temp lives).
Pair __cdecl create_ff();                  // Creatable<Instance>::create<ForceField>
void __cdecl setParent(Ref*, S*);          // placeholder, replaced below
namespace boost {
void call_once(void (*)(), long&);
}
extern "C" void fn_0045b820(void);
extern "C" long g_0096de94;
void* __cdecl slot_index_fn();             // fn_0045b2b0
extern "C" void (__cdecl* invalid_parameter_noinfo)();

struct RefAttach : Ref {
    void attach(S*); // Instance::setParent (thiscall)
};

extern "C" Ref* __fastcall fn_0045de20(S* self, int unusedEdx)
{
    Ref* result = self->existing();
    if (!result) {
        Pair p = create_ff();
        result = p.value;
        boost::call_once(fn_0045b820, g_0096de94);
        unsigned index = (unsigned)slot_index_fn();
        if (index >= (unsigned)(self->last - self->first))
            invalid_parameter_noinfo();
        Entry& entry = self->first[index];
        entry.value = p.value;
        entry.owner = p.owner;
        ((RefAttach*)result)->attach(self);
    }
    return result;
}

#include <math.h>

namespace G3D { class CoordinateFrame; }
namespace RBX {
class Math {
public:
    static void getHeadingElevation(const G3D::CoordinateFrame& cf, float& heading, float& elevation);
};
}

// INFERRED: layout from offsets only; object type unknown.
struct CamLike {
    char pad0[0x174];
    char frame[0x24];   // CoordinateFrame at +0x174
    float pos[3];       // +0x198
    char pad1[0x1c8 - 0x1a4];
    float focus[3];     // +0x1c8
};

extern "C" void __fastcall fn_005cc0c0(CamLike* self, int unusedEdx, float* heading, float* elevation, float* outDistance)
{
    RBX::Math::getHeadingElevation(*(const G3D::CoordinateFrame*)self->frame, *heading, *elevation);
    float dx = self->pos[0] - self->focus[0];
    float dy = self->pos[1] - self->focus[1];
    float dz = self->pos[2] - self->focus[2];
    *outDistance = (float)sqrt((double)(dx * dx + dy * dy + dz * dz));
}

extern "C" char g_0083a5d8[];   // INFERRED: unnamed global at 0x0083a5d8 in the original
extern "C" char g_0083a5e8[];   // INFERRED: unnamed global at 0x0083a5e8 in the original
extern "C" char g_0083a5f8[];   // INFERRED: unnamed global at 0x0083a5f8 in the original
extern "C" char g_0083a608[];   // INFERRED: unnamed global at 0x0083a608 in the original
extern "C" char g_0083a618[];   // INFERRED: unnamed global at 0x0083a618 in the original
extern "C" char g_0083a628[];   // INFERRED: unnamed global at 0x0083a628 in the original
extern "C" char g_0083a638[];   // INFERRED: unnamed global at 0x0083a638 in the original
extern "C" char g_0083a640[];   // INFERRED: unnamed global at 0x0083a640 in the original
extern "C" char g_0083a648[];   // INFERRED: unnamed global at 0x0083a648 in the original
extern "C" char g_0083a654[];   // INFERRED: unnamed global at 0x0083a654 in the original
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

struct Local_005cdbf0_Control {
    virtual void unused();
    virtual void dispose();
    virtual void destroy();
    volatile long strong;
    volatile long weak;
};

struct Local_005cdbf0_Shared {
    void* object;
    Local_005cdbf0_Control* volatile control;
    __forceinline ~Local_005cdbf0_Shared()
    {
        Local_005cdbf0_Control* p = control;
        if (p) {
            if (_InterlockedDecrement(&p->strong) == 0) {
                p->dispose();
                if (_InterlockedDecrement(&p->weak) == 0)
                    p->destroy();
            }
        }
    }
};

struct Local_005cdbf0_Member {
    char pad[0xac];
    void Destroy();   // INFERRED: thiscall helper corresponding to fn_005107a0
};

struct Local_005cdbf0_Base {
    volatile unsigned long table0;
    char pad04[0x0c];
    volatile unsigned long table10;
    volatile unsigned long table14;
    char pad18[8];
    volatile unsigned long table20;
    volatile unsigned long table24;
    char pad28[0x1c];
    volatile unsigned long table44;
    char pad48[0x1c];
    volatile unsigned long table64;
    char pad68[0x1c];
    volatile unsigned long table84;
    char pad88[0x1c];
    volatile unsigned long tableA4;
    char padA8[0x1c];
    volatile unsigned long tableC4;
    char padC8[0x68];
    int Destroy();   // INFERRED: thiscall helper corresponding to fn_005cc120
};

struct Local_005cdbf0 {
    Local_005cdbf0_Base base;
    Local_005cdbf0_Member member;
    Local_005cdbf0_Shared shared;
};

__forceinline void Local_005cdbf0_body(Local_005cdbf0* self)
{
    self->base.table0 = (unsigned long)&g_0083a654;
    self->base.table10 = (unsigned long)&g_0083a648;
    self->base.table14 = (unsigned long)&g_0083a640;
    self->base.table20 = (unsigned long)&g_0083a638;
    self->base.table24 = (unsigned long)&g_0083a628;
    self->base.table44 = (unsigned long)&g_0083a618;
    self->base.table64 = (unsigned long)&g_0083a608;
    self->base.table84 = (unsigned long)&g_0083a5f8;
    self->base.tableA4 = (unsigned long)&g_0083a5e8;
    self->base.tableC4 = (unsigned long)&g_0083a5d8;
    Local_005cdbf0_Control* p = self->shared.control;
    if (p) {
        if (_InterlockedDecrement(&p->strong) == 0) {
            p->dispose();
            if (_InterlockedDecrement(&p->weak) == 0)
                p->destroy();
        }
    }
    self->member.Destroy();
    volatile int sink = self->base.Destroy();
    (void)sink;
}

extern "C" void __fastcall fn_005cdbf0(Local_005cdbf0* self, int unusedEdx)
{
    Local_005cdbf0_body(self);
}

// INFERRED: minimal stand-ins; real headers not available.
#include <new>

namespace RBX {
struct TextureId {};
namespace Reflection {
    struct DescriptorBase {
        virtual ~DescriptorBase() {}
        virtual void f1() {}
    };
    struct StringHolder : DescriptorBase {
        char pad[0x14];
        void* buffer; // INFERRED: offset 0x18
        StringHolder() : buffer(0) {}
        virtual ~StringHolder() {
            if (buffer)
                operator delete(buffer);
        }
    };
    template<class T, int N>
    struct BoundProp : StringHolder {
        BoundProp() {}
        virtual ~BoundProp() {}
    };
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
