// =============================================================================
// HttpTrustCheck.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/HttpTrustCheck.cpp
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

#define _SCL_SECURE_NO_DEPRECATE
#include "util/Http.h"
#include <boost/thread/once.hpp>
#include <windows.h>
#include <atlutil.h>

namespace RBX
{
extern bool skipTrustCheck;
extern boost::once_flag trustCheckOnce;
void initializeTrustCheck();

	bool Http::trustCheck(const char* url)
	{
		boost::call_once(&initializeTrustCheck, trustCheckOnce);
		if (skipTrustCheck)
			return true;

		if (ATL::CString("about:blank") == url)
			return true;

		if (isRobloxSite(url))
			return true;

		if (isScript(url))
			return true;

		ATL::CUrl crack;
		crack.CrackUrl(url);
		switch (crack.GetScheme())
		{
		case ATL_URL_SCHEME_FTP:
		case ATL_URL_SCHEME_HTTP:
		case ATL_URL_SCHEME_HTTPS:
			return false;
		default:
		{
			ATL::CString sUrl = url;
			sUrl.Replace("%20", " ");
			if (sUrl.Find("res://") == 0)
			{
				if (sUrl.Find("res://mshtml.dll") == 0) return true;
				if (sUrl.Find("res://ieframe.dll") == 0) return true;
				if (sUrl.Find("res://shdoclc.dll") == 0) return true;
				TCHAR module[_MAX_PATH];
				if (GetModuleFileName(NULL, module, _MAX_PATH))
				{
					ATL::CString strResourceURL;
					strResourceURL.Format(_T("res://%s"), module);
					if (sUrl.Find(strResourceURL) == 0) return true;
				}
			}
			return false;
		}
		}
	}

}
