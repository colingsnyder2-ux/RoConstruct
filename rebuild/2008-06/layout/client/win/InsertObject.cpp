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

#include "v8datamodel/Decal.h"
#include "v8datamodel/custommesh.h"
#include "util/Sound.h"
#include "InsertDecal.h"
#include "util/ImageContent.h"
#include <afxdlgs.h>

static ContentId registerImageFile(const char* path)
{
	std::ifstream file(path, std::ios::in | std::ios::binary);
	return registerImageContent(file, getMimeType(path));
}

// Ensures the content provider exists and returns the image path unchanged.
const CString& InsertDecal::prepareImage(const CString& path)
{
	if (dataModel)
		ServiceProvider::create<ContentProvider>(static_cast<const ServiceProvider*>(dataModel));
	return path;
}

// Asks for an image file and inserts it as a decal on the target.
void InsertDecal::doIt(IDataState*)
{
	CString filter;
	filter.LoadString(IDS_IMAGEFILTER);
	CFileDialog dialog(TRUE, NULL, NULL, 0, filter, NULL, 0, TRUE);
	if (dialog.DoModal() == IDOK)
	{
		ContentId content = registerImageFile(prepareImage(dialog.GetPathName()));
		boost::shared_ptr<Decal> instance = createInstance();
		instance->setTexture(content);
		instance->setName(std::string(dialog.GetFileTitle()));
		instance->setParent(getTarget());
		(dataModel ? dataModel->create<Selection>() : 0)->setSelection(instance.get());
		recordCameraHistory(getName().c_str(), workspace.get());
	}
}

InsertDecal::InsertDecal(DataModel* dm, const char* name) : EditSelectionVerb(std::string(name), dm) {}

boost::shared_ptr<Decal> InsertDecal::createInstance()
{
	return Creatable<Instance>::create<Decal>();
}

boost::shared_ptr<Decal> InsertTexture::createInstance()
{
	return Creatable<Instance>::create<Texture>();
}

// Returns the single selected part or special shape that a decal can go on.
Instance* InsertDecal::getTarget() const
{
	Selection* selected = ServiceProvider::create<Selection>(dataModel);
	if (selected->size() == 1)
	{
		Instance* item = selected->front().get();
		if (dynamic_cast<PartInstance*>(item))
			return item;
		if (dynamic_cast<SpecialShape*>(item))
			return item;
	}
	return NULL;
}

bool InsertDecal::isEnabled() const
{
	return EditSelectionVerb::isEnabled() && getTarget() != NULL;
}
