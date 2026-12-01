// INFERRED: std::map/set-style tree erase(first, last) with checked iterators {container, node}.
struct TreeIter {
    void* cont;
    int* node;
};

struct TreeSelf {
    void* proxy;
    char pad[0x14]; // INFERRED: unused here
    int* head;
    int size;
};

extern "C" int __fastcall fn_0068fff0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0068d3e0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00691f90(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" TreeIter* __fastcall fn_006939b0(TreeSelf* self, int unusedEdx, TreeIter* out,
                                            TreeIter first, TreeIter last)
{
    if ((int)first.node == self->head[0] && (int)last.node == (int)self->head) {
        fn_0068fff0(self, 0, self->head[1]);
        self->head[1] = (int)self->head;
        self->size = 0;
        self->head[0] = (int)self->head;
        self->head[2] = (int)self->head;
        out->cont = self->proxy;
        out->node = (int*)self->head[0];
        return out;
    }
    while (first.node != last.node) {
        int* cur = first.node;
        void* c = first.cont;
        fn_0068d3e0(&first, 0);
        TreeIter tmp;
        fn_00691f90(self, 0, (int)&tmp, (int)c, (int)cur);
    }
    out->cont = self->proxy;
    out->node = first.node;
    return out;
}

// INFERRED: std::map/set hinted insert with checked-iterator asserts; layout from disassembly only. Not compiled or diffed.
extern "C" int __fastcall fn_006922f0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_0068d2c0(void* self, int unusedEdx);
extern "C" int __fastcall fn_0068d210(void* self, int unusedEdx);
extern "C" int* __fastcall fn_00693dc0(void* self, int unusedEdx, int a1, int a2);
extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct Node { char pad[8]; Node* next; unsigned key; };
struct Head { char pad[8]; Node* first; unsigned key; };

struct Tree {
    void* proxy;        // 0x00
    char pad[0x14];
    Head* head;         // 0x18
    unsigned size;      // 0x1c
};

struct Iter { void* proxy; Node* node; Node* extra; Head* head; };

extern "C" int* __fastcall fn_006976f0(Tree* self, int unusedEdx, int* ret, void* proxy, Node* node, unsigned* key)
{
    if (self->size == 0) {
        fn_006922f0(self, 0, (int)ret, 1, (int)self->head, (int)key);
        return ret;
    }
    Head* head = self->head;
    if (proxy == 0 || proxy != self->proxy)
        _invalid_parameter_noinfo();
    if ((void*)node == (void*)head->first) {
        if (*key < ((unsigned*)node)[3]) {
            fn_006922f0(self, 0, (int)ret, 1, (int)node, (int)key);
            return ret;
        }
    } else {
        if (proxy == 0 || proxy != self->proxy)
            _invalid_parameter_noinfo();
        if ((void*)node == (void*)self->head) {
            Node* n = *(Node**)((char*)self->head + 8);
            if (((unsigned*)n)[3] < *key) {
                fn_006922f0(self, 0, (int)ret, 0, (int)n, (int)key);
                return ret;
            }
        } else if (((unsigned*)node)[3] > *key) {
            Iter it = { proxy, 0, node, 0 };
            fn_0068d2c0(&it, 0);
            Node* p = it.extra;
            if (((unsigned*)p)[3] < *key) {
                bool isNil = *((char*)p->next + 0x39) != 0;
                fn_006922f0(self, 0, (int)ret, isNil ? 0 : 1, (int)p, (int)key);
                return ret;
            }
        } else if (((unsigned*)node)[3] < *key) {
            Iter it = { proxy, 0, node, self->head };
            fn_0068d210(&it, 0);
            bool isNil = *((char*)node->next + 0x39) != 0;
            fn_006922f0(self, 0, (int)ret, isNil ? 0 : 1, (int)node, (int)key);
            return ret;
        }
    }
    int* r = fn_00693dc0(self, 0, (int)ret, (int)key);
    ret[0] = r[0];
    ret[1] = r[1];
    return ret;
}

// INFERRED: no class headers were available, so this uses raw offsets on an opaque object.
// INFERRED: the callee names and signatures below follow the fn_<addr> convention.
// INFERRED: the SEH unwind table is left to /EHsc and not reproduced by hand.
#include <new>

struct RbxSceneManager;

extern "C" void __fastcall fn_00698890(RbxSceneManager* self, int unusedEdx); // clearScene
extern "C" void __fastcall fn_006987c0(RbxSceneManager* self, int unusedEdx); // destroyAllCameras
extern "C" void __fastcall fn_0046b070(void* self, int unusedEdx);            // inner map dtor
extern "C" void __fastcall fn_0068d1a0(void* iter, int unusedEdx);            // const_iterator::_Inc
extern "C" void __fastcall fn_00693970(void* tree, int unusedEdx, void* node); // _Tree::_Erase

// INFERRED: imported destructors (std::string dtor and Ogre::SceneManager dtor).
extern "C" __declspec(dllimport) void __fastcall fn_imp_string_dtor(void* self, int unusedEdx);
extern "C" __declspec(dllimport) void __fastcall fn_imp_SceneManager_dtor(void* self, int unusedEdx);
// INFERRED: imported vtable symbol of Ogre::QueuedRenderableVisitor (address is stored).
extern "C" __declspec(dllimport) char rgmain_vtbl_QueuedRenderableVisitor[];

