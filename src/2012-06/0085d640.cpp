// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct D {
    char pad0[0x14];
    char** gf;
    char pad1[0x24 - 0x18];
    char** gn;
    char pad2[0x34 - 0x28];
    int* gc;
    char pad3[0xa4 - 0x38];
    char* base;
    int size;
    int pad4;
    unsigned m;
    void setg(char* f, char* n, char* l) { *gf = f; *gn = n; *gc = (int)(l - n); }
    bool bit() const { return (unsigned char)(m >> 1) & 1; }
    void f();
};
void D::f()
{
    bool b = ((m >> 1) & 1) != 0;
    if (b) setg(base, base, base + size); else setg(0, 0, 0);
}

