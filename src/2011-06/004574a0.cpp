// from server: 100% by lenkuti

struct CRenderSettingsItem
{
    int value;
    void SetValue(int);
};

extern "C" void __stdcall Target(int);

void CRenderSettingsItem::SetValue(int value)
{
    if (value != *(int*)((char*)this + 0x9c))
    {
        *(int*)((char*)this + 0x9c) = value;
        Target(0xcb364c);
    }
}


