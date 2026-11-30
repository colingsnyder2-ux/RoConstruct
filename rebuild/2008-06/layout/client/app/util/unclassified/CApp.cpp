// =============================================================================
// CApp.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/CApp.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afx.h>
#include "CApp2008.h"
#include "CRobloxApp.h"
#include "util/ContentProvider.h"
#include <iphlpapi.h>
#include <boost/scoped_ptr.hpp>

STDMETHODIMP CApp::get_ID(BSTR* pVal)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());

	IP_ADAPTER_INFO adapterInfo[100];
	DWORD bufferLength = sizeof(adapterInfo);
	DWORD result = GetAdaptersInfo(adapterInfo, &bufferLength);
	if (result != ERROR_SUCCESS)
		return E_FAIL;

	CComBSTR id;
	if (bufferLength > 0)
	{
		boost::scoped_ptr<RBX::MD5Hasher> hasher(RBX::MD5Hasher::create());
		for (unsigned int i = 0; i < bufferLength / sizeof(IP_ADAPTER_INFO); i++)
			hasher->addData(adapterInfo[i].AdapterName);
		id = CString(hasher->c_str());
	}

	return id.CopyTo(pVal);
}
