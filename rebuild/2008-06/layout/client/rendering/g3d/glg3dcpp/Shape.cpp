// =============================================================================
// Shape.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/Shape.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CRenderSettings.h"
#include "reflection/enumconverter.h"

template class RBX::Reflection::EnumDesc<CRenderSettings::GraphicsMode>;
template class RBX::Reflection::EnumDesc<CRenderSettings::AASamples>;
template class RBX::Reflection::EnumDesc<CRenderSettings::BevelMode>;
template class RBX::Reflection::EnumDesc<CRenderSettings::ShadowMode>;

template class RBX::Reflection::EnumDesc<CRenderSettings::FrameRateManagerMode>;

template class RBX::Reflection::EnumDesc<CRenderSettings::AntialiasingMode>;

// INFERRED: the wrapper names; the targets are separately compiled out-of-line functions.
#include <vector>

namespace RBX { namespace Reflection { class ClassDescriptor; } }

std::vector<RBX::Reflection::ClassDescriptor*>& __cdecl classDescriptorList_0056fef0();   // 0056fef0
void __cdecl clientStatics_0049edb0();                                                    // 0049edb0

std::vector<RBX::Reflection::ClassDescriptor*>& __cdecl sub_0056ff50()
{
	return classDescriptorList_0056fef0();
}

void __cdecl sub_0049f2d0()
{
	clientStatics_0049edb0();
}

// INFERRED: 0056be10 is an identical-COMDAT-folded function-local-static getter, not a real Shape::axes body.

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

#include "util/Sound.h"

template class RBX::Reflection::EnumDesc<RBX::Soundscape::ReverbType>;

#include "v8datamodel/Camera.h"

template class RBX::Reflection::EnumDesc<RBX::Camera::CameraType>;

// INFERRED: method name getEnumItem (placeholder; no donor name recovered; the slot/binding is evidence).
#undef _RELEASEASSERT
#include <memory>
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surfaces.h"
#include "reflection/reflection.h"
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

#include "v8datamodel/Feature.h"

template class RBX::Reflection::EnumDesc<RBX::Feature::LeftRight>;

template class RBX::Reflection::EnumDesc<RBX::Feature::InOut>;
