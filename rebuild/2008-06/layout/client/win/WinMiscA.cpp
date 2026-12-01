#include <afxwin.h>
#include "CWorkspace.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/SelectionChanged.h"
#include "util/RunStateOwner.h"

void CWorkspace::onEvent(const RBX::Workspace*, RBX::DrawChanged) {
    runService->invalidateRunViews();
}

void CWorkspace::onEvent(const RBX::Selection*, RBX::SelectionChanged) {
    runService->invalidateRunViews();
}

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"

HRESULT CWorkspace::FinalConstruct() {
    dataModel = RBX::DataModel::createDataModel(true);
    RBX::DataModel::Lock lock(dataModel);
    runService = RBX::shared_from(dataModel->create<RBX::RunService>());
    RBX::Notifier<RBX::Workspace, RBX::DrawChanged>::connect(dataModel->getWorkspace(), this);
    // 0046b5c0 calls ServiceProvider::create<Selection>, not find.
    RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::connect(dataModel->create<RBX::Selection>(), this);
    return S_OK;
}

// 2008-06 native LuaFunctionCreator2008 (inactive): ATL CComCreator<CComObjectNoLock<CLuaFunction>>::CreateInstance (004186d0).
#include "LuaFunctionCom2008.h"

template HRESULT WINAPI ATL::CComCreator<ATL::CComObject<CLuaFunction> >::CreateInstance(void*, REFIID, LPVOID*);
template class ATL::CComObject<CLuaFunction>;

CLuaFunction::CLuaFunction() : identity() {}

// 0040f1e0 ?_Buynode@?$list@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "util/Object.h"

template class std::list<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >;

// INFERRED: sub_00449d20 (placeholder name for 00449d20 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"
#include "CAboutRobloxDialog.h"

void sub_00449d20()
{
    CAboutRobloxDialog dlg(NULL);
    dlg.DoModal();
}
