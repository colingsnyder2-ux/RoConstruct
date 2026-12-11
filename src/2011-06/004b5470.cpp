// from server: 100% by lenkuti

extern "C" void __cdecl fn_00401610(void*, void*);
extern "C" void __cdecl fn_0080b15d(void*);
extern void fn_004b5440();

int g_00cb5988;
int g_00cb598c;
int g_00cb5990;
char g_00cb5994;

int* func_004b5470()
{
    fn_00401610((void*)0xcb5994, (void*)0x4b5440);
    if (!(g_00cb5990 & 1)) {
        g_00cb5990 |= 1;
        g_00cb5988 = 0;
        g_00cb598c = 0;
        fn_0080b15d((void*)0xa321d0);
    }
    return &g_00cb5988;
}

