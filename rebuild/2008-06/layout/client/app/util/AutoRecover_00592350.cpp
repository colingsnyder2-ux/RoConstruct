// INFERRED: std::map<unsigned, T> hint insert (iterator insert(const_iterator where, const value_type& v)),
// compiled with checked iterators; node layout: left +0, parent +4, right +8, key +0xc, isnil +0x19.
// INFERRED: tree layout: proxy +0, head +0x18, size +0x1c.

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    unsigned key;
    unsigned pad;
    unsigned pad2;
    char color;
    char isnil;
};

struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct Tree {
    void* proxy;
    unsigned pad[5];
    TreeNode* head;
    unsigned size;
};

extern "C" int __fastcall fn_004af270(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004ae370(Tree* self, int unusedEdx, TreeIter* ret, int addLeft, TreeNode* where, const unsigned* val);
extern "C" void __fastcall fn_004abf40(TreeIter* self);
extern "C" void __fastcall fn_005b7250(TreeIter* self);
extern "C" bool __fastcall fn_005ecca0(TreeIter* self, int unusedEdx, TreeIter* other);
extern "C" void __cdecl _invalid_parameter_noinfo();

extern "C" TreeIter* __fastcall fn_00592350(Tree* self, int unusedEdx, TreeIter* ret,
                                            void* whereProxy, TreeNode* whereNode, const unsigned* val)
{
    if (self->size == 0) {
        fn_004ae370(self, 0, ret, 1, self->head, val);
        return ret;
    }
    if (!whereProxy || whereProxy != self->proxy)
        _invalid_parameter_noinfo();

    if (whereNode == self->head->left) {
        if (*val < whereNode->key) {
            fn_004ae370(self, 0, ret, 1, whereNode, val);
            return ret;
        }
    } else {
        if (!whereProxy || whereProxy != self->proxy)
            _invalid_parameter_noinfo();
        if (whereNode == self->head) {
            TreeNode* last = self->head->right;
            if (last->key < *val) {
                fn_004ae370(self, 0, ret, 0, last, val);
                return ret;
            }
        } else if (*val < whereNode->key) {
            TreeIter prev = { whereProxy, whereNode };
            fn_004abf40(&prev);
            if (prev.node->key < *val) {
                if (prev.node->right->isnil)
                    fn_004ae370(self, 0, ret, 0, prev.node, val);
                else
                    fn_004ae370(self, 0, ret, 1, whereNode, val);
                return ret;
            }
        } else if (whereNode->key < *val) {
            TreeIter next = { whereProxy, whereNode };
            TreeIter endIt = { self->proxy, self->head };
            fn_005b7250(&next);
            if (fn_005ecca0(&next, 0, &endIt) || *val < next.node->key) {
                if (whereNode->right->isnil)
                    fn_004ae370(self, 0, ret, 0, whereNode, val);
                else
                    fn_004ae370(self, 0, ret, 1, next.node, val);
                return ret;
            }
        }
    }

    TreeIter tmp;
    TreeIter* r = (TreeIter*)(long)fn_004af270(self, 0, (int)&tmp, (int)val);
    ret->proxy = r->proxy;
    ret->node = r->node;
    return ret;
}

#include <new>

namespace RBX {
    class TextureId {};
    namespace Reflection {
        // INFERRED: base descriptor with a vtable and padding up to offset 0x18.
        class PropDescriptor {
        public:
            int pad[5];
            virtual ~PropDescriptor() {}
        };
        // INFERRED: derived vtable store absent in original destructor.
        template<class T, int B>
        class __declspec(novtable) BoundProp : public PropDescriptor {
        public:
            // INFERRED: heap pointer owned by the property object.
            void* owned;
            BoundProp() : owned(0) {}
            ~BoundProp() { if (owned) operator delete(owned); }
        };
    }
    class Sky {
    public:
        static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
    };
    Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// INFERRED: this is std::vector<pod8>::_Ufill(E* dest, size_t count, const E& val),
// which returns dest + count. The class name is not known, so self is a void*.
// INFERRED: the disassembly pushes only 6 args (add esp,0x18), so this
// declaration has 6 params. The convention and name are unchanged.
// INFERRED: the 5th argument is a pointer-sized struct passed by value, and the
// 6th is an empty tag struct passed by value.

struct E { int v[2]; };
struct Tag { };
struct PtrWrap { const E* p; };

extern "C" int fn_0067ca20(E* dest, unsigned int count, const E* val, void* alloc, PtrWrap val2, Tag tag);

extern "C" E* __fastcall fn_0065ac20(void* self, int unusedEdx, E* dest, unsigned int count, const E& val)
{
    PtrWrap w;
    w.p = &val;
    fn_0067ca20(dest, count, &val, (char*)self + 8, w, Tag());
    return dest + count;
}

extern "C" int __fastcall fn_0065af80(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_0065aee0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
// INFERRED: _Vector_iterator::operator+ ; ecx = iterator, args = (result buffer, offset), returns pointer to iterator
extern "C" int* __fastcall fn_0067c910(void* self, int unusedEdx, void* outBuf, unsigned n);

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layout of a checked-iterator vector<shared_ptr<Instance>>: container ptr at 0, first/last at 0xc/0x10
struct InstVec {
    int* cont;
    int pad[2];
    int* first;
    int* last;
    int* end;
};

// INFERRED: behaves like vector::resize(newSize, val) with val (8 bytes, shared_ptr) passed on the stack
extern "C" void __fastcall fn_0065b430(InstVec* self, int unusedEdx, unsigned newSize, int v1, int v2)
{
    int* last = self->last;
    unsigned size = (unsigned)(last - self->first) >> 1;
    if (newSize > size) {
        if (self->first > last)
            _invalid_parameter_noinfo();
        fn_0065af80(self, 0, (int)self->cont, (int)self->last,
                    (int)(newSize - (((unsigned)((char*)self->last - (char*)self->first)) >> 3)),
                    (int)&v1);
        return;
    }
    if (newSize < size) {
        if (self->first > last)
            _invalid_parameter_noinfo();
        int* cont = self->cont;
        int* first = self->first;
        if (first > self->last)
            _invalid_parameter_noinfo();
        struct { int* cont; int* ptr; } it;
        it.cont = self->cont;
        it.ptr = first;
        int tmp[2];
        int* r = fn_0067c910(&it, 0, tmp, newSize);
        fn_0065aee0(self, 0, (int)tmp, r[0], r[1], (int)it.cont, (int)last);
        (void)cont;
    }
}

// Byte match unverified.
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);

// INFERRED: Source and destination RTTI descriptors and bad_cast throw metadata.
extern "C" char g_009291fc;
extern "C" char g_00950f1c;
extern "C" _ThrowInfo g_008d362c;

namespace std {
    // INFERRED: MSVC 2008 x86 storage for the imported bad_cast constructor.
    struct bad_cast {
        char storage[12];
        bad_cast(const char*);
    };
}

extern "C" void (__thiscall *g_00802864)(std::bad_cast*, const char*);

__forceinline std::bad_cast::bad_cast(const char* message) {
    g_00802864(this, message);
}

namespace {
    // INFERRED: Layouts and virtual slots follow the observed offsets.
    struct Value {
        virtual ~Value();
        virtual void unused();
        virtual Value* clone();
    };

    __forceinline Value* cloneValue(Value* value) {
        if (value)
            return value->clone();
        return 0;
    }

    struct Argument {
        void* value;
        Value* owner;

        Argument(void*, Value*);
        ~Argument();
    };

    __forceinline Argument::Argument(void* p, Value* q) : value(p) {
        owner = cloneValue(q);
    }

    __forceinline Argument::~Argument() {
        if (owner)
            delete owner;
    }

    struct Input {
        virtual void unused();
        virtual void get(int, Argument*);
    };

    struct S {
        char padding[64];
        void* value;
        Value* owner;
    };
}

extern "C" int __fastcall fn_005c9950(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" void __fastcall fn_005c99f0(S* self, int unusedEdx, void* object, Input* input) {
    Argument argument(self->value, self->owner);
    input->get(1, &argument);

    void* result = __RTDynamicCast(
        object, 0,
        &g_009291fc,
        &g_00950f1c,
        0);

    if (!result) {
        std::bad_cast error("bad cast");
        _CxxThrowException(&error, &g_008d362c);
        __assume(0);
    }

    fn_005c9950(
        self,
        reinterpret_cast<int>(&argument),
        reinterpret_cast<int>(result),
        reinterpret_cast<int>(reinterpret_cast<char*>(input) + 4),
        reinterpret_cast<int>(&argument));
}

// ProfilingItem (global namespace, RTTI 00839f0c) is recovered in native-classes/StatsService.cpp, the unit that owns
// the original range 005c8e50..005ca365: constructor 005c9f70, update 005c9fe0, getTimes 005c9440 (not exact yet),
// Creatable<Instance>::create<ProfilingItem> 005ca1c0, Item::createBoundChildItem 005ca240 and the GetTimes
// descriptor initializer 007f5cb0. This file held an earlier, non-compiling duplicate of that class (undeclared
// Bucket / Reflection names, placement-new into Tuple) together with duplicate template instantiations; it no longer
// defines anything, so the bodies have a single provider.

// Self-contained test for 004a8b60 (IdSerializer::deserializeInstanceRef)
// thiscall member function with 3 stack args

namespace RBX
{
    class Instance
    {
    public:
        Instance() {}
        virtual ~Instance() {}
    };

    namespace RakNet
    {
        class BitStream
        {
        public:
            BitStream() {}
        };
    }

    namespace Guid
    {
        struct Data
        {
            unsigned int data1;
            unsigned short data2;
            unsigned short data3;
            unsigned char data4[8];
        };
    }

    namespace Reflection
    {
        class RefPropertyDescriptor;
        class ConstProperty;
    }

    class Instance;

    // Forward declarations for template types
    template<typename T> class FactoryProduct;
    template<typename T> class BoundFuncDesc;

    // VHint namespace for FactoryProduct
    namespace VHint
    {
        template<typename T>
        class FactoryProduct
        {
        public:
            // Creator method - thiscall, ret 8 (2 stack args)
            // Matches 0x4a70b0
            __declspec(noinline) void Creator(RakNet::BitStream& stream, void* context)
            {
                // Dummy implementation - just needs to exist
            }
        };
    }

    // Network namespace for BoundFuncDesc
    namespace Network
    {
        namespace VPlayers
        {
            template<typename T>
            class BoundFuncDesc
            {
            public:
                // Constructor or static method - cdecl, takes 2 args
                // Matches 0x49ba80
                __declspec(noinline) BoundFuncDesc(void* context, const Guid::Data& guid)
                {
                    // Dummy implementation
                }
            };
        }
    }

    namespace Network
    {
        class IdSerializer : public Instance
        {
        public:
            // FactoryProduct creator at offset 0xF54 (from 0x4a70b0: add ecx, 0xF54)
            char factory_padding[0xF54];
            VHint::FactoryProduct<void> factoryProduct; // Simplified

            // IdSerializer method at 004a8b60
            // thiscall: ecx = this, ret 0xC (3 stack args)
            // Assembly:
            //   mov eax, [esp+4]     ; arg1 (BitStream&)
            //   push esi
            //   mov esi, [esp+0x10]  ; arg3 (context)
            //   push esi             ; push context
            //   push eax             ; push stream
            //   call FactoryProduct::Creator  ; ecx = this (IdSerializer*), calls Creator(stream, context)
            //   mov ecx, [esp+0xC]   ; arg2 (Guid::Data&)
            //   push ecx             ; push guid
            //   push esi             ; push context
            //   call BoundFuncDesc   ; BoundFuncDesc(context, guid)
            //   add esp, 8
            //   pop esi
            //   ret 0xC

            __declspec(noinline) void deserializeInstanceRef(
                RakNet::BitStream& stream,
                Guid::Data& guid,
                void* context)
            {
                // Call FactoryProduct::Creator(stream, context)
                // ecx = this (IdSerializer*), Creator is at this+0xF54
                VHint::FactoryProduct<void>* factory = 
                    reinterpret_cast<VHint::FactoryProduct<void>*>(reinterpret_cast<char*>(this) + 0xF54);
                factory->Creator(stream, context);

                // Call BoundFuncDesc(context, guid)
                Network::VPlayers::BoundFuncDesc<void> boundFunc(context, guid);
            }
        };
    }
}

// Force template instantiation
namespace RBX { namespace VHint { template class FactoryProduct<void>; } }
namespace RBX { namespace Network { namespace VPlayers { template class BoundFuncDesc<void>; } } }

// Force emission
void (RBX::Network::IdSerializer::*force_deserializeInstanceRef)(
    RBX::RakNet::BitStream&,
    RBX::Guid::Data&,
    void*) = &RBX::Network::IdSerializer::deserializeInstanceRef;
