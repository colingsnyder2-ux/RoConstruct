// from server: 100% by lenkuti

struct CRenderSettingsItem
{
    int value;
    void SetValue(int);
};

extern "C" void __stdcall Target(int);

void CRenderSettingsItem::SetValue(int value)
{
    if (value != *(int*)((char*)this + 0xd8))
    {
        *(int*)((char*)this + 0xd8) = value;
        Target(0xcb35fc);
    }
}

