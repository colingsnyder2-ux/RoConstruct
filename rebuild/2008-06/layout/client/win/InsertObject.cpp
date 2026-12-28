// InsertObject.cpp
// Commands that insert an object or a service chosen by class name
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RobloxResource.h"
#include "CInsertObjectDialog.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Selection.h"
#include "InsertObject.h"
#include "CameraHistory.h"

using namespace RBX;

InsertService::InsertService(DataModel* dm) : RunStateVerb("Insert Service", dm) {}

// Asks for a class name and checks that it can be created as a service.
void InsertService::doIt(IDataState*)
{
	boost::shared_ptr<Instance> empty;
	CInsertObjectDialog dialog(empty, NULL);
	dialog.className = AfxGetApp()->GetProfileString("InsertService", "ClassName", NULL).GetBuffer();
	if (dialog.DoModal() == IDOK)
	{
		AfxGetApp()->WriteProfileString("InsertService", "ClassName", dialog.className);
		boost::shared_ptr<Instance> instance = dialog.selected;
		if (!instance)
		{
			CString error;
			error.Format(IDS_INSERTOBJECTFAILED, dialog.className);
			std::string message(error);
			throw std::runtime_error(message);
		}
		if (!ServiceProvider::create(dataModel, instance->getClassName()))
		{
			CString error;
			error.Format(IDS_CREATESERVICEFAILED, dialog.className);
			std::string message(error);
			throw std::runtime_error(message);
		}
	}
}

namespace RBX
{
	inline const Name& Verb::getName() const
	{
		return name;
	}
}

// Returns the single selected object, else Workspace if nothing is selected, else null.
Instance* InsertObject::target() const
{
	Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
	size_t count = selected->size();
	if (count == 1)
		return selected->front().get();
	if (count == 0)
		return dataModel->getWorkspace();
	return NULL;
}

// Shows the insert dialog, remembers the class chosen and creates it under the target.
void InsertObject::doIt(IDataState*)
{
	if (!target())
		throw std::runtime_error("InsertObject: Target Instance is NULL");
	boost::shared_ptr<Instance> parent = shared_from(target());
	CInsertObjectDialog dialog(parent, NULL);
	dialog.className = AfxGetApp()->GetProfileString("InsertObject", "ClassName", NULL).GetBuffer();
	if (dialog.DoModal() == IDOK)
	{
		AfxGetApp()->WriteProfileString("InsertObject", "ClassName", dialog.className);
		boost::shared_ptr<Instance> instance = dialog.selected;
		if (!instance)
		{
			CString error;
			error.Format(IDS_INSERTOBJECTFAILED, dialog.className);
			std::string message(error);
			throw std::runtime_error(message);
		}
		if (parent && !parent->canAddChild(instance.get()))
			throw std::runtime_error(G3D::format(
			    "%s cannot be a child of %s", instance->getClassNameStr().c_str(), parent->getName().c_str()));
		instance->setParent(parent.get());
		ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel))
		    ->setSelection(instance.get());
		recordCameraHistory(getName().c_str(), dataModel);
	}
}

// INFERRED: vtable slot 2 0041f9a0 = call target(); neg; sbb; neg (bool(target()))
bool InsertObject::isEnabled() const
{
	return target() != NULL;
}

InsertObject::InsertObject(DataModel* dm) : RunStateVerb("Insert Object", dm) {}
