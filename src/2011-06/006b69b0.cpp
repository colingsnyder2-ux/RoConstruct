// from server: 100% by lenkuti

extern "C" void __cdecl fn_00401610(void*, void*);
extern "C" void __cdecl fn_0080b15d(void*);
extern void fn_006b6980();

int g_00cd0808;
int g_00cd080c;
int g_00cd0810;
char g_00cd0814;

int* func_006b69b0()
{
    fn_00401610((void*)0xcd0814, (void*)0x6b6980);
    if (!(g_00cd0810 & 1)) {
        g_00cd0810 |= 1;
        g_00cd0808 = 0;
        g_00cd080c = 0;
        fn_0080b15d((void*)0xa3c7d0);
    }
    return &g_00cd0808;
}

