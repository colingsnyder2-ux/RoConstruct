// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
#define f f_006b5ba0
#define S_func_006b5ba0 S_func_006b5ba0_006b5ba0
// STOPGAP local-class-name server-exact unit copy of src/2008-06/006b5ba0.cpp for 006b5ba0
// from server: 100% by auto
struct I_func_006b5ba0 {
    char pad[44];
    int m_x;
};
struct S_func_006b5ba0 {
    char pad[252];
    I_func_006b5ba0* m_p;
    int f();
};
int S_func_006b5ba0::f()
{
    return m_p->m_x;
}
