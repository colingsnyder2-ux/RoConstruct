// INFERRED: no class headers were available, so the hierarchy below is a stand-in.
// The target is a compiler-generated `vector deleting destructor'`adjustor{20}' thunk:
//   sub ecx, 14h ; jmp DescribedCreatable<Hat,Accoutrement,&sHat>::`vector deleting destructor'
// It is emitted as an entry of the secondary vftable (subobject at offset 20) of
// DescribedCreatable<Hat,Accoutrement,&sHat>. The explicit instantiation below
// instantiates the (inline) constructor and destructor, which emits the vftables
// and therefore the adjustor thunk.

namespace RBX {

extern const char* const sHat;

class Hat;

// INFERRED: primary polymorphic base, vptr plus 16 bytes of data, so the next base is at offset 20.
struct PrimaryBase {
    virtual ~PrimaryBase() {}
    int pad[4];
};

// INFERRED: secondary polymorphic base at offset 20 with a virtual destructor.
struct SecondaryBase {
    virtual ~SecondaryBase() {}
    int pad2;
};

class Accoutrement : public PrimaryBase, public SecondaryBase {
public:
    Accoutrement() {}
    virtual ~Accoutrement() {}
};

template<class T, class Base, const char* const* Name>
class DescribedCreatable : public Base {
public:
    DescribedCreatable() {}
    virtual ~DescribedCreatable() {}
};

} // namespace RBX

// Explicit instantiation forces emission of the constructor, destructor, vftables and thunk.
template class RBX::DescribedCreatable<RBX::Hat, RBX::Accoutrement, &RBX::sHat>;

#include <windows.h>

// ATL CRegParser::CParseBuffer layout
struct CParseBuffer {
    int m_nPos;      // +0
    int m_nBufSize;  // +4
    char* m_pBuf;    // +8
};

extern "C" int fn_00401810(char* dst, unsigned size, const char* src, unsigned count); // Checked::tcsncpy_s (cdecl)

extern "C" int __fastcall fn_00401de0(CParseBuffer* self, int unusedEdx, const char* pch, int nChars)
{
    int newSize = self->m_nPos + nChars + 1;
    if (newSize <= self->m_nPos || newSize <= nChars)
        return 0;

    if (newSize >= self->m_nBufSize) {
        do {
            if (self->m_nBufSize > 0x3fffffff)
                return 0;
            self->m_nBufSize *= 2;
        } while (newSize >= self->m_nBufSize);

        // INFERRED: ATL AtlMultiply(size_t) 64-bit overflow check on m_nBufSize * sizeof(char);
        // old buffer pointer read before the check to match the original load scheduling
        char* pOld = self->m_pBuf;
        unsigned long long ull = (unsigned long long)(unsigned)self->m_nBufSize * (unsigned long long)sizeof(char);
        if (ull > 0xFFFFFFFFull)
            return 0;
        char* pTemp = (char*)CoTaskMemRealloc(pOld, (ULONG)ull);
        if (pTemp == 0)
            return 0;
        self->m_pBuf = pTemp;
    }

    if (self->m_nPos < 0 || self->m_nPos >= self->m_nBufSize)
        return 0;
    if (self->m_nBufSize - self->m_nPos > self->m_nBufSize)
        return 0;

    fn_00401810(self->m_pBuf + self->m_nPos, self->m_nBufSize - self->m_nPos, pch, nChars);
    self->m_nPos += nChars;
    self->m_pBuf[self->m_nPos] = 0;
    return 1;
}

// INFERRED: body of ATL::CRegParser::ChToByte (atl-8.0 atl.cpp), emitted
// directly under the fixed fn_<address> C-linkage name.
extern "C" unsigned char fn_00401f50(const char ch)
{
    switch (ch) {
    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
        return (unsigned char)(ch - '0');
    case 'A': case 'B': case 'C':
    case 'D': case 'E': case 'F':
        return (unsigned char)(10 + (ch - 'A'));
    case 'a': case 'b': case 'c':
    case 'd': case 'e': case 'f':
        return (unsigned char)(10 + (ch - 'a'));
    default:
        // ATLASSERT(FALSE) compiled out in release
        return 0;
    }
}

// ATL CRegParser::SkipWhiteSpace analog: advance past space/tab/CR/LF.

// INFERRED: ATL CRegParser, m_pchCur at offset 0 (binary reads [ecx] as the cursor)
struct CRegParser {
    char* m_pchCur;
};

extern "C" void __fastcall fn_00402000(CRegParser* self, int unusedEdx)
{
    for (;;) {
        switch (*self->m_pchCur) {
        case ' ':
        case '\t':
        case '\n':
        case '\r':
            self->m_pchCur = ::CharNextA(self->m_pchCur);
            continue;
        default:
            return;
        }
    }
}

// INFERRED: table of 12 key-name strings at 0x80add8 (ATL CRegParser never-delete list)
extern "C" const char* const g_0080add8[12];

// INFERRED: ATL CRegParser::CanForceRemoveKey shape; returns 0 on match, 1 otherwise
extern "C" int __stdcall fn_00402190(const char* lpszKey)
{
    for (int i = 0; i < 12; i++)
    {
        if (!lstrcmpiA(lpszKey, g_0080add8[i]))
            return 0;
    }
    return 1;
}

// INFERRED: no CRegParser header was available, so the ATL member
// CRegParser::HasSubKeys(HKEY) is defined as an extern "C" fastcall function
// with the object pointer first and a dummy edx argument.
extern "C" BOOL __fastcall fn_004021d0(void* self, int unusedEdx, HKEY hkey)
{
    DWORD dwSubKeys = 0;
    LONG lRes = RegQueryInfoKeyA(hkey, NULL, NULL, NULL, &dwSubKeys,
                                 NULL, NULL, NULL, NULL, NULL, NULL, NULL);
    if (lRes != ERROR_SUCCESS)
        return FALSE;
    return dwSubKeys > 0;
}

// INFERRED: the class is unknown; the code returns whether the first dword member is non-null.
struct Unknown402410 {
    void* ptr;
};

extern "C" bool __fastcall fn_00402410(Unknown402410* self, int unusedEdx)
{
    return self->ptr != 0;
}

// INFERRED: layout of CComPolyObject<CAxHostWindow>: vptr at +0, m_dwRef at +4,
// virtual slot 3 (+0xc) is the deleting destructor (after QueryInterface/AddRef/Release).
struct PolyObj {
    virtual long __stdcall QueryInterface_(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef_();
    virtual unsigned long __stdcall Release_();
    virtual ~PolyObj();
    long m_dwRef;
};

// INFERRED: CComSingleThreadModel::Decrement works through a long* (hides the
// non-null knowledge of the object pointer so the delete keeps its null test).
static inline long Decrement(long* p)
{
    return --(*p);
}

extern "C" unsigned long __stdcall fn_004028c0(PolyObj* self)
{
    unsigned long l = (unsigned long)Decrement(&self->m_dwRef);
    if (l == 0)
        delete self;
    return l;
}

#include <string>

// INFERRED: The string begins four bytes into the object.
struct Local_00413460 {
    char prefix[4];
    std::string value;
};

// INFERRED: The required cdecl signature passes self on the stack.
// The disassembly instead receives the object in ECX, so this cannot match its ABI.
extern "C" void __fastcall fn_00413460(Local_00413460* self, int)
{
    self->value.~basic_string();
}
