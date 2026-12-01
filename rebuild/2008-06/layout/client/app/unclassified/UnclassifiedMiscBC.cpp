// Byte match unverified.
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);

extern "C" char g_009291fc;
extern "C" char g_00937c18;
extern "C" _ThrowInfo g_008d362c;

namespace std {
    // INFERRED: Storage size follows the verified analog.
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
    // INFERRED: The destructor and clone occupy vtable slots 0 and 2.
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

    // INFERRED: The copied argument holds a pointer and its cloned owner.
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

    // INFERRED: The input method occupies vtable slot 1.
    struct Input {
        virtual void unused();
        virtual void get(int, Argument*);
    };

    // INFERRED: The object holds these fields at offsets 0x40 and 0x44.
    struct S {
        char padding[64];
        void* value;
        Value* owner;
    };
}

extern "C" int __fastcall fn_0049b810(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" void __fastcall fn_0049b8e0(S* self, int unusedEdx, void* object, Input* input) {
    Argument argument(self->value, self->owner);
    input->get(1, &argument);

    void* result = __RTDynamicCast(
        object, 0,
        &g_009291fc,
        &g_00937c18,
        0);

    if (!result) {
        std::bad_cast error("bad cast");
        _CxxThrowException(&error, &g_008d362c);
        __assume(0);
    }

    fn_0049b810(
        self,
        reinterpret_cast<int>(&argument),
        reinterpret_cast<int>(result),
        reinterpret_cast<int>(reinterpret_cast<char*>(input) + 4),
        reinterpret_cast<int>(&argument));
}

struct Fn0049d450Self {
    char padding[0x1ac];
    int value; // INFERRED: field at +0x1ac compared and stored by target
};

extern "C" void __fastcall fn_0040db00(Fn0049d450Self* self, int unusedEdx, void* arg);

extern "C" void __fastcall fn_0049d450(Fn0049d450Self* self, int unusedEdx, int v)
{
    if (v != self->value) {
        self->value = v;
        // edx is passed through unchanged, so the tail call emits no "xor edx, edx"
        fn_0040db00(self, unusedEdx, reinterpret_cast<void*>(0x97029c));
    }
}

extern "C" char g_00823244[];   // INFERRED: unnamed global at 0x00823244 in the original
extern "C" char g_00823258[];   // INFERRED: unnamed global at 0x00823258 in the original
extern "C" char g_00823260[];   // INFERRED: unnamed global at 0x00823260 in the original
extern "C" int __fastcall fn_004a0020(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __cdecl atexit(void (__cdecl *)(void));
extern "C" void fn_007fbb70(void);

// INFERRED: global object at 0x970c48 is a static signal/event object constructed with 3 args
extern char g_00970c48[];

extern "C" void fn_007f1bd0(void)
{
    // INFERRED: original thiscall leaves edx unset; uninitialized dummy avoids the xor
    int unusedEdx;
    fn_004a0020(g_00970c48, unusedEdx, ((int)&g_00823244), ((int)&g_00823258), ((int)&g_00823260));
    atexit(fn_007fbb70);
}

// INFERRED: the constructor is a plain thiscall member with no EH, so declare it
// as a non-throwing, trivially-destructible-free type and avoid a placement new.
namespace RBX {
class RunService;
namespace Reflection {
template<class C, class Sig>
struct SignalDesc {
    SignalDesc(const char* name, const char* arg);
};
}
}

typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> Desc;

extern Desc g_00970c7c;
extern "C" void fn_007fbae0(void);
extern "C" int atexit(void (__cdecl *)(void));

extern "C" void fn_007f1c00()
{
    // INFERRED: constructs the global in place
    g_00970c7c.Desc::SignalDesc("ConnectionRejected", "peer");
    atexit(fn_007fbae0);
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00946364[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Holder
{
    virtual ~Holder();
    virtual const void *type() const;
};

// INFERRED: stands in for boost::bad_any_cast (derived from std::bad_cast)
struct BadCast
{
    unsigned long storage[3];
    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    construct_bad_cast(this, "bad cast");
    storage[0] = reinterpret_cast<unsigned long>(g_0080ba2c);
}

extern "C" void *__cdecl fn_0059a910(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00946364)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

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
