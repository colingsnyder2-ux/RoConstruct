#include "CPropGrid.h"
#include "v8tree/PropertyChanged.h"

void CPropGrid::onEvent(const RBX::Instance*, RBX::PropertyChanged event)
{
    boost::recursive_mutex::scoped_lock lock(mutex);
    if (!dirty) {
        std::map<const RBX::Reflection::PropertyDescriptor*, Item*>::const_iterator found =
            propertyItems.find(&event.getDescriptor());
        if (found != propertyItems.end()) pendingItems.insert(found->second);
        requestUpdate();
    }
}

#include "v8tree/Instance.h"

void CPropGrid::removeInstance(boost::shared_ptr<RBX::Instance> instance)
{
    RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::disconnect(instance, this);
    groups.remove(instance.get());
}

void CPropGrid::addInstance(boost::shared_ptr<RBX::Instance> instance)
{
    groups.add(instance.get());
    RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::connect(instance, this);
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Vector_const_iterator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *,std::allocator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *,std::allocator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *> >;
template class std::vector<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *,std::allocator<RBX::Listener<RBX::Instance,RBX::PropertyChanged> *> >;

BEGIN_MESSAGE_MAP(CPropGrid, CXTPPropertyGrid)
    ON_WM_CREATE()
    ON_MESSAGE(WM_USER + 101, OnUpdate)
END_MESSAGE_MAP()

int CPropGrid::OnCreate(LPCREATESTRUCT)
{
    if (Default() == -1) return -1;
    SetTheme((XTPPropertyGridPaintTheme)6);
    XTPImageManager()->InternalAddRef();
    SetImageManager(XTPImageManager());
    return 0;
}
