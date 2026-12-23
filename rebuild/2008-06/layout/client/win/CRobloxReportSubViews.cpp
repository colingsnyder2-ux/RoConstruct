// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxReportSubViews.h"
#include "CRobloxDoc.h"

void setActiveDocument(bool active, CRobloxDoc* document);

IMPLEMENT_DYNCREATE(CRobloxReportDocView, CRobloxReportView)

void CRobloxReportDocView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
    CXTPReportView::OnActivateView(bActivate, pActivateView, pDeactiveView);
    if (bActivate)
        setActiveDocument(true, static_cast<CRobloxDoc*>(m_pDocument));
    else if (pActivateView != pDeactiveView)
        setActiveDocument(false, static_cast<CRobloxDoc*>(m_pDocument));
}

IMPLEMENT_DYNCREATE(CRobloxReportPaneView, CRobloxReportView)

BEGIN_MESSAGE_MAP(CRobloxReportPaneView, CRobloxReportView)
END_MESSAGE_MAP()

CRobloxReportPaneView::CRobloxReportPaneView()
{
}

void CRobloxReportPaneView::OnInitialUpdate()
{
    CXTPReportView::OnInitialUpdate();
    CRobloxDoc* document = static_cast<CRobloxDoc*>(m_pDocument);
    if (document)
        setDataModel(document->getDataModel());
    else
        setDataModel(boost::shared_ptr<RBX::DataModel>());
    ActiveDocView* view = this;
    view->update(activeDocDataModel, boost::shared_ptr<RBX::DataModel>());
}

void CRobloxReportPaneView::update(boost::shared_ptr<RBX::DataModel> current, boost::shared_ptr<RBX::DataModel>)
{
    setDataModel(current);
}

template class RBX::Listener<RBX::Instance,RBX::ChildAdded>;
template class RBX::Listener<RBX::Instance,RBX::ChildRemoved>;
