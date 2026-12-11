// from server: 100% by lenkuti

extern "C" void __cdecl fn_00401610(void*, void*);
extern "C" void __cdecl fn_0080b15d(void*);
extern void fn_004358d0();

int g_00cb2728;
int g_00cb272c;
int g_00cb2730;
char g_00cb2734;

int* func_00435900()
{
    fn_00401610((void*)0xcb2734, (void*)0x4358d0);
    if (!(g_00cb2730 & 1)) {
        g_00cb2730 |= 1;
        g_00cb2728 = 0;
        g_00cb272c = 0;
        fn_0080b15d((void*)0xa30c10);
    }
    return &g_00cb2728;
}
