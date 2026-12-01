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

// INFERRED: minimal layout model of BoundProp<TextureId,1> static object.
struct PropBase {
    virtual ~PropBase() {}
    char pad[0x14];
};

struct BoundPropLayout : PropBase {
    void* owned; // at +0x18 (0x979ea4 - 0x979e8c)
    virtual ~BoundPropLayout() {
        if (owned)
            ::operator delete(owned);
    }
};

extern BoundPropLayout g_00979e8c;

// INFERRED: dynamic atexit destructor of Sky::prop_SkyRt
extern "C" void fn_007ff010(void)
{
    g_00979e8c.BoundPropLayout::~BoundPropLayout();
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

extern "C" char g_0083fe40[];
extern "C" char g_008402a4[];
extern "C" char g_0097b11c[];

// INFERRED: layout from the disassembly; PropertyDescriptor header is 0x18 bytes, then type at +0x18 and binding at +0x1c.
struct Local_005eea70 {
    unsigned int vtable;
    unsigned int pad[5];
    void* type;
    void* binding;
};

struct Local_005eea70_Binding {
    unsigned int vtable;
    unsigned int getter;
    unsigned int setter;
};

extern "C" void fn_00557330(void (*fn)(), void* flag);
extern "C" void fn_005ed620();
extern "C" void* fn_005ed5c0();
extern "C" void* fn_0059c7f0();
extern "C" void __fastcall fn_0056c650(Local_005eea70* self, int unusedEdx,
                                       void* owner, void* type,
                                       unsigned int a, unsigned int b,
                                       unsigned int flags);
extern "C" int fn_006a0920(int a1);

extern "C" Local_005eea70* __fastcall fn_005eea70(Local_005eea70* self, int unusedEdx,
                                                  unsigned int a, unsigned int b,
                                                  unsigned int getter, unsigned int setter,
                                                  unsigned int flags)
{
    fn_00557330(fn_005ed620, reinterpret_cast<void*>(g_0097b11c));
    void* type = fn_005ed5c0();
    fn_0056c650(self, 0, fn_0059c7f0(), type, a, b, flags);
    self->type = type;
    self->vtable = (unsigned)g_008402a4;
    Local_005eea70_Binding* bnd =
        reinterpret_cast<Local_005eea70_Binding*>(fn_006a0920(0xc));
    if (bnd) {
        bnd->vtable = (unsigned)g_0083fe40;
        bnd->getter = getter;
        bnd->setter = setter;
    }
    self->binding = bnd;
    return self;
}

// INFERRED: BoundProp<TextureId,1> layout from disassembly: object at 0x97b414,
// owned pointer at +0x18, vtable pointer at +0 reset to base descriptor vtable (0x80b730).
// INFERRED: owned type has an empty non-trivial dtor, so delete keeps its null check.
extern "C" char g_vtbl_0080b730[];

struct OwnedValue {
    int v;
    ~OwnedValue() {}
};

struct BoundPropTextureIdLayout {
    void* vtbl;
    int pad[5];
    OwnedValue* owned;
};

BoundPropTextureIdLayout prop_SkyRt;

// dynamic atexit destructor for Sky::prop_SkyRt
extern "C" void fn_007ffc30(void)
{
    delete prop_SkyRt.owned;
    prop_SkyRt.vtbl = g_vtbl_0080b730;
}

// INFERRED: minimal local layout; real headers not available. Member at +0x18 is
// a heap pointer freed in ~BoundProp (typed delete => null check), then the base
// dtor resets the vptr (0x80b730).
// INFERRED: dtors are throw() so no EH unwind frame is emitted (target has none).
namespace RBX {
class TextureId {};
class Sky;
namespace Reflection {
class PropDescriptor {
public:
    int pad[5];
    PropDescriptor() {}
    virtual ~PropDescriptor() throw() {}
};
template <class T, int N>
class BoundProp : public PropDescriptor {
public:
    char* storage;
    BoundProp() : storage(0) {}
    virtual ~BoundProp() throw() { delete storage; }
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
