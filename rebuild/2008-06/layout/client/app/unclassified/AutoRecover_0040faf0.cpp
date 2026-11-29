// =============================================================================
// AutoRecover_0040faf0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0040faf0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <windows.h>
#include <ole2.h>
#include <oleidl.h>

// INFERRED: minimal class layout from XTDropSource.h (vptr at 0, ref count at +4).
class CXTDropSource : public IDropSource
{
public:
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void** ppReturn);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall QueryContinueDrag(BOOL bEsc, DWORD dwKeyState);
	virtual HRESULT __stdcall GiveFeedback(DWORD dwEffect);

protected:
	ULONG m_uiRefCount;
};

ULONG __stdcall CXTDropSource::AddRef()
{
	return ++m_uiRefCount;
}
