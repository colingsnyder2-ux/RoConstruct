// INFERRED: header paths, struct shapes and the signature are reconstructed from the disassembly alone.
// INFERRED: unverified against the headers or the compiler. Call order and copies follow the asm.
#include "G3D/Array.h"
#include "G3D/Vector4.h"

// INFERRED: 0x10-byte by-value argument, Array<Vector4> (12 bytes) plus two flag bytes at +0xc/+0xd
struct Vec4Block {
    G3D::Array<G3D::Vector4> data;
    bool flagA;
    bool flagB;
};

// INFERRED: 0x1c-byte result, three words followed by a Vec4Block at +0xc
struct Vec4Result {
    int a;
    int b;
    int c;
    Vec4Block block;
};

// INFERRED: thiscall helper (ecx = temp result buffer), takes the Vec4Block copy plus two words
extern "C" Vec4Result* __fastcall fn_00498e80(Vec4Result* tmp, int unusedEdx, Vec4Block blockCopy, int p0, int p1);

extern "C" Vec4Result* fn_00499430(Vec4Result* out, int p0, int p1, Vec4Block block)
{
    Vec4Block localCopy = block;                                  // 0x496ef0 _copy, then flag bytes
    Vec4Result tmp;
    Vec4Result* r = fn_00498e80(&tmp, 0, localCopy, p0, p1);      // 0x498e80

    out->a = tmp.a;
    out->b = tmp.b;
    out->c = tmp.c;
    out->block = r->block;                                        // second _copy, then flag bytes
    return out;                                                   // temps freed via alignedFree
}

// INFERRED: no native headers were provided, so minimal local declarations stand in for them.
#include <vector>
#include <cstddef>
#include <boost/shared_ptr.hpp>

namespace RBX {

class ServiceProvider;

class Instance {
public:
    void setParent(Instance* parent);
};

class RunService : public Instance {
};

template<class T>
class Creatable {
public:
    template<class U>
    static boost::shared_ptr<U> create();
};

class ServiceProvider : public Instance {
public:
    // INFERRED: vector of shared_ptr<Instance> at +0x19c, filled by create<>
    mutable std::vector< boost::shared_ptr<Instance> > services;

    template<class T> static unsigned int doGetClassIndex();
    template<class T> T* create() const;
};

} // namespace RBX

// INFERRED: callee 0x452c80 is a thiscall lookup (ServiceProvider::find<RunService>) taking this in ecx
extern "C" RBX::RunService* __fastcall fn_00452c80(const RBX::ServiceProvider* self, int unusedEdx);
// INFERRED: once-init routine and flag used with boost::call_once
extern "C" void fn_00450860();
extern long g_runServiceClassIndexFlag;

namespace boost {
void call_once(void (*f)(), long& flag);
}

template<>
RBX::RunService* RBX::ServiceProvider::create<RBX::RunService>() const
{
    RBX::RunService* existing = fn_00452c80(this, 0);
    if (existing)
        return existing;

    boost::shared_ptr<RBX::RunService> result = RBX::Creatable<RBX::Instance>::create<RBX::RunService>();

    boost::call_once(&fn_00450860, g_runServiceClassIndexFlag);
    unsigned int index = doGetClassIndex<RBX::RunService>();

    services[index] = result;

    result->setParent(const_cast<RBX::ServiceProvider*>(this));
    return result.get();
}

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
