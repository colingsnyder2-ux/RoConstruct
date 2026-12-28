// ClipboardVerbs.cpp
// Cut, copy, paste and delete commands on the selection
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RobloxResource.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Selection.h"
#include "ClipboardVerbs.h"
#include "CameraHistory.h"
#include "v8xml/SerializerV2.h"
#include <intrin.h>
using namespace RBX;

namespace RBX
{
	inline const Name& Verb::getName() const
	{
		return name;
	}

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
