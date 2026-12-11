// =============================================================================
// Accoutrement__Accoutrement.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Accoutrement__Accoutrement.cpp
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
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/PartInstance.h"
#include "humanoid/Humanoid.h"
#include "tool/DragUtilities.h"
#include <boost/bind.hpp>

namespace RBX
{
	const char sAccoutrement[] = "Accoutrement";
	const char sHat[] = "Hat";

	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	template<> Reflection::ClassDescriptor& Reflection::Described<Accoutrement, sAccoutrement,
		FactoryProduct<Accoutrement, Instance, sAccoutrement> >::classDescriptor() {
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sAccoutrement);
		return descriptor;
	}
	template<> Reflection::ClassDescriptor& Reflection::Described<Hat, sHat,
		FactoryProduct<Hat, Accoutrement, sHat> >::classDescriptor() {
		static Reflection::ClassDescriptor descriptor(Accoutrement::classDescriptor(), sHat);
		return descriptor;
	}

	template class FactoryProduct<Accoutrement, Instance, sAccoutrement>;
	template class FactoryProduct<Hat, Accoutrement, sHat>;
	template DescribedCreatable<Accoutrement, Instance, sAccoutrement>::DescribedCreatable();
	template DescribedCreatable<Hat, Accoutrement, sHat>::DescribedCreatable();

	Reflection::PropDescriptor<Accoutrement, G3D::CoordinateFrame> prop_AttachmentPoint(
		"AttachmentPoint",
		"Appearance",
		&Accoutrement::getAttachmentPoint,
		&Accoutrement::setAttachmentPoint,
		Reflection::PropertyDescriptor::STREAMING);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentPos(
		"AttachmentPos",
		"Appearance",
		&Accoutrement::getAttachmentPos,
		&Accoutrement::setAttachmentPos,
		Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentForward(
		"AttachmentForward",
		"Appearance",
		&Accoutrement::getAttachmentForward,
		&Accoutrement::setAttachmentForward,
		Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentUp(
		"AttachmentUp",
		"Appearance",
		&Accoutrement::getAttachmentUp,
		&Accoutrement::setAttachmentUp,
		Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentRight(
		"AttachmentRight",
		"Appearance",
		&Accoutrement::getAttachmentRight,
		&Accoutrement::setAttachmentRight,
		Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, int> prop_BackendAccoutrementState(
		"BackendAccoutrementState",
		"Appearance",
		&Accoutrement::getBackendAccoutrementState,
		&Accoutrement::setBackendAccoutrementState,
		Reflection::PropertyDescriptor::STREAMING);

	Accoutrement::Accoutrement()
		: backendAccoutrementState(NOTHING)
	{
		setName("Accoutrement");
	}

	Accoutrement::~Accoutrement()
	{
	}

	const G3D::CoordinateFrame& Accoutrement::getAttachmentPoint() const
	{
		return attachmentPoint;
	}

	// it __declspec(noinline) for the same reason. INFERRED: the attribute is not proven to be original source.
	__declspec(noinline) void Accoutrement::downFrom_InCharacter()
	{
		characterChildAdded.disconnect();
		characterChildRemoved.disconnect();
	}

	const G3D::Vector3 Accoutrement::getAttachmentPos() const
	{
		return attachmentPoint.translation;
	}

	const G3D::Vector3 Accoutrement::getAttachmentForward() const
	{
		return attachmentPoint.lookVector();
	}

	const G3D::Vector3 Accoutrement::getAttachmentUp() const
	{
		return attachmentPoint.upVector();
	}

	const G3D::Vector3 Accoutrement::getAttachmentRight() const
	{
		return attachmentPoint.rightVector();
	}

	void Accoutrement::onCameraNear(float distance)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (ICameraSubject* subject = dynamic_cast<ICameraSubject*>(getChild(i)))
				subject->onCameraNear(distance);
		}
	}

	void Accoutrement::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(getChild(i)))
				renderable->render3dSelect(adorn, selectState);
		}
	}

	void Accoutrement::setBackendAccoutrementState(int value)
	{
		if (value != backendAccoutrementState)
		{
			backendAccoutrementState = (AccoutrementState)value;
			raisePropertyChanged(prop_BackendAccoutrementState);
		}
	}

	void Accoutrement::setDesiredState(AccoutrementState desiredState, const ServiceProvider* serviceProvider)
	{
		do
		{
			if (backendAccoutrementState < desiredState)
			{
				switch (backendAccoutrementState)
				{
				case IN_CHARACTER:
					upTo_Equipped();
					break;
				case IN_WORKSPACE:
					upTo_InCharacter();
					break;
				case HAS_HANDLE:
					upTo_InWorkspace();
					break;
				case NOTHING:
					connectTouchEvent();
					break;
				default:
					break;
				}
				setBackendAccoutrementState(backendAccoutrementState + HAS_HANDLE);
			}
			else if (desiredState < backendAccoutrementState)
			{
				switch (backendAccoutrementState)
				{
				case EQUIPPED:
					downFrom_Equipped();
					break;
				case IN_CHARACTER:
					downFrom_InCharacter();
					break;
				case IN_WORKSPACE:
					downFrom_InWorkspace();
					break;
				case HAS_HANDLE:
					downFrom_HasHandle();
					break;
				default:
					break;
				}
				setBackendAccoutrementState(backendAccoutrementState - HAS_HANDLE);
			}
		} while (desiredState != backendAccoutrementState);
	}

	void Accoutrement::upTo_Equipped()
	{
		handleTouched.disconnect();

		std::vector<boost::weak_ptr<PartInstance> > parts;
		PartInstance::findParts(this, parts);
		DragUtilities::unJoinFromOutsiders(parts);

		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* head = humanoid->getHead();
		PartInstance* handle = getHandle();
		if (handle)
			handle->setCanCollide(false);   // 0059dd80, 2008 addition to the donor body

		buildWeld(head, handle, humanoid->getTopOfHead(), attachmentPoint, "HeadWeld");
	}

	void Accoutrement::downFrom_Equipped()
	{
		ModelInstance* character = NULL;

		if (weld)
		{
			PartInstance* part = weld->getPart0();
			if (part)
				character = dynamic_cast<ModelInstance*>(part->getParent());

			weld->setParent(NULL);
			weld.reset();
		}

		if (Humanoid::modelIsCharacter(character))
		{
			G3D::CoordinateFrame cf = character->getLocation();
			G3D::Vector3 pos = cf.translation;
			pos.y += 4.0f;
			pos += cf.lookVector() * 8.0f;

			PartInstance* handle = getHandle();
			if (handle)
			{
				handle->setCanCollide(true);   // 0059dd80, 2008 addition to the donor body
				handle->moveToPoint(pos);
				handle->setRotationalVelocity(G3D::Vector3(1.0f, 1.0f, 1.0f));
			}
		}

		onCameraNear(999.0f);
		connectTouchEvent();
	}

	void Accoutrement::connectTouchEvent()
	{
		if (PartInstance* handle = getHandle())
			handleTouched = PartInstance::event_Touched.connect(handle, boost::bind(&Accoutrement::onEvent_HandleTouched, this, _1), 10);
		else
			handleTouched.disconnect();
	}

	void Accoutrement::onEvent_HandleTouched(boost::shared_ptr<Instance> other)
	{
		if (backendAccoutrementState == IN_WORKSPACE)
		{
			Instance* character = other->getParent();

			if (Humanoid* humanoid = Humanoid::modelIsCharacter(character))
			{
				if (humanoid->getTorso() && !character->findFirstChildOfType<Accoutrement>())
					setParent(character);
			}
		}
	}

	void Accoutrement::onEvent_AddedBackend(boost::shared_ptr<Instance> child)
	{
		if (child.get() != this)
			updateDesiredState();
	}

	void Accoutrement::onEvent_RemovedBackend(boost::shared_ptr<Instance> child)
	{
		if (child.get() != this)
		{
			if (child.get() == weld.get())
				setDesiredState(NOTHING, ServiceProvider::findServiceProvider(this));
			updateDesiredState();
		}
	}

	void Accoutrement::dropAllOthers(ModelInstance* model, Accoutrement* accoutrement)
	{
		Workspace* workspace = Workspace::findWorkspace(model);
		if (workspace)
		{
			while (Accoutrement* other = model->findFirstChildOfType<Accoutrement>())
			{
				if (other != accoutrement)
					other->setParent(workspace);
			}
		}
	}

	void Accoutrement::setAttachmentPos(const G3D::Vector3& v)
	{
		setAttachmentPoint(G3D::CoordinateFrame(attachmentPoint.rotation, v));
	}

	Hat::Hat()
	{
		setName("Hat");
	}
}

template void RBX::Name::callDoDeclare<RBX::sAccoutrement>();
template void RBX::Name::callDoDeclare<RBX::sHat>();
