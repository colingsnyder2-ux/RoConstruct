// ReflectionMetadata.cpp
// Reflection::Metadata XML descriptors, InsertObject, and ClipboardVerbs.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define _ATL_APARTMENT_THREADED
#include <atlbase.h>
#include <atlcom.h>
#include "CBrowserView.h"
#include "CBrowserDoc.h"
#include <SensAPI.h>
#include "util/Http.h"
#include "CRobloxDoc.h"
#include "LogManager.h"
#include "CChatPrompt.h"
#include "Network/Players.h"
#include "v8datamodel/DataModel.h"
#include "ChatEnter.h"
#include "v8tree/ServiceFind.h"
#include "CSelectionCaption.h"
#include "COutputView.h"
#include <atlenc.h>
#include "CWebToolbox.h"
#include "DHTMLWindow.h"
#include "CContent.h"
#include "Network/Client.h"
#include "LuaHtmlBinder.h" // CLuaHtmlView (CHtmlView base, CLuaFunction pointer +0xfc)
#include "v8datamodel/Workspace.h"
#include "reflection/Metadata.h"
#include "v8xml/SerializerV2.h"
#include "CInsertObjectDialog.h"
#include "InsertObject.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/SpecialShape.h"
#include "util/Sound.h"
#include "ClipboardVerbs.h"
#include <intrin.h>
#include "util/LDrawEntities.h"


using namespace RBX;

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			char sEvents[] = "ReflectionMetadataEvents";

			char sFunctions[] = "ReflectionMetadataFunctions";

			char sProperties[] = "ReflectionMetadataProperties";

			char sMember[] = "ReflectionMetadataMember";

			char sClass[] = "ReflectionMetadataClass";

			char sItem[] = "ReflectionMetadataItem";

			char sClasses[] = "ReflectionMetadataClasses";

			// Adds a metadata entry for a class, or just marks the existing one if already present.
			void Classes::addClass(const RBX::Reflection::ClassDescriptor& descriptor)
			{
				Instance* existing;
				const std::string& key = descriptor.name.name;
				existing = findFirstChildByName(key);
				if (existing)
				{
					static_cast<Item*>(existing)->browsable = false;
					return;
				}

				boost::shared_ptr<Class> c = Creatable<Instance>::create<Class>();
				c.get()->setName(descriptor.name.name);
				c.get()->browsable = false;
				c.get()->setParent(this);
			}

			// Finds a class's metadata by name, optionally falling back to its base classes.
			RBX::Reflection::Metadata::Class* Classes::lookup(
			    const RBX::Reflection::ClassDescriptor& descriptor, bool recursive) const
			{
				Instance* result = findFirstChildByName(descriptor.name.toString());
				if (result)
					return static_cast<Class*>(result);

				if (recursive && descriptor.getBase())
					return lookup(*descriptor.getBase(), true);

				return 0;
			}
		}
	}

	template<>
	const Name& FactoryProduct<Metadata::Reflection, Instance, Metadata::sReflection>::getClassName() const
	{
		return Name::declare<Metadata::sReflection>();
	}

	namespace Reflection
	{
		namespace Metadata
		{
			char sReflection[] = "ReflectionMetadata";

			Reflection::Reflection() : classes(NULL) {}

			Reflection::~Reflection() {}

			bool Reflection::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const RBX::Reflection::Metadata::Classes*>(child) != NULL;
			}

			Classes::Classes() {}

			Classes::~Classes() {}

			bool Classes::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const Class*>(child) != NULL;
			}

			static Instance* childOf(Instance* parent, const std::string& name)
			{
				if (parent)
					return parent->findFirstChildByName(name);
				return NULL;
			}

			// Finds the metadata entry for a property of a class.
			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::PropertyDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Properties* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Properties>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

			// Finds the metadata entry for a function of a class.
			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::FunctionDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Functions* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Functions>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

			// Finds the metadata entry for a signal of a class.
			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::SignalDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Events* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Events>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

			// Creates the shared metadata object once and loads the XML file beside the executable.
			boost::shared_ptr<Reflection> Reflection::singleton()
			{
				static boost::shared_ptr<Reflection> cached;
				if (!cached)
				{
					cached = Creatable<Instance>::create<Reflection>();
					CString filename;
					AfxGetModuleShortFileName(AfxGetApp()->m_hInstance, filename);
					CString directory((const char*)filename);
					PathRemoveFileSpecA(directory.GetBuffer(directory.GetLength()));
					directory.ReleaseBuffer();
					cached->load((const char*)(directory + "\\ReflectionMetadata.xml"));
				}
				return cached;
			}

			// Parses the metadata XML file and hooks up the class list.
			void Reflection::load(std::string filename)
			{
				if (filename.size() == 0)
					return;
				std::ifstream stream(filename.c_str(), std::ios::in | std::ios::binary);
				TextXmlParser parser(stream.rdbuf());
				std::auto_ptr<XmlElement> root(parser.parse());
				MergeBinder binder;
				readChildren(root.get(), binder);
				binder.resolveRefs();
				classes = findFirstChildOfType<RBX::Reflection::Metadata::Classes>();
				if (classes)
				{
					classes->addClass(RBX::Reflection::ClassDescriptor::rootDescriptor());
					classes->addClass(Instance::classDescriptor());
					classes->addClass(Reflection::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Classes::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Item::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Class::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Member::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Properties::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Functions::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Events::classDescriptor());
				}
			}

			// Finds class metadata through the class list, or returns null if none is loaded.
			RBX::Reflection::Metadata::Class* Reflection::lookup(const RBX::Reflection::ClassDescriptor& descriptor,
			    bool flag) const
			{
			    if (classes)
			        return classes->lookup(descriptor, flag);
			    return 0;
			}

			Members::Members() {}

			bool Members::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const Member*>(child) != NULL;
			}

			Member::Member() {}

			Member::~Member() {}

			Properties::Properties() {}

			Properties::~Properties() {}

			Functions::Functions() {}

			Functions::~Functions() {}

			Events::Events() {}

			Events::~Events() {}

			// Returns the class's icon index, never negative, consulting the parent when unset.
			int Class::getImageIndex() const
			{
				if (explorerImageIndex == -1)
					return dynamic_cast<const Class*>(getParent()) &&
					       dynamic_cast<const Class*>(getParent())->getImageIndex();
				return (std::max)(explorerImageIndex, 0);
			}
		} // namespace Metadata
	} // namespace Reflection

	// Returns this class's sort order in the explorer, inheriting a flag from the parent class.
	int Reflection::Metadata::Class::explorerOrder() const
	{
		if (explorerOrderIndex)
			return explorerOrderIndex;
		if (dynamic_cast<Class*>(getParent()))
		{
			if (dynamic_cast<Class*>(getParent())->explorerOrder())
				return 1;
		}
		return 0;
	}

	template<>
	inline const Name& FactoryProduct<Reflection::Metadata::Class, Reflection::Metadata::Item,
	    Reflection::Metadata::sClass>::getClassName() const
	{
		return Name::declare<Reflection::Metadata::sClass>();
	}

	namespace Reflection
	{
		namespace Metadata
		{
			Class::Class() : explorerOrderIndex(-1), explorerImageIndex(0) {}

			bool Class::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const Members*>(child) != NULL;
			}
		}
	}

	// Shifts a chain of index ranges down after an element is removed.
	void RaiseRange::removeIndex(size_t removed)
	{
		RaiseRange* range = this;
		do
		{
			if (range->upper > removed)
				--range->upper;
			if (range->index >= removed)
				--range->index;
			range = range->previous;
		} while (range);
	}

	template<>
	const Name& NonFactoryProduct<Instance, Reflection::Metadata::sItem>::getClassName() const
	{
		return Name::declare<Reflection::Metadata::sItem>();
	}

	namespace Reflection
	{
		namespace Metadata
		{
			Item::Item() : browsable(true), deprecated(false), preliminary(false) {}

			static BoundProp<bool, 1> prop_Browsable(
			    "Browsable", "Reflection", &Item::browsable, PropertyDescriptor::STANDARD);
			static BoundProp<bool, 1> prop_Deprecated(
			    "Deprecated", "Reflection", &Item::deprecated, PropertyDescriptor::STANDARD);
			static BoundProp<bool, 1> prop_Preliminary(
			    "Preliminary", "Reflection", &Item::preliminary, PropertyDescriptor::STANDARD);
			static BoundProp<std::string, 1> prop_summary(
			    "summary", "Reflection", &Item::summary, PropertyDescriptor::STANDARD);
			static BoundProp<int, 1> prop_ExplorerOrder(
			    "ExplorerOrder", "Reflection", &Class::explorerOrderIndex, PropertyDescriptor::STANDARD);
			static BoundProp<int, 1> prop_ExplorerImageIndex(
			    "ExplorerImageIndex", "Reflection", &Class::explorerImageIndex, PropertyDescriptor::STANDARD);
		}
	}
}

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

