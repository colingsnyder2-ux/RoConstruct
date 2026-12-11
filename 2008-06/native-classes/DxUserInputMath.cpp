// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#define NOMINMAX
#include <algorithm>

// INFERRED: constants at 0x819bac and 0x81c434 are read-only floats (0.5f and a bias).
extern const float g_00819bac;
extern const float g_0081c434;
void fn_0046a010(float* a, float* b, float* c, float* d, int n, float z);   // 0046a010

// 0046a130 PARKED at 93% (121 vs 115 B): target keeps v live in st0 (`fst [esp+0x18]; fcomp [esi+4]; test ah,5; jp`); rejected: max(c,v) 84%, max(v,c) 93%, max(-expr,c) 93% (all emit fld/fld/fcompp + test ah,0x41).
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
// carries the value; shape from the byte-exact mined analog src/2008-06/00469340.cpp, names ours.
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