// INFERRED: unknown vtables of local classes (RbxSceneManager, shared-ptr holder, visitor base).
extern "C" char g_0084ed34[];
extern "C" char g_0084ec3c[];
extern "C" char g_0084e9a4[];

typedef void (__fastcall *VFn1)(void* self, int unusedEdx, int arg);
typedef void (__fastcall *VFn0)(void* self, int unusedEdx);

extern "C" void __fastcall fn_0069e220(RbxSceneManager* self, int unusedEdx)
{
    char* base = reinterpret_cast<char*>(self);
    *reinterpret_cast<void**>(base) = g_0084ed34;

    fn_00698890(self, 0);
    fn_006987c0(self, 0);

    // Destroy the map values stored in each node of the tree at +0x4268.
    char* tree = base + 0x4268;
    void* it = **reinterpret_cast<void***>(base + 0x4280);
    for (;;)
    {
        void* head = *reinterpret_cast<void**>(tree + 0x18);
        if (it == head)
            break;
        void* val = *reinterpret_cast<void**>(reinterpret_cast<char*>(it) + 0x28);
        if (val)
        {
            fn_0046b070(val, 0);
            ::operator delete(val);
        }
        fn_0068d1a0(&it, 0);
    }

    // Tree clear
    void** head = *reinterpret_cast<void***>(tree + 0x18);
    fn_00693970(tree, 0, head[1]);
    head = *reinterpret_cast<void***>(tree + 0x18);
    head[1] = head;
    head = *reinterpret_cast<void***>(tree + 0x18);
    *reinterpret_cast<int*>(tree + 0x1c) = 0;
    head[0] = head;
    head = *reinterpret_cast<void***>(tree + 0x18);
    head[2] = head;

    // Owned object with virtual deleting destructor in slot 0.
    void* obj = *reinterpret_cast<void**>(base + 0x8be8);
    if (obj)
    {
        void** vt = *reinterpret_cast<void***>(obj);
        reinterpret_cast<VFn1>(vt[0])(obj, 0, 1);
    }

    // Embedded QueuedRenderableVisitor.
    *reinterpret_cast<void**>(base + 0x8bf0) = g_0084e9a4;
    *reinterpret_cast<void**>(base + 0x8bf0) = rgmain_vtbl_QueuedRenderableVisitor;

    // Ref-counted shared pointer member.
    void* sp = base + 0x8bd8;
    int* rc = *reinterpret_cast<int**>(base + 0x8be0);
    *reinterpret_cast<void**>(sp) = g_0084ec3c;
    if (rc)
    {
        --*rc;
        if (*rc == 0)
        {
            void** vt = *reinterpret_cast<void***>(sp);
            reinterpret_cast<VFn0>(vt[1])(sp, 0);
        }
    }

    fn_imp_string_dtor(base + 0x8bbc, 0);
    fn_imp_SceneManager_dtor(self, 0);
}

// INFERRED: constructor of std::string imported via IAT slot, called thiscall
typedef void (__thiscall *StrCtor)(void*, const char*);
extern StrCtor g_basic_string_ctor_802458;

// INFERRED: atexit thunk for the global string
extern "C" void fn_008014a0(void);
extern "C" int fn_006a17af(void (*)(void));

// INFERRED: global std::string storage at 0x97daf0, literal at 0x84d750
extern char g_0097daf0[];
extern const char g_0084d750[];

extern "C" void fn_007f9050(void)
{
    g_basic_string_ctor_802458(g_0097daf0, g_0084d750);
    fn_006a17af(fn_008014a0);
}

namespace Ogre {
class __declspec(dllimport) Viewport {
public:
    bool getShadowsEnabled() const;
};
}

// INFERRED: the argument is a struct pointer with a 16-bit count at offset 4.
struct fn_0068bf80_Arg {
    int unk0;
    unsigned short count;
};

// INFERRED: the class is unknown, so its fields are accessed by raw byte offset.
struct fn_0068bf80_Self;

typedef bool (__thiscall *fn_0068bf80_VFn)(void*);

extern "C" bool __fastcall fn_0068bf80(fn_0068bf80_Self* self, int unusedEdx, const fn_0068bf80_Arg* arg)
{
    char* base = reinterpret_cast<char*>(self);

    if (*(base + 0x8b82) == 0) {
        Ogre::Viewport* vp = *reinterpret_cast<Ogre::Viewport**>(base + 0xbc);
        if (vp->getShadowsEnabled()) {
            void** vtbl = *reinterpret_cast<void***>(base);
            fn_0068bf80_VFn fn = reinterpret_cast<fn_0068bf80_VFn>(vtbl[0x2f0 / 4]);
            int mode;
            bool hit = false;
            if (fn(self)) {
                mode = *reinterpret_cast<int*>(base + 0x8a54);
                if (mode == 2)
                    hit = true;
            }
            if (!hit) {
                mode = *reinterpret_cast<int*>(base + 0x8a54);
                if (mode == 1 || *(base + 0x8b81) != 0)
                    hit = true;
            }
            if (hit) {
                if (arg->count > 0)
                    return false;
            }
        }
    }
    return true;
}
