#include <stdlib.h>

// INFERRED: minimal local stand-ins for the reflection types; real headers not shown.
namespace RBX {
    class RunService;
    namespace Reflection {
        template<class T, class Sig>
        class SignalDesc {
        public:
            SignalDesc(const char* name, const char* category);
            ~SignalDesc();
            char storage[64];
        };
    }
}

// INFERRED: the event is a static of type SignalDesc<RunService, void(float)>
typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> PlayerAddedDesc;

namespace RBX { namespace Reflection {
    template<> SignalDesc<RBX::RunService, void(float)>::SignalDesc(const char*, const char*);
    template<> SignalDesc<RBX::RunService, void(float)>::~SignalDesc();
}}

PlayerAddedDesc event_PlayerAdded("PlayerAdded", "player");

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

// INFERRED: the disassembly pushes 9 dwords (a1,a2,a3,a4f,a5f,a6,a7,0.0f,G),
// so the callee is declared with 9 parameters rather than the 5 in the hint.
extern "C" int fn_00687860(int a1, int a2, int a3, float a4, float a5,
                           int a6, int a7, float a8, float a9);

// INFERRED: global float read from 0x84e97c
extern float g_float_0084e97c;

extern "C" int __stdcall fn_0068b5c0(int a1, int a2, int a3, float a4, float a5, int a6, int a7)
{
    return fn_00687860(a1, a2, a3, a4, a5, a6, a7, 0.0f, g_float_0084e97c);
}

// INFERRED: endThreads is volatile and located at offset 4.
class ProfiledRakPeer
{
    volatile bool endThreads;

public:
    virtual bool IsActive() const;
};

bool ProfiledRakPeer::IsActive() const
{
    return !endThreads;
}

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::increment over nodes whose
// word 0 is parent pointer | color bit, word 1 is left, word 2 is right.

extern "C" void fn_004c66c0(unsigned int*& x)
{
    if (x[2]) {
        x = (unsigned int*)x[2];
        while (x[1]) x = (unsigned int*)x[1];
    } else {
        unsigned int* y = (unsigned int*)(x[0] & ~1u);
        while (x == (unsigned int*)y[2]) {
            x = y;
            y = (unsigned int*)(y[0] & ~1u);
        }
        if ((unsigned int*)x[2] != y) x = y;
    }
}

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::decrement over nodes whose
// word 0 is parent pointer | color bit (0=red, 1=black), word 1 is left, word 2 is right.

extern "C" void fn_004c6710(unsigned int*& x)
{
    if ((x[0] & 1u) == 0 && (unsigned int*)(((unsigned int*)(x[0] & ~1u))[0] & ~1u) == x) {
        x = (unsigned int*)x[2];
    } else if (x[1]) {
        unsigned int* y = (unsigned int*)x[1];
        while (y[2]) y = (unsigned int*)y[2];
        x = y;
    } else {
        unsigned int* y = (unsigned int*)(x[0] & ~1u);
        while (x == (unsigned int*)y[1]) {
            x = y;
            y = (unsigned int*)(y[0] & ~1u);
        }
        x = y;
    }
}

// INFERRED: boost multi_index ordered_index_node_impl style rotate_left
// with compressed parent/colour word (low bit = colour).
struct OINode;

struct OIParentRef {
    unsigned int* pc;

    OINode* pointer() const { return (OINode*)(*pc & 0xfffffffeu); }

    OIParentRef& operator=(OINode* p) {
        *pc = (unsigned int)p | (*pc & 1u);
        return *this;
    }
    OIParentRef& operator=(const OIParentRef& r) {
        // INFERRED: keep own colour bit, take other's pointer bits
        *pc = (*pc & 1u) | (*r.pc & 0xfffffffeu);
        return *this;
    }
};

struct OINode {
    unsigned int parentcolor;
    OINode* leftp;
    OINode* rightp;

    OIParentRef parent() { OIParentRef r; r.pc = &parentcolor; return r; }
    OINode*& left() { return leftp; }
    OINode*& right() { return rightp; }
};

extern "C" void fn_004c6770(OINode* x, unsigned int* rootpc)
{
    OIParentRef root;
    root.pc = rootpc;

    OINode* y = x->right();
    x->right() = y->left();
    if (y->left() != 0) {
        y->left()->parent() = x;
    }
    y->parent() = x->parent();
    if (x == root.pointer()) {
        root = y;
    } else if (x == x->parent().pointer()->left()) {
        x->parent().pointer()->left() = y;
    } else {
        x->parent().pointer()->right() = y;
    }
    y->left() = x;
    x->parent() = y;
}

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::rotate_right
// with compressed parent/colour word (low bit = colour).
struct Local_004c67f0_Node;

struct Local_004c67f0_ParentRef {
    unsigned int* pc;

    Local_004c67f0_Node* pointer() const { return (Local_004c67f0_Node*)(*pc & 0xfffffffeu); }

    Local_004c67f0_ParentRef& operator=(Local_004c67f0_Node* p) {
        *pc = (unsigned int)p | (*pc & 1u);
        return *this;
    }
    Local_004c67f0_ParentRef& operator=(const Local_004c67f0_ParentRef& r) {
        *pc = (*pc & 1u) | (*r.pc & 0xfffffffeu);
        return *this;
    }
};

struct Local_004c67f0_Node {
    unsigned int parentcolor;
    Local_004c67f0_Node* leftp;
    Local_004c67f0_Node* rightp;

    Local_004c67f0_ParentRef parent() { Local_004c67f0_ParentRef r; r.pc = &parentcolor; return r; }
    Local_004c67f0_Node*& left() { return leftp; }
    Local_004c67f0_Node*& right() { return rightp; }
};

extern "C" void fn_004c67f0(Local_004c67f0_Node* x, unsigned int* rootpc)
{
    Local_004c67f0_ParentRef root;
    root.pc = rootpc;

    Local_004c67f0_Node* y = x->left();
    x->left() = y->right();
    if (y->right() != 0) {
        y->right()->parent() = x;
    }
    y->parent() = x->parent();
    if (x == root.pointer()) {
        root = y;
    } else if (x == x->parent().pointer()->right()) {
        x->parent().pointer()->right() = y;
    } else {
        x->parent().pointer()->left() = y;
    }
    y->right() = x;
    x->parent() = y;
}

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::link with compressed parent/color word.
struct Local_004c6980_Node;

struct Local_004c6980_ParentRef {
    unsigned int* r;
    Local_004c6980_ParentRef(unsigned int* r_) : r(r_) {}
    operator Local_004c6980_Node*() const {
        return (Local_004c6980_Node*)(*r & ~1u);
    }
    Local_004c6980_ParentRef& operator=(Local_004c6980_Node* p) {
        *r = (unsigned int)p | (*r & 1u);
        return *this;
    }
};

struct Local_004c6980_Node {
    unsigned int parentcolor_;
    Local_004c6980_Node* left_;
    Local_004c6980_Node* right_;

    Local_004c6980_ParentRef parent() { return Local_004c6980_ParentRef(&parentcolor_); }
    Local_004c6980_Node*& left() { return left_; }
    Local_004c6980_Node*& right() { return right_; }
};

extern "C" void fn_004c6870(Local_004c6980_Node* x, Local_004c6980_ParentRef root);

extern "C" void fn_004c6980(Local_004c6980_Node* x, int side, Local_004c6980_Node* position, Local_004c6980_Node* header)
{
    if (side == 0) {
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
