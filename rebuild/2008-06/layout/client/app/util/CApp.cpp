// =============================================================================
// CApp.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/CApp.cpp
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
#include "CApp2008.h"
#include "CRobloxApp.h"
#include "util/ContentProvider.h"
#include <iphlpapi.h>
#include <boost/scoped_ptr.hpp>
#include <atlutil.h>
#include <exception>
#include <string>
#include "v8datamodel/DebugSettings.h"
#include "util/StandardOut.h"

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

// ---- merged from CApp_RobloxAuthenticate.cpp ----
// INFERRED: free function at 0x00429360, cdecl, defined elsewhere.
long reportWorkspaceSiteError(const _GUID& guid, const std::exception& e);

// INFERRED: free function at 0x004060d0, cdecl, returns CString by hidden pointer (global namespace).
CString applicationBaseUrl();

// INFERRED: constructor at 0x004097a0 (the disassembly names it with an unrelated mangled name).
extern "C" int __fastcall fn_004097a0(void* self, int unusedEdx, const char* host);
// INFERRED: 0x004097c0 takes 3 stack args (std::string* result, url, ticket); the declared
extern "C" int __fastcall fn_004097c0(void* self, int unusedEdx, void* resultString, const char* url, const char* ticket);
// INFERRED: destructor of the object built by fn_004097a0; no stack arg is pushed in the disassembly.
extern "C" int __fastcall fn_0068b7e0(void* self, int unusedEdx);

STDMETHODIMP CApp::RobloxAuthenticate(BSTR url, BSTR ticket)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());

	RBX::StandardOut::singleton()->print(
		RBX::MESSAGE_INFO,
		"CApp::RobloxAuthenticate %s %s",
		static_cast<LPCSTR>(CString(url)),
		static_cast<LPCSTR>(CString(ticket)));

	try {
		CUrl crackedUrl;
		crackedUrl.CrackUrl(applicationBaseUrl(), 0);

		// INFERRED: 0x1c-byte authenticator object, opaque.
		char authenticator[0x1c];
		fn_004097a0(authenticator, 0, crackedUrl.GetHostName());

		// INFERRED: result string storage written by the callee, destroyed afterwards.
		union {
			char raw[sizeof(std::string)];
			double align;
		} result;
		fn_004097c0(authenticator, 0, result.raw,
			static_cast<LPCSTR>(CString(url)),
			static_cast<LPCSTR>(CString(ticket)));
		reinterpret_cast<std::string*>(result.raw)->~basic_string();

		fn_0068b7e0(authenticator, 0);
	}
	catch (std::exception& e) {
		return reportWorkspaceSiteError(CLSID_App, e);
	}

	return S_OK;
}
