// 0042a330: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "LogManager.h"

typedef boost::detail::tss_adapter<ThreadLogManager> F;
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF), see fix_c2770.py
void c2770_FunctorInst_0042a330_1(F g) { boost::function1<void, void *, std::allocator<boost::function_base> > f(g); }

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

// 0042b330: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

void __cdecl f(void *a, void *b)
{
	typedef void (__cdecl *Fn)(void *, void *, void *);
	void **p = (void **)a;
	Fn fn = (Fn)p[0];
	fn(b, p[1], p[2]);
}

// INFERRED: sub_00449d20 (placeholder name for 00449d20 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "CAboutRobloxDialog.h"

void sub_00449d20()
{
    CAboutRobloxDialog dlg(NULL);
    dlg.DoModal();
}

// 0042a3d0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
typedef boost::detail::tss_adapter<ThreadLogManager> F;
template boost::thread_specific_ptr<ThreadLogManager >::thread_specific_ptr();
