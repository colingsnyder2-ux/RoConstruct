// =============================================================================
// CWorkspaceExecScriptHelper.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CWorkspaceExecScriptHelper.cpp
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
#include <atlbase.h>
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "reflection/type.h"
#include "LuaArgs.h"
#include <G3D/format.h>

typedef char LuaArgsSizeCheck[sizeof(LuaArgs) == 24 ? 1 : -1];
typedef char LuaValueSizeCheck[sizeof(RBX::Reflection::Value) == 8 ? 1 : -1];

extern SAFEARRAY* __cdecl makeSafeArray(RBX::Reflection::ValueCollection*);
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);
extern const CLSID workspaceSiteErrorContext;

HRESULT CWorkspace::execScript(const char* script, VARIANT a, VARIANT b, VARIANT c, VARIANT d, SAFEARRAY** result) {
    HRESULT hr = checkSite();
    if (hr)
        return hr;
    try {
        RBX::DataModel::Lock lock(dataModel);
        LuaArgs args;
        args.push(a);
        args.push(b);
        args.push(c);
        args.push(d);
        std::auto_ptr<RBX::Reflection::ValueCollection> ret = getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(
            RBX::Security::TrustedCOM,
            script,
            0,
            args.values);
        if (result)
            *result = makeSafeArray(ret.get());
        return S_OK;
    } catch (std::exception& e) {
        std::string s(script);
        std::string msg = G3D::format("DoExecScript failed because %s.  %s", e.what(), s.substr(0, 64).c_str());
        hr = reportWorkspaceSiteError(workspaceSiteErrorContext, msg.c_str(), 0);
    }
    return hr;
}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Reflection::Value> >;
template class std::auto_ptr<std::vector<RBX::Reflection::Value,std::allocator<RBX::Reflection::Value> > >;
template class std::vector<RBX::Reflection::Value,std::allocator<RBX::Reflection::Value> >;
