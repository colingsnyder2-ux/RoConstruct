// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE
struct S
{
    char pad[0x70];
    bool flag;
    float get() const;
};
float S::get() const { return flag ? 0.03125f : 1.0f; }