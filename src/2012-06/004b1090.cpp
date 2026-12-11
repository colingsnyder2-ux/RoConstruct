// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
unsigned char g_flag = 0;
void __cdecl trace(int, const char*, int);
long __stdcall f(void*, void*)
{
    if (g_flag)
        trace(g_flag, "CWorkspace::Write", 0);
    return 0x80004005L;
}