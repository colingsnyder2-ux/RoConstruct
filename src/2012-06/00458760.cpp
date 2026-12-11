// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
struct XItem
{
    static int __stdcall Compare(const float* a, const float* b);
};

int __stdcall XItem::Compare(const float* a, const float* b)
{
    return *a == *b;
}