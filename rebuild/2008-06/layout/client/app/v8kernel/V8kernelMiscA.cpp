// 2008-06 native RBX::Kernel (inactive); evidence in native-headers/v8kernel/Kernel2008.h.
// Verified by tests/record_native_kernel_stages.py. Rows: the scalar deleting destructor 005fb0c0 (vtable 0084105c is
// emitted here), numBodies 005faa20, numPoints 005faa30, numConnectors 005faa40. The constructor 005fb650 and the
// destructor 005faca0 are built but not exact: the donor KernelData (0x30, inline destructor) and CodeProfiler
// (0x20040) differ from the 2008 ones (0x3c with an out-of-line destructor 005fa970; 0xc048), see PROPOSALS.
// stepWorld 005fb3f0 and the insert / remove rows are not built (Body / Point / Connector).
#include "v8kernel/Kernel2008.h"
#include "v8kernel/KernelData.h"
#include "util/Profiling.h"

namespace RBX
{
	int Kernel::numKernels;

	// 005fb650 (not exact: KernelData / CodeProfiler sizes)
	Kernel::Kernel(IStage* upstream)
		: IStage(upstream, NULL),
		  inStepCode(false),
		  kernelData(new KernelData()),
		  profilingKernel(new Profiling::CodeProfiler("Kernel"))
	{
		++numKernels;
	}

	// 005faca0 (not exact: the donor ~KernelData is inline)
	Kernel::~Kernel()
	{
		--numKernels;
		delete kernelData;
	}

	// 0077d800 (folded `mov eax, 7`): KERNEL_STAGE of the 2008 StageType (opt-in native-headers/kernel-stages v8kernel/IStage.h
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
#include "v8kernel/Link.h"
#include "v8kernel/Body.h"

// DUPLICATE: G3D::Matrix3::_mul 005137f0 is the verbatim G3D 6.09 library body (native-classes/G3DMatrix3.cpp line
// 1641). It compiled byte-exact here too; kept out of the build so the library body is not defined twice.
#if defined(LINK_DUPLICATE_BODIES_ENABLED)
// 005137f0
void G3D::Matrix3::_mul(const Matrix3& A, const Matrix3& B, Matrix3& out) {
    const float* ARowPtr = A.elt[0];
    float* outRowPtr     = out.elt[0];
        outRowPtr[0] =
            ARowPtr[0] * B.elt[0][0] +
            ARowPtr[1] * B.elt[1][0] +
            ARowPtr[2] * B.elt[2][0];
        outRowPtr[1] =
            ARowPtr[0] * B.elt[0][1] +
            ARowPtr[1] * B.elt[1][1] +
            ARowPtr[2] * B.elt[2][1];
        outRowPtr[2] =
            ARowPtr[0] * B.elt[0][2] +
            ARowPtr[1] * B.elt[1][2] +
            ARowPtr[2] * B.elt[2][2];

    ARowPtr       = A.elt[1];
    outRowPtr     = out.elt[1];

        outRowPtr[0] =
            ARowPtr[0] * B.elt[0][0] +
            ARowPtr[1] * B.elt[1][0] +
            ARowPtr[2] * B.elt[2][0];
        outRowPtr[1] =
            ARowPtr[0] * B.elt[0][1] +
            ARowPtr[1] * B.elt[1][1] +
            ARowPtr[2] * B.elt[2][1];
        outRowPtr[2] =
            ARowPtr[0] * B.elt[0][2] +
            ARowPtr[1] * B.elt[1][2] +
            ARowPtr[2] * B.elt[2][2];

    ARowPtr       = A.elt[2];
    outRowPtr     = out.elt[2];

        outRowPtr[0] =
            ARowPtr[0] * B.elt[0][0] +
            ARowPtr[1] * B.elt[1][0] +
            ARowPtr[2] * B.elt[2][0];
        outRowPtr[1] =
            ARowPtr[0] * B.elt[0][1] +
            ARowPtr[1] * B.elt[1][1] +
            ARowPtr[2] * B.elt[2][1];
        outRowPtr[2] =
            ARowPtr[0] * B.elt[0][2] +
            ARowPtr[1] * B.elt[1][2] +
            ARowPtr[2] * B.elt[2][2];
}
#endif

namespace RBX {
// 005989d0 (registry ?recoveredFrameMultiply@RBX@@YAXABVCoordinateFrame@G3D@@0AAV23@@Z, a synthetic descriptive name).
// GUARDED: the target calls the private static G3D::Matrix3::_mul 005137f0 directly (no alias check), so the real
// declaration was a Matrix3 friend/member; the installed G3D Matrix3.h (tools/rbxgs) grants no such access (C2248).
// Remaining blocker: the original declaration of 005989d0 (batch 32 park note). Enable once a header grants access.
void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out);
#if defined(LINK_MATRIX3_GRANTS_MUL_ACCESS)
#pragma float_control(precise, off, push)
void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out) {
 G3D::Matrix3::_mul(A.rotation,B.rotation,out.rotation);
 out.translation = A.pointToWorldSpace(B.translation);
}
#pragma float_control(pop)
#endif
}
using namespace RBX;

