// INFERRED: layout of the 8-byte (Instance*, shared_count) vector element and the call_once flag/init names come from the disassembly only.
#include <stdlib.h>

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace boost {
namespace detail {
class shared_count {
public:
    shared_count& operator=(const shared_count& r);
    ~shared_count();
    void* pi_;
};
}
void call_once(void (*f)(), long& flag);
}

namespace RBX {
class Instance {
public:
    void setParent(Instance* parent);
};
}

struct InstPtr {
    RBX::Instance* px;
    boost::detail::shared_count pn;
};

extern "C" int __fastcall fn_004b3380(void* self, int unusedEdx);
extern "C" void *fn_004adb60(void* ret);
extern "C" void fn_004ac600();
extern "C" int fn_004ab470();
extern long g_00971490;

extern "C" RBX::Instance* __fastcall fn_004b3870(char* self, int unusedEdx)
{
    int r = fn_004b3380(self, 0);
    if (r)
        return (RBX::Instance*)r;

    InstPtr p;
    p.px = 0;
    fn_004adb60(&p);
    boost::call_once(fn_004ac600, g_00971490);
    unsigned idx = (unsigned)fn_004ab470();

    InstPtr* begin = *(InstPtr**)(self + 0x19c);
    InstPtr* end = *(InstPtr**)(self + 0x1a0);
    if (idx >= (unsigned)(end - begin))
        _invalid_parameter_noinfo();
    InstPtr* slot = (*(InstPtr**)(self + 0x19c)) + idx;
    slot->px = p.px;
    slot->pn = p.pn;
    p.px->setParent((RBX::Instance*)self);
    return p.px;
}

// INFERRED: layout of the inner object and the owning class is unknown;
// only the accessed offsets are modeled.
struct fn_00575820_Inner {
    char pad[0x1b4];
    int state;
};

struct fn_00575820_Self {
    char pad[0x20c];
    fn_00575820_Inner* inner;
};

extern "C" bool __fastcall fn_00575820(fn_00575820_Self* self, int unusedEdx)
{
    return self->inner->state == 1;
}

// INFERRED: structs below are layout analogs derived from the disassembly offsets.
namespace RBX { double getRealTime(); }

struct GuiEvent {
    int type;
    int a4;
    int a8;
    int ac;
    short x;
    short y;
    void* source;
};

struct GuiResponse {
    void* handled;
    void* target;
};

struct GuiHandler {
    virtual GuiResponse* process(GuiResponse* out, const GuiEvent* ev);
};

extern float g_guiMouseX;  // 0x974d78
extern float g_guiMouseY;  // 0x974d7c
extern "C" void* __fastcall fn_00575890(void* self, int unusedEdx, GuiResponse* out, const GuiEvent* ev);
extern "C" int __fastcall fn_00492320(void* self, int unusedEdx, int a1);

#define FIELD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" void __fastcall fn_00575ba0(void* self, int unusedEdx, const GuiEvent* ev)
{
    double t0 = RBX::getRealTime();

    if (ev->type >= 1 && ev->type <= 7) {
        g_guiMouseX = (float)ev->x;
        g_guiMouseY = (float)ev->y;
    }

    GuiEvent e;
    e.type = ev->type;
    e.a4 = ev->a4;
    e.a8 = ev->a8;
    e.ac = ev->ac;
    e.x = ev->x;
    e.y = ev->y;
    e.source = self ? (char*)self + 0x1f0 : 0;

    GuiResponse tmp;
    GuiResponse* r;
    GuiHandler* cur = FIELD(GuiHandler*, self, 0x22c);
    if (cur) {
        r = cur->process(&tmp, &e);
    } else {
        tmp.handled = 0;
        tmp.target = 0;
        r = &tmp;
    }
    void* handled = r->handled;
    void* target = r->target;

    if (!handled) {
        r = ((GuiHandler*)((char*)FIELD(void*, self, 0x224) + 0x130))->process(&tmp, &e);
        handled = r->handled; target = r->target;
        if (!handled) {
            r = ((GuiHandler*)((char*)FIELD(void*, self, 0x21c) + 0x130))->process(&tmp, &e);
            handled = r->handled; target = r->target;
            if (!handled) {
                r = ((GuiHandler*)((char*)FIELD(void*, self, 0x1fc) + 0x130))->process(&tmp, &e);
                handled = r->handled; target = r->target;
                if (!handled) {
                    r = (GuiResponse*)fn_00575890(self, 0, &tmp, &e);
                    handled = r->handled; target = r->target;
                }
            }
        }
    }

    bool flag = false;
    if (handled) {
        void* p = FIELD(void*, self, 0x204);
        void* cmp = p ? (char*)p + 0x2e8 : 0;
        flag = FIELD(void*, self, 0x22c) != cmp;
    }
    FIELD(char, self, 0x230) = flag;

    if (!handled) {
        void* p = FIELD(void*, self, 0x204);
        r = ((GuiHandler*)((char*)p + 0x2e8))->process(&tmp, &e);
        handled = r->handled;
        target = r->target;
    }

    int t = ev->type;
    if ((t >= 1 && t <= 7) || t == 10)
        fn_00492320(self, 0, 0);

    FIELD(void*, self, 0x22c) = target;
    void* timer = FIELD(void*, self, 0x20c);
    FIELD(double, timer, 0x1e0) += RBX::getRealTime() - t0;
}

// INFERRED: function-local static with a non-trivial dtor (atexit thunk at 0x7fd3c0).
// Layout from the stores: 3 dwords, then two bools (0, 1). Returns the object's address.
struct Fn00577690Static {
    int a;
    int b;
    int c;
    bool d;
    bool e;
    Fn00577690Static() : b(0), c(0), a(0), d(false), e(true) {}
    ~Fn00577690Static();
};

Fn00577690Static::~Fn00577690Static() {
    // INFERRED: real dtor body lives at the 0x7fd3c0 thunk; not recovered here.
}

extern "C" Fn00577690Static* fn_00577690()
{
    static Fn00577690Static instance;
    return &instance;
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

// INFERRED: no headers were supplied. These are minimal local stand-ins whose layout comes from the disassembly.
// The vtable pointer is at +0 and the owned pointer at +0x18, which is 0x97d5a4 minus 0x97d58c.
// The store of 0x80b730 is the base-class vtable written by the base destructor.
// INFERRED: operator delete is declared throw() so no EH frame is built (the target has none).
void __cdecl operator delete(void*) throw();

namespace RBX {
class TextureId {};

namespace Reflection {
class Descriptor {
public:
    Descriptor() : pad0(0), pad1(0), pad2(0), pad3(0), pad4(0) {}
    virtual ~Descriptor() {}
    virtual void anchor() {}
    int pad0, pad1, pad2, pad3, pad4; // INFERRED: fills offsets 4..0x17
};

template <class T, int B>
class BoundProp : public Descriptor {
public:
    BoundProp() : owned(new char[4]) {}
    ~BoundProp() { delete owned; } // INFERRED: member at +0x18 freed with operator delete
    char* owned;
};
} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
} // namespace RBX
