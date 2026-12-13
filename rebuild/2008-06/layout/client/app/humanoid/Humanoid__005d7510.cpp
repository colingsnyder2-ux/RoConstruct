// from server: 100% by auto
struct S_func_005d7510 {
    char pad0[452];
    int m_x;
    int* f();
};
int* S_func_005d7510::f()
{
    return &m_x;
}
// native-profile: vendor
// native-flags: /O2 /GS- /EHsc /MD
