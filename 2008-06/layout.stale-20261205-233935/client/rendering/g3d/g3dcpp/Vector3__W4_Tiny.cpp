// =============================================================================
// Vector3__W4_Tiny.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__W4_Tiny.cpp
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

// STOPGAP W4: tiny functions with unit-local class stubs (layouts INFERRED from the asm only).
#include <vector>
#include <utility>
#include <list>

struct AFX_MSGMAP;
extern const AFX_MSGMAP messageMapCRobloxApp;
class CRobloxApp { protected: virtual const AFX_MSGMAP* GetMessageMap() const; };
const AFX_MSGMAP* CRobloxApp::GetMessageMap() const { return &messageMapCRobloxApp; }

class CXTPStatusBarPane { public: char pad[0x34]; int m_bVisible; int IsVisible() const; };
int CXTPStatusBarPane::IsVisible() const { return m_bVisible; }

namespace G3D { class Vector3 { public: int x, y, z; unsigned int hashCode() const; }; }
unsigned int G3D::Vector3::hashCode() const { return x + y * 37 + z * 101; }

class CWnd; class CFont;
struct IFontHost { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual int Get(CFont*); };
class CXTPFontDC { public: int m_pad0; IFontHost* m_pDC; int m_hFont; void SetFont(CFont* pFont); };
void CXTPFontDC::SetFont(CFont* pFont) {
    if (m_pDC && pFont) { int h = m_pDC->Get(pFont); if (!m_hFont && h) m_hFont = h; }
}

struct lua_State { char pad[8]; double* top; };
void lua_pushnumber(lua_State* L, double n) { double* o = L->top; *o = n; ((int*)o)[2] = 3; L->top += 2; }

typedef std::pair<unsigned, unsigned> PII;
template class std::vector<PII>;
