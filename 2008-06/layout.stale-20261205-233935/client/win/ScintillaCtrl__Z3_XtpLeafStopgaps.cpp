// =============================================================================
// ScintillaCtrl__Z3_XtpLeafStopgaps.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/ScintillaCtrl__Z3_XtpLeafStopgaps.cpp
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

// INFERRED: pad sizes / vtable-bearing bases only to place members; names are local.
#define Z3Popup CXTPPopupBar_006a6f00
#define Z3Controls CXTPControls_006f3be0
#define Z3FontDC CXTPFontDC_006f7f40
#define Z3Base CXTPBitmapDC_006f7f40
struct Z3Item;
struct Z3Popup { virtual void v(); char pad[0x1d4 - 4]; void* member; void* get() const { return member; } };
void* Z3Popup_get(const Z3Popup* p) { return p->get(); }
struct Z3Controls { Z3Item* Find(int, int, int, int) const; Z3Item* FindControl(int nId) const { return Find(0, nId, 0, 0); } };
Z3Item* Z3Controls_find(const Z3Controls* c, int id) { return c->FindControl(id); }
struct Z3Base { virtual ~Z3Base() throw(); };
struct Z3FontDC : Z3Base { void Release() throw(); __declspec(noinline) virtual ~Z3FontDC() throw() { Release(); } };
void Z3FontDC_del(Z3FontDC* p) { delete p; }
Z3FontDC* Z3FontDC_new() { return new Z3FontDC; }
