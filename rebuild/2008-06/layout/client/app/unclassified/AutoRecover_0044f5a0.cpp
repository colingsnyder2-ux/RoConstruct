// =============================================================================
// AutoRecover_0044f5a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0044f5a0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afxwin.h>

// INFERRED: no class header was provided, so the classes are declared locally.
// INFERRED: CSaveToRobloxDialog derives from the MFC CDialog (names and /D_AFXDLL suggest it).
// Its constructor and destructor (??1CSaveToRobloxDialog@@UAE@XZ at 0x45fe20)
// are declared but not defined here.
// The target is the compiler-generated vector deleting destructor of
// CPublishAsPlaceDialog: an inlined, empty ~CPublishAsPlaceDialog that calls
// the base destructor, then the optional global operator delete.

class CSaveToRobloxDialog : public CDialog
{
public:
    CSaveToRobloxDialog();
    virtual ~CSaveToRobloxDialog();
};

class CPublishAsPlaceDialog : public CSaveToRobloxDialog
{
public:
    CPublishAsPlaceDialog();
    virtual ~CPublishAsPlaceDialog() {}
};

// INFERRED: defining the constructor out of line makes this translation unit
// emit the vtable, and with it the deleting destructor (the target).
CPublishAsPlaceDialog::CPublishAsPlaceDialog()
{
}
