// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct GUID { unsigned long a; unsigned short b, c; unsigned char d[8]; };
extern const GUID I1, I2;
int __cdecl eq(const GUID& a, const GUID& b);
long __stdcall getif(void* self, void** ppv);
struct E { long __stdcall QI(const GUID& riid, void** ppv); };
long __stdcall E::QI(const GUID& riid, void** ppv) {
    if (!ppv) return 0x80004003;
    if (eq(riid, I1) || eq(riid, I2)) return getif(this, ppv);
    *ppv = 0;
    return 0x80004002;
}
