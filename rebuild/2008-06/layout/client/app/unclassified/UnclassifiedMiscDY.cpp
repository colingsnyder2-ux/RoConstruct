// INFERRED: minimal local declarations; the native headers are not included
// because the previous include path did not exist. Mangled names match the
// disassembly comments.
namespace G3D {
class Vector2 {
public:
    float x, y;
    Vector2() {}
};
class Vector3 {
public:
    float x, y, z;
    Vector2 xz() const;
};
class CoordinateFrame {
public:
    float rotation[9];
    Vector3 translation;
};
}

namespace RBX {
class ModelInstance;
class PartInstance {
public:
    const G3D::CoordinateFrame& getCoordinateFrame() const;
};
class Humanoid {
public:
    static PartInstance* getHeadFromCharacter(const ModelInstance* character);
};
}

// INFERRED: owner object type unknown; accessed by offset, as in the disassembly.
struct MapView;
struct MapScale;

extern "C" MapScale* fn_00492e00(MapView* self);
extern "C" void __fastcall fn_00489910(MapView* self, int unusedEdx, float* outRect);
extern "C" void __fastcall fn_0048b8a0(MapView* self, int unusedEdx, float* rect, const void* a, const void* b);
extern "C" void __fastcall fn_0048ae50(void* target, int unusedEdx, float* rect);

extern "C" const double kScaleLimitHi; // 0x00821e00 INFERRED name
extern "C" const double kScaleLimitLo; // 0x00821df8 INFERRED name
extern "C" const float kFloatOne;      // 0x00819bac INFERRED name
extern "C" const float kFloatBias;     // 0x0081c434 INFERRED name

// INFERRED: __thiscall, one stack arg (ret 4); the arg is the thiscall target of fn_0048ae50.
extern "C" void __fastcall fn_004930d0(MapView* self, int unusedEdx, void* target)
{
    char* base = reinterpret_cast<char*>(self);
    MapScale* scaleObj = fn_00492e00(self);
    RBX::ModelInstance* character = *reinterpret_cast<RBX::ModelInstance**>(base + 0x170);
    if (!scaleObj || !character)
        return;

    RBX::PartInstance* head = RBX::Humanoid::getHeadFromCharacter(character);
    if (!head)
        return;

    // INFERRED: out buffer layout from stack offsets (+0, +8, +0x10 read).
    float view[6];
    fn_00489910(self, 0, view);
    float w = view[2] - view[0];
    float h = view[4] - view[2];

    G3D::Vector2 pos = head->getCoordinateFrame().translation.xz();

    char* so = reinterpret_cast<char*>(scaleObj);
    double scale = (double)(1.0f / *reinterpret_cast<float*>(so + 0x1c0)) * *reinterpret_cast<double*>(so + 0x1c8);

    // INFERRED: clamp branches reconstructed from the x87 flow; exact operand order is a guess.
    float a, b;
    if (kScaleLimitHi > scale) {
        a = w * kFloatOne;
        b = h * kFloatOne;
    } else if (kScaleLimitLo > scale) {
        a = w;
        b = h;
    } else {
        a = w + kFloatBias;
        b = h + kFloatBias;
    }
    float fa = (float)scale * a;
    float fb = (float)scale * b;

    float rect[4];
    rect[0] = pos.x - fa;
    rect[1] = pos.y - fb;
    rect[2] = pos.x + fa;
    rect[3] = pos.y + fb;

    fn_0048b8a0(self, 0, rect, reinterpret_cast<const void*>(0x96fdd0), reinterpret_cast<const void*>(0x96fcf0));
    fn_0048ae50(target, 0, rect);
}

#include <boost/shared_ptr.hpp>

// INFERRED: no class headers were provided, so these are minimal local
// declarations. The template statics are declared but not defined, so they
// link to the mangled symbols named in the disassembly comments.
namespace RBX {
    class Instance;
    class PartInstance;
    namespace Network { class Players; }

    class ServiceProvider {
    public:
        template<class T> static T* find(const Instance* context);
    };

    template<class T> boost::shared_ptr<T> shared_from(T* p);
}

// INFERRED: thiscall on Players with hidden result pointer and a
// shared_ptr<PartInstance> by value (3 stack dwords).
extern "C" void __fastcall fn_00498030(void* self, int unusedEdx,
                                       void* result,
                                       boost::shared_ptr<RBX::PartInstance> part);

#pragma warning(disable: 4700)

extern "C" RBX::Instance* fn_0049acd0(RBX::PartInstance* part)
{
    RBX::Network::Players* players =
        RBX::ServiceProvider::find<RBX::Network::Players>(
            reinterpret_cast<const RBX::Instance*>(part));
    if (players)
    {
        int edxDummy; // INFERRED: edx is not set by the original (thiscall)
        struct Raw { void* a; void* b; } buf;
        fn_00498030(players, edxDummy, &buf, RBX::shared_from<RBX::PartInstance>(part));
        boost::shared_ptr<RBX::Instance>& r =
            *reinterpret_cast<boost::shared_ptr<RBX::Instance>*>(&buf);
        RBX::Instance* p = r.get();
        r.~shared_ptr();
        return p;
    }
    return 0;
}

// INFERRED: disassembly builds a 0x16c-byte object via malloc + ctor and hands it to
// shared_ptr(p, Deleter). Types below are local stand-ins; Deleter needs operator()
// because boost 1.34 shared_count calls d(p).
#include <stdlib.h>
#include <new>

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

// INFERRED: minimal stand-in for boost::any; only the templated operator= is needed.
namespace boost {
    class any {
    public:
        template<class T> any& operator=(const T& rhs);
        void* content;
    };
}

namespace RBX {
    class Instance;
    namespace Reflection {
        class Type {
        public:
            template<class T> static const Type& singleton();
        };
        struct Value {
            const Type* type;
            boost::any  value;
            template<class T> T& convert();
            // INFERRED: inline setter storing type then value
            template<class T> void set(const T& v)
            {
                type = &Type::singleton<T>();
                value = v;
            }
        };
    }
}

using RBX::Instance;
using RBX::Reflection::Value;
using RBX::Reflection::Type;

// INFERRED: target object type; the bound method takes and returns shared_ptr<Instance> by value.
struct ObjThis {
    boost::shared_ptr<Instance> method(boost::shared_ptr<Instance> a);
};
typedef boost::shared_ptr<Instance> (ObjThis::*InstFn)(boost::shared_ptr<Instance>);

// INFERRED: member-function descriptor with the method pointer at +0x38 and this-adjust at +0x3c
struct MemberFnDesc {
    char       pad[0x38];
    InstFn     fn;
    int        thisAdjust;
};

extern "C" void __fastcall fn_0049b810(MemberFnDesc* self, int unusedEdx, char* obj, Value* result, Value* arg)
{
    result->set(((ObjThis*)(obj + self->thisAdjust)->*(self->fn))(arg->convert< boost::shared_ptr<Instance> >()));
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