namespace RBX
{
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

namespace RBX
{
	namespace LDraw2Lua
	{
		LDraw2RobloxColorMap::~LDraw2RobloxColorMap() {}

		LDraw2RobloxPartMap::~LDraw2RobloxPartMap() {}

		LDraw2RobloxColorMap::LDraw2RobloxColorMap(int ldraw, int roblox) : ldrawCode(ldraw), robloxCode(roblox) {}

		NativeRobloxPart::NativeRobloxPart(int shape, int formFactor, std::string size, std::string offset)
		    : shape(shape), formFactor(formFactor), size(size), offset(offset)
		{
		}

		LDraw2RobloxPartMap::LDraw2RobloxPartMap(
		    std::string name, std::string description, std::string filename, int fidelity)
		    : name(name), description(description), filename(filename), fidelity(fidelity)
		{
		}

		void LDraw2RobloxPartMap::addPart(const NativeRobloxPart& part)
		{
			parts.push_back(part);
		}

		std::string LDraw2RobloxPartMap::getFilename() const
		{
			return filename;
		}

		NativeRobloxPart* LDraw2RobloxPartMap::getPart()
		{
			return parts.size() > 0 ? &parts.at(0) : NULL;
		}

		LuaObjectWriter::~LuaObjectWriter() {}

		// Zeroes the command's type, color and numeric values.
		LDrawCommand::LDrawCommand(LDraw2RobloxMapRoot* owner) : output(owner)
		{
			values[0] = 0.0;
			values[1] = 0.0;
			values[2] = 0.0;
			values[3] = 0.0;
			type = 0;
			values[4] = 0.0;
			color = 0;
			values[5] = 0.0;
			values[6] = 0.0;
			values[7] = 0.0;
			values[8] = 0.0;
			values[9] = 0.0;
			values[10] = 0.0;
			values[11] = 0.0;
			(void)std::string(""); // The original constructs and discards this temporary.
		}
	}
}
