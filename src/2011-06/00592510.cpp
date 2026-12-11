// from server: 100% by lenkuti

struct CRenderSettingsItem
{
    int value;
    void SetValue(int);
};

extern "C" void __stdcall Target(int);

void CRenderSettingsItem::SetValue(int value)
{
    if (value != *(int*)((char*)this + 0xa4))
    {
        *(int*)((char*)this + 0xa4) = value;
        Target(0xcbb810);
    }
}


