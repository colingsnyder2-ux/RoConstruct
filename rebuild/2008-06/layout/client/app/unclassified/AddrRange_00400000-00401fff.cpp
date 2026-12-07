#include <windows.h>

// ATL CRegParser::CParseBuffer layout
struct CParseBuffer {
    int m_nPos;      // +0
    int m_nBufSize;  // +4
    char* m_pBuf;    // +8
};

extern "C" int fn_00401810(char* dst, unsigned size, const char* src, unsigned count); // Checked::tcsncpy_s (cdecl)

extern "C" int __fastcall fn_00401de0(CParseBuffer* self, int unusedEdx, const char* pch, int nChars)
{
    int newSize = self->m_nPos + nChars + 1;
    if (newSize <= self->m_nPos || newSize <= nChars)
        return 0;

    if (newSize >= self->m_nBufSize) {
        do {
            if (self->m_nBufSize > 0x3fffffff)
                return 0;
            self->m_nBufSize *= 2;
        } while (newSize >= self->m_nBufSize);

        // INFERRED: ATL AtlMultiply(size_t) 64-bit overflow check on m_nBufSize * sizeof(char);
        // old buffer pointer read before the check to match the original load scheduling
        char* pOld = self->m_pBuf;
        unsigned long long ull = (unsigned long long)(unsigned)self->m_nBufSize * (unsigned long long)sizeof(char);
        if (ull > 0xFFFFFFFFull)
            return 0;
        char* pTemp = (char*)CoTaskMemRealloc(pOld, (ULONG)ull);
        if (pTemp == 0)
            return 0;
        self->m_pBuf = pTemp;
    }

    if (self->m_nPos < 0 || self->m_nPos >= self->m_nBufSize)
        return 0;
    if (self->m_nBufSize - self->m_nPos > self->m_nBufSize)
        return 0;

    fn_00401810(self->m_pBuf + self->m_nPos, self->m_nBufSize - self->m_nPos, pch, nChars);
    self->m_nPos += nChars;
    self->m_pBuf[self->m_nPos] = 0;
    return 1;
}

// ATL CRegParser::SkipWhiteSpace analog: advance past space/tab/CR/LF.

// INFERRED: ATL CRegParser, m_pchCur at offset 0 (binary reads [ecx] as the cursor)
struct CRegParser {
    char* m_pchCur;
};

extern "C" void __fastcall fn_00402000(CRegParser* self, int unusedEdx)
{
    for (;;) {
        switch (*self->m_pchCur) {
        case ' ':
        case '\t':
        case '\n':
        case '\r':
            self->m_pchCur = ::CharNextA(self->m_pchCur);
            continue;
        default:
            return;
        }
    }
}

#include <string>

// INFERRED: The string begins four bytes into the object.
struct Local_00413460 {
    char prefix[4];
    std::string value;
};

// INFERRED: The required cdecl signature passes self on the stack.
// The disassembly instead receives the object in ECX, so this cannot match its ABI.
extern "C" void __fastcall fn_00413460(Local_00413460* self, int)
{
    self->value.~basic_string();
}

// INFERRED: tail-jump thunk to virtual method at vtable offset 0xfc (slot 63)
// INFERRED: slot declared __fastcall with the pass-through edx so the compiler keeps edx live and emits jmp [eax+0xfc]
struct Local_0043a1d0 {
    virtual void s0();  virtual void s1();  virtual void s2();  virtual void s3();
    virtual void s4();  virtual void s5();  virtual void s6();  virtual void s7();
    virtual void s8();  virtual void s9();  virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62();
    virtual void s63();
};

extern "C" void __fastcall fn_0043a1d0(Local_0043a1d0* self)
{
    self->s63();
}

// INFERRED: ATL structs are declared locally (layout taken from the disassembly offsets);
// callees use the fn_<addr> convention.

struct FnGuid {
    unsigned long  Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char  Data4[8];
};

