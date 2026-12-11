// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Inner { void g(void* a, void* b); };
struct VAuthoringSettings {
    char pad0[16];
    Inner in;
    void* FactoryProduct(void* a, void* b);
};
void* VAuthoringSettings::FactoryProduct(void* a, void* b)
{
    volatile int z = 0;
    in.g(a, b);
    return a;
}
