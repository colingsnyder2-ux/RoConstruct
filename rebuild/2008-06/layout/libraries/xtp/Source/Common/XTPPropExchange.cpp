// =============================================================================
// XTPPropExchange.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/libraries/xtp/Source/Common/XTPPropExchange.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afx.h>

// INFERRED: minimal XTP layouts; offsets from the disassembly (m_bLoading +0x28, m_pArchive +0x44).
class CXTPPropExchange
{
public:
    CXTPPropExchange();
    virtual ~CXTPPropExchange();

    char m_pad04[0x24];
    BOOL m_bLoading;
    char m_pad2C[0x18];
};

class CXTPPropExchangeArchive : public CXTPPropExchange
{
public:
    CXTPPropExchangeArchive(CArchive& ar);
    virtual ~CXTPPropExchangeArchive();

    CArchive* m_pArchive;
};

CXTPPropExchangeArchive::CXTPPropExchangeArchive(CArchive& ar)
{
    m_pArchive = &ar;
    m_bLoading = ar.IsLoading();
}
