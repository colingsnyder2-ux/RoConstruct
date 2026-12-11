// from server: 100% by lenkuti

extern "C" void __cdecl fn_00401610(void*, void*);
extern "C" void __cdecl fn_0080b15d(void*);
extern void fn_006b6a00();

int g_00cd0818;
int g_00cd081c;
int g_00cd0820;
char g_00cd0824;

int* func_006b6a30()
{
    fn_00401610((void*)0xcd0824, (void*)0x6b6a00);
    if (!(g_00cd0820 & 1)) {
        g_00cd0820 |= 1;
        g_00cd0818 = 0;
        g_00cd081c = 0;
        fn_0080b15d((void*)0xa3c7b0);
    }
    return &g_00cd0818;
}

