// 2008-06 override of tools/rbxgs/Client/App/include/v8datamodel/PVInstance.h: class names are .data
// char arrays passed directly as template arguments (see native-headers/util/Name.h).
#pragma once
#include <g3d/vector3.h>
#include <g3d/coordinateframe.h>
#include <g3d/ray.h>
#include "RbxGraphics/Adorn.h"
#include "v8tree/Instance.h"
#include "v8world/Controller.h"
#include "v8datamodel/IPrimaryPart.h"
#include "util/IControllable.h"
#include "util/ILocation.h"
#include "util/ComputeProp.h"
#include "util/Extents.h"

namespace RBX
{
	class Primitive;

	extern char sPVInstance[];
	class __declspec(novtable) PVInstance : public Reflection::Described<PVInstance, sPVInstance, Instance>,
					   public IControllable,
					   public virtual IPrimaryPart,
					   public virtual ILocation
	{
	protected:
		ComputeProp<bool, PVInstance> IsControllable;
		ComputeProp<bool, PVInstance> IsTopFlag;
		ComputeProp<G3D::ReferenceCountedPointer<Controller>, PVInstance> TopPVController;
	private:
		bool canSelect;
		Controller::ControllerType controllerType;
		bool showControllerFlag;
	protected:
		boost::scoped_ptr<G3D::CoordinateFrame> legacyOffset;
	public:
		static const Reflection::EnumPropDescriptor<PVInstance, Controller::ControllerType> prop_ControllerType;
	  
	private:
		bool computeIsControllable() const;
		bool computeIsTopFlag() const;
		G3D::ReferenceCountedPointer<Controller> computeTopPVController() const;
		void dirtyAll();
	protected:
		PVInstance(const char* name);
	public:
		virtual ~PVInstance();
	public:
		Controller::ControllerType getControllerType() const
		{
			return controllerType;
		}
		void setControllerType(Controller::ControllerType _control);
		bool getShowControllerFlag() const
		{
			return showControllerFlag;
		}
		void setShowControllerFlag(bool _showControllerFlag);
	protected:
		virtual size_t topHashCode() const
		{
			return 0;
		}
		virtual size_t childHashCode() const
		{
			return 0;
		}
		virtual void onChildAdded(Instance* instance);
		virtual void onChildRemoving(Instance* instance);
		virtual void onDescendentAdded(Instance* instance);
		virtual void onDescendentRemoving(const boost::shared_ptr<Instance>& instance);
		virtual void readProperty(const XmlElement* propertyElement, IReferenceBinder& binder);
	public:
		virtual bool isControllable() const
		{
			return IsControllable.getValue();
		}
	protected:
		void renderCoordinateFrame(Adorn* adorn);
		void onControllerChanged();
		virtual void onChildControllerChanged();
		virtual void onParentControllerChanged();
		virtual void onExtentsChanged() const;
	public:
		void moveToPoint(G3D::Vector3 point);
		Controller* getTopPVController() const
		{
			Controller* controller = TopPVController.getValue().pointer();
			if (controller)
				return controller;
			else
				return NullController::getStaticNullController();
		}
		bool isChaseable() const
		{
			return getTopPVController()->hasIntelligence() && IsControllable.getValue();
		}
		virtual Extents getExtentsWorld() const = 0;
		virtual Extents getExtentsLocal() const = 0;
		virtual const Primitive* getBiggestPrimitive() const = 0;
		virtual bool hitTest(const G3D::Ray&, G3D::Vector3&) = 0;
		void writeCoordinateFrameData(XmlState*);
		void writeVelocityData(XmlState*);
		const PVInstance* getTopLevelPVParent() const;
		PVInstance* getTopLevelPVParent();
		// 005840a0 (out of line in the ModelInstance unit; called by computeIsTopFlag 006090c0): a dynamic_cast of
		// the raw parent (+0x104), then getTypedRoot<PVInstance> 005836d0 compared with the raw parent reloaded (the
		// 2007 openrbx shape). The right-hand side is a plain static_cast: getTypedParent's rbx_static_cast check
		// (units built with _RELEASEASSERT) is not in 005840a0 / 00609690; this spelling keeps ModelInstance
		// render3dAdorn 00584360 / shouldRender3dAdorn 00584310 exact (batch 41: the `== getParent()` Instance*
		// compare flipped the 00584360 argument register ecx -> eax).
		bool isTopLevelPVInstance() const
		{
			return !queryTypedParent<PVInstance>() || getTypedRoot<PVInstance>() == static_cast<const PVInstance*>(getParent());
		}
		void setPVGridOffsetLegacy(const G3D::CoordinateFrame& _offset);
		G3D::CoordinateFrame* getLegacyOffset()
		{
			return legacyOffset.get();
		}
		void clearLegacyOffset();
		virtual void legacyTraverseState(const G3D::CoordinateFrame& parentState) = 0;
	};
}
