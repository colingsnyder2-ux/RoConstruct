// from server: 100% by lenkuti

extern "C" void __stdcall Function_00411f60(int);

struct KeyframeSequence_005982f0
{
    char pad0[0x6e];
    unsigned char m_dc;

    void Function_005982f0(unsigned char value);
};

void KeyframeSequence_005982f0::Function_005982f0(unsigned char value)
{
    if (m_dc != value)
    {
        m_dc = value;
        Function_00411f60(0xcbbaf8);
    }
}
