// 00448950: explicit instantiation of the class the body at 00448950 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "CRenderSettings.h"

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::ShadowMode>;
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::ShadowMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::ShadowMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::ShadowMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::ShadowMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::ShadowMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::ShadowMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::ShadowMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::ShadowMode const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 00448a30: explicit instantiation of the class the body at 00448a30 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AntialiasingMode>;
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::AntialiasingMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::AntialiasingMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::AntialiasingMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::AntialiasingMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::AntialiasingMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::AntialiasingMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::AntialiasingMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::AntialiasingMode const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 00448b40: explicit instantiation of the class the body at 00448b40 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AASamples>;
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*, CRenderSettings::AASamples (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::AASamples), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*, CRenderSettings::AASamples (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::AASamples const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*, CRenderSettings::AASamples (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::AASamples), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*, CRenderSettings::AASamples (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::AASamples const&), RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::restore (+ inlined link).
struct Local_004c9930_Node;

struct Local_004c9930_ParentRef {
    unsigned int* r;
    operator Local_004c9930_Node*() const {
        return (Local_004c9930_Node*)(*r & ~1u);
    }
    Local_004c9930_ParentRef& operator=(Local_004c9930_Node* p) {
        *r = (unsigned int)p | (*r & 1u);
        return *this;
    }
};

struct Local_004c9930_Node {
    unsigned int parentcolor_;
    Local_004c9930_Node* left_;
    Local_004c9930_Node* right_;

    Local_004c9930_ParentRef parent() { Local_004c9930_ParentRef p; p.r = &parentcolor_; return p; }
    Local_004c9930_Node*& left() { return left_; }
    Local_004c9930_Node*& right() { return right_; }
};

extern "C" void fn_004c6710(Local_004c9930_Node*& x);
extern "C" void fn_004c6870(Local_004c9930_Node* x, Local_004c9930_ParentRef root);

static inline void link_node(Local_004c9930_Node* x, bool to_right, Local_004c9930_Node* position, Local_004c9930_Node* header)
{
    if (!to_right) {
        position->left() = x;
        if (position == header) {
            header->parent() = x;
            header->right() = x;
        } else if (position == header->left()) {
            header->left() = x;
        }
    } else {
        position->right() = x;
        if (position == header->right()) {
            header->right() = x;
        }
    }
    x->parent() = position;
    x->left() = 0;
    x->right() = 0;
    fn_004c6870(x, header->parent());
}

extern "C" void fn_004c9930(Local_004c9930_Node* x, Local_004c9930_Node* position, Local_004c9930_Node* header)
{
    if (position->left() == 0 || position->left() == header) {
        link_node(x, false, position, header);
    } else {
        fn_004c6710(position);
        link_node(x, true, position, header);
    }
}

// INFERRED: no class headers were provided, so every layout and callee below is reconstructed
// from the disassembly. Exception-unwind state (the fs:[0] frame) is not reproduced.
// INFERRED: the five 0x18-byte members at +0x70..+0xd0 are modelled as a head-node container.

struct HeadNode { void* owner; };

struct NodeContainer {
    HeadNode* head;   // +0x00
    int       pad[2]; // +0x04, +0x08 left untouched
    int       a;      // +0x0c
    int       b;      // +0x10
    int       c;      // +0x14
};

struct FormFactorEnumDesc {
    const void*   vtable;      // +0x00
    char          base[0x2c];  // EnumDescriptor base data up to +0x30
    char          mapA[0x20];  // +0x30
    char          mapB[0x20];  // +0x50
    NodeContainer c0;          // +0x70
    NodeContainer c1;          // +0x88
    NodeContainer c2;          // +0xa0
    NodeContainer c3;          // +0xb8
    NodeContainer c4;          // +0xd0
};

extern "C" int g_0094ab60;     // type_info for the enum type
extern "C" char g_00832db8[];  // INFERRED: vtable of the FormFactor enum descriptor
extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* ti);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);
extern "C" const void* fn_00553f90(const char* name, int n);
extern "C" int* __fastcall fn_005644a0(void* self, int unusedEdx, const void** key);

static inline void initContainer(NodeContainer* c)
{
    HeadNode* n = (HeadNode*)fn_006a0920(4);
    if (n)
        n->owner = c;
    else
        n = 0;
    c->head = n;
    c->a = 0;
    c->b = 0;
    c->c = 0;
}

