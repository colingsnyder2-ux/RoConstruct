// INFERRED: no class header available; callees declared by address. Target is a
// __thiscall member with one stack arg, written as __fastcall(self, edx, arg) -> ret 4.

struct ArrayAndFlags {
    unsigned char array[0xc];   // G3D::Array<Vector4>
    unsigned char flagA;        // +0xc
    unsigned char flagB;        // +0xd
};

extern "C" int   fn_00574fe0(void* self);                                           // cdecl, returns mode 0..4
extern "C" ArrayAndFlags* fn_00577690();                                            // cdecl, no args
extern "C" void  __fastcall fn_00576f90(void* dst, int unusedEdx, const void* src); // G3D::Array<Vector4>::operator=
extern "C" void* __fastcall fn_004125d0(void* self, int unusedEdx);                 // ServiceProvider::find<Players>
extern "C" void  __fastcall fn_004995d0(void* players, int unusedEdx, ArrayAndFlags* arg);
extern "C" void* fn_0049ac80(void* instance);                                       // Players::findLocalPlayer (static, cdecl)
extern "C" void  __fastcall fn_004930d0(void* player, int unusedEdx, ArrayAndFlags* arg);

extern "C" void __fastcall fn_00578c20(void* self, int unusedEdx, ArrayAndFlags* arg)
{
    switch (fn_00574fe0(self)) {
    case 0:
        if (self) {
            void* players = fn_004125d0(self, 0);
            if (players)
                fn_004995d0(players, 0, arg);
        }
        break;
    case 1:
    case 2: {
        void* player = fn_0049ac80(self);
        if (player)
            fn_004930d0(player, 0, arg);
        break;
    }
    case 3:
    case 4: {
        ArrayAndFlags* src = fn_00577690();
        fn_00576f90(arg, 0, src);
        arg->flagA = src->flagA;
        arg->flagB = src->flagB;
        break;
    }
    }
}

// INFERRED: no headers were provided, so the types below are minimal local declarations.
// The Mark ctor/dtor and Camera::onHeartbeat link to the mangled names in the disassembly comments.
namespace RBX {
    namespace Profiling {
        class CodeProfiler;
        class Mark {
        public:
            Mark(CodeProfiler& profiler, bool enable);
            ~Mark();
        private:
            // INFERRED: the object occupies at most 0x20 bytes on the stack.
            char storage[28];
        };
    }
    class Camera {
    public:
        void onHeartbeat();
    };
}

// INFERRED: the object embedded at +0x288 has a vtable whose slot 1 returns the Camera.
struct CameraHolder {
    virtual void* slot0();
    virtual RBX::Camera* getCamera();
};

extern "C" int __fastcall fn_00578ca0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_005fbd80(void* self, int unusedEdx);

extern "C" void __fastcall fn_00578e50(void* self, int unusedEdx, float arg)
{
    char* p = (char*)self;
    if (*(p + 0x259) != 0) {
        char* inner = *(char**)(p + 0x204);
        RBX::Profiling::CodeProfiler* prof = *(RBX::Profiling::CodeProfiler**)(inner + 0x428);
        RBX::Profiling::Mark mark(*prof, true);

        fn_00578ca0(self, 0, arg);

        char* inner2 = *(char**)(p + 0x204);
        CameraHolder* holder = (CameraHolder*)(inner2 + 0x288);
        holder->getCamera()->onHeartbeat();

        fn_005fbd80(*(void**)(p + 0x1fc), 0);
    }
}

// Byte match unverified.
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);

extern "C" char g_009291fc;
extern "C" char g_0092e8a0;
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

extern "C" int __fastcall fn_00579040(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" void __fastcall fn_00579100(S* self, int unusedEdx, void* object, Input* input) {
    Argument argument(self->value, self->owner);
    input->get(1, &argument);

    void* result = __RTDynamicCast(
        object, 0,
        &g_009291fc,
        &g_0092e8a0,
        0);

    if (!result) {
        std::bad_cast error("bad cast");
        _CxxThrowException(&error, &g_008d362c);
        __assume(0);
    }

    fn_00579040(
        self,
        reinterpret_cast<int>(&argument),
        reinterpret_cast<int>(result),
        reinterpret_cast<int>(reinterpret_cast<char*>(input) + 4),
        reinterpret_cast<int>(&argument));
}

extern "C" char g_00849b9c[];   // INFERRED: unnamed global at 0x00849b9c in the original
extern "C" char g_00849bb8[];   // INFERRED: unnamed global at 0x00849bb8 in the original
extern "C" char g_00849bc0[];   // INFERRED: unnamed global at 0x00849bc0 in the original
extern "C" char g_00849bcc[];   // INFERRED: unnamed global at 0x00849bcc in the original
extern "C" char g_00849be4[];   // INFERRED: unnamed global at 0x00849be4 in the original
extern "C" char g_00849bf0[];   // INFERRED: unnamed global at 0x00849bf0 in the original
extern "C" char g_00849c00[];   // INFERRED: unnamed global at 0x00849c00 in the original
extern "C" char g_00849c0c[];   // INFERRED: unnamed global at 0x00849c0c in the original
extern "C" char g_00849c1c[];   // INFERRED: unnamed global at 0x00849c1c in the original
extern "C" char g_00849c2c[];   // INFERRED: unnamed global at 0x00849c2c in the original
extern "C" char g_00849c3c[];   // INFERRED: unnamed global at 0x00849c3c in the original
extern "C" char g_00849c4c[];   // INFERRED: unnamed global at 0x00849c4c in the original
extern "C" char g_00849c5c[];   // INFERRED: unnamed global at 0x00849c5c in the original
extern "C" char g_00849c6c[];   // INFERRED: unnamed global at 0x00849c6c in the original
extern "C" char g_00849c74[];   // INFERRED: unnamed global at 0x00849c74 in the original
extern "C" char g_00849c7c[];   // INFERRED: unnamed global at 0x00849c7c in the original
extern "C" char g_00849c8c[];   // INFERRED: unnamed global at 0x00849c8c in the original

