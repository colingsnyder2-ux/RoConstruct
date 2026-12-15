// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP local-class-name server-exact unit copy of src/2008-06/004117b0.cpp for 004117b0
// from server: 100% by auto
struct S_func_004117b0 {
    char pad0[272];
    int m_x;
    int* f();
};
int* S_func_004117b0::f()
{
    return &m_x;
}
