// EXACT (nc_build 005a1030 ?createImpl 100.00; fresh-class analog, not the original declarations). Former STOPGAP: functional rewrite.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 005a1030 (RBX::PartTool): allocate a 0x28-byte object whose vtable is at 0x833840 and which stores two Vec
// (+8 and +0x18), hand it back through the sret Owner. Fresh local class with its own vtable replaces the
// private-member vendor header that blocked autofill (C2248); slots other than the destructor are unknown.
// INFERRED: Owner must be non-POD (sret in the target, which returns the sret pointer in eax); ~Owner is left undefined.
struct Vec { float x, y, z; };
struct Owner {
    void* p;
    Owner(void* q) : p(q) {}
    ~Owner();  // INFERRED: owning pointer wrapper; never called here
};
struct ToolImpl {  // INFERRED: 0x28 bytes, Vec at +8 and +0x18
    virtual ~ToolImpl() {}
    int unk4;
    Vec a;
    int unk14;
    Vec b;
    int unk24;
    ToolImpl(const Vec& va, const Vec& vb) : a(va), b(vb) {}
};

Owner __cdecl createImpl(Vec a, Vec b) {
    return Owner(new ToolImpl(a, b));
}
