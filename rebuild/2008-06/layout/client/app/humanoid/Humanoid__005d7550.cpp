// from server: 100% by auto
struct S_func_005d7550 {
    char pad0[476];
    int m_x;
    int* f();
};
int* S_func_005d7550::f()
{
    return &m_x;
}
// native-profile: vendor
// native-flags: /O2 /GS- /EHsc /MD
