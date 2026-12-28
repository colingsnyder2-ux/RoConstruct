// DocumentInitialize.cpp
// Studio document setup: registers menu and toolbar verbs such as camera, paste and insert.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxDoc.h"
#include "RobloxResource.h"
#include "CInsertObjectDialog.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "Network/Players.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/custommesh.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Selection.h"
#include "util/Sound.h"
#include "NativeExitCommand.h"
#include "NativeCameraCommands.h"
#include "ClipboardVerbs.h"
#include "InsertDecal.h"
#include "InsertObject.h"
#include "CameraHistory.h"
#include "v8tree/ServiceFind.h"
#include "v8tree/InstanceAncestry.h"
#include "v8xml/SerializerV2.h"
#include <intrin.h>
#include <sstream>
using namespace RBX;

class ReportAbuseVerb : public Verb
{
	CRobloxDoc* doc;

public:
	__forceinline ReportAbuseVerb(CRobloxDoc* doc, VerbContainer* container) : Verb(container, "ReportAbuse"), doc(doc)
	{
	}

	virtual bool isEnabled() const;
	virtual void doIt(IDataState*);
};

void ReportAbuseVerb::doIt(IDataState*)
{
	::PostMessage(AfxGetApp()->m_pMainWnd->m_hWnd, WM_COMMAND, ID_TOOLS_REPORTABUSE, 0);
}

bool ReportAbuseVerb::isEnabled() const
{
	DataModel::Lock lock(doc->getDataModel());
	return doc->getDataModel()->create<Network::Players>()->canReportAbuse();
}

namespace RBX
{
	inline VerbContainer* Verb::getContainer() const
	{
		return container;
	}

	inline const G3D::Rect2D& RootInstance::getViewPort()
	{
		return viewPort;
	}

	template<>
	boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);

	DeleteSelectionVerb::DeleteSelectionVerb(VerbContainer* container, DataModel* dm, std::string name)
	    : DeleteBase(container, dm, name)
	{
	}
}

CutVerb::CutVerb(DataModel* dm) : DeleteSelectionVerb(dm, dm, "Cut") {}

void CutVerb::doIt(IDataState* state)
{
	getContainer()->getVerb("Copy")->doIt(state);
	DeleteBase::doIt(state);
}

CopyVerb::CopyVerb(DataModel* dm) : EditSelectionVerb("Copy", dm) {}

// Enabled when the clipboard holds the right format and, for paste into, one item is selected.
bool PasteVerb::isEnabled() const
{
	if (::IsClipboardFormatAvailable(getClipboardFormat()) != 1)
		return false;
	if (!pasteInto)
		return true;
	Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
	return selected->size() == 1;
}

PasteVerb::PasteVerb(DataModel* dm, bool into) : Verb(dm, into ? "PasteInto" : "Paste"), dataModel(dm), pasteInto(into)
{
}

class InsertTexture : public InsertDecal
{
public:
	InsertTexture(DataModel* dm) : InsertDecal(dm, "InsertTexture") {}

protected:
	virtual boost::shared_ptr<Decal> createInstance();
};

class InsertService : public RunStateVerb
{
public:
	__declspec(noinline) InsertService(DataModel*);
	virtual void doIt(IDataState*);
};

InsertService::InsertService(DataModel* dm) : RunStateVerb("Insert Service", dm) {}

