// from server: 100% by lenkuti

extern "C" void __stdcall Function_00411f60(int);

struct KeyframeSequence_00598310
{
    char pad0[0x6c];
    unsigned char m_dc;

    void Function_00598310(unsigned char value);
};

void KeyframeSequence_00598310::Function_00598310(unsigned char value)
{
    if (m_dc != value)
    {
        m_dc = value;
        Function_00411f60(0xcbbd90);
    }
}

