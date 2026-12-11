// =============================================================================
// CRobloxDoc__DocumentLDraw.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CRobloxDoc__DocumentLDraw.cpp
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
#include <afxdlgs.h>
#include <sstream>
#include "CRobloxDoc.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "reflection/type.h"
#include "util/LDrawParser.h"

void CRobloxDoc::handle_454c90()
{
    CString filter;
    filter.LoadString(0x8d);
    CFileDialog dlg(TRUE, "ldr", 0, 6, filter, 0, 0, TRUE);
    if (dlg.DoModal() == IDOK) {
        RBX::LDraw2Lua::LDrawParser parser(dlg.GetPathName());
        std::ostringstream stream(std::ios_base::out);
        parser.parse(stream);
        stream.flush();
        try {
            RBX::DataModel::Lock request(workspace->getDataModel());
            RBX::Reflection::ValueCollection args;
            std::string script = stream.str();
            getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(RBX::Security::LocalGUI, script.c_str(), "LDraw", args);
        } catch (std::exception& e) {
            AfxMessageBox(e.what(), MB_ICONHAND);
        }
    }
}
