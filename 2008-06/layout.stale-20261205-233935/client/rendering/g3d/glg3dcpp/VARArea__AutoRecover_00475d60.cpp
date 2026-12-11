// =============================================================================
// VARArea__AutoRecover_00475d60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/VARArea__AutoRecover_00475d60.cpp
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

#include <windows.h>
#include <stdlib.h>
#include <string>

extern "C" void fn_0050a940(void);
extern "C" void fn_0050a9b0(void);

struct Local_475d60_Img {
    virtual ~Local_475d60_Img() {}
    volatile long references;
};

extern "C" void __fastcall fn_0045ad90(Local_475d60_Img* self);

extern unsigned long g_0096efd0;
extern int g_0096efcc;
extern bool g_0096efe1;
namespace G3D { namespace _internal { extern bool (__cdecl *_failureHook)(const char*, const std::string&, const char*, int, bool&, bool); } } // 0x94278c (real data pointer, not a toy g_ name)
extern void (__stdcall *g_0096f8e8)(int, unsigned long*);

struct Local_475d60_Ref {
    Local_475d60_Img* p;
    __forceinline ~Local_475d60_Ref() {
        if (p) {
            if (InterlockedDecrement(&p->references) == 0) {
                fn_0045ad90(p);
                if (p)
                    delete p;
            }
            p = 0;
        }
    }
};

struct Local_475d60_Base {
    __forceinline virtual ~Local_475d60_Base() {}
};

struct Local_475d60 : Local_475d60_Base {
    unsigned long padding0[2];
    Local_475d60_Ref image;
    unsigned long padding1[6];
    unsigned long size;
    unsigned long texture;
    void* memory;
    __forceinline virtual ~Local_475d60() {
        g_0096efd0 -= size;
        if (size) {
            switch (g_0096efcc) {
            case 1:
                g_0096f8e8(1, &texture);
                texture = 0;
                break;
            case 2:
                free(memory);
                memory = 0;
                break;
            default:
                if (!g_0096efe1) {
                    fn_0050a940();
                    if (G3D::_internal::_failureHook &&
                        G3D::_internal::_failureHook("false", "Fell through switch.",
                                   ".\\glg3dcpp\\VARArea.cpp", 136, g_0096efe1, true))
                        exit(-1);
                    fn_0050a9b0();
                }
                break;
            }
            size = 0;
        }
    }
};

extern "C" void __fastcall fn_00475d60(Local_475d60* self, int unusedEdx)
{
    self->Local_475d60::~Local_475d60();
}
