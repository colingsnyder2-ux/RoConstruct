// =============================================================================
// AutoRecover_00401de0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00401de0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
