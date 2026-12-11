// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) Str { Str(const char*); ~Str(); char d[28]; };
struct S {
    char pad[0x40];
    bool flag;
    Str f();
};
Str S::f()
{
    return Str(flag ? "GrabRotateCursor" : "DragCursor");
}
