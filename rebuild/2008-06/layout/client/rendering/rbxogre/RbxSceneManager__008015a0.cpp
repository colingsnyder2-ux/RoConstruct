// from server: 100% by auto
struct __declspec(dllimport) T_func_008015a0 { void m(); };
extern T_func_008015a0 G1_func_008015a0;
void func_008015a0()
{
    G1_func_008015a0.m();
}
// native-profile: vendor
// native-flags: /O2 /GS- /EHsc /MD
