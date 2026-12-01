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

// 006da420: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/XTPReportRows.cpp"

// INFERRED: 006da420 is a 5-byte jump to CArray<class CXTPReportRow *,class CXTPReportRow *>::~CArray<class CXTPReportRow *,class CXTPReportRow *>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_006da420 : CArray<class CXTPReportRow *,class CXTPReportRow *> { ~Thunk_006da420(); };
Thunk_006da420::~Thunk_006da420() {}