// DUPLICATES kept out of the build: Link() 00613d20 and RevoluteLink::computeChildInParent 00613cc0 are byte-exact in
// native-classes/Leaves2008RevoluteLink.cpp (also exact here), Link::dirty 00613cb0 is exact in
// native-classes/Inferred_00613cb0.cpp (this donor-Body copy is not: RBXASSERT and the donor Body layout).
#if defined(LINK_DUPLICATE_BODIES_ENABLED)
// 00613d20
Link::Link():body(NULL) {stateIndex = Body::getNextStateIndex();}
#endif

// 0047d410 (folded empty body)
Link::~Link()
{
}

#if defined(LINK_DUPLICATE_BODIES_ENABLED)
// 00613cb0
void Link::dirty()
{
	if (body)
	{
		RBXASSERT(body->getLink() == this);
		body->getRoot()->advanceStateIndex();
	}
}
#endif

// 00613d60: DUPLICATE (batch 39). The 2008 body calls Body::updatePV 00599360 on the parent (+0x14) and then reads
// parent stateIndex +0x90 (native-headers/v8kernel/Body2008.h layout); it is now exact in
// native-classes/Leaves2008RevoluteLink.cpp against Body2008.h getStateIndex. This donor-Body copy had no candidate.
#if defined(LINK_DUPLICATE_BODIES_ENABLED)
const G3D::CoordinateFrame& Link::getChildInParent() const
{
	int bodyStateIndex = body->getParent()->getStateIndex();

	if (stateIndex != bodyStateIndex)
	{
		computeChildInParent(childInParent);
		stateIndex = bodyStateIndex;
	}
	return childInParent;
}
#endif

#if defined(LINK_DUPLICATE_BODIES_ENABLED)
// 00613cc0
void RevoluteLink::computeChildInParent(G3D::CoordinateFrame& answer) const
{
    G3D::CoordinateFrame rotatedParentCoord(
        Math::rotateAboutZ(parentCoord.rotation, jointAngle), 
        parentCoord.translation);

    recoveredFrameMultiply(rotatedParentCoord, childCoordInverse, answer);
}
#endif

#pragma float_control(pop)

namespace RBX
{
	void Body::onChildAdded(Body* child)
	{
		// makeCofmDirty() inlined once; only the recursive parent call stays a call.
		// INFERRED: Cofm dirty flag is the byte at +4, SimBody dirty flag is the byte at +8
		// (raw byte offsets, since those members are not visible in the headers).
		if (!cofm || !((char*)cofm)[4])
		{
			if (parent)
				parent->makeCofmDirty();
			else if (simBody)
				((char*)simBody)[8] = 1;
			if (cofm)
				((char*)cofm)[4] = 1;
		}

		// INFERRED: IndexArray::fastAppend stores the index in the child (+0x18) then appends to the G3D::Array.
		children.fastAppend(child);

		if (cofm == NULL)
		{
			cofm = new Cofm(this);
		}
	}
}

// INFERRED: Cache member names; member types evidenced by the constructor 004f1990
// (two std::map<BrickColor::Number, Color4> at +0/+0x20, GuidRegistryMutex at +0x40) and operator new(0x4c).
// INFERRED: free function name initialize (registry identity-unlock); stores the Cache at 00972880.
#include <map>
#include "v8datamodel/BrickColor.h"
#include "G3D/Color4.h"
#include "util/GuidRegistry.h"

namespace PlayerNativeMaterial {
namespace {

struct Cache
{
	std::map<RBX::BrickColor::Number, G3D::Color4> colors;
	std::map<RBX::BrickColor::Number, G3D::Color4> specular;
	RBX::GuidRegistryMutex mutex;
	Cache();
};

// 004f1990: the two map ctors (_Tree ctor 004f0fc0, ICF-shared) at +0 / +0x20, then GuidRegistryMutex 00563070 at +0x40.
Cache::Cache()
{
}

Cache* cache;

}
}

void __cdecl initialize(void)
{
	PlayerNativeMaterial::cache = new PlayerNativeMaterial::Cache;
}
