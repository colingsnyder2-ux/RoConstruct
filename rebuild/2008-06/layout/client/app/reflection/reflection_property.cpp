// =============================================================================
// reflection_property.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/reflection/reflection_property.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/enumconverter.h"
#include <map>

namespace RBX
{
	namespace Reflection
	{
		std::vector<const EnumDescriptor*>& EnumDescriptor::allEnums()
		{
			static std::vector<const EnumDescriptor*> enums;
			return enums;
		}

		std::map<const Name*, const EnumDescriptor*>& EnumDescriptor::allEnumsByName()
		{
			static std::map<const Name*, const EnumDescriptor*> enums;
			return enums;
		}

		EnumDescriptor::EnumDescriptor(const char* typeName, const type_info& type)
			: Type(typeName, type, "token"),
			  allItems(),
			  enumCount(0),
			  enumCountMSB(0)
		{
			allEnums().push_back(this);
			allEnumsByName()[&name] = this;
		}
	}
}

#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "util/ContentProvider.h"
#include "G3D/Vector2int16.h"
#include "G3D/Color3.h"
#include "v8datamodel/BrickColor.h"
#include "reflection/property.h"
#include "v8xml/XmlElement.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		const Type& Type::singleton<boost::shared_ptr<DescribedBase> >()
		{
			static Type type("Object", typeid(boost::shared_ptr<DescribedBase>));
			return type;
		}

		template<>
		const Type& Type::singleton<boost::shared_ptr<Instance> >()
		{
			static Type type("Instance", typeid(boost::shared_ptr<Instance>));
			return type;
		}

		template<>
		const Type& Type::singleton<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >()
		{
			static Type type("Objects", typeid(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >));
			return type;
		}

		template<>
		const Type& Type::singleton<int>()
		{
			static Type type("int", typeid(int));
			return type;
		}

		template<>
		const Type& Type::singleton<bool>()
		{
			static Type type("bool", typeid(bool));
			return type;
		}

		template<>
		const Type& Type::singleton<float>()
		{
			static Type type("float", typeid(float));
			return type;
		}

		template<>
		const Type& Type::singleton<double>()
		{
			static Type type("double", typeid(double));
			return type;
		}

		template<>
		const Type& Type::singleton<ContentId>()
		{
			static Type type("Content", typeid(ContentId));
			return type;
		}

		template<>
		const Type& Type::singleton<std::string>()
		{
			static Type type("string", typeid(std::string));
			return type;
		}

		template<>
		const Type& Type::singleton<G3D::Vector3>()
		{
			static Type type("Vector3", typeid(G3D::Vector3));
			return type;
		}

		template<>
		const Type& Type::singleton<G3D::Vector2int16>()
		{
			static Type type("Vector2int16", typeid(G3D::Vector2int16));
			return type;
		}

		template<>
		const Type& Type::singleton<G3D::Color3>()
		{
			static Type type("Color3", typeid(G3D::Color3));
			return type;
		}

		template<>
		const Type& Type::singleton<ValueCollection>()
		{
			static Type type("Table", typeid(ValueCollection));
			return type;
		}
		// TypeSingletonsBoot2008.cpp holds an INFERRED stand-in Type("Tuple", typeid(Tuple), "Complex") that says the exe has
#ifdef APPUNIT564_DEFINES_TUPLE_SINGLETON
		template<>
		const Type& Type::singleton<Tuple>()
		{
			static Type type("Tuple", typeid(Tuple));
			return type;
		}
#endif

		template<>
		const Type& Type::singleton<BrickColor>()
		{
			static Type type("BrickColor", typeid(BrickColor), "int");
			return type;
		}

		XmlElement* PropertyDescriptor::write(const DescribedBase* instance, bool ignoreWriteProtection) const
		{
			if (!ignoreWriteProtection) {
				if (isReadOnly()) {
					return NULL;
				}

				if (!canStreamWrite()) {
					return NULL;
				}
			}

			XmlElement* element = new XmlElement(type.tag);

			element->addAttribute<const RBX::Name*>(name_name, &name);

			writeValue(instance, element);

			return element;
		}
	}
}

#include "reflection/object.h"

namespace RBX
{
	namespace Reflection
	{
		PropertyDescriptor::PropertyDescriptor(ClassDescriptor& classDescriptor, const Type& type, const char* name, const char* category, Functionality flags)
			: MemberDescriptor(classDescriptor, name, category),
			  bIsPublic(flags & UI),
			  bCanStreamWrite((flags & STREAMING) >> 2),
			  type(type)
		{
			classDescriptor.PropertyContainer::declare(this);
		}
	}
}