// Asks for a class name and checks that it can be created as a service.
void InsertService::doIt(IDataState*)
{
	boost::shared_ptr<Instance> empty;
	CInsertObjectDialog dialog(empty, NULL);
	dialog.className = AfxGetApp()->GetProfileString("InsertService", "ClassName", NULL).GetBuffer();
	if (dialog.DoModal() == IDOK)
	{
		const char* (CString::*convert)() const = &CString::operator const char*;
		AfxGetApp()->WriteProfileString("InsertService", "ClassName", (dialog.className.*convert)());
		boost::shared_ptr<Instance> instance = dialog.selected;
		if (!instance)
		{
			CString error;
			error.Format(IDS_INSERTOBJECTFAILED, dialog.className);
			std::string message((error.*convert)());
			throw std::runtime_error(message);
		}
		if (!ServiceProvider::create(dataModel, instance->getClassName()))
		{
			CString error;
			error.Format(IDS_CREATESERVICEFAILED, dialog.className);
			std::string message((error.*convert)());
			throw std::runtime_error(message);
		}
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
		const char* (CString::*convert)() const = &CString::operator const char*;
		AfxGetApp()->WriteProfileString("InsertObject", "ClassName", (dialog.className.*convert)());
		boost::shared_ptr<Instance> instance = dialog.selected;
		if (!instance)
		{
			CString error;
			error.Format(IDS_INSERTOBJECTFAILED, dialog.className);
			std::string message((error.*convert)());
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

// Inserts instances from clipboard XML, unless connected as a client.
void PasteVerb::doIt(IDataState* state)
{
	if (dataModel->findFirstChildByName("NetworkClient"))
		return;
	if (!OpenClipboard(AfxGetMainWnd()->m_hWnd))
		return;
	HGLOBAL data = GetClipboardData(getClipboardFormat());
	const char* text = static_cast<const char*>(GlobalLock(data));
	std::vector<boost::shared_ptr<Instance> > instances;
	{
		std::istringstream input(text, std::ios::in);
		TextXmlParser parser(input.rdbuf());
		std::auto_ptr<XmlElement> root(parser.parse());
		Selection* selected = dataModel ? dataModel->create<Selection>() : NULL;
		Instance* parent = pasteInto && selected->size() == 1 ? selected->front().get() : dataModel->getWorkspace();
		InsertMode mode = pasteInto ? INSERT_TO_TREE : INSERT_TO_3D_VIEW;
		SerializerV2 serializer;
		serializer.loadInstances(root.get(), instances);
		dataModel->getWorkspace()->insertInstances(instances, parent, mode, SUPPRESS_PROMPTS);
		selected->setSelection(instances.begin(), instances.end());
	}
	GlobalUnlock(data);
	CloseClipboard();
	const Name& verbName = getName();
	_ReadWriteBarrier();
	recordCameraHistory(verbName.c_str(), dataModel);
	state->setDirty(true);
}

void __cdecl collectSelection(XmlElement*, boost::shared_ptr<Instance>);

// Serializes the selection to XML on the clipboard.
void CopyVerb::doIt(IDataState*)
{
	XmlElement* root = SerializerV2::newRootElement();
	Selection* selected = dataModel ? dataModel->create<Selection>() : NULL;
	std::for_each(selected->selection->begin(), selected->selection->end(), boost::bind(&collectSelection, root, _1));
	std::ostringstream stream(std::ios::out);
	TextXmlWriter writer(stream);
	writer.serialize(root);
	delete root;
	if (OpenClipboard(AfxGetMainWnd()->m_hWnd))
	{
		EmptyClipboard();
		std::string text = stream.str();
		HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, text.length() + 1);
		char* destination = static_cast<char*>(GlobalLock(memory));
		strcpy(destination, text.c_str());
		GlobalUnlock(memory);
		SetClipboardData(getClipboardFormat(), memory);
		CloseClipboard();
	}
}

// Creates the COM workspace and registers all of the document's commands.
void CRobloxDoc::initializeCommands()
{
	HRESULT hr =
	    ATL::CComObject<CWorkspace>::CreateInstance(reinterpret_cast<ATL::CComObject<CWorkspace>**>(&workspace));
	if (hr == S_OK)
	{
	}
	else
		throw std::runtime_error("Unable to create CWorkspace");
	workspace->AddRef();
	boost::shared_ptr<DataModel> dm = workspace->getDataModel();
	DataModel::Lock lock(dm);
	{
		const char* (CString::*convert)() const = &CString::operator const char*;
		std::string documentName((m_strTitle.*convert)());
		dm->setName(documentName);
	}
	standardVerbs.reset(new StandardVerbs(dm.get()));
	ownedVerbs.push_back(new ReportAbuseVerb(this, static_cast<VerbContainer*>(dm.get())));
	ownedVerbs.push_back(new ExitCommand(this, static_cast<VerbContainer*>(dm.get())));
	ownedVerbs.push_back(new FixedCameraCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraPanLeftCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraPanRightCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraTiltUpCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraTiltDownCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraZoomInCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraZoomOutCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraCenterCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraZoomExtentsCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraModelViewCommand(workspace->getWorkspace()));
	bindExisting(ID_EDIT_CLEAR, &standardVerbs->deleteSelection);
	bindExisting(ID_EDIT_SELECT_ALL, &standardVerbs->selectAll);
	bindExisting(ID_EDIT_DUPLICATE, &standardVerbs->duplicate);
	bindExisting(ID_EDIT_UNLOCKALL, &standardVerbs->allCanSelect);
	bindExisting(ID_EDIT_LOCK, &standardVerbs->canNotSelect);
	bindExisting(ID_TOOLS_JOINSELECTEDBRICKS, &standardVerbs->join);
	bindExisting(ID_TOOLS_FORCEASSERTION, &standardVerbs->forceAssertion);
	bindExisting(ID_TOOLS_ENGINESTATS, &standardVerbs->engineStats);
	{
		const Name& name = Name::lookup("Group");
		commandNames[ID_FORMAT_GROUP] = &name;
	}
	{
		const Name& name = Name::lookup("UnGroup");
		commandNames[ID_FORMAT_UNGROUP] = &name;
	}
	{
		const Name& name = Name::lookup("WeldSelection");
		commandNames[ID_FORMAT_GLUETOWELDS] = &name;
	}
	{
		const Name& name = Name::lookup("SnapSelection");
		commandNames[ID_FORMAT_WELDTOSNAPS] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionRotate");
		commandNames[ID_FORMAT_ROTATE] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionTilt");
		commandNames[ID_FORMAT_TILT] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionUpBrick");
		commandNames[ID_SELECTION_UPBRICK] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionUpPlate");
		commandNames[ID_SELECTION_UPPLATE] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionDown");
		commandNames[ID_SELECTION_DOWN] = &name;
	}
	bindExisting(ID_FORMAT_SETMODELFRONT, &standardVerbs->toolModelSetFront);
	bindExisting(ID_FORMAT_SETMODELPRIMARYPART, &standardVerbs->toolModelSetPrimaryPart);
	bindOwned(ID_EDIT_CUT, new CutVerb(dm.get()));
	bindOwned(ID_EDIT_COPY, new CopyVerb(dm.get()));
	bindOwned(ID_EDIT_PASTE, new PasteVerb(dm.get(), false));
	bindOwned(ID_EDIT_PASTEINTO, new PasteVerb(dm.get(), true));
	bindOwned(ID_INSERT_DECAL, new InsertDecal(dm.get(), "InsertDecal"));
	bindOwned(ID_INSERT_TEXTURE, new InsertTexture(dm.get()));
	bindOwned(ID_INSERT_OBJECT, new InsertObject(dm.get()));
	bindOwned(ID_INSERT_SERVICE, new InsertService(dm.get()));
	bindExisting(ID_INSERT_CLEARSTARTERPACK, &standardVerbs->clearStarterpack);
	bindExisting(ID_INSERT_CLEARBACKPACK, &standardVerbs->clearBackpack);
	{
		const Name& name = Name::lookup("FillTool");
		commandNames[ID_TOOL_FILLCOLOR] = &name;
	}
	const Name& name = Name::lookup("DropperTool");
	commandNames[ID_TOOL_PICKCOLOR] = &name;
	bindExisting(ID_TOOL_DRAG, &standardVerbs->toolArrow);
	bindExisting(ID_TOOL_RESIZE, &standardVerbs->toolResize);
	bindExisting(ID_TOOL_MOVE, &standardVerbs->toolAxisMove);
	bindExisting(ID_TOOL_LOCK, &standardVerbs->toolLock);
	bindExisting(ID_TOOL_ANCHOR, &standardVerbs->toolAnchor);
	bindExisting(ID_TOOL_GLUESURFACE, &standardVerbs->toolGlue);
	bindExisting(ID_TOOL_SMOOTHSURFACE, &standardVerbs->toolFlat);
	bindExisting(ID_TOOL_WELDSURFACE, &standardVerbs->toolWeld);
	bindExisting(ID_TOOL_STUDS, &standardVerbs->toolStuds);
	bindExisting(ID_TOOL_INLET, &standardVerbs->toolInlet);
	bindExisting(ID_TOOL_MOTORSURFACE, &standardVerbs->toolRightMotor);
	bindExisting(ID_TOOL_HINGESURFACE, &standardVerbs->toolHinge);
}
