// =============================================================================
// AutoRecover_0045fef0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045fef0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no class headers were provided, so the layout below is a minimal stand-in.
// The primary vptr is at +0 and a secondary base with its own vptr sits at +0x74.
// The code at 0x45fef0 is the compiler-generated scalar deleting destructor, so it is
// produced from the user-declared virtual destructor, not written out by hand.

struct CRobloxDHtmlDialogBase0 {
    virtual void vf0() {}
    char pad[0x74 - 4];
};

struct CRobloxDHtmlDialogBase1 {
    virtual void vf1() {}
};

class CRobloxDHtmlDialog : public CRobloxDHtmlDialogBase0, public CRobloxDHtmlDialogBase1 {
public:
    CRobloxDHtmlDialog() {}
    virtual ~CRobloxDHtmlDialog(); // defined elsewhere (0x401050)
};

class CSaveToRobloxDialog : public CRobloxDHtmlDialog {
public:
    CSaveToRobloxDialog();
    virtual ~CSaveToRobloxDialog();
};

CSaveToRobloxDialog::CSaveToRobloxDialog() {}

CSaveToRobloxDialog::~CSaveToRobloxDialog() {}
