// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /Od /Ob0 /GS- /EHsc /MD
struct __declspec(dllimport) E { E(const char* s); ~E(); char d[8]; };
E f(int a, const char* s)
{
    return E(s);
}
