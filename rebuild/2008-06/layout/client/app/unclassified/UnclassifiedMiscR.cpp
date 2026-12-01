// INFERRED: Each three-word argument is a member-function pointer.
struct MemberPointer {
    void (*function)();
    int adjustment;
    int virtualOffset;
};

extern "C" void fn_005a05c0();
extern "C" void fn_005a5200();
extern "C" void __cdecl fn_007fe0b0();
extern "C" int __cdecl atexit(void (__cdecl*)());
extern "C" char g_009769d8;

extern "C" int __fastcall fn_005a3be0(
    void* self, int unusedEdx, const char* name, const char* category,
    MemberPointer getter, MemberPointer setter, int flags);

extern "C" void __cdecl fn_007f4ea0()
{
    MemberPointer setter = {fn_005a5200, 0, 0};
    MemberPointer getter = {fn_005a05c0, 0, 0};
    fn_005a3be0(&g_009769d8, 0, "CurrentCamera", "Data", getter, setter, 5);
    atexit(fn_007fe0b0);
}

// 005772b0 / 005772e0: boost::bind nullary call operators instantiated by DataModel.cpp
// (bound std::string(*)(std::string) and std::string(*)(std::string, std::string)).
#include <string>
#include <boost/bind.hpp>

template std::string boost::_bi::bind_t<
    std::string,
    std::string (__cdecl*)(std::string),
    boost::_bi::list1<boost::_bi::value<std::string> > >::operator()();

// INFERRED: 005772e0 calls list2<value<string>,value<string>>::operator() at 00576e50 (registry decorated name)
template std::string boost::_bi::bind_t<
    std::string,
    std::string (__cdecl*)(std::string, std::string),
    boost::_bi::list2<boost::_bi::value<std::string>, boost::_bi::value<std::string> > >::operator()();

// 2008-06 00578ca0 (428 B, ret 4): the DataModel's per-frame step. Picks whether the simulation steps (mode 0/3/4:
// the run object's +0x1b4 == 1; mode 1/2: debug global 00974e61), copies the shared render state (00577690), and runs
// the profiled sub-steps: workspace 005a2580 + run service 005571b0 or the idle 005a0e30, then 00557150.
// All class and member names are INFERRED from call shapes only (no header owns this function yet).
namespace RBX {
    namespace Profiling {
        class CodeProfiler;
        class Mark {
        public:
            Mark(CodeProfiler& profiler, bool enable);   // 005c3f80
            ~Mark();                                      // 005c42d0
        private:
            char storage[24];   // INFERRED: same Mark footprint as 00578e50
        };
    }
    struct RenderArrayState {   // see DataModelRecovery_00578c20.cpp
        char array[0xc];
        bool flagA;
        bool flagB;
    };
}
extern "C" int fn_00574fe0(void* self);                                    // run mode 0..4
extern "C" RBX::RenderArrayState* fn_00577690();                           // shared state static
extern "C" void __cdecl fn_00507d20(void* p);                              // G3D::System::alignedFree
extern bool g_flag_00974e61;                                               // INFERRED: debug global

struct Fn00578ca0State {   // local copy of the shared state; copy constructor is 00496ef0 (array copy)
    void* data;
    char rest[0x8];
    bool flagA;
    bool flagB;
    Fn00578ca0State(const RBX::RenderArrayState* src);   // 00496ef0
    ~Fn00578ca0State() { fn_00507d20(data); }
};
struct Fn00578ca0Run { char pad[0x1b4]; int mode; void step(float dt); void idleStep(float dt); };   // 005571b0 / 00557150 (INFERRED)
struct Fn00578ca0Owner {   // object at Self+0x204
    char pad[0x42c];
    RBX::Profiling::CodeProfiler* profilerStep;       // +0x42c
    RBX::Profiling::CodeProfiler* profilerIdle;       // +0x430
    RBX::Profiling::CodeProfiler* profilerRun;        // +0x434
    RBX::Profiling::CodeProfiler* profilerAfter;      // +0x438
    void idle();                                      // 005a0e30
};
extern double __stdcall fn_005a2580(float dt, Fn00578ca0Owner* owner, Fn00578ca0State* state);   // INFERRED: stdcall, double result dropped
struct Fn00578ca0Self {
    char pad0[0x204];
    Fn00578ca0Owner* owner;
    char pad1[0x20c - 0x208];
    Fn00578ca0Run* run;
    void applyRenderState(Fn00578ca0State* s);   // 00578c20
    void frame(float dt);                         // 00578ca0
};
void Fn00578ca0Self::frame(float dt)
{
    bool simulate = false;
    switch (fn_00574fe0(this)) {
    case 0:
    case 3:
    case 4:
        simulate = run->mode == 1;
        break;
    case 1:
    case 2:
        simulate = g_flag_00974e61;
        break;
    }
    RBX::RenderArrayState* shared = fn_00577690();
    Fn00578ca0State state(shared);
    state.flagA = shared->flagA;
    state.flagB = shared->flagB;
    if (g_flag_00974e61)
        applyRenderState(&state);
    if (simulate) {
        {
            RBX::Profiling::Mark mark(*owner->profilerStep, true);
            fn_005a2580(dt, owner, &state);
        }
        {
            RBX::Profiling::Mark mark(*owner->profilerRun, true);
            run->step(dt);
        }
    } else {
        RBX::Profiling::Mark mark(*owner->profilerIdle, true);
        owner->idle();
    }
    {
        RBX::Profiling::Mark mark(*owner->profilerAfter, true);
        run->idleStep(dt);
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

#include "G3D/Array.h"
#include "G3D/Vector4.h"

namespace G3D {

// INFERRED: header path "G3D/Array.h" and resize(n, shrinkIfNecessary=true) as func_0048a7c0.
template<>
Array<Vector4>& Array<Vector4>::operator=(const Array<Vector4>& other) {
    resize(other.num, true);
    for (int i = 0; i < num; ++i) {
        data[i] = other.data[i];
    }
    return *this;
}

}
