// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern volatile long refs;
extern void* h;
void __cdecl f()
{
    if (!InterlockedDecrement(&refs)) {
        if (h) { CloseHandle(h); h = 0; }
    }
}
