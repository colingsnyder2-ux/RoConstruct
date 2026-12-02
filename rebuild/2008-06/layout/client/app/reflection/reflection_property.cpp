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

// 2008-06 native RBX::Reflection::EnumDescriptor registry members (flags copied from EnumDescriptorLifetime.cpp, the
// sibling unit holding ~EnumDescriptor 0056c080). The core reflection/enumconverter.h declares the constructor and
// the two private static registries out of line; none of them had a native body.
// Identity: registry ??0EnumDescriptor@Reflection@RBX@@IAE@PBDABVtype_info@@@Z (0056c590);
// ?allEnums@EnumDescriptor@Reflection@RBX@@CAAAV?$vector@PBVEnumDescriptor@... (0056bf90). 0056c520 carries the
// COMDAT-folded registry name ?dictionary@Name@RBX@@ but it is the map accessor the constructor calls before
// map<const Name*, const EnumDescriptor*>::operator[] 005644a0 (static at 00974b34, guard 00974b54).
#include "reflection/enumconverter.h"
#include <map>

namespace RBX
{
	namespace Reflection
	{
		// 0056bf90: function-local static vector 00974b18 (guard 00974b30, vector ctor 004293d0, atexit 007fd1c0).
		std::vector<const EnumDescriptor*>& EnumDescriptor::allEnums()
		{
			static std::vector<const EnumDescriptor*> enums;
			return enums;
		}

		// 0056c520: function-local static map 00974b34 (guard 00974b54, _Tree ctor 00446110, atexit 007fd200).
		std::map<const Name*, const EnumDescriptor*>& EnumDescriptor::allEnumsByName()
		{
			static std::map<const Name*, const EnumDescriptor*> enums;
			return enums;
		}

		// 0056c590 (`ret 8`): Type(typeName, type, "token" 0082f650) 004897a0, vtable 0082f648, allItems / enumCount /
		// enumCountMSB zeroed, then allEnums().push_back (004213a0) and allEnumsByName()[&name] = this (005644a0).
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

// 2008-06 native reflection type singletons of the application range 00564000..00570000 (inactive).
// Type::singleton<T> 0056ca70..0056cfb0: a function-local static Type(name, typeid(T)) built through the out-of-line
// Type(const char*, const type_info&) 0056bd90 (emitted here as the header-inline COMDAT), destroyed at exit by the
// atexit stubs 007fd210..007fd2d0. The name strings and type descriptors are read from the pushes of each body.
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
		// 0056ca70: "Object" 00821634, type descriptor 00937010 (boost::shared_ptr<DescribedBase>)
		template<>
		const Type& Type::singleton<boost::shared_ptr<DescribedBase> >()
		{
			static Type type("Object", typeid(boost::shared_ptr<DescribedBase>));
			return type;
		}

		// 0056cae0: "Instance" 0082d92c, 00935980 (boost::shared_ptr<Instance>)
		template<>
		const Type& Type::singleton<boost::shared_ptr<Instance> >()
		{
			static Type type("Instance", typeid(boost::shared_ptr<Instance>));
			return type;
		}

		// 0056cb50: "Objects" 0082f6a0, 00938950 (boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >)
		template<>
		const Type& Type::singleton<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >()
		{
			static Type type("Objects", typeid(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >));
			return type;
		}

		// 0056cbc0: "int" 00820df4, 0092bed0
		template<>
		const Type& Type::singleton<int>()
		{
			static Type type("int", typeid(int));
			return type;
		}

		// 0056cc30: "bool" 00820dec, 00929644
		template<>
		const Type& Type::singleton<bool>()
		{
			static Type type("bool", typeid(bool));
			return type;
		}

		// 0056cca0: "float" 00820e10, 0092bedc
		template<>
		const Type& Type::singleton<float>()
		{
			static Type type("float", typeid(float));
			return type;
		}

		// 0056cd10: "double" 0082f6a8, 0092bee8
		template<>
		const Type& Type::singleton<double>()
		{
			static Type type("double", typeid(double));
			return type;
		}

		// 0056cd80: "Content" 0082f6b0, 0092bf44 (RBX::ContentId)
		// Identity: Type::singleton<ContentId>() 0056cd80 is the only function here; RBX::TextureId has no Type function of
		// its own (AppUnit594_2008/TextureIdType2008.h forwards singleton<TextureId> inline to this one, and the TextureId
		// rows 005978a0 / 00597a90 call 0056cd80 directly), so 0056cd80 never carries the singleton<TextureId> name.
		template<>
		const Type& Type::singleton<ContentId>()
		{
			static Type type("Content", typeid(ContentId));
			return type;
		}

