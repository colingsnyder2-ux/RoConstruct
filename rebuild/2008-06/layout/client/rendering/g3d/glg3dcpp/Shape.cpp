// =============================================================================
// Shape.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/Shape.cpp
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

// 00447e70: EnumDesc<T>::callDoSingleton and its target doSingleton (00447e10); T is read from the RTTI vftable the constructor called by 00447e10 installs (thunk_lane.py, no model)
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

template class RBX::Reflection::EnumDesc<CRenderSettings::GraphicsMode>;
// The neighbouring callDoSingleton / doSingleton pairs of the same CRenderSettings EnumDesc run (batch 51). Each
// doSingleton calls the constructor that EnumDescCtors2008.cpp specializes; its name string identifies the enum:
//   00447e00 -> 00447da0 (ctor 00447060 "AASamples", vftable 00815ec8)
//   00447fc0 -> 00447f60 (ctor 00447680 "Bevels", vftable 00815ef8)
//   00448030 -> 00447fd0 (ctor 00447800 "Shadow", vftable 00815f04)
template class RBX::Reflection::EnumDesc<CRenderSettings::AASamples>;
template class RBX::Reflection::EnumDesc<CRenderSettings::BevelMode>;
template class RBX::Reflection::EnumDesc<CRenderSettings::ShadowMode>;

// 00447ee0: EnumDesc<CRenderSettings::FrameRateManagerMode>::callDoSingleton, a 5-byte jump to 00447e80. The constructor called by the target installs the RTTI vftable of RBX::Reflection::EnumDesc<CRenderSettings::FrameRateManagerMode> (thunk_lane.py, no model)
template class RBX::Reflection::EnumDesc<CRenderSettings::FrameRateManagerMode>;

// 00447f50: EnumDesc<CRenderSettings::AntialiasingMode>::callDoSingleton, a 5-byte jump to 00447ef0. The constructor called by the target installs the RTTI vftable of RBX::Reflection::EnumDesc<CRenderSettings::AntialiasingMode> (thunk_lane.py, no model)
template class RBX::Reflection::EnumDesc<CRenderSettings::AntialiasingMode>;

// 2008-06 native tail-jump thunks (5 B `jmp`), identity placeholders. Callee identities: 0056fef0 is the reflection class-list
// accessor (function-local static vector, AppUnit5ACScriptContext.cpp rootDescriptor row); 0049edb0 is the Network::Client
// statics initializer (AutoRecover_0049edb0.cpp). Shapes from the byte-exact mined analogs src/2008-06/0056ff50.cpp / 0049f2d0.cpp.
// INFERRED: the wrapper names; the targets are separately compiled out-of-line functions.
#include <vector>

namespace RBX { namespace Reflection { class ClassDescriptor; } }

std::vector<RBX::Reflection::ClassDescriptor*>& __cdecl classDescriptorList_0056fef0();   // 0056fef0
void __cdecl clientStatics_0049edb0();                                                    // 0049edb0

// 0056ff50
std::vector<RBX::Reflection::ClassDescriptor*>& __cdecl sub_0056ff50()
{
    return classDescriptorList_0056fef0();
}

// 0049f2d0
void __cdecl sub_0049f2d0()
{
    clientStatics_0049edb0();
}

// INFERRED: 0056be10 is an identical-COMDAT-folded function-local-static getter, not a real Shape::axes body.
// It is labelled Shape::axes only because of the folded symbol name. The bytes build a static
// RBX::GuidRegistryMutex (ctor 00563070) with an atexit dtor and return its address.

namespace G3D
{
	class CoordinateFrame;

	class Shape
	{
	public:
		virtual CoordinateFrame& axes();
	};
}

namespace RBX
{
	// INFERRED: opaque layout; the ctor and dtor live elsewhere (ctor 00563070, dtor stub 007fd1a0)
	class GuidRegistryMutex
	{
	public:
		GuidRegistryMutex();
		~GuidRegistryMutex();
	};
}

G3D::CoordinateFrame& G3D::Shape::axes()
{
	static RBX::GuidRegistryMutex mutex;
	return *reinterpret_cast<G3D::CoordinateFrame*>(&mutex);
}

// 005bbea0: EnumDesc<RBX::Soundscape::ReverbType>::callDoSingleton, a 5-byte jump to 005bbe40. The constructor called by the target installs the RTTI vftable of RBX::Reflection::EnumDesc<RBX::Soundscape::ReverbType> (thunk_lane.py, no model)
#include "util/Sound.h"

template class RBX::Reflection::EnumDesc<RBX::Soundscape::ReverbType>;

// 005cd8b0: EnumDesc<T>::callDoSingleton and its target doSingleton (005cd850); T is read from the RTTI vftable the constructor called by 005cd850 installs (thunk_lane.py, no model)
#include "v8datamodel/Camera.h"

template class RBX::Reflection::EnumDesc<RBX::Camera::CameraType>;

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

// 0060b840: EnumDesc<RBX::Feature::LeftRight>::callDoSingleton, a 5-byte jump to 0060b7e0. The constructor called by the target installs the RTTI vftable of RBX::Reflection::EnumDesc<RBX::Feature::LeftRight> (thunk_lane.py, no model)
#include "v8datamodel/Feature.h"

template class RBX::Reflection::EnumDesc<RBX::Feature::LeftRight>;

// 0060b8b0: EnumDesc<RBX::Feature::InOut>::callDoSingleton, a 5-byte jump to 0060b850. The constructor called by the target installs the RTTI vftable of RBX::Reflection::EnumDesc<RBX::Feature::InOut> (thunk_lane.py, no model)
template class RBX::Reflection::EnumDesc<RBX::Feature::InOut>;
