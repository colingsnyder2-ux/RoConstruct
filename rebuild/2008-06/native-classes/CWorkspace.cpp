// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /GS-
#include <afxwin.h>
#include "../native-headers/CWorkspace.h"
#include "../native-headers/v8datamodel/DataModel.h"
#include "../native-headers/v8datamodel/Selection.h"
#include "../native-headers/v8datamodel/Workspace.h"
#include "v8xml/XmlElement.h"
#include "v8xml/SerializerV2.h"
#include "security/SecurityContext.h"

// 0046ab60: ATL/base constructors and both shared owners initialize themselves.
CWorkspace::CWorkspace() {}

// 0046a940: return the retained DataModel owner by value.
boost::shared_ptr<RBX::DataModel> CWorkspace::getDataModel() { return dataModel; }

// 0046ab90: serialize DataModel children under its native lock.
std::auto_ptr<XmlElement> CWorkspace::writeXmlModel() {
    std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
    RBX::DataModel::Lock lock(dataModel);
    getDataModel()->writeChildren(root.get());
    return root;
}

// 0046b0e0: detach typed notifier listeners before releasing owners.
// dedup: CWorkspace::cleanup defined in Fn_0046b0e0.obj


















// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class ATL::IDispatchImpl<IWorkspace,&IID_IWorkspace,&LIBID_RobloxLib,1,2,ATL::CComTypeInfoHolder>;
template class ATL::IObjectWithSiteImpl<CWorkspace>;
template class RBX::Listener<RBX::Workspace,RBX::DrawChanged>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::Workspace,RBX::DrawChanged> *,std::allocator<RBX::Listener<RBX::Workspace,RBX::DrawChanged> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Workspace,RBX::DrawChanged> *,std::allocator<RBX::Listener<RBX::Workspace,RBX::DrawChanged> *> >;

RBX::Workspace* CWorkspace::getWorkspace()
{
    if (dataModel)
        return dataModel->getWorkspace();
    return 0;
}

