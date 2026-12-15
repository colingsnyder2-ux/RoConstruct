// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP local-class-name server-exact unit copy of src/2008-06/005834b0.cpp for 005834b0
// from server: 100% by auto
struct S_func_005834b0 {
    char pad0[432];
    int m_x;
    int* f();
};
int* S_func_005834b0::f()
{
    return &m_x;
}
