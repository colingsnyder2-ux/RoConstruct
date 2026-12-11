// from server: 100% by GuyWithAComputer_
struct UnknownClass
{
    int pad_0[63];
    int* field_FC;
    void func_0062f2f0();
};

void UnknownClass::func_0062f2f0()
{
    int* eax = field_FC;
    if (eax)
    {
        *(int*)((char*)eax + 0xE0) |= 1;
    }
}
