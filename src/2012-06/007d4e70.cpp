// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct V3 { int a, b, c; };
struct S {
    char pad[8];
    char* data;
    V3 f(void* v);
};
V3 S::f(void* v)
{
    int off = v ? (int)v - 0x1c : 0;
    return *(V3*)(data + off);
}
