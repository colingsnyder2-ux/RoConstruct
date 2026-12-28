// ReflectionMetadata.cpp
// Loads and looks up the XML metadata describing classes and members for the editor.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"
#include <afxpriv.h>
#include <shlwapi.h>
#include "v8xml/SerializerV2.h"
#include <fstream>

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

			static __forceinline Instance* childOf(Instance* parent, const std::string& name)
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
