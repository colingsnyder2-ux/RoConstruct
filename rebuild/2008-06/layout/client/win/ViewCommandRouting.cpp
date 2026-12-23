// =============================================================================
// ViewCommandRouting.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/ViewCommandRouting.cpp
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

#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Verb.h"
#include <exception>

template<>
BOOL VerbBinder<CRobloxView, CView>::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info)
{
    if (code == 0 || code == -1) {
        std::map<UINT, const RBX::Name*>::iterator it = commandNames.find(id);
        if (it != commandNames.end() && it->second) {
            CRobloxView* view = static_cast<CRobloxView*>(this);
            const boost::shared_ptr<const RBX::DataModel> model = view->getDataModel();
            RBX::DataModel::Lock lock(model);
            const RBX::Name* name = it->second;
            RBX::VerbContainer* verbs = static_cast<RBX::VerbContainer*>(view);
            RBX::Verb* verb = verbs ? verbs->getVerb(*name) : 0;
            if (verb) {
                if (code == 0) {
                    try { verb->doIt(model ? const_cast<RBX::DataModel*>(model.get()) : 0); }
                    catch (std::exception& error) { AfxMessageBox(error.what(), 0, 0); }
                } else {
                    CCmdUI* ui = static_cast<CCmdUI*>(extra);
                    ui->Enable(verb->isEnabled() ? TRUE : FALSE);
                    ui->SetCheck(verb->isChecked() ? 1 : 0);
                }
            }
            return TRUE;
        }
    }
    return CView::OnCmdMsg(id, code, extra, info);
}

template class VerbBinder<CRobloxView,CView>;
