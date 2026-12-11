// =============================================================================
// Accoutrement__AppUnit5B0_2008Accoutrement.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Accoutrement__AppUnit5B0_2008Accoutrement.cpp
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

#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/XmlElement.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"

namespace RBX
{
	// INFERRED: the one definition lives in Accoutrement.cpp (same original unit, external linkage); these are references.
	extern Reflection::PropDescriptor<Accoutrement, G3D::CoordinateFrame> prop_AttachmentPoint;
	extern Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentPos;
	extern Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentForward;
	extern Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentUp;
	extern Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentRight;
	extern Reflection::PropDescriptor<Accoutrement, int> prop_BackendAccoutrementState;

	void Accoutrement::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		const Name* name = NULL;
		if (const XmlAttribute* attrib = propertyElement->findAttribute(name_name))
		{
			if (attrib->getValue(name))
			{
				if (name->name == "BackendAccoutrementState")
					return;
			}
		}
		Instance::readProperty(propertyElement, binder);
	}

	const PartInstance* Accoutrement::getHandleConst() const
	{
		return dynamic_cast<PartInstance*>(findFirstChildByName("Handle"));
	}

	const G3D::CoordinateFrame Accoutrement::getLocation() const
	{
		const PartInstance* handle = getHandleConst();
		return handle ? handle->getCoordinateFrame() : G3D::CoordinateFrame();
	}

	void Accoutrement::setAttachmentPoint(const G3D::CoordinateFrame& value)
	{
		if (value != attachmentPoint)
		{
			attachmentPoint = value;
			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->raiseDrawChanged();
			raisePropertyChanged(prop_AttachmentPoint);
			if (weld)
				weld->setC1(attachmentPoint);
		}
	}

	void Accoutrement::setAttachmentForward(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 oldX = c.rotation.getColumn(0);
		G3D::Vector3 oldY = c.rotation.getColumn(1);
		G3D::Vector3 z = -v.direction();
		G3D::Vector3 x = oldY.cross(z);
		x.unitize();
		G3D::Vector3 y = z.cross(x);
		y.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	void Accoutrement::setAttachmentUp(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 col0 = c.rotation.getColumn(0);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);
		G3D::Vector3 y = v.direction();
		G3D::Vector3 yc = y;
		G3D::Vector3 oldX = col0;
		G3D::Vector3 z = oldX.cross(yc);
		z.unitize();
		G3D::Vector3 yy = y;
		G3D::Vector3 zc = z;
		G3D::Vector3 x = yy.cross(zc);
		x.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	void Accoutrement::setAttachmentRight(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 col1 = c.rotation.getColumn(1);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);
		G3D::Vector3 x = v.direction();
		G3D::Vector3 xc = x;
		G3D::Vector3 oldY = col1;
		G3D::Vector3 z = xc.cross(oldY);
		z.unitize();
		G3D::Vector3 xx = x;
		G3D::Vector3 zc = z;
		G3D::Vector3 y = zc.cross(xx);
		y.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	XmlElement* Accoutrement::write()
	{
		if (!writeUnlocked)
			return new XmlElement(tag_External, InstanceHandle(this));
		else
			return Instance::write();
	}

	Accoutrement::AccoutrementState Accoutrement::computeDesiredState(Instance* testParent)
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(testParent);
		if (!humanoid)
			return IN_WORKSPACE;
		if (!humanoid->getTorso())
			return NOTHING;
		return EQUIPPED;
	}

	Accoutrement::AccoutrementState Accoutrement::computeDesiredState()
	{
		if (!getHandleConst())
			return NOTHING;
		if (!Workspace::contextInWorkspace(this))
			return HAS_HANDLE;
		return computeDesiredState(getParent());
	}

	void Accoutrement::updateDesiredState()
	{
		setDesiredState(computeDesiredState(), ServiceProvider::findServiceProvider(this));
	}

	void Accoutrement::onAncestorChanged(const AncestorChanged& event)
	{
		const ServiceProvider* oldProvider = ServiceProvider::findServiceProvider(event.oldParent);
		const ServiceProvider* newProvider = ServiceProvider::findServiceProvider(event.newParent);
		if (oldProvider)
		{
			if (Network::Players::backendProcessing(oldProvider, true))
				setDesiredState(NOTHING, oldProvider);
			else
				backendAccoutrementState = NOTHING;
		}
		Instance::onAncestorChanged(event);
		if (newProvider && Network::Players::backendProcessing(newProvider, true))
			updateDesiredState();
	}
}

template class RBX::Notifier<RBX::Workspace,RBX::DrawChanged>;
template class boost::shared_ptr<RBX::Weld>;
template class std::vector<RBX::Listener<RBX::Workspace,RBX::DrawChanged> *,std::allocator<RBX::Listener<RBX::Workspace,RBX::DrawChanged> *> >;
