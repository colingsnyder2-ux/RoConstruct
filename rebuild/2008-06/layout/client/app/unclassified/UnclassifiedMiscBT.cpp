// 004484d0: explicit instantiation of the class the body at 004484d0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "CRenderSettings.h"

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::FrameRateManagerMode>;
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::FrameRateManagerMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::FrameRateManagerMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::FrameRateManagerMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::FrameRateManagerMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode const&), RBX::Reflection::PropertyDescriptor::Functionality);

#include <stdlib.h>

// INFERRED: MSVCR90 import (called via indirect [0x802890]); not declared by the headers used here.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is std::vector<T*>::resize(n, val) with MSVC 2008 checked iterators.
// Layout: +0 proxy/container, +0xc _Myfirst, +0x10 _Mylast.
struct VecIter {
    void* proxy;
    int*  ptr;
};

struct PtrVector {
    void* proxy;      // +0
    int   pad[2];     // +4, +8
    int*  first;      // +0xc
    int*  last;       // +0x10
};

extern "C" int __fastcall fn_004c7a90(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// INFERRED: iterator operator+(ptrdiff_t)
extern "C" VecIter* __fastcall fn_0064a900(VecIter* self, int unusedEdx, VecIter* ret, int n);
// INFERRED: vector::erase(first, last)
extern "C" void __fastcall fn_00445dc0(PtrVector* self, int unusedEdx, VecIter* ret, VecIter f, VecIter l);

extern "C" void __fastcall fn_004c7d20(PtrVector* self, int unusedEdx, unsigned int newSize, int val)
{
    int* first = self->first;
    int* last = self->last;
    unsigned int size = (unsigned int)(last - first);

    if (newSize > size) {
        if (first > last)
            _invalid_parameter_noinfo();
        fn_004c7a90(self, 0, (int)self->proxy, (int)last,
                    (int)(newSize - (unsigned int)(self->last - self->first)), (int)&val);
        return;
    }
    if (newSize < size) {
        if (first > last)
            _invalid_parameter_noinfo();
        void* proxy = self->proxy;
        int* b = self->first;
        if (b > self->last)
            _invalid_parameter_noinfo();
        VecIter it;
        it.proxy = self->proxy;
        it.ptr = b;
        VecIter tmp;
        VecIter* r = fn_0064a900(&it, 0, &tmp, (int)newSize);
        VecIter lastIt;
        lastIt.proxy = proxy;
        lastIt.ptr = last;
        VecIter out;
        fn_00445dc0(self, 0, &out, *r, lastIt);
    }
}

// 00448660: explicit instantiation of the class the body at 00448660 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::BevelMode>;
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::BevelMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::BevelMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::BevelMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::BevelMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::BevelMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::BevelMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::BevelMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::BevelMode const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 00448950: explicit instantiation of the class the body at 00448950 stores the vftable of (RTTI identity, twin_lane.py, no model)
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
