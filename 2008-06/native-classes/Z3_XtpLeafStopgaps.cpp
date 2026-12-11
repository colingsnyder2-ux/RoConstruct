// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// Z3 STOPGAP: XTP toolkit leaf functions with unit-local stand-in classes (no XTP headers in the tree). Shapes from the asm:
//   006a6f00 CXTPPopupBar getter of the pointer member at +0x1d4;   006f3be0 CXTPControls::FindControl(int) = FindControl(0, nId, 0, FALSE);
//   006f7f40 CXTPFontDC dtor: vtable store, release call on this, tail jump to the base dtor.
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
