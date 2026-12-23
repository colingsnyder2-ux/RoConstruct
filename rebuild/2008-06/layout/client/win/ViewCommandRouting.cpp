// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
