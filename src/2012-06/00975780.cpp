// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE
struct S
{
    char padding[216];
    double value;
};

int f(S *a, S *b)
{
    return a->value < b->value ? 1 : 0;
}