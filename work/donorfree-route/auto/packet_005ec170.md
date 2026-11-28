You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?intToNormalId@RBX@@YA?AW4NormalId@1@H@Z at 0x005ec170   (demangled: enum RBX::NormalId __cdecl RBX::intToNormalId(int))
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005ec170 mov    eax, dword ptr [esp + 4]     
005ec174 ret                                 
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
// ---- tools/rbxgs/Client/App/roc_espeon_aug2007_abstract_family_d41596b0c632e733.cpp
InObject;

		RBX::NormalId face = getCoordOrientation() == Z_OUT
							     ? faceId
							     : RBX::intToNormalId((faceId + NORM_X_NEG) % NORM_UNDEFINED);

		return G3D::CoordinateFrame(RBX::normalIdToMatrix3(face), ptInObject);
	}

	void Feature::setFaceId(NormalId value)
	{
		if (faceId != value)
		{
			faceId = value;
			raisePropertyChanged(prop_FaceId);
		}
	}

	void Feature::setTopBottom(TopBottom value)
	{
		if (topBottom != value)
		{
			topBottom = value;
			raisePropertyChanged(prop_TopBottom);
		}
	}

	void Feature::setLeftRight(LeftRight value)
	{
		if (leftRight != value)
		{
			leftRight = value;
			raisePropertyChanged(prop_LeftRight);
		}
	}

	void Feature::setInOut(InOut value)
	{
		if (inOut != value)
		{
			inOut = value;
			raisePropertyChanged(prop_InOut);
		}
	}

    const char* sHole = "Hole";

	Hole::Hole()
	{
		setName("Hole");
	}

	void Hole::render3dAdorn(Adorn* adorn)
	{
		G3D::CoordinateFrame worldCoord;

		if (getRenderCoord(worldCoord))
			DrawAdorn::cylinder(adorn, worldCoord, 2, 0.2, 0.3, G3D::Color3::black());
	}

    const char* sMotorFeature = "MotorFeature";

	MotorFeature::MotorFeature()
	{
		setName("MotorFeature");
	}

	void MotorFeature::render3dAdorn(Adorn* adorn)
	{
		G3D::CoordinateFrame worldCoord;

		if (getRenderCoord(worldCoord))
			DrawAdorn::cylinder(adorn, worldCoord, 2, 1.0, 0.3, G3D::Color3::yellow());
	}

    const char* sVelocityMotor = "VelocityMotor";

	VelocityMotor::VelocityMotor()
		: DescribedCreatable(new MotorJoint())
	{
		setName("VelocityMotor");
	}

	VelocityMotor::~VelocityMotor()
	{
	}

	// TODO: figure out where this can go, maybe it's not an inline? it's the
	// only way i can make this work sensibly though
	static inline Primitive* _getParentPrimitive(Instance* instance)
	{
		if (instance)
		{
			PartInstance* part = dynamic_cast<PartInstance*>(instance->getParent());

			if (part)
				return part->getPrimitive();
		}

		return NULL;
	}

	void VelocityMotor::setPart(int i, Feature* feature)
	{
		Primitive* prim = _getParentPrimitive(feature);

		G3D::CoordinateFrame c = feature ? feature->computeLocalCoordinateFrame() : G3D::CoordinateFrame();

		if (motorJoint()->getPrimitive(i) != prim)
		{
			motorJoint()->setPrimitive(i, prim);

			if (prim)
				motorJoint()->setJointCoord(i, c);
		}
	}

	void VelocityMotor::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);

		setPart(0, dynamic_cast<Feature*>(this->getParent()));

		World* oldWorld = motorJoint()->getWorld();
		World* wsWorld = Workspace::getWorldIfInWorkspace(this);

		if (oldWorld != wsWorld)
		{
			if (oldWorld)
			{
				oldWorld->removeJoint(motorJoint());
				setPart(0, NULL);
				setPart(1, NULL);
				RBXASSERT(!motorJoint()->getWorld());
			}

			if (wsWorld)
			{
				wsWorld->insertJoint(motorJoint());
				RBXASSERT(motorJoint()->getWorld());
			}
		}
	}

	void VelocityMotor::onEvent_HoleAncestorChanged()
	{
		RBXASSERT(hole.get());
		setPart(1, hole.get());
	}

	void VelocityMotor::setHole(Hole* value)
	{
		if (value != getHole())
		{
			hole = RBX::shared_from(value);
			raisePropertyChanged(prop_Hole);

			setPart(1, getHole());

			if (getHole())
				holeAncestorChanged = event_ancestryChanged.connect(hole.get(), boost::bind(&VelocityMotor::onEvent_HoleAncestorChanged, this));
			else
				holeAncestorChanged.disconnect();
		}
	}

	float VelocityMotor::getMaxVelocity() const
	{
		return rbx_static_cast<MotorJoint*>(joint)->maxVelocity;
	}

	void VelocityMotor::setMaxVelocity(float value)
	{
		if (value != getMaxVelocity())
		{
			rbx_static_cast<MotorJoint

// ---- tools/rbxgs/Client/App/roc_espeon_aug2007_abstract_family_e34cd2ddfdddacd9.cpp
InObject;

		RBX::NormalId face = getCoordOrientation() == Z_OUT
							     ? faceId
							     : RBX::intToNormalId((faceId + NORM_X_NEG) % NORM_UNDEFINED);

		return G3D::CoordinateFrame(RBX::normalIdToMatrix3(face), ptInObject);
	}

	void Feature::setFaceId(NormalId value)
	{
		if (faceId != value)
		{
			faceId = value;
			raisePropertyChanged(prop_FaceId);
		}
	}

	void Feature::setTopBottom(TopBottom value)
	{
		if (topBottom != value)
		{
			topBottom = value;
			raisePropertyChanged(prop_TopBottom);
		}
	}

	void Feature::setLeftRight(LeftRight value)
	{
		if (leftRight != value)
		{
			leftRight = value;
			raisePropertyChanged(prop_LeftRight);
		}
	}

	void Feature::setInOut(InOut value)
	{
		if (inOut != value)
		{
			inOut = value;
			raisePropertyChanged(prop_InOut);
		}
	}

    const char* sHole = "Hole";

	Hole::Hole()
	{
		setName("Hole");
	}

	void Hole::render3dAdorn(Adorn* adorn)
	{
		G3D::CoordinateFrame worldCoord;

		if (getRenderCoord(worldCoord))
			DrawAdorn::cylinder(adorn, worldCoord, 2, 0.2, 0.3, G3D::Color3::black());
	}

    const char* sMotorFeature = "MotorFeature";

	MotorFeature::MotorFeature()
	{
		setName("MotorFeature");
	}

	void MotorFeature::render3dAdorn(Adorn* adorn)
	{
		G3D::CoordinateFrame worldCoord;

		if (getRenderCoord(worldCoord))
			DrawAdorn::cylinder(adorn, worldCoord, 2, 1.0, 0.3, G3D::Color3::yellow());
	}

    const char* sVelocityMotor = "VelocityMotor";

	VelocityMotor::VelocityMotor()
		: DescribedCreatable(new MotorJoint())
	{
		setName("VelocityMotor");
	}

	VelocityMotor::~VelocityMotor()
	{
	}

	// TODO: figure out where this can go, maybe it's not an inline? it's the
	// only way i can make this work sensibly though
	static inline Primitive* _getParentPrimitive(Instance* instance)
	{
		if (instance)
		{
			PartInstance* part = dynamic_cast<PartInstance*>(instance->getParent());

			if (part)
				return part->getPrimitive();
		}

		return NULL;
	}

	void VelocityMotor::setPart(int i, Feature* feature)
	{
		Primitive* prim = _getParentPrimitive(feature);

		G3D::CoordinateFrame c = feature ? feature->computeLocalCoordinateFrame() : G3D::CoordinateFrame();

		if (motorJoint()->getPrimitive(i) != prim)
		{
			motorJoint()->setPrimitive(i, prim);

			if (prim)
				motorJoint()->setJointCoord(i, c);
		}
	}

	void VelocityMotor::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);

		setPart(0, dynamic_cast<Feature*>(this->getParent()));

		World* oldWorld = motorJoint()->getWorld();
		World* wsWorld = Workspace::getWorldIfInWorkspace(this);

		if (oldWorld != wsWorld)
		{
			if (oldWorld)
			{
				oldWorld->removeJoint(motorJoint());
				setPart(0, NULL);
				setPart(1, NULL);
				RBXASSERT(!motorJoint()->getWorld());
			}

			if (wsWorld)
			{
				wsWorld->insertJoint(motorJoint());
				RBXASSERT(motorJoint()->getWorld());
			}
		}
	}

	void VelocityMotor::onEvent_HoleAncestorChanged()
	{
		RBXASSERT(hole.get());
		setPart(1, hole.get());
	}

	void VelocityMotor::setHole(Hole* value)
	{
		if (value != getHole())
		{
			hole = RBX::shared_from(value);
			raisePropertyChanged(prop_Hole);

			setPart(1, getHole());

			if (getHole())
				holeAncestorChanged = event_ancestry
## A sibling native source (style example)
// AdornRbxGfx.cpp
// RBX::AdornRbxGfx bodies as compiled into the June 2008 client (inactive native recovery).
// Declarations: native-headers/RbxGraphics/AdornRbxGfx2008.h. Verified by tests/record_native_adorn.py (VS2008 RTM
// 21022, document-swap flags + Ogre 1.4.5 client headers + /fp:fast).
//
// Only bodies that need nothing beyond the AdornRbxGfx layout and the Ogre / std headers are built here. Everything
// that reads the Ogre::VisualEngine (+0x4: scene manager +0x4, 2D manager +0x14, viewport +0x10) or calls the exe-local
// RbxSceneNode / RbxEntity / RbxSubEntity / RbxFont methods waits for those declarations (see the recorder receipt).
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
#include "RbxGraphics/AdornRbxGfx2008.h"
#include <OgreSceneNode.h>
#include <OgreMatrix3.h>
#include <OgreMatrix4.h>
#include <OgreQuaternion.h>
#include <OgreVector3.h>
#include "util/Utilities.h"
#include "RenderLib/TextureProxy2008.h"

// The AdornRbxGfx image block (0066fc30..00671d5f) holds the out-of-line members of its four containers. Explicit
// instantiation emits the same COMDATs here: std::map<std::string, Ogre::MeshPtr> (+0x78), std::map<std::string,
// Ogre::SceneNode*> (+0xb8 / +0xf4), std::vector<Ogre::RbxSubEntity*> (+0x48 / +0x60), std::vector<Ogre::SceneNode*>
// (+0xa0 / +0xdc).
template class std::map<std::string, Ogre::MeshPtr>;
template class std::_Tree<std::_Tmap_traits<std::string, Ogre::MeshPtr, std::less<std::string>,
                                            std::allocator<std::pair<const std::string, Ogre::MeshPtr> >, false> >;
template class std::map<std::string, Ogre::SceneNode*>;
template class std::_Tree<std::_Tmap_traits<std::string, Ogre::SceneNode*, std::less<std::string>,
                                            std::allocator<std::pair<const std::string, Ogre::SceneNode*> >, false> >;
template class std::vector<Ogre::RbxSubEntity*>;
template class std::vector<Ogre::SceneNode*>;

namespace RBX
{
    // 0097da58: incremented by uniqueName 0066fc00, reset to 0 by finishRenderPass 00671f90.
    int nameCounter;   // global 0097da58: external linkage (AdornRbxGfx2d.cpp finishRenderPass is exact only so)

    void AdornRbxGfx::setObjectToWorldMatrix(const G3D::CoordinateFrame& c)
    {
        objectToWorld = c;
    }

    // Slots 15 / 22 / 23 are empty: the image folds them onto the shared `ret 4` / `ret 0xc` / `ret 0x10` bodies
    // 0070bdf0 / 006ad2a0 / 004e83a0.
    void AdornRbxGfx::setColor(const G3D::Color4& color)
    {
    }

    void AdornRbxGfx::lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float scale)
    {
    }

    void AdornRbxGfx::axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale)
    {
    }

    // G3D::Matrix3 / Vector3 and Ogre::Matrix3 / Vector3 share their float layout; the original passes the addresses of
    // objectToWorld.rotation (+0x114) and .translation (+0x138) straight to the Ogre calls.
    void AdornRbxGfx::getObjectToWorld(Ogre::Matrix4& transform, const Ogre::Vector3& offset, const Ogre::Vector3& scale,
                                       const Ogre::Quaternion& rotation)
    {
        Ogre::Quaternion q;
        q.FromRotationMatrix(reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation));
        q = q * rotation;
        transform.makeTransform(offset + reinterpret_cast<const Ogre::Vector3&>(ob
