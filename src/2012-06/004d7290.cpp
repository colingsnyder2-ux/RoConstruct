// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
__declspec(dllimport) void *operator new(unsigned int, int, int, int);
__declspec(dllimport) void operator delete(void *, int, int, int);
struct T { char d[0x4770]; T(void *a); };
struct F { T *f(void *a); };
T *F::f(void *a)
{
    return new (0, 0, 0) T(a);
}
