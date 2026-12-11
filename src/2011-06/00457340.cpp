// from server: 100% by lenkuti

extern "C" void __stdcall Function_411f60(int);

struct CRenderSettingsItem
{
    char padding[0x104];
    unsigned char value;
    void setValue(unsigned char);
};

void CRenderSettingsItem::setValue(unsigned char v)
{
    if (v != value)
    {
        value = v;
        Function_411f60(0xcb3470);
    }
}
