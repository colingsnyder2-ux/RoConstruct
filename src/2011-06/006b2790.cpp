// from server: 100% by lenkuti

struct GuiButton
{
    void SetFlag(int, unsigned char value);
};

void GuiButton::SetFlag(int, unsigned char value)
{
    *(unsigned char*)((char*)this + 0x180) = value;
}
