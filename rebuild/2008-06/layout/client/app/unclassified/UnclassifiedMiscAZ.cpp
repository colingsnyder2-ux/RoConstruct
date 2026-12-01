#include <new>

namespace RBX {
    class TextureId {};

    namespace Reflection {
        // INFERRED: base descriptor with a virtual destructor, 0x18 bytes (vptr + 5 ints).
        class PropDescriptorBase {
        public:
            int pad[5];
            PropDescriptorBase() {}
            virtual ~PropDescriptorBase() throw() {}
        };

        // INFERRED: owning buffer member (string/vector-like) at offset 0x18.
        struct OwnedBuffer {
            void* p;
            OwnedBuffer() : p(0) {}
            ~OwnedBuffer() throw() { if (p) ::operator delete(p); }
        };

        template<class T, int N>
        class BoundProp : public PropDescriptorBase {
        public:
            OwnedBuffer owned;
            BoundProp() {}
        };
    }

    class Sky {
    public:
        static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
    };

    Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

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
