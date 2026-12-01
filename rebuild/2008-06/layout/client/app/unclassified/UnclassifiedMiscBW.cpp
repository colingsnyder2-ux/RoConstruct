#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>

// INFERRED: minimal local declarations, since no native headers were shown.
namespace RBX {
    class Instance;
    namespace Reflection {
        class Type;
    }
}

typedef boost::shared_ptr<RBX::Instance> InstancePtr;

// RBX::Reflection::Value::convert<int>()
extern "C" int* __fastcall fn_0056ea60(void* self, int unusedEdx);
// RBX::Reflection::Type::singleton<shared_ptr<Instance>>()
extern "C" const RBX::Reflection::Type* fn_0056cae0();

// INFERRED: a reflection value holding a type pointer and a boost::any.
struct ReflValue {
    const RBX::Reflection::Type* type;
    boost::any value;

    template<class T>
    void set(const T& v)
    {
        type = fn_0056cae0();
        value = v;
    }
};

// INFERRED: a single-inheritance target class, so the member pointer is 4 bytes.
class InvokeTarget {
public:
    InstancePtr callFn(int);
};

typedef InstancePtr (InvokeTarget::*InstanceMethod)(int);

// INFERRED: a bound member-function descriptor, with the member pointer at +0x38 and the object offset at +0x3c.
struct InstanceMethodInvoker {
    char pad[0x38];
    InstanceMethod fn;
    int thisAdjust;
};

extern "C" void __fastcall fn_0049b0b0(InstanceMethodInvoker* self, int unusedEdx,
                                       int object,
                                       ReflValue* result,
                                       void* args)
{
    result->set((((InvokeTarget*)(object + self->thisAdjust))->*(self->fn))(*fn_0056ea60(args, unusedEdx)));
}

// INFERRED: callee is a true __thiscall member (no edx setup in the original); a member decl
// avoids the fastcall dummy-edx zeroing. Mangled name aliased to the shared fn_ symbol.
struct Chatted_Event { int run(int a1, int a2, int a3); };
#pragma comment(linker, "/alternatename:?run@Chatted_Event@@QAEHHHH@Z=_fn_00492890")

extern "C" void fn_007fb770(void);
extern Chatted_Event g_0096fca0_obj;
extern "C" int __cdecl atexit(void (__cdecl *)(void));

// INFERRED: static initializer registering the "Chatted" event (message, recipient), then atexit destructor
extern "C" void fn_007f12c0(void)
{
    g_0096fca0_obj.run((int)"Chatted", (int)"message", (int)"recipient");
    atexit(fn_007fb770);
}

// INFERRED: unnamed thiscall member (this in ecx, float[4] out on stack); signed 16-bit fields at +0x1c8..+0x1ce widened to float.
extern "C" void __fastcall fn_00489910(char* self, int unusedEdx, float* out)
{
    out[0] = (float)*(short*)(self + 0x1c8);
    out[1] = (float)*(short*)(self + 0x1ca);
    out[2] = (float)*(short*)(self + 0x1cc);
    out[3] = (float)*(short*)(self + 0x1ce);
}

#include <new>

// INFERRED: 16-byte zero-initialised element (four floats), array layout {data, num, numAllocated}
struct V4 {
    float x, y, z, w;
    V4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
};

struct V4Array {
    V4* data;
    int num;
    int numAllocated;
};

// reallocates storage; copies up to the given element count
extern "C" void __fastcall fn_00489aa0(V4Array* self, int unusedEdx, int copyCount);

// INFERRED: G3D Array<V4>::resize(n, shrinkIfNecessary); the growth factors are guessed constants
extern "C" void __fastcall fn_0048a7c0(V4Array* self, int unusedEdx, int n, bool shrinkIfNecessary)
{
    int oldNum = self->num;
    self->num = n;

    // INFERRED: function-local static (guard at 0x96fb94, value at 0x96fb90)
    static int minElements = 10;

    int num = self->num;
    int alloc = self->numAllocated;

    if (num > alloc) {
        if (alloc == 0) {
            self->numAllocated = n;
        } else if (num < minElements) {
            self->numAllocated = minElements;
        } else {
            float factor = 3.0f;
            if ((unsigned)(alloc * 16) > 400000u) {
                factor = 1.5f;
            } else if ((unsigned)(alloc * 16) > 64000u) {
                factor = 2.0f;
            }
            self->numAllocated = (int)(factor * (float)alloc) - alloc + num;
            if (self->numAllocated < minElements) {
                self->numAllocated = minElements;
            }
        }
        fn_00489aa0(self, 0, oldNum);
    } else if (num <= alloc / 3 && shrinkIfNecessary && num > minElements) {
        if (num >= oldNum) {
            num = oldNum;
        }
        fn_00489aa0(self, 0, num);
    }

    for (int i = oldNum; i < self->num; ++i) {
        new (&self->data[i]) V4();
    }
}

