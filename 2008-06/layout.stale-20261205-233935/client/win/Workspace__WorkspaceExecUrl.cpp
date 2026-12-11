// =============================================================================
// Workspace__WorkspaceExecUrl.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/Workspace__WorkspaceExecUrl.cpp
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

#include <afxwin.h>
#include <atlbase.h>
#include <sstream>
#include <boost/iostreams/copy.hpp>
#include "util/NativeContentProvider.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include <G3D/format.h>

extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);
extern const CLSID workspaceSiteErrorContext;

HRESULT __stdcall CWorkspace::ExecUrlScript(BSTR url, VARIANT a, VARIANT b, VARIANT c, VARIANT d, SAFEARRAY** result) {
    try {
        AFX_MANAGE_STATE(AfxGetAppModuleState());
        std::ostringstream stream;
        try {
            CStringA path(url);
            std::auto_ptr<std::istream> content(RBX::ServiceProvider::create<RBX::ContentProvider>(dataModel.get())->getContent(RBX::ContentId((const char*)path)));
            boost::iostreams::copy(*content, stream, 4096);
        } catch (std::exception& e) {
            std::string message = G3D::format("Failed to get URL, %s", e.what());
            return reportWorkspaceSiteError(workspaceSiteErrorContext, message.c_str(), 0);
        }
        return execScript(stream.str().c_str(), a, b, c, d, result);
    } catch (CException* e) {
        char buffer[255];
        e->GetErrorMessage(buffer, 255);
        std::string message = G3D::format("CException %s", buffer);
        return reportWorkspaceSiteError(workspaceSiteErrorContext, message.c_str(), 0);
    } catch (ATL::CAtlException e) {
        std::string message = G3D::format("CAtlException %d", e.m_hr);
        return reportWorkspaceSiteError(workspaceSiteErrorContext, message.c_str(), 0);
    } catch (...) {
        return reportWorkspaceSiteError(workspaceSiteErrorContext, "Unexpected exception", 0);
    }
}
