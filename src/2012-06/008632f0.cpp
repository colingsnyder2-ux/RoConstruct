// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
typedef void *HANDLE;
extern "C" __declspec(dllimport) HANDLE __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall DuplicateHandle(HANDLE, HANDLE, HANDLE, HANDLE *, unsigned long, int, unsigned long);
struct __declspec(dllimport) Exc { Exc(); virtual ~Exc(); char d[12]; };
HANDLE f(HANDLE h){ HANDLE p = GetCurrentProcess(); HANDLE r = 0; if (!DuplicateHandle(p, h, p, &r, 0, 0, 2)) throw Exc(); return r; }
