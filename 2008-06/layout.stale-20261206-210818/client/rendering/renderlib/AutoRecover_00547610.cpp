// =============================================================================
// AutoRecover_00547610.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/AutoRecover_00547610.cpp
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

// INFERRED: no verified header available for the G3D/RBX types here, so every callee

struct Ptr { void* p; };  // INFERRED: G3D::ReferenceCountedPointer<T> is one pointer
struct V3 { float x, y, z; };

extern "C" {
void* fn_006a0920(int size);
void* __fastcall fn_00548570(void* self, int edx);
void* __fastcall fn_004e6030(void* self, int edx, void* p);
void __fastcall fn_0054c1d0(void* self, int edx, void* out);
void __fastcall fn_004377b0(void* self, int edx);
void __fastcall fn_00547440(void* self, int edx, void* a, void* b, void* c);
void* __fastcall fn_004dd2e0(void* self, int edx, int prim);
void __fastcall fn_0054ae90(void* self, int edx, int a);
void __fastcall fn_00553850(void* self, int edx, void* out);
void __fastcall fn_00542710(void* self, int edx);
void* __fastcall fn_00542990(void* self, int edx);
void __fastcall fn_00548f80(void* self, int edx, void* a, float b);
void __fastcall fn_00502a70(void* self, int edx);
void __fastcall fn_0054bf70(void* self, int edx);
void* __fastcall fn_0054bfc0(void* self, int edx, int a);
void* __fastcall fn_0054bf90(void* self, int edx);
void* __fastcall fn_0054c030(void* self, int edx, int a);
void* __fastcall fn_0054c000(void* self, int edx);
void* __fastcall fn_004f0820(void* self, int edx, void* other);
}

extern "C" Ptr* fn_00547610(Ptr* result, void* a, void* frame, float* outRadius)
{
    void* raw = fn_006a0920(0x88);
    void* mesh = raw ? fn_00548570(raw, 0) : 0;
    Ptr meshPtr;
    fn_004e6030(&meshPtr, 0, mesh);

    char bounds[12];
    fn_0054c1d0(a, 0, bounds);
    V3 lo, hi;
    fn_004377b0(&lo, 0);
    fn_004377b0(&hi, 0);
    fn_00547440(a, 0, &lo, &hi, 0);

    *outRadius = 0;
    for (int pass = 0; pass < 1; ++pass) {
        void* lraw = fn_006a0920(0x28);
        void* level = lraw ? fn_004dd2e0(lraw, 0, 5) : 0;
        Ptr levelPtr;
        fn_004e6030(&levelPtr, 0, level);
        fn_00502a70(&levelPtr, 0);
    }

    fn_004f0820(result, 0, &meshPtr);
    fn_00502a70(&meshPtr, 0);
    return result;
}
