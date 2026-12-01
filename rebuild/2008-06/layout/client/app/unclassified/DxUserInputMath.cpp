// =============================================================================
// DxUserInputMath.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/DxUserInputMath.cpp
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

#define NOMINMAX
#include <algorithm>

// INFERRED: constants at 0x819bac and 0x81c434 are read-only floats (0.5f and a bias).
extern const float g_00819bac;
extern const float g_0081c434;
void fn_0046a010(float* a, float* b, float* c, float* d, int n, float z);   // 0046a010

// 0046a130: INFERRED: four Vector2-like pointers (only the y slot is used); c.y = max(...) through std::max (ref-returning).
void fn_0046a130(float* a, float* b, float* c, float* d)
{
    float t = a[1] + c[1];
    fn_0046a010(a, b, c, d, 6, 0.0f);
    b[1] = 0.0f;
    c[1] = t;
    c[1] = (std::max)(-(d[1] * g_00819bac - g_0081c434), c[1]);
}

// 00469340: INFERRED: converts one device axis sample (axis index, value) into a Vector2 whose x (axis 0) or y (axis 1)
struct DxAxisSample { int axis; int value; };   // INFERRED: two dwords read at +0 (axis) and +4 (value)
struct DxAxisVector { float x; float y; };      // INFERRED: matches G3D::Vector2
void __cdecl sub_00469340(DxAxisVector* result, const DxAxisSample* sample)
{
    result->x = 0.0f;
    if (sample->axis == 0) {
        result->y = 0.0f;
        result->x = (float)sample->value;
    } else {
        result->y = 0.0f;
        result->y = (float)sample->value;
    }
}