		// 0056cdf0: "string" 0082f6b8, 0092bef8
		template<>
		const Type& Type::singleton<std::string>()
		{
			static Type type("string", typeid(std::string));
			return type;
		}

		// 0056ce60: "Vector3" 0082f6c0, 00946364
		template<>
		const Type& Type::singleton<G3D::Vector3>()
		{
			static Type type("Vector3", typeid(G3D::Vector3));
			return type;
		}

		// 0056ced0: "Vector2int16" 0082f6c8, 00931034
		template<>
		const Type& Type::singleton<G3D::Vector2int16>()
		{
			static Type type("Vector2int16", typeid(G3D::Vector2int16));
			return type;
		}

		// 0056cf40: "Color3" 0082f6d8, 009463a4
		template<>
		const Type& Type::singleton<G3D::Color3>()
		{
			static Type type("Color3", typeid(G3D::Color3));
			return type;
		}

		// 0056cfb0: "Table" 0082f6e0, 0092bf60 (std::vector<Value>, the header's ValueCollection)
		template<>
		const Type& Type::singleton<ValueCollection>()
		{
			static Type type("Table", typeid(ValueCollection));
			return type;
		}
		// 0056d020: "Tuple" 0082f6e8, 00946340 (.?AUTuple@Reflection@RBX@@), untagged, atexit 007fd2e0.
		// TypeSingletonsBoot2008.cpp holds an INFERRED stand-in Type("Tuple", typeid(Tuple), "Complex") that says the exe has
		// none; this is the exe body. Guarded so the two never both define the specialization (proposal: drop the stand-in).
#ifdef APPUNIT564_DEFINES_TUPLE_SINGLETON
		template<>
		const Type& Type::singleton<Tuple>()
		{
			static Type type("Tuple", typeid(Tuple));
			return type;
		}
#endif

		// 0056d120: "BrickColor" 0082f710, 00935398, tag "int" 00820df4: the tagged Type(name, type, tag) 004897a0
		template<>
		const Type& Type::singleton<BrickColor>()
		{
			static Type type("BrickColor", typeid(BrickColor), "int");
			return type;
		}

		// 0056bee0 (registry placeholder func_0056bee0, 170 B, ret 8): PropertyDescriptor::write, beside
		// PropertyDescriptor::read 0056be00 of the same reflection unit; caller Instance::writeProperties 00558b80.
		// isReadOnly (slot +4) and bCanStreamWrite (bit 1 of +0x10) unless ignoreWriteProtection; new XmlElement (0x28)
		// tagged type.tag (+0x14 -> +0xc); new XmlAttribute (0x18) name_name (00975338) = &name (+4) appended to the
		// attribute list (+0x20/+0x24); writeValue slot +0x28. Body: the 2007 openrbx reflection_property.cpp.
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

// 2008-06 native Reflection::PropertyDescriptor constructor (inactive), reflection/property.cpp area 0056c000.
// reflection/property.h declares the protected constructor without a body. Same shape as SignalDescriptor's
// constructor 0056bab0 (AppUnit568Signal.cpp): the header-inline MemberDescriptor(ClassDescriptor&, name, category)
// 0056b480, then the two flag bits merged into the bitfield word +0x10 (bIsPublic = flags & UI; bCanStreamWrite from
// a signed shift: the target computes (flags sar 2) & 1, then add/or into bit 1; '!= 0' folds to shr 1 / and 2 and
// was rejected, as was the same pair assigned in the body), the Type reference at +0x14, and MemberDescriptorContainer<PropertyDescriptor>::declare 0056c170 on the
// property container at ClassDescriptor+8. The class is __declspec(novtable): no vftable store.
#include "reflection/object.h"

namespace RBX
{
	namespace Reflection
	{
		// 0056c650 ??0PropertyDescriptor@Reflection@RBX@@IAE@AAVClassDescriptor@12@ABVType@12@PBD2W4Functionality@012@@Z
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

// 2008-06 native Reflection::EnumDescriptor::~EnumDescriptor 0056c080 (donor tools/openrbx reflection_property.cpp:72 for the
// body; the allItems vector and Type base destruction are inline in the target).
#include <algorithm>

namespace RBX { namespace Reflection {
EnumDescriptor::~EnumDescriptor()
{
    allEnums().erase(std::find(allEnums().begin(), allEnums().end(), this));
}
}}

// 2008-06 native RBX::Reflection::EnumDescriptor members of the reflection type unit (0056bf90..0056c520 lies
// between the signal unit 0056a590..0056bd8f and the TypedPropertyDescriptor/Value rows of Inferred_0056f0b0.cpp).
// reflection/enumconverter.h (core, read-only) declares ~EnumDescriptor out of line; allEnums() 0056bf90 is the
// out-of-line private static accessor it calls three times.