struct FnCatMapEntry;

struct FnObjMapEntry {
    const FnGuid* pclsid;                          // +0
    long (__stdcall *pfnUpdateRegistry)(int);      // +4
    void* pad0[5];                                 // +8..+0x1b
    const FnCatMapEntry* (__stdcall *pfnGetCategoryMap)(); // +0x1c
};

struct FnComModule {
    unsigned int cbSize;                           // +0
    void* m_hInstTypeLib;                          // +4
    FnObjMapEntry** m_ppAutoObjMapFirst;           // +8
    FnObjMapEntry** m_ppAutoObjMapLast;            // +0xc
};

extern "C" int __cdecl fn_0042ad40(const FnGuid* a, const FnGuid* b);
extern "C" long __stdcall fn_0044b1b0(const FnGuid* clsid, const FnCatMapEntry* map, int bRegister);
extern "C" long __stdcall fn_0044b590(void* hInst, const wchar_t* lpszIndex);

extern "C" long __stdcall fn_0044b6b0(FnComModule* pComModule, int bRegTypeLib, const FnGuid* pCLSID)
{
    if (pComModule == 0)
        return (long)0x80070057L; // E_INVALIDARG

    long hr = 0;
    for (FnObjMapEntry** ppEntry = pComModule->m_ppAutoObjMapFirst;
         ppEntry < pComModule->m_ppAutoObjMapLast; ppEntry++)
    {
        if (*ppEntry != 0)
        {
            FnObjMapEntry* pEntry = *ppEntry;
            if (pCLSID != 0)
            {
                if (!fn_0042ad40(pCLSID, pEntry->pclsid))
                    continue;
            }
            hr = pEntry->pfnUpdateRegistry(1);
            if (hr < 0)
                break;
            hr = fn_0044b1b0(pEntry->pclsid, pEntry->pfnGetCategoryMap(), 1);
            if (hr < 0)
                break;
        }
    }
    if (hr >= 0 && bRegTypeLib)
        hr = fn_0044b590(pComModule->m_hInstTypeLib, 0);
    return hr;
}

// INFERRED: no class headers were available, so the vendor types are declared minimally below.
// INFERRED: fn_00457ff0 is the non-deleting destructor of CXTPHeapObjectT<CXTPReportRows,...>; it takes `this` in ecx.
// INFERRED: g_0097e10c is the allocator's counter and g_0097e114 is its "use heap allocator" flag.
// INFERRED: the target is defined as a C-linkage function because the class cannot be reproduced without its headers.
#include <stddef.h>

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long* p);

struct CXTPReportRowAllocatorData;

template<class T>
struct CXTPHeapAllocatorT
{
    static void Free_mem(void* p);
};

extern volatile long g_0097e10c;
extern int g_0097e114;

struct CXTPHeapObjectRows;

extern "C" void __fastcall fn_00457ff0(CXTPHeapObjectRows* self);

extern "C" void* __fastcall fn_00458150(CXTPHeapObjectRows* self, int unusedEdx, unsigned int flags)
{
    fn_00457ff0(self);
    if (flags & 1)
    {
        // inlined CXTPHeapObjectT::operator delete
        if (g_0097e114)
        {
            CXTPHeapAllocatorT<CXTPReportRowAllocatorData>::Free_mem(self);
            return self;
        }
        InterlockedDecrement(&g_0097e10c);
        ::operator delete((void*)self);
    }
    return self;
}

// INFERRED: 0x45f9f0 is a mid-function fragment (the first bytes are a misdecoded tail).
// This is a best-effort analog of the tail of a doc/view initializer. The frame
// (ebp = ServiceProvider* slot, esi = this) is taken from the disassembly.

namespace RBX {
    class Instance;
    class RunService;
    class ServiceProvider;
    class Adorn;
    class UserInputBase;
    class IRunView;
    class CRenderSettings;
}