struct Local_0063c430 {
    unsigned int words[77];
    int* offsets;
    unsigned int rest[38];
};

// INFERRED: tail-called base destructor body at 0x59b970 (thiscall, no stack args)
extern "C" void __fastcall fn_0059b970(Local_0063c430* self, int unusedEdx);

extern "C" void __fastcall fn_0063c430(Local_0063c430* self, int unusedEdx)
{
    int* table = self->offsets;
    self->words[0] = ((int)&g_00849c8c);
    self->words[4] = ((int)&g_00849c7c);
    self->words[5] = ((int)&g_00849c74);
    self->words[8] = ((int)&g_00849c6c);
    self->words[9] = ((int)&g_00849c5c);
    self->words[17] = ((int)&g_00849c4c);
    self->words[25] = ((int)&g_00849c3c);
    self->words[33] = ((int)&g_00849c2c);
    self->words[41] = ((int)&g_00849c1c);
    self->words[49] = ((int)&g_00849c0c);
    self->words[76] = ((int)&g_00849c00);
    self->rest[26] = ((int)&g_00849bf0);
    self->rest[34] = ((int)&g_00849be4);
    self->rest[37] = ((int)&g_00849bcc);

    *reinterpret_cast<unsigned int*>(
        reinterpret_cast<char*>(self) + 0x134 + table[1]) = ((int)&g_00849bc0);
    *reinterpret_cast<unsigned int*>(
        reinterpret_cast<char*>(self) + 0x134 + self->offsets[2]) = ((int)&g_00849bb8);
    *reinterpret_cast<unsigned int*>(
        reinterpret_cast<char*>(self) + 0x134 + self->offsets[3]) = ((int)&g_00849b9c);

    int displacement = self->offsets[1];
    *reinterpret_cast<int*>(
        reinterpret_cast<char*>(self) + 0x130 + displacement) =
        displacement - 0x2b8;

    displacement = self->offsets[2];
    *reinterpret_cast<int*>(
        reinterpret_cast<char*>(self) + 0x130 + displacement) =
        displacement - 0x2c0;

    displacement = self->offsets[3];
    *reinterpret_cast<int*>(
        reinterpret_cast<char*>(self) + 0x130 + displacement) =
        displacement - 0x2c8;

    fn_0059b970(self, unusedEdx);
}

// INFERRED: stand-in for the static BoundProp<TextureId,1> object layout.
extern "C" {
    extern void* g_009745f4;   // heap pointer member (e.g. owned string buffer)
    extern void* g_009745dc;   // vtable slot of the static prop object
    extern char  g_0080b730[]; // vtable of base descriptor class
}

// INFERRED: atexit destructor for RBX::Sky::prop_SkyRt
extern "C" void __cdecl fn_007fcdd0(void)
{
    if (g_009745f4)
        operator delete(g_009745f4);
    g_009745dc = (void*)g_0080b730;
}

// INFERRED: the original headers were not available, so the types below are minimal
// stand-ins that only reproduce the mangled symbol name and the layout the destructor
// touches: the vptr at +0, a 0x18-byte block after it, and the owned pointer at +0x1c.
// Both destructors are __forceinline so the atexit thunk gets the body inlined
// instead of a jump to an out-of-line destructor.
namespace RBX {
class TextureId {};
namespace Reflection {
struct DescriptorBase {
    virtual __forceinline ~DescriptorBase() {}
    char pad[0x18];
};
template <class T, bool B>
class BoundProp : public DescriptorBase {
public:
    char* ptr;
    BoundProp() : ptr(0) {}
    __forceinline ~BoundProp() {
        if (ptr)
            delete ptr;
    }
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, true> prop_SkyRt;
};
Reflection::BoundProp<TextureId, true> Sky::prop_SkyRt;
}

// INFERRED: object layout; only the two floats at +0x14c (lower bound) and +0x150 (value) are used.
struct ClampedFloatObject {
    char  pad[0x14c];
    float minValue;   // +0x14c
    float value;      // +0x150
};

// INFERRED: global float upper bound at 0x8163a4
extern "C" float g_float_008163a4;
// INFERRED: property descriptor at 0x96d49c, passed to the change notifier
extern "C" char g_desc_0096d49c[];

// INFERRED: tail-called thiscall helper (property-changed raise) taking a descriptor pointer
extern "C" void __fastcall fn_0040db00(ClampedFloatObject* self, int unusedEdx, const void* desc);

extern "C" void __fastcall fn_004490c0(ClampedFloatObject* self, int unusedEdx, float v)
{
    float upper = g_float_008163a4;
    const float* p = (v > self->minValue) ? &v : &self->minValue;
    if (!(upper > *p))
        p = &upper;
    float result = *p;
    if (self->value != result) {
        self->value = result;
        fn_0040db00(self, 0, g_desc_0096d49c);
    }
}
