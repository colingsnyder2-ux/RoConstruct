// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
extern "C" void __declspec(dllimport) __stdcall LeaveCriticalSection(void *);
extern "C" int __declspec(dllimport) __stdcall ReleaseMutex(void *);

struct ContentProvider {
    int value;
    unsigned char flag;
    int count;
    void f();
};

void ContentProvider::f()
{
    if (--count != 0)
        return;

    if (flag)
        ReleaseMutex((void *)value);
    else
        LeaveCriticalSection((void *)value);
}
// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
