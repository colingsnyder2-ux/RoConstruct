// =============================================================================
// Shape__Exact_enum_item.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/Shape__Exact_enum_item.cpp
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

// INFERRED: method name getEnumItem (placeholder; no donor name recovered; the slot/binding is evidence).
#undef _RELEASEASSERT
#include <memory>
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surfaces.h"
#include "reflection/reflection.h"
#include "reflection/enumconverter.h"
#include "util/SurfaceTypeType.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		inline const Type& Type::singleton<Controller::InputType>()
		{
			return EnumDesc<Controller::InputType>::singleton();
		}
	}

	template<NormalId id, typename Enum>
	class SurfaceEnumPropDescriptor : public Reflection::EnumPropertyDescriptor
	{
	private:
		std::auto_ptr<typename Reflection::TypedPropertyDescriptor<Enum>::GetSet> getset;
	public:
		// slot 16 (+0x40)
		const Reflection::EnumDescriptor::Item* getEnumItem(const Reflection::DescribedBase* instance) const
		{
			Enum value = getset->getValue(instance);
			return Reflection::EnumDesc<Enum>::singleton().convertToItem(value);
		}
	};

	template class SurfaceEnumPropDescriptor<NORM_Y, SurfaceType>;
	template class SurfaceEnumPropDescriptor<NORM_Y, Controller::InputType>;
}
