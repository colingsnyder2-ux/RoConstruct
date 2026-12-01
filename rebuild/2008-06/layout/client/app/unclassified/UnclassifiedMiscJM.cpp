// =============================================================================
// AutoRecover_005529b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005529b0.cpp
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

namespace G3D { const double& inf(); }

// INFERRED: 8-byte iterator pair (ConvexHull-like container iterator)
struct Fn5529b0Iter { int a; int b; };

extern "C" Fn5529b0Iter* __fastcall fn_00540660(void* self, int unusedEdx, Fn5529b0Iter* out);
extern "C" Fn5529b0Iter* __fastcall fn_00540630(void* self, int unusedEdx, Fn5529b0Iter* out);
extern "C" void* __fastcall fn_00541180(Fn5529b0Iter* it);
extern "C" void __fastcall fn_00541160(Fn5529b0Iter* it);
extern "C" bool __fastcall fn_00540f20(Fn5529b0Iter* it, int unusedEdx, Fn5529b0Iter* other);
extern "C" float __fastcall fn_00552e00(void* self, int unusedEdx, int a1);

extern "C" void* __fastcall fn_005529b0(char* self, int unusedEdx, int arg)
{
    void* result = 0;
    float best = (float)G3D::inf();
    Fn5529b0Iter tmp;
    Fn5529b0Iter end = *fn_00540660(self + 8, 0, &tmp);
    Fn5529b0Iter it;
    fn_00540630(self + 8, 0, &it);
    for (;; fn_00541160(&it)) {
        if (!fn_00540f20(&it, 0, &end))
            break;
        float d = fn_00552e00(fn_00541180(&it), 0, arg);
        if (best > d) {
            result = fn_00541180(&it);
            best = d;
        }
    }
    return result;
}
