// INFERRED: std::vector<Ogre::Vector3>::_Ufill(_Ptr, _Count, _Val); arg order from the push sequence.
struct Vector3 { float x, y, z; };

extern "C" void fn_004dca70(Vector3* first, unsigned count, const Vector3* val,
                            void* alloc, const Vector3* valTypePtr, char scalarTag);

extern "C" Vector3* __fastcall fn_004dcd90(char* self, int unusedEdx, Vector3* first,
                                           unsigned count, const Vector3* val)
{
    fn_004dca70(first, count, val, self + 8, val, 0);
    return first + count;
}

namespace Ogre {
struct Vector3 {
    float x, y, z;
};
}

// INFERRED: empty tag struct passed by value (std::_Scalar_ptr_iterator_tag style)
struct UninitCopyTag {};

// INFERRED: std::_Uninit_copy<const Vector3*, Vector3*, allocator<Vector3>> argument layout from the push sequence
extern "C" Ogre::Vector3* __cdecl fn_004dc670(const Ogre::Vector3* first,
                                              const Ogre::Vector3* last,
                                              Ogre::Vector3* dest,
                                              void* alloc,
                                              Ogre::Vector3* dest2,
                                              UninitCopyTag tag);

// INFERRED: object is a vector-like container with its allocator at offset 8
extern "C" Ogre::Vector3* __fastcall fn_004dd7a0(void* self, int unusedEdx,
                                                 const Ogre::Vector3* first,
                                                 const Ogre::Vector3* last,
                                                 Ogre::Vector3* dest)
{
    UninitCopyTag tag;
    return fn_004dc670(first, last, dest, (char*)self + 8, dest, tag);
}

#include <vector>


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

// Declaration-only view of the real class (this unit has stand-in Ogre/G3D types, so Instance.h cannot be included here).
namespace RBX { class Instance { public: void setParent(Instance* newParent); }; }
// 0055a8f0 is the real RBX::Instance::setParent(Instance*) (identity registry); Ref is the ForceField's shared_ptr control
// block view and S the parent Instance (INFERRED: both reached by cast, no header relates these stand-ins to Instance).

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
        reinterpret_cast<RBX::Instance*>(result)->setParent(reinterpret_cast<RBX::Instance*>(self));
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
