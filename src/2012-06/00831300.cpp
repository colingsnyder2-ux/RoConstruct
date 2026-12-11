// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
void** __cdecl f(void** first, void** last, void** dest)
{
    void** l = last;
    while (first != l)
        *--dest = *--l;
    return dest;
}