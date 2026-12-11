// native-flags: /O2 /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// STOPGAP 2008-06: data symbol __Inf (MSVCP90's exported `_Inf`, xmath.h _Dconst). Objs compiled without dllimport
// (numeric_limits<double>::infinity in 004a6ea0.obj, pre5961_pre5871_unplaced.lib(005e7d80.obj)) reference the plain
// `__Inf`; the link only has `__imp___Inf` (msvcprt.lib), and a data import cannot be aliased, so it is unresolved
// (address 0 -> crash). Define it locally with the IEEE +inf bit pattern. Remove once those objs are rebuilt with
// dllimport. Layout: _Dconst = union {unsigned short _Word[8]; float; double; long double} (VS2008 xmath.h);
// +inf double = 0x7FF0000000000000 -> little-endian _Word[3] = 0x7FF0.
typedef union { unsigned short _Word[8]; float _Float; double _Double; long double _Long_double; } _Dconst;
extern "C" extern const _Dconst _Inf;
extern "C" const _Dconst _Inf = { { 0, 0, 0, 0x7FF0 } };
