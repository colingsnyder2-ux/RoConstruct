// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// ownerless:005ea320 lane. Native recovery of the slot-16 (+0x40) virtual of
// RBX::SurfaceEnumPropDescriptor<face, Enum>:
//   005ee550 = SurfaceType instantiation (call_once &005ed620, singleton 005ed5c0, flag 0097b11c)
//   005edb80 = Controller::InputType instantiation (call_once &005ed690, singleton 005ed630, flag 0097b120)
// Evidence: work/native-client/layout/vtables.json vftable
//   .?AV?$SurfaceEnumPropDescriptor@$00W4SurfaceType@RBX@@@RBX@@ slot 16 = 005ee550
//   .?AV?$SurfaceEnumPropDescriptor@$00W4InputType@Controller@RBX@@@ slot 16 = 005edb80
// and rebuild/2008-06/native-classes/LuaBridge2008Instance.cpp:83-86 (slot 16 returns the
// const EnumDescriptor::Item* at index getEnumValue() of the enum's item vector).
// The body reads getset (+0x1c), calls getset->getValue(instance), then inlines
// EnumDesc<Enum>::singleton().convertToItem(value) (enumToItem vector bounds checks).
// INFERRED: method name getEnumItem (placeholder; no donor name recovered; the slot/binding is evidence).
#undef _RELEASEASSERT
#include <memory>
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surfaces.h"
#include "reflection/reflection.h"
#include "reflection/enumconverter.h"
#include "util/SurfaceTypeType.h"

namespace RBX {
	// The same specialization as util/ControllerInputTypeType.h, which cannot be included here:
	// its util/Controller.h redefines the RBX::Controller that v8world/Controller.h already
	// declares through PartInstance.h (see native-classes/SurfacePropDescriptor.cpp:15-21).
	namespace Reflection {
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
