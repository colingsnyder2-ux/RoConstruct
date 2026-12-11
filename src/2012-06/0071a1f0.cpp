// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) Str { Str(); Str(const Str&); ~Str(); char d[28]; };
struct G {
    char pad[0x94];
    int flag;
    char pad2[0xc0 - 0x98];
    Str s;
    Str f();
};
Str G::f()
{
    if (flag == 0) return s;
    return Str();
}
