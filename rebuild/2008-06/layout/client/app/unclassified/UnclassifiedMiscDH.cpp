// PARKED at 86.6%: target does lea ecx,[eax+0x288] then loads the vptr from ecx and reuses eax for the profiler
// pointer; member, MI-base and ref variants all schedule the loads differently (3 hypotheses rejected).
// 2008-06 00578e50 (155 B): per-heartbeat step of the DataModel-owned run loop: profile mark, step 00578ca0, camera
// onHeartbeat, backpack update 005fbd80. Layout and names are INFERRED from this body only (no donor header):
// INFERRED: +0x259 "running" flag, +0x204 owner struct (profiler at +0x428, CameraHolder at +0x288), +0x1fc backpack.
namespace RBX {
    namespace Profiling {
        class CodeProfiler;
        class Mark {
        public:
            Mark(CodeProfiler& profiler, bool enable);   // 005c3f80
            ~Mark();                                      // 005c42d0
        private:
            char storage[24];   // INFERRED: frame size of 00578e50 leaves 0x18 bytes
        };
    }
    class Camera { public: void onHeartbeat(); };         // 005cd100
}
struct CameraHolder {
    virtual void* slot0();
    virtual RBX::Camera* getCamera();   // vtable slot 1
};
struct Fn00578e50Owner {   // INFERRED: object at Self+0x204
    char pad0[0x288];
    CameraHolder cameraHolder;
    char pad1[0x428 - 0x288 - sizeof(CameraHolder)];
    RBX::Profiling::CodeProfiler* profiler;
};
struct Fn00578e50Backpack { void update(); };             // 005fbd80
struct Fn00578e50Self {
    char pad0[0x1fc];
    Fn00578e50Backpack* backpack;
    char pad1[0x204 - 0x200];
    Fn00578e50Owner* owner;
    char pad2[0x259 - 0x208];
    bool running;
    void step(float dt);                                  // 00578ca0
    void heartbeat(float dt);                             // 00578e50
};
void Fn00578e50Self::heartbeat(float dt)
{
    if (running) {
        RBX::Profiling::Mark mark(*owner->profiler, true);
        step(dt);
        owner->cameraHolder.getCamera()->onHeartbeat();
        backpack->update();
    }
}

// 2008-06 0057a6c0 (239 B, ret 4): DataModel adorn/render pass. Counts the pass (+0x250), lets the owner's adorn sink
// (+0x204 -> +0x1a0, vtable slot 3) and the JointsService bucket render the adorn, optionally the second sink
// (+0x3b0 -> +4), then - only when both debug globals are set - collects the per-process render state (00578c20) into
// a local array and hands it to 00608890. Names INFERRED from call shapes only.
struct Adorn;
struct IAdornSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void render(Adorn* a);   // vtable slot 3
};
struct Fn0057a6c0JointsBucket { void renderAdorn(Adorn* a); };   // 005dd360 at JointsService+0x138
struct Fn0057a6c0Joints { char pad[0x138]; Fn0057a6c0JointsBucket bucket; };
struct Fn0057a6c0Finder { Fn0057a6c0Joints* findJoints(); };      // 004b34c0 ServiceProvider::find<JointsService>
extern "C" void __cdecl fn_00507d20(void* p);                     // G3D::System::alignedFree
extern bool g_flag_00974e61;   // INFERRED: debug globals
extern bool g_flag_00974e62;

struct Fn0057a6c0Array {   // INFERRED: G3D-array-like local freed by its dtor
    void* data;
    int size;
    int alloc;
    bool b0;
    bool b1;
    Fn0057a6c0Array() { size = 0; alloc = 0; data = 0; b0 = false; b1 = true; }   // INFERRED: store order in 0057a6c0 is +4,+8,+0,+0xc,+0xd
    ~Fn0057a6c0Array() { fn_00507d20(data); }
    void consume(Adorn* a);   // 00608890
};
struct Fn0057a6c0SecondBase { virtual void vfFirst(); };
struct Fn0057a6c0Second : Fn0057a6c0SecondBase, IAdornSink {};   // INFERRED: IAdornSink is a second base at +4 (lea ecx,[eax+4] then vptr load)
struct Fn0057a6c0Owner {   // object at Self+0x204
    char pad0[0x1a0];
    IAdornSink sink0;
    char pad1[0x3b0 - 0x1a0 - sizeof(IAdornSink)];
    Fn0057a6c0Second* second;
};
struct Fn0057a6c0Self {
    char pad0[0x204];
    Fn0057a6c0Owner* owner;
    char pad1[0x230 - 0x208];
    bool flag230;
    char pad2[0x250 - 0x231];
    int passCount;
    char pad3[0x259 - 0x254];
    bool running;
    void collect(Fn0057a6c0Array* out);   // 00578c20 (see DataModelRecovery_00578c20.cpp)
    void renderAdorn(Adorn* adorn);       // 0057a6c0
};
void Fn0057a6c0Self::renderAdorn(Adorn* adorn)
{
    if (running) {
        ++passCount;
        if (adorn) {
            owner->sink0.render(adorn);
            Fn0057a6c0Joints* joints = ((Fn0057a6c0Finder*)this)->findJoints();
            if (joints)
                joints->bucket.renderAdorn(adorn);
            if (!flag230)
                owner->second->render(adorn);
            if (g_flag_00974e61 && g_flag_00974e62) {
                Fn0057a6c0Array arr;
                collect(&arr);
                arr.consume(adorn);
            }
        }
    }
}

