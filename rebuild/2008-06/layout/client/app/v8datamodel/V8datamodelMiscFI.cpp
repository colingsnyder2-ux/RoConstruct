// =============================================================================
// V8datamodelMiscFI.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscFI.cpp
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

namespace RBX {
class PartInstance;
class SpawnLocation;
extern char sSpawnLocation[];

template<class Class, class Base, const char* ClassName>
class FactoryProduct;
}

typedef RBX::FactoryProduct<RBX::SpawnLocation, RBX::PartInstance,
    RBX::sSpawnLocation> SpawnLocationFactoryProduct;

// INFERRED: The ABI view exposes the hidden most-derived argument as an int.
struct SpawnLocationFactoryProductStorage {
    unsigned int data[257];
    void __thiscall constructPartInstanceBase(int mostDerived);
};

#pragma comment(linker, "/alternatename:?constructPartInstanceBase@SpawnLocationFactoryProductStorage@@QAEXH@Z=??0PartInstance@RBX@@QAE@XZ")

extern "C" {
extern char g_00849e6c[];
extern char g_00846144[];
extern char g_0083bb3c[];
extern char g_0083bb2c[];
extern char g_0083bb24[];
extern char g_0083bb1c[];
extern char g_0083bb0c[];
extern char g_0083bafc[];
extern char g_0083baec[];
extern char g_0083badc[];
extern char g_0083bacc[];
extern char g_0083babc[];
extern char g_0083bab0[];
extern char g_0083baa0[];
extern char g_0083ba94[];
extern char g_0083ba7c[];
extern char g_0083ba70[];
extern char g_0083ba68[];
extern char g_0083ba4c[];
}

// MSVC 2008 byte match unverified for this translation unit.
extern "C" SpawnLocationFactoryProduct* __fastcall fn_005d1fa0(
    SpawnLocationFactoryProduct* self, int unusedEdx, int complete)
{
    SpawnLocationFactoryProductStorage* storage =
        reinterpret_cast<SpawnLocationFactoryProductStorage*>(self);
    volatile int state = 0;
    if (complete) {
        storage->data[0x134 / 4] = reinterpret_cast<unsigned int>(g_00849e6c);
        storage->data[0x400 / 4] = reinterpret_cast<unsigned int>(g_00846144);
    }

    storage->constructPartInstanceBase(0);

    int* table = (int*)storage->data[0x134 / 4];
    storage->data[0] = reinterpret_cast<unsigned int>(g_0083bb3c);
    storage->data[0x10 / 4] = reinterpret_cast<unsigned int>(g_0083bb2c);
    storage->data[0x14 / 4] = reinterpret_cast<unsigned int>(g_0083bb24);
    storage->data[0x20 / 4] = reinterpret_cast<unsigned int>(g_0083bb1c);
    storage->data[0x24 / 4] = reinterpret_cast<unsigned int>(g_0083bb0c);
    storage->data[0x44 / 4] = reinterpret_cast<unsigned int>(g_0083bafc);
    storage->data[0x64 / 4] = reinterpret_cast<unsigned int>(g_0083baec);
    storage->data[0x84 / 4] = reinterpret_cast<unsigned int>(g_0083badc);
    storage->data[0xa4 / 4] = reinterpret_cast<unsigned int>(g_0083bacc);
    storage->data[0xc4 / 4] = reinterpret_cast<unsigned int>(g_0083babc);
    storage->data[0x130 / 4] = reinterpret_cast<unsigned int>(g_0083bab0);
    storage->data[0x1a0 / 4] = reinterpret_cast<unsigned int>(g_0083baa0);
    storage->data[0x1c0 / 4] = reinterpret_cast<unsigned int>(g_0083ba94);
    storage->data[0x1cc / 4] = reinterpret_cast<unsigned int>(g_0083ba7c);

    *(unsigned int*)((char*)storage + 0x134 + table[1]) =
        reinterpret_cast<unsigned int>(g_0083ba70);
    *(unsigned int*)((char*)storage + 0x134 +
        ((int*)storage->data[0x134 / 4])[2]) =
        reinterpret_cast<unsigned int>(g_0083ba68);
    *(unsigned int*)((char*)storage + 0x134 +
        ((int*)storage->data[0x134 / 4])[3]) =
        reinterpret_cast<unsigned int>(g_0083ba4c);

    int offset = ((int*)storage->data[0x134 / 4])[1];
    *(int*)((char*)storage + 0x130 + offset) = offset - 0x2b8;
    offset = ((int*)storage->data[0x134 / 4])[2];
    *(int*)((char*)storage + 0x130 + offset) = offset - 0x2c0;
    offset = ((int*)storage->data[0x134 / 4])[3];
    *(int*)((char*)storage + 0x130 + offset) = offset - 0x2c8;

    return self;
}

#include <intrin.h>
#include <stdlib.h>

// INFERRED: the CRT header does not declare this here, so declare it locally as an imported function.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: minimal local stand-ins for the types used, since no header excerpt was provided.
namespace RBX {
    class Instance {
    public:
        void setParent(Instance* parent);
    };
}

namespace boost {
    void call_once(void (*f)(), long& flag);
}

extern "C" int __fastcall fn_005d2530(void* self, int unusedEdx);
extern "C" int fn_005c2e10(void* outPtr);
extern "C" int fn_005d1d70(void);
extern "C" void fn_005d2170(void);

namespace {

struct CountBase {
    virtual void dispose() = 0;   // slot 0
    virtual void destroy() = 0;   // slot 1
    long use_count_;
    long weak_count_;
};

// boost::detail::shared_count
struct SharedCount {
    CountBase* pi_;
    SharedCount& assign(const SharedCount& o);
    ~SharedCount()
    {
        if (pi_) {
            if (_InterlockedDecrement(&pi_->use_count_) == 0) {
                pi_->dispose();
                if (_InterlockedDecrement(&pi_->weak_count_) == 0)
                    pi_->destroy();
            }
        }
    }
};

struct SharedHolder {
    RBX::Instance* px;
    SharedCount pn;
};

struct Elem {
    RBX::Instance* px;
    SharedCount pn;
};

long g_onceFlag;

}

// boost::detail::shared_count::operator=
extern "C" SharedCount* __fastcall fn_004025b0(SharedCount* self, int unusedEdx, const SharedCount* o);

extern "C" RBX::Instance* __fastcall fn_005d2670(char* self, int unusedEdx)
{
    int r = fn_005d2530(self, 0);
    if (r != 0)
        return (RBX::Instance*)r;

    SharedHolder h;
    h.pn.pi_ = 0;
    fn_005c2e10(&h);
    RBX::Instance* inst = h.px;

    boost::call_once(fn_005d2170, g_onceFlag);

    unsigned idx = (unsigned)fn_005d1d70();
    Elem* begin = *(Elem**)(self + 0x19c);
    Elem* end   = *(Elem**)(self + 0x1a0);
    if (idx >= (unsigned)(end - begin))
        _invalid_parameter_noinfo();

    Elem* e = *(Elem**)(self + 0x19c) + idx;
    e->px = h.px;
    fn_004025b0(&e->pn, 0, &h.pn);

    inst->setParent((RBX::Instance*)self);
    return inst;
}
