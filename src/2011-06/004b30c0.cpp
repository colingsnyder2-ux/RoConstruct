// from server: 100% by lenkuti

extern "C" void __cdecl fn_00401610(void*, void*);
extern "C" void __cdecl fn_0080b15d(void*);
extern void fn_004b3090();

int g_00cb5730;
int g_00cb5734;
int g_00cb5738;
char g_00cb573c;

int* func_004b30c0()
{
    fn_00401610((void*)0xcb573c, (void*)0x4b3090);
    if (!(g_00cb5738 & 1)) {
        g_00cb5738 |= 1;
        g_00cb5730 = 0;
        g_00cb5734 = 0;
        fn_0080b15d((void*)0xa32150);
    }
    return &g_00cb5730;
}

