// from server: 86% by GuyWithAComputer_
struct seg_00660000 {
    int f();
    char pad_0[120];
    int field_78;
    char pad_78[104];
    int field_E8;
};

int seg_00660000::f()
{
    if (field_E8 != 0)
    {
        field_E8 = 0;
        field_78 = 0;
    }
    typedef int (__thiscall *VirtualFunc)(void*);
    VirtualFunc vfunc = (VirtualFunc)(*(int*)(*(int*)this + 316));
    return vfunc(this);
}
