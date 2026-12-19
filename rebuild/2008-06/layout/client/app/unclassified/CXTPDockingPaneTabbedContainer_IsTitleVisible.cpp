// =============================================================================
// AutoRecover_0075da80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTPDockingPaneTabbedContainer_IsTitleVisible.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

typedef unsigned long DWORD;

class CXTPDockingPanePaintManager {
public:
    char pad[0x2c];
    int m_bShowCaption; // INFERRED: offset 0x2c tested by the target
};

class CXTPDockingPane {
public:
    DWORD GetOptions() const;
};

class CXTPDockingPaneBase {
public:
    CXTPDockingPanePaintManager* GetPaintManager() const;
    char pad[0x144]; // INFERRED: fills to 0x198 in the container
};

// INFERRED: layout stub; the real header is not available. Base subobject sits at 0x54.
struct TabbedContainerPrefix { char pad[0x54]; };

class CXTPDockingPaneTabbedContainer : public TabbedContainerPrefix, public CXTPDockingPaneBase {
public:
    int IsTitleVisible() const;
    int m_198;
    char pad2[8];
    CXTPDockingPane* m_pSelectedPane; // 0x1a4
};

int CXTPDockingPaneTabbedContainer::IsTitleVisible() const
{
    if (m_198 && m_pSelectedPane &&
        !(m_pSelectedPane->GetOptions() & 8) &&
        GetPaintManager()->m_bShowCaption)
        return 1;
    return 0;
}