// INFERRED: Win32 declarations written locally to avoid pulling in windows.h
struct HWND__;
typedef HWND__* HWND;
typedef int BOOL;
typedef struct tagRECT RECT;
extern "C" __declspec(dllimport) BOOL __stdcall InvalidateRect(HWND hWnd, const RECT* lpRect, BOOL bErase);

// INFERRED: shared_ptr-like pair {px, pn}
struct SharedPtrRaw { void* px; void* pn; };

extern RBX::RunService* createRunService_004530f0(RBX::ServiceProvider* sp);
extern SharedPtrRaw* sharedFromRunService_00618a40(SharedPtrRaw* out, RBX::RunService* rs);
extern void sharedCountAssign_004025b0(void* dst, void* src);
extern RBX::CRenderSettings* renderSettingsSingleton_00412d50(int create);
extern void renderSettingsInit_004492d0(RBX::CRenderSettings* rs);
extern void initViewA_0045d850(void* self);
extern void initViewB_0045b3a0(void* self);
extern void userInputInit_005cea00(void* userInput, RBX::Adorn* adorn);
extern void* getWorkspaceLike_0045de20(RBX::ServiceProvider* sp);
extern RBX::Instance* getInstanceFor_00458610(RBX::ServiceProvider* sp);
extern void makeInstance_0045f730(SharedPtrRaw* out, void* arg);
extern void instanceSetParent_0055a8f0(void* inst, RBX::Instance* parent);
extern void instanceAttach_005ca240(void* inst, void* arg);
extern void runServiceAddRunView_005557c0(void* runService, void* runView);
extern void dataModelLockDtor_005773c0(void* lock);
extern void initMisc_0045c890(void* self);

struct DocFragmentThis {
    char pad0[0x20];
    void* hwnd;            // +0x20
    char pad1[0x54 - 0x24];
    void* runView;         // +0x54 (IRunView subobject, vtable slot 1 takes double)
    char pad2[0x5c - 0x58];
    int mode;              // +0x5c
    char pad3[0x64 - 0x60];
    void* renderInst_px;   // +0x64
    void* renderInst_pn;   // +0x68
    char pad4[0x78 - 0x6c];
    void* runService_px;   // +0x78
    void* runService_pn;   // +0x7c
    char pad5[0x84 - 0x80];
    void* userInput;       // +0x84
    char pad6[0x98 - 0x88];
    void* attachArg;       // +0x98
    char pad7[0xb0 - 0x9c];
    void* nameSource;      // +0xb0
    RBX::Adorn* adorn;     // +0xb4
};

void docInitTail_0045f9f0(DocFragmentThis* self, RBX::ServiceProvider* sp, char* lock)
{
    SharedPtrRaw tmp;
    RBX::RunService* rs = sp ? createRunService_004530f0(sp) : 0;
    SharedPtrRaw* p = sharedFromRunService_00618a40(&tmp, rs);
    self->runService_px = p->px;
    sharedCountAssign_004025b0(&self->runService_pn, &p->pn);

    renderSettingsInit_004492d0(renderSettingsSingleton_00412d50(0));

    if (self->mode == 0)
        initViewA_0045d850(self);
    else
        initViewB_0045b3a0(self);

    userInputInit_005cea00(self->userInput, self->adorn);

    // runView->vtbl[1](0.0)
    typedef void (__thiscall *SetTimeFn)(void*, double);
    void** vt = *(void***)&self->runView;
    ((SetTimeFn)vt[1])(&self->runView, 0.0);

    initMisc_0045c890(self);

    char* ws = sp ? (char*)getWorkspaceLike_0045de20(sp) : 0;
    *(void**)(ws + 0x130) = self->userInput;

    RBX::Instance* parent = sp ? getInstanceFor_00458610(sp) : 0;

    typedef void* (__thiscall *GetFn)(void*);
    void** nvt = *(void***)self->nameSource;
    void* arg = ((GetFn)nvt[7])(self->nameSource);
    SharedPtrRaw* q = &tmp;
    makeInstance_0045f730(q, arg);
    self->renderInst_px = q->px;
    sharedCountAssign_004025b0(&self->renderInst_pn, &q->pn);

    std::string name("Render");
    typedef void (__thiscall *SetNameFn)(void*, std::string*);
    void** ivt = *(void***)self->renderInst_px;
    ((SetNameFn)ivt[1])(self->renderInst_px, &name);

    instanceSetParent_0055a8f0(self->renderInst_px, parent);
    instanceAttach_005ca240(self->renderInst_px, self->attachArg);
    runServiceAddRunView_005557c0(self->runService_px, &self->runView);

    dataModelLockDtor_005773c0(lock);

    if (self->hwnd)
        InvalidateRect((HWND)self->hwnd, 0, 1);
}

