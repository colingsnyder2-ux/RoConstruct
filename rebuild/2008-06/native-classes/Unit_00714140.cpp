// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP local-class-name server-exact unit copy of src/2008-06/00714140.cpp for 00714140
// from server: 100% by auto
struct I_func_00714140 {
    char pad[324];
    int m_x;
};
struct S_func_00714140 {
    char pad[176];
    I_func_00714140* m_p;
    int f();
};
int S_func_00714140::f()
{
    return m_p->m_x;
}
