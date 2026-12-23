// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /I{headers}/variants/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// native-flags: /I{headers}/variants/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8kernel/Kernel2008.h"
#include "v8kernel/KernelData.h"
#include "util/Profiling.h"
#include "v8kernel/Link.h"
#include "v8kernel/Body.h"
#include <map>
#include "v8datamodel/BrickColor.h"
#include "G3D/Color4.h"
#include "util/GuidRegistry.h"

namespace RBX
{
	int Kernel::numKernels;

	// 005fb650 (not exact: KernelData / CodeProfiler sizes)

	Kernel::~Kernel()
	{
		--numKernels;
		delete kernelData;
	}

	// through the native-flags line).
	IStage::StageType Kernel::getStageType()
	{
		return KERNEL_STAGE;
	}

	// 005faa20
	int Kernel::numBodies() const
	{
		return kernelData->bodies.size();
	}

	// 005faa30
	int Kernel::numPoints() const
	{
		return kernelData->points.size();
	}

	// 005faa40
	int Kernel::numConnectors() const
	{
		return kernelData->connectors.size();
	}
}

#pragma float_control(precise, off, push)

namespace RBX
{
	// 005989d0 (registry ?recoveredFrameMultiply@RBX@@YAXABVCoordinateFrame@G3D@@0AAV23@@Z, a synthetic descriptive name).
	// GUARDED: the target calls the private static G3D::Matrix3::_mul 005137f0 directly (no alias check), so the real
	// Remaining blocker: the original declaration of 005989d0 (parked note). Enable once a header grants access.
	void recoveredFrameMultiply(
	    const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out);
#if defined(LINK_MATRIX3_GRANTS_MUL_ACCESS)
#pragma float_control(precise, off, push)

	void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out)
	{
		G3D::Matrix3::_mul(A.rotation, B.rotation, out.rotation);
		out.translation = A.pointToWorldSpace(B.translation);
	}

#pragma float_control(pop)
#endif
}

using namespace RBX;

// 0047d410 (folded empty body)
Link::~Link() {}

// 00613d60

#pragma float_control(pop)

// INFERRED: Cache member names; member types evidenced by the constructor 004f1990
// (two std::map<BrickColor::Number, Color4> at +0/+0x20, GuidRegistryMutex at +0x40) and operator new(0x4c).
// INFERRED: free function name initialize (registry identity-unlock); stores the Cache at 00972880.

namespace PlayerNativeMaterial
{
	namespace
	{
		struct Cache
		{
			std::map<RBX::BrickColor::Number, G3D::Color4> colors;
			std::map<RBX::BrickColor::Number, G3D::Color4> specular;
			RBX::GuidRegistryMutex mutex;
			Cache();
		};

		// 004f1990
		Cache::Cache() {}

		Cache* cache;

	}
}

inline void __cdecl initialize(void)
{
	PlayerNativeMaterial::cache = new PlayerNativeMaterial::Cache;
}