// INFERRED: the target starts mid-function (at "call edx"), so this is a best-effort
// reconstruction of the tail of a larger routine. The register-carried state is modelled
// as parameters: esi -> self, ebx -> parent, edi -> runView.

struct SpCountedBase {
    struct VT {
        void* dtor;
        void (__fastcall *dispose)(SpCountedBase*);
        void (__fastcall *destroy)(SpCountedBase*);
    };
    VT* vt;
    volatile long useCount;
    volatile long weakCount;
};

struct SharedCount {
    SpCountedBase* pi;
};

struct SpPair {
    void* px;
    SharedCount pn;
};

struct InstanceVT {
    void* slot0;
    void (__fastcall *setName)(void* self, int unusedEdx, const std::string* name);
};

struct InstanceLike {
    InstanceVT* vt;
};

extern "C" int fn_0045f730(int a1, int a2);
extern "C" int __fastcall fn_005ca240(void* self, int unusedEdx, int a1);
// INFERRED: RBX::Instance::setParent, RunService::addRunView, DataModel::Lock::~Lock
extern "C" void __fastcall fn_00402_shared_count_assign(void* self, int unusedEdx, const void* other);
extern "C" void __fastcall fn_0055a8f0(void* self, int unusedEdx, void* parent);
extern "C" void __fastcall fn_005557c0(void* self, int unusedEdx, void* runView);
extern "C" void __fastcall fn_005773c0(void* lock);

extern "C" void fn_0045faf0(char* self, void* parent, void* runView, int arg0, int arg1)
{
    SharedCount tmp;
    char lock[8];
    SpPair* r = (SpPair*)fn_0045f730((int)&tmp, arg0);

    *(void**)(self + 0x64) = r->px;
    fn_00402_shared_count_assign(self + 0x68, 0, &r->pn);

    SpCountedBase* pi = tmp.pi;
    if (pi) {
        if (InterlockedDecrement(&pi->useCount) == 0) {
            pi->vt->dispose(pi);
            if (InterlockedDecrement(&pi->weakCount) == 0)
                pi->vt->destroy(pi);
        }
    }

    {
        std::string name("Render");
        InstanceLike* inst = *(InstanceLike**)(self + 0x64);
        inst->vt->setName(inst, 0, &name);
    }

    fn_0055a8f0(*(void**)(self + 0x64), 0, parent);
    fn_005ca240(*(void**)(self + 0x64), 0, *(int*)(self + 0x98));
    fn_005557c0(*(void**)(self + 0x78), 0, runView);
    fn_005773c0(lock);

    HWND hwnd = *(HWND*)(self + 0x20);
    if (hwnd)
        InvalidateRect(hwnd, 0, TRUE);
}

// INFERRED: this-adjusting thunk (ecx -= 0x28, tail jump to 0x4690d0); return type unknown, void assumed.
extern "C" void __fastcall fn_004690d0(char* self, int unusedEdx);

extern "C" void __fastcall fn_004690b0(char* self, int unusedEdx)
{
    fn_004690d0(self - 0x28, unusedEdx);
}
