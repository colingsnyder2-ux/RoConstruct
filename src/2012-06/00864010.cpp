// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Inner { char d[0x20]; Inner& operator=(const Inner&); };
struct __declspec(align(8)) S { Inner a; float f; };
void fill(S* first, S* last, const S& v)
{
    for (; first != last; ++first)
        *first = v;
}