// INFERRED: 005a0e30 is a thiscall tail thunk: forwards this->member (+0x2e4) as `this` of 0x5e9520.
struct Fn005e9520Target { void run(); };
struct Fn005a0e30Self {
    char pad[0x2e4];
    Fn005e9520Target* member;
    void forward();
};
void Fn005a0e30Self::forward() { member->run(); }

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

#include <cstddef>

namespace RBX {

class TextureId {};

namespace Reflection {

// INFERRED: base descriptor class; its inline virtual dtor resets the vptr to the base vtable
class PropertyDescriptor {
public:
    PropertyDescriptor() {}
    virtual ~PropertyDescriptor() {}
    int pad[5];
};

// INFERRED: BoundProp<TextureId,1> owns a buffer pointer at offset 0x18
template<class T, int N>
class BoundProp : public PropertyDescriptor {
public:
    void* owned;
    BoundProp() : owned(0) {}
    virtual ~BoundProp()
    {
        if (owned)
            ::operator delete(owned);
    }
};

} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX

// INFERRED: header-free model of the compiler-generated atexit destructor
// for Sky::prop_SkyRt. The static object lives at 0x974750; its member at
// 0x974768 is a heap pointer, and the vtable is reset to 0x80b730.
extern void* g_00974768;
extern const void* g_00974750;
extern const char g_0080b730[];

extern "C" void fn_007fced0(void)
{
    if (g_00974768)
        operator delete(g_00974768);
    g_00974750 = g_0080b730;
}

// INFERRED: no native headers were available for this class, so the layout and the
// callee signatures below are reconstructed from the disassembly alone.
// The disassembly has SEH states 0..0xc, so the original has member destructors that
// this version does not reproduce.

struct TreeHead {
    void* head;      // +0x00 sentinel node pointer
    int   pad[2];    // +0x04, +0x08
    int   f0c;       // +0x0c
    int   f10;       // +0x10
    int   f14;       // +0x14
};

struct ErrorReportingEnumDesc {
    void*    vtable;          // +0x00
    char     base[0x2c];      // +0x04 .. +0x2f (base EnumDescriptor data)
    char     mapA[0x20];      // +0x30
    char     mapB[0x20];      // +0x50
    TreeHead t0;              // +0x70
    TreeHead t1;              // +0x88
    TreeHead t2;              // +0xa0
    TreeHead t3;              // +0xb8
    TreeHead t4;              // +0xd0
};

extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern char g_009452c4[];
extern char g_0082e308[];
extern char g_0082e3a0[];
extern char g_0082e390[];
extern char g_0082e380[];

static inline void initTree(TreeHead* t)
{
    void** node = (void**)fn_006a0920(4);
    if (node)
        *node = t;
    else
        node = 0;
    t->head = node;
    t->f0c = 0;
    t->f10 = 0;
    t->f14 = 0;
}

extern "C" ErrorReportingEnumDesc* __fastcall fn_00564d70(ErrorReportingEnumDesc* self, int unusedEdx)
{
    char tmpA;
    char tmpB;

    fn_0056c590(self, 0, g_0082e3a0, g_009452c4);
    self->vtable = g_0082e308;
    fn_00446110(self->mapA, 0, &tmpA, &tmpB);
    fn_00446110(self->mapB, 0, &tmpA, &tmpB);
    initTree(&self->t0);
    initTree(&self->t1);
    initTree(&self->t2);
    initTree(&self->t3);
    initTree(&self->t4);
    fn_0064d530(self, 0, 0, g_0082e390);
    fn_0064d530(self, 0, 1, g_0082e380);
    return self;
}