extern "C" FormFactorEnumDesc* __fastcall fn_0059c4a0(FormFactorEnumDesc* self, int unusedEdx)
{
    char t1, t2;
    fn_0056c590(self, 0, "FormFactor", &g_0094ab60);
    self->vtable = g_00832db8;
    fn_00446110(self->mapA, 0, &t2, &t1);
    fn_00446110(self->mapB, 0, &t2, &t1);
    initContainer(&self->c0);
    initContainer(&self->c1);
    initContainer(&self->c2);
    initContainer(&self->c3);
    initContainer(&self->c4);
    fn_0064d530(self, 0, 0, "Symmetric");
    fn_0064d530(self, 0, 1, "Brick");
    fn_0064d530(self, 0, 2, "Plate");
    const void* key = fn_00553f90("Block", -1);
    *fn_005644a0(self->mapB, 0, &key) = 1;
    return self;
}

extern "C" char g_0059c490[];   // INFERRED: unnamed global at 0x0059c490 in the original
extern "C" char g_00832f74[];   // INFERRED: unnamed global at 0x00832f74 in the original
extern "C" char g_0097648c[];   // INFERRED: unnamed global at 0x0097648c in the original
#include <new>

typedef unsigned Word;

struct Triple
{
    Word a, b, c;
};

// boost::call_once(void(*)(), long&)
extern "C" void __cdecl fn_00557330(void*, void*);
// INFERRED: these two return descriptors (0059c430 first, 0059c7f0 second)
extern "C" Word __cdecl fn_0059c430();
extern "C" Word __cdecl fn_0059c7f0();
// operator delete
extern "C" void __cdecl fn_006a067a(void*);

struct Owner
{
    void* p;

    Owner(Owner&);
    ~Owner();
};

__forceinline Owner::Owner(Owner& other)
{
    void* value = other.p;
    other.p = 0;
    p = value;
}

__forceinline Owner::~Owner()
{
    if (p)
        fn_006a067a(p);
}

// INFERRED: struct return via hidden pointer, caller-cleaned stack args
extern "C" Owner __cdecl fn_0059a5e0(Triple, Triple);

struct Base
{
    Word table;
    Word data[5];
    Word descriptor;

    Base(Word, Word, Word);
    // INFERRED: real thiscall member (0056c650, PropertyDescriptor ctor)
    void initialize(Word, Word, Word, Word, Word);
    ~Base();
};

__forceinline Base::Base(Word name, Word attributes, Word flags)
{
    fn_00557330(reinterpret_cast<void*>(((int)&g_0059c490)),
                reinterpret_cast<void*>(((int)&g_0097648c)));
    Word classDescriptor = fn_0059c430();
    Word typeDescriptor = fn_0059c7f0();
    initialize(typeDescriptor, classDescriptor, name, attributes, flags);
    descriptor = classDescriptor;
}

struct Local_0059d130 : Base
{
    Owner binding;
    Word finalDescriptor;

    Local_0059d130(Word, Word, Triple, Triple, Word);
};

Local_0059d130::Local_0059d130(Word name, Word attributes, Triple first, Triple second, Word flags)
    : Base(name, attributes, flags),
      binding((table = ((int)&g_00832f74), fn_0059a5e0(first, second)))
{
    fn_00557330(reinterpret_cast<void*>(((int)&g_0059c490)),
                reinterpret_cast<void*>(((int)&g_0097648c)));
    finalDescriptor = fn_0059c430();
}

extern "C" Local_0059d130* __fastcall fn_0059d130(Local_0059d130* self, int unusedEdx,
                                                  Word name, Word attributes,
                                                  Word f0, Word f1, Word f2,
                                                  Word s0, Word s1, Word s2,
                                                  Word flags)
{
    Triple first = { f0, f1, f2 };
    Triple second = { s0, s1, s2 };
    return new (self) Local_0059d130(name, attributes, first, second, flags);
}

// INFERRED: class names and layouts are unknown; these file-local types only
// reproduce the member offsets and the RTTI dynamic_cast used by the target.
struct RbxBaseObj {
    virtual void anchor() = 0;
};

struct RbxDerivedObj : public RbxBaseObj {
    char pad0[0x1e8 - 4];
    float valueA;           // +0x1e8
    char pad1[0x328 - 0x1ec];
    float valueB;           // +0x328
};

struct RbxOwner {
    char pad[0x104];
    RbxBaseObj* target;     // +0x104
};

extern "C" float __fastcall fn_0059eca0(RbxOwner* self, int unusedEdx)
{
    if (self->target) {
        RbxDerivedObj* d = dynamic_cast<RbxDerivedObj*>(self->target);
        if (d) {
            return 1.0f - (1.0f - d->valueA) * d->valueB;
        }
    }
    return 0.0f;
}
