// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
extern "C" {
    extern void (__stdcall *EnterCriticalSection)(void *);
    extern void (__stdcall *LeaveCriticalSection)(void *);
    extern unsigned long (__stdcall *WaitForSingleObject)(void *, unsigned long);
    extern int (__stdcall *ReleaseMutex)(void *);
}

struct S {
    void *handle;
    bool criticalSection;
    unsigned int count;
    void lock();
};

void S::lock()
{
    if (criticalSection)
        EnterCriticalSection(handle);
    else
        WaitForSingleObject(handle, 0xFFFFFFFFUL);

    ++count;
    if (count > 1) {
        if (criticalSection)
            LeaveCriticalSection(handle);
        else
            ReleaseMutex(handle);
    }
}
// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
