// from server: 92% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct VBase { int h(); };
struct B2 : virtual VBase { };
extern bool g_flag;
extern int g_obj;
struct VMegaClusterInstance {
    char pad[0x84];
    B2 sub;
    int* FactoryProduct();
};
int* VMegaClusterInstance::FactoryProduct()
{
    if (g_flag) return &g_obj;
    return (int*)sub.h();
}
