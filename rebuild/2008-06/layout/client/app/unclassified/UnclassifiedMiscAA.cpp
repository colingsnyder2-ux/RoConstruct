// INFERRED: no class headers were available, so the object is accessed by raw offsets
// and the callees are declared as fn_ externs.

struct Adorn;

struct IAdornSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void render(Adorn* a); // vtable slot 3
};

extern "C" void* __fastcall fn_004b34c0(void* self, int unusedEdx);                 // ServiceProvider::find<JointsService>
extern "C" void  __fastcall fn_005dd360(void* self, int unusedEdx, Adorn* a);       // IRenderableBucket::render3dAdornItems
extern "C" int   __fastcall fn_00578c20(void* self, int unusedEdx, int a1);
extern "C" int   __fastcall fn_00608890(void* self, int unusedEdx, int a1);
extern "C" void  __cdecl    fn_00507d20(void* p);                                   // G3D::System::alignedFree

extern bool g_flag_00974e61; // INFERRED: global flags
extern bool g_flag_00974e62;

// INFERRED: G3D-array-like local with a destructor that frees its buffer
struct LocalArray {
    void* data;
    int   size;
    int   alloc;
    bool  b0;
    bool  b1;
    LocalArray() : data(0), size(0), alloc(0), b0(false), b1(true) {}
    ~LocalArray() { fn_00507d20(data); }
};

struct RenderSelf;

extern "C" void __fastcall fn_0057a6c0(RenderSelf* self, int unusedEdx, Adorn* adorn)
{
    char* base = reinterpret_cast<char*>(self);
    if (*(bool*)(base + 0x259)) {
        ++*(int*)(base + 0x250);
        if (adorn) {
            char* p204 = *(char**)(base + 0x204);
            IAdornSink* sink = (IAdornSink*)(p204 + 0x1a0);
            sink->render(adorn);

            void* joints = fn_004b34c0(self, 0);
            if (joints)
                fn_005dd360((char*)joints + 0x138, 0, adorn);

            if (!*(bool*)(base + 0x230)) {
                char* o = *(char**)(*(char**)(base + 0x204) + 0x3b0);
                IAdornSink* s2 = (IAdornSink*)(o + 4);
                s2->render(adorn);
            }

            if (g_flag_00974e61 && g_flag_00974e62) {
                LocalArray arr;
                fn_00578c20(self, 0, (int)&arr);
                fn_00608890(&arr, 0, (int)adorn);
            }
        }
    }
}

#include <string>
#include <intrin.h>

#pragma intrinsic(_InterlockedDecrement)

namespace RBX {

class ServiceProvider;
struct ServiceAdded;

template<class Owner, class Event> class Listener;

// INFERRED: minimal declaration of the Notifier template used for removeListener
template<class Owner, class Event>
class Notifier
{
public:
    void removeListener(Listener<Owner, Event>* listener) const;
};

// INFERRED: minimal declarations for the base-class destructors
class VerbContainer
{
public:
    virtual ~VerbContainer();
};

class ServiceProvider
{
public:
    virtual ~ServiceProvider();
};

} // namespace RBX

// INFERRED: boost::detail::sp_counted_base layout (vtbl: dtor, dispose, destroy; use_count, weak_count)
struct roc_sp_counted_base
{
    virtual ~roc_sp_counted_base() {}
    virtual void dispose() = 0;
    virtual void destroy() { delete this; }
    long use_count_;
    long weak_count_;
};

static __forceinline void roc_release(roc_sp_counted_base* pi)
{
    if (pi != 0)
    {
        if (_InterlockedDecrement(&pi->use_count_) == 0)
        {
            pi->dispose();
            if (_InterlockedDecrement(&pi->weak_count_) == 0)
                pi->destroy();
        }
    }
}

// vtables written during destruction
extern "C" void* g_008303cc[];
extern "C" void* g_008303c0[];
extern "C" void* g_008303b8[];
extern "C" void* g_008303b0[];
extern "C" void* g_008303a0[];
extern "C" void* g_00830390[];
extern "C" void* g_00830380[];
extern "C" void* g_00830370[];
extern "C" void* g_00830360[];
extern "C" void* g_00830350[];
extern "C" void* g_00830340[];
extern "C" void* g_00830330[];
extern "C" void* g_00830320[];
extern "C" void* g_00830318[];
extern "C" void* g_0083030c[];
extern "C" void* g_00830304[];
extern "C" void* g_008302f8[];

// INFERRED: DataModel-like object; only offsets used here matter
struct DataModelObj
{
    char raw[0x268];
};

#define AT(T, off) (*(T*)((char*)self + (off)))

extern "C" void __fastcall fn_0057ad70(DataModelObj* self, int unusedEdx)
{
    AT(void*, 0x000) = g_008303cc;
    AT(void*, 0x010) = g_008303c0;
    AT(void*, 0x014) = g_008303b8;
    AT(void*, 0x020) = g_008303b0;
    AT(void*, 0x024) = g_008303a0;
    AT(void*, 0x044) = g_00830390;
    AT(void*, 0x064) = g_00830380;
    AT(void*, 0x084) = g_00830370;
    AT(void*, 0x0a4) = g_00830360;
    AT(void*, 0x0c4) = g_00830350;
    AT(void*, 0x130) = g_00830340;
    AT(void*, 0x150) = g_00830330;
    AT(void*, 0x170) = g_00830320;
    AT(void*, 0x1c8) = g_00830318;
    AT(void*, 0x1f0) = g_0083030c;
    AT(void*, 0x1f4) = g_00830304;
    AT(void*, 0x1f8) = g_008302f8;

    // Listener<ServiceProvider,ServiceAdded> sub-object at +0x1f8: unregister from provider
    char* provider = AT(char*, 0x20c);
    if (provider != 0)
    {
        ((RBX::Notifier<RBX::ServiceProvider, RBX::ServiceAdded>*)(provider + 0x170))
            ->removeListener((RBX::Listener<RBX::ServiceProvider, RBX::ServiceAdded>*)((char*)self + 0x1f8));
    }

    roc_release(AT(roc_sp_counted_base*, 0x260));

    ((std::string*)((char*)self + 0x234))->~basic_string();

    roc_release(AT(roc_sp_counted_base*, 0x228));
    roc_release(AT(roc_sp_counted_base*, 0x220));
    roc_release(AT(roc_sp_counted_base*, 0x218));
    roc_release(AT(roc_sp_counted_base*, 0x210));
    roc_release(AT(roc_sp_counted_base*, 0x208));
    roc_release(AT(roc_sp_counted_base*, 0x200));

    ((RBX::VerbContainer*)((char*)self + 0x1c8))->RBX::VerbContainer::~VerbContainer();
    ((RBX::ServiceProvider*)self)->RBX::ServiceProvider::~ServiceProvider();
}

// INFERRED: tail-call thunk; loads member at this+0x2e4 into ecx and jumps to 0x5e9520 (thiscall on that member).
extern "C" void __fastcall fn_005e9520(void* member, int unusedEdx);

struct Fn005a0e30Self {
    char pad[0x2e4];
    void* member;
};

extern "C" void __fastcall fn_005a0e30(Fn005a0e30Self* self, int unusedEdx)
{
    fn_005e9520(self->member, 0);
}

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
