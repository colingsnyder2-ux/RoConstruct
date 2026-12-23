// =============================================================================
// SecureHtmlAdSyndicator.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/SecureHtmlAdSyndicator.cpp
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

#include <afxwin.h>
#include <atlutil.h>
#include "util/Http.h"
#include <G3D/format.h>

CString applicationBaseUrl();

bool isAdSyndicator(const char* address)
{
    ATL::CUrl parsed;
    parsed.CrackUrl(address);
    ATL::ATL_URL_SCHEME scheme = parsed.GetScheme();
    if (scheme != ATL::ATL_URL_SCHEME_FTP && (scheme <= ATL::ATL_URL_SCHEME_GOPHER || scheme > ATL::ATL_URL_SCHEME_HTTPS))
        return false;
    CString host(parsed.GetHostName());
    host.MakeLower();
    static std::string query = static_cast<LPCSTR>(applicationBaseUrl() + "/IDE/IsAdSyndicator.ashx?site=%s");
    RBX::Http request(G3D::format(query.c_str(), static_cast<LPCSTR>(host)).c_str());
    try {
        std::string result;
        request.get(result);
        return result == "true";
    } catch (...) {
        return false;
    }
}
