// =============================================================================
// AutoRecover_0045faf0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045faf0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the target starts mid-function (at "call edx"), so this is a best-effort
#include <windows.h>
#include <string>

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
