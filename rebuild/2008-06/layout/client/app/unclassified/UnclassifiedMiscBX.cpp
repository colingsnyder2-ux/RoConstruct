// 006da420: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/XTPReportRows.cpp"

// INFERRED: 006da420 is a 5-byte jump to CArray<class CXTPReportRow *,class CXTPReportRow *>::~CArray<class CXTPReportRow *,class CXTPReportRow *>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_006da420 : CArray<class CXTPReportRow *,class CXTPReportRow *> { ~Thunk_006da420(); };
Thunk_006da420::~Thunk_006da420() {}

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

#include <stdlib.h>

// INFERRED: minimal local stand-ins for the reflection types; real headers not shown.
namespace RBX {
    class RunService;
    namespace Reflection {
        template<class T, class Sig>
        class SignalDesc {
        public:
            SignalDesc(const char* name, const char* category);
            ~SignalDesc();
            char storage[64];
        };
    }
}

// INFERRED: the event is a static of type SignalDesc<RunService, void(float)>
typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> PlayerAddedDesc;

namespace RBX { namespace Reflection {
    template<> SignalDesc<RBX::RunService, void(float)>::SignalDesc(const char*, const char*);
    template<> SignalDesc<RBX::RunService, void(float)>::~SignalDesc();
}}

PlayerAddedDesc event_PlayerAdded("PlayerAdded", "player");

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
