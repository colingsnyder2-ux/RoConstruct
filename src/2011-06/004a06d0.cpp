// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /MD
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);

long __stdcall addReference(char* object) {
    return InterlockedIncrement(reinterpret_cast<volatile long*>(object + 0x14));
}