// INFERRED: signature from the disassembly (thiscall, 3 stack args, ret 0xc); the arg types are guesses.
struct Vec2 { float x, y; };
struct Vec2i16 { short x, y; };

// INFERRED: callee at +0xc in the vtable of the object at [arg+0x18]; takes (ptr, Vector2int16*).
struct Target { virtual void v0(); virtual void v1(); virtual void v2(); virtual void set(void* sub, Vec2i16* v); };
struct Holder { char pad[0x18]; Target* target; };

// G3D::Vector2int16::Vector2int16(const Vector2&)
extern "C" void __fastcall fn_005122d0(Vec2i16* self, int unusedEdx, const Vec2* v);

extern "C" void __fastcall fn_0048b8a0(char* self, int unusedEdx, const Vec2* pair, Holder* a, Holder* b)
{
    Vec2i16 v;
    fn_005122d0(&v, 0, pair);
    a->target->set(self ? self + 0x14 : 0, &v);

    Vec2i16 w;
    fn_005122d0(&w, 0, pair + 1);
    b->target->set(self ? self + 0x14 : 0, &w);
}

// INFERRED: disassembly builds a 0x16c-byte object via malloc + ctor and hands it to
// shared_ptr(p, Deleter). Types below are local stand-ins; Deleter needs operator()
// because boost 1.34 shared_count calls d(p).
#include <stdlib.h>

namespace RBX {
    class Instance { public: virtual ~Instance() {} };
    class BodyVelocity : public Instance { char pad[0x168]; public: BodyVelocity(); };

    template<class T> struct Creatable {
        struct Deleter {
            template<class U> void operator()(U* p) const { delete p; }
        };
        template<class U> static boost::shared_ptr<U> create();
    };

    template<> template<>
    boost::shared_ptr<BodyVelocity> Creatable<Instance>::create<BodyVelocity>()
    {
        Creatable<Instance>::Deleter d;
        void* mem = malloc(0x16c);
        BodyVelocity* p = mem ? new (mem) BodyVelocity() : 0;
        return boost::shared_ptr<BodyVelocity>(p, d);
    }
}

extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

struct Control {
    virtual void unused();
    virtual void dispose();
    virtual void destroy();
    volatile long strong;
    volatile long weak;
    void release();
};

__forceinline void Control::release()
{
    if (_InterlockedDecrement(&strong) == 0) {
        dispose();
        if (_InterlockedDecrement(&weak) == 0)
            destroy();
    }
}

struct S {
    void* pointer;
};

// INFERRED: callee takes a pointer to the first of the 5 stack dwords (a by-value record)
extern "C" int __stdcall fn_0048e3b0(unsigned long* a1);

// INFERRED: the 5 stack dwords form a record: 3 words, a ref-count control block pointer, and a trailing dword
extern "C" S* __fastcall fn_0048e5d0(S* self, int unusedEdx,
                                     unsigned long a1, unsigned long a2, unsigned long a3,
                                     Control* control, unsigned long last)
{
    self->pointer = 0;
    fn_0048e3b0(&a1);

    if (control)
        control->release();

    return self;
}

extern "C" int __fastcall fn_0048d9e0(void* self, int unusedEdx, int a1, int a2);

extern "C" void* _AddressOfReturnAddress(void);
#pragma intrinsic(_AddressOfReturnAddress)

// INFERRED: the original reads two stack dwords (object, const char*) and returns with
// a plain ret, so no callee-cleaned stack args. The required signature is
// (self, unusedEdx) with 0 stack args, so the two real args are read from the caller's
// stack right above the return address.
extern "C" void* __fastcall fn_0048e620(void* self, int unusedEdx)
{
    void** ra = (void**)_AddressOfReturnAddress();
    void* obj = ra[1];
    const char* s = (const char*)ra[2];

    volatile int dummy = 0; // INFERRED: dead local stored to [esp+4]
    (void)dummy;
    const char* p = s;
    while (*p++ != '\0') {
    }
    const char* end = s + (p - (s + 1));
    fn_0048d9e0(obj, 0, (int)s, (int)end);
    return obj;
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
