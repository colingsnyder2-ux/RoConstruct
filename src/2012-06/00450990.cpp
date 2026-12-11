// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" __declspec(dllimport) long __stdcall InterlockedExchange(volatile long*, long);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(void*, unsigned, unsigned, long);
struct M { void put(int); };
struct S { char p0[0x20]; void* hwnd; char p1[0xfc]; volatile long flag; M m; void f(int a); };
void S::f(int a) {
    m.put(a);
    if (InterlockedExchange(&flag, 1) == 0)
        PostMessageA(hwnd, 0x465, 0, 0);
}

