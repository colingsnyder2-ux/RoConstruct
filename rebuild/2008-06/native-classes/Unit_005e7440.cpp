// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /D_MBCS /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP local-class-name server-exact unit copy of src/2008-06/005e7440.cpp for 005e7440
// from server: 100% by auto
struct S_func_005e7440 {
    char pad0[8];
    int m_x;
    int* f();
};
int* S_func_005e7440::f()
{
    return &m_x;
}
