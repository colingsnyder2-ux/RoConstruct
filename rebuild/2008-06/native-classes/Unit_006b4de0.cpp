// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
#define CXTPCommandBar CXTPCommandBar_006b4de0
// STOPGAP local-class-name server-exact unit copy of src/2008-06/006b4de0.cpp for 006b4de0
// from server: 100% by tester
struct CXTPCommandBar {
    void* GetNext();
};

void* CXTPCommandBar::GetNext()
{
    void* p = this;
    void* r = ((void* (__thiscall *)(void*))((*(void***)p)[0x194 / 4]))(p);
    if (r != 0) {
        do {
            p = r;
            r = ((void* (__thiscall *)(void*))((*(void***)p)[0x194 / 4]))(p);
        } while (r != 0);
    }
    return p;
}
