// Surfaces.cpp
// Part surface properties and the enum property descriptors used to reflect them.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/PartInstance.h"
#include "util/SurfaceType.h"
#include "reflection/enumconverter.h"
namespace RBX { namespace Reflection { template<> inline const Type& Type::singleton<SurfaceType>() { return EnumDesc<SurfaceType>::singleton(); } } }

#include "v8datamodel/Workspace.h"
#include "v8datamodel/UserController.h"
#include "v8tree/ServiceFind.h"
namespace RBX
{
	namespace Reflection
	{
		// The same specialization as util/ControllerInputTypeType.h, which cannot be included here: its util/Controller.h
		// redefines the RBX::Controller that v8world/Controller.h already declares through PartInstance.h.
		template <>
		inline const Type& Type::singleton<Controller::InputType>()
		{
			return EnumDesc<Controller::InputType>::singleton();
		}

		// Casts a script value to a surface type or throws a cast error.
		template <>
		SurfaceType& Value::genericConvert<SurfaceType>()
		{
			SurfaceType* id = boost::any_cast<SurfaceType>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				boost::any_cast<std::string>(&value);
			}
			throw std::runtime_error(G3D::format(
			    "Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<SurfaceType>().tag.name.c_str()));
		}

		// Casts a script value to a surface input type or throws a cast error.
		template <>
		Controller::InputType& Value::genericConvert<Controller::InputType>()
		{
			Controller::InputType* id = boost::any_cast<Controller::InputType>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				boost::any_cast<std::string>(&value);
			}
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.name.c_str(),
			    Type::singleton<Controller::InputType>().tag.name.c_str()));
		}

		template <>
		SurfaceType& Value::convert<SurfaceType>()
		{
			return genericConvert<SurfaceType>();
		}

		template <>
		Controller::InputType& Value::convert<Controller::InputType>()
		{
			return genericConvert<Controller::InputType>();
		}
	}

	Surface& Surfaces::operator[](NormalId face)
	{
		switch (face)
		{
			case NORM_Y_NEG:
				return Bottom;
			case NORM_Z:
				return Back;
			case NORM_Z_NEG:
				return Front;
			case NORM_X:
				return Right;
			case NORM_X_NEG:
				return Left;
			default:
				return Top;
		}
	}

	template <NormalId id, typename Type, typename GetFunction, typename SetFunction>
	class SurfaceGetSet : public Reflection::TypedPropertyDescriptor<Type>::GetSet
	{
	private:
		GetFunction get;
		SetFunction set;

	public:
		SurfaceGetSet(GetFunction g, SetFunction s) : get(g), set(s) {}

		virtual bool isReadOnly() const
		{
			return false;
		}

		virtual bool isWriteOnly() const
		{
			return false;
		}

		virtual Type getValue(const Reflection::DescribedBase* instance) const
		{
			PartInstance* o = (PartInstance*)instance;
			return (o->getSurfaces()[id].*get)();
		}

		virtual void setValue(Reflection::DescribedBase* instance, const Type& value) const
		{
			PartInstance* o = (PartInstance*)instance;
			(o->getSurfaces()[id].*set)(value);
		}
	};

	template <NormalId id>
	class SurfaceDescriptor : public Reflection::PropertyDescriptor
	{
	public:
		SurfaceDescriptor(const char* name)
		    : PropertyDescriptor(
		          PartInstance::classDescriptor(), Reflection::Type::singleton<Surface>(), name, "Data", LEGACY)
		{
		}

		virtual bool isReadOnly() const
		{
			return false;
		}

		virtual bool isWriteOnly() const
		{
			return true;
		}

		virtual bool equalValues(const Reflection::DescribedBase* a, const Reflection::DescribedBase* b) const
		{
			return false;
		}

		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			throw std::runtime_error("SurfaceDescriptor::set not implemented");
		}

		virtual void setVariant(Reflection::DescribedBase* instance, const Reflection::Value& value) const
		{
			throw std::runtime_error("SurfaceDescriptor::get not implemented");
		}

		virtual bool hasStringValue() const
		{
			return false;
		}

		virtual std::string getStringValue(const Reflection::DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		virtual bool setStringValue(Reflection::DescribedBase* instance, const std::string& text) const
		{
			return PropertyDescriptor::setStringValue(instance, text);
		}

		virtual void readValue(
		    Reflection::DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			static_cast<PartInstance*>(instance)->getSurfaces()[id].readValue(element, binder);
		}

		virtual void writeValue(const Reflection::DescribedBase* instance, XmlElement* element) const {}
	};

	template <NormalId id, typename Type>
	class SurfacePropDescriptor : public Reflection::TypedPropertyDescriptor<Type>
	{
	public:
		template <typename GetFunction, typename SetFunction>
		SurfacePropDescriptor(
		    const char* name, const char* category, GetFunction get, SetFunction set, Functionality flags)
		    : Reflection::TypedPropertyDescriptor<Type>::TypedPropertyDescriptor(PartInstance::classDescriptor(), name,
		          category,
		          std::auto_ptr<Reflection::TypedPropertyDescriptor<Type>::GetSet>(
		              new SurfaceGetSet<id, Type, GetFunction, SetFunction>(get, set)),
		          flags)
		{
		}
	};

	template <NormalId id, typename Enum>
	class SurfaceEnumPropDescriptor : public Reflection::EnumPropertyDescriptor
	{
	private:
		std::auto_ptr<typename Reflection::TypedPropertyDescriptor<Enum>::GetSet> getset;

	public:
		template <typename GetFunction, typename SetFunction>
		SurfaceEnumPropDescriptor(
		    const char* name, const char* category, GetFunction get, SetFunction set, Functionality flags)
		    : EnumPropertyDescriptor(
		          PartInstance::classDescriptor(), Reflection::EnumDesc<Enum>::singleton(), name, category, flags),
		      getset(new SurfaceGetSet<id, Enum, GetFunction, SetFunction>(get, set))
		{
		}

		// Read and write permissions come from the getset.
		virtual bool isReadOnly() const
		{
			return getset->isReadOnly();
		}

		virtual bool isWriteOnly() const
		{
			return getset->isWriteOnly();
		}

		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			value = getset->getValue(instance);
		}

		virtual void setVariant(Reflection::DescribedBase*, const Reflection::Value&) const;

		Enum getValue(const Reflection::DescribedBase* object) const
		{
			return getset->getValue(object);
		}

		void setValue(Reflection::DescribedBase* object, Enum value) const
		{
			getset->setValue(object, value);
		}

		virtual bool equalValues(const Reflection::DescribedBase* a, const Reflection::DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		virtual bool hasStringValue() const
		{
			return true;
		}

		virtual std::string getStringValue(const Reflection::DescribedBase* instance) const
		{
			return Reflection::EnumDesc<Enum>::singleton().convertToString(getValue(instance));
		}

		// Parses an enum name and sets the property.
		virtual bool setStringValue(Reflection::DescribedBase* instance, const std::string& text) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(Name::lookup(text.c_str()), val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}

		virtual void writeValue(const Reflection::DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		// Loads an enum property from XML, accepting either its name or number.
		virtual void readValue(Reflection::DescribedBase* instance, const XmlElement* element, IReferenceBinder&) const
		{
			if (!element->isXsiNil())
			{
				if (element->isValueType<std::string>())
				{
					std::string text;
					if (element->getValue(text))
					{
						Enum val;
						if (Reflection::EnumDesc<Enum>::singleton().convertToValue(Name::lookup(text.c_str()), val))
						{
							getset->setValue(instance, val);
							return;
						}
					}
				}
				int value;
				if (element->getValue(value))
					getset->setValue(instance, (Enum)value);
			}
		}

		virtual unsigned getIndexValue(const Reflection::DescribedBase* instance) const
		{
			return Reflection::EnumDesc<Enum>::singleton().convertToIndex(getValue(instance));
		}

		// Sets the property from an enum item's position in its list.
		virtual bool setIndexValue(Reflection::DescribedBase* instance, unsigned index) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(index, val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}

		// INFERRED: slots 16/17 (original 18-slot vtable; same pair as EnumPropDescriptor): 005edb80/005ee550
		// getEnumItem, 005ee970/005ee860 setStringValue(Name)
		virtual const Reflection::EnumDescriptor::Item* getEnumItem(const Reflection::DescribedBase* instance) const
		{
			return Reflection::EnumDesc<Enum>::singleton().convertToItem(getValue(instance));
		}

		// Sets the property from an interned enum name.
		virtual bool setStringValue(Reflection::DescribedBase* instance, const Name& name) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(name, val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}

		virtual int getEnumValue(const Reflection::DescribedBase* instance) const
		{
			return getValue(instance);
		}

		// Sets the property from a number if it is a valid enum value.
		virtual bool setEnumValue(Reflection::DescribedBase* instance, int intValue) const
		{
			if (Reflection::EnumDesc<Enum>::singleton().isValue(intValue))
			{
				setValue(instance, (Enum)intValue);
				return true;
			}
			return false;
		}
	};

	template <NormalId id, typename Enum>
	void SurfaceEnumPropDescriptor<id, Enum>::setVariant(
	    Reflection::DescribedBase* instance, const Reflection::Value& value) const
	{
		getset->setValue(instance, value.get<Enum>());
	}

	// Write-only legacy properties that load old per-face elements. The side names do not match the NormalId face names.
	static SurfaceDescriptor<NORM_Y> desc_LegacyTop("Top");
	static SurfaceDescriptor<NORM_Y_NEG> desc_LegacyBottom("Bottom");
	static SurfaceDescriptor<NORM_X_NEG> desc_LegacyLeft("Back");
	static SurfaceDescriptor<NORM_X> desc_LegacyRight("Front");
	static SurfaceDescriptor<NORM_Z_NEG> desc_LegacyFront("Right");
	static SurfaceDescriptor<NORM_Z> desc_LegacyBack("Left");
	static SurfaceEnumPropDescriptor<NORM_Y, SurfaceType> desc_TopType("TopSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y, Controller::InputType> desc_TopSurfaceInput("TopSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y, float> desc_TopParamA("TopParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y, float> desc_TopParamB("TopParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y_NEG, SurfaceType> desc_BottomType("BottomSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y_NEG, Controller::InputType> desc_BottomSurfaceInput("BottomSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y_NEG, float> desc_BottomParamA("BottomParamA", "Surface Inputs",
	    &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y_NEG, float> desc_BottomParamB("BottomParamB", "Surface Inputs",
	    &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X_NEG, SurfaceType> desc_LeftType("LeftSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X_NEG, Controller::InputType> desc_LeftSurfaceInput("LeftSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X_NEG, float> desc_LeftParamA("LeftParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X_NEG, float> desc_LeftParamB("LeftParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X, SurfaceType> desc_RightType("RightSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X, Controller::InputType> desc_RightSurfaceInput("RightSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X, float> desc_RightParamA("RightParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X, float> desc_RightParamB("RightParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z_NEG, SurfaceType> desc_FrontType("FrontSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z_NEG, Controller::InputType> desc_FrontSurfaceInput("FrontSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z_NEG, float> desc_FrontParamA("FrontParamA", "Surface Inputs",
	    &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z_NEG, float> desc_FrontParamB("FrontParamB", "Surface Inputs",
	    &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z, SurfaceType> desc_BackType("BackSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z, Controller::InputType> desc_BackSurfaceInput("BackSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z, float> desc_BackParamA("BackParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z, float> desc_BackParamB("BackParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);

	// Returns true if the property is one of the six surface type properties.
	bool Surfaces::isSurfaceDescriptor(const Reflection::PropertyDescriptor& descriptor)
	{
		if (&descriptor == &desc_TopType)
			return true;
		if (&descriptor == &desc_BottomType)
			return true;
		if (&descriptor == &desc_LeftType)
			return true;
		if (&descriptor == &desc_RightType)
			return true;
		if (&descriptor == &desc_FrontType)
			return true;
		if (&descriptor == &desc_BackType)
			return true;
		return false;
	}

	// Returns the surface type property descriptor for the given face.
	const Reflection::PropertyDescriptor& Surfaces::getSurfaceType(NormalId face) const
	{
		switch (face)
		{
			case NORM_Y_NEG:
				return desc_BottomType;
			case NORM_Z:
				return desc_BackType;
			case NORM_Z_NEG:
				return desc_FrontType;
			case NORM_X:
				return desc_RightType;
			case NORM_X_NEG:
				return desc_LeftType;
			default:
			case NORM_Y:
				return desc_TopType;
		}
	}

	// Returns the surface input property descriptor for the given face.
	const Reflection::PropertyDescriptor& Surfaces::getSurfaceInput(NormalId face) const
	{
		switch (face)
		{
			case NORM_Y_NEG:
				return desc_BottomSurfaceInput;
			case NORM_Z:
				return desc_BackSurfaceInput;
			case NORM_Z_NEG:
				return desc_FrontSurfaceInput;
			case NORM_X:
				return desc_RightSurfaceInput;
			case NORM_X_NEG:
				return desc_LeftSurfaceInput;
			default:
			case NORM_Y:
				return desc_TopSurfaceInput;
		}
	}

	// Returns the first surface parameter property descriptor for the given face.
	const Reflection::PropertyDescriptor& Surfaces::getParamA(NormalId face) const
	{
		switch (face)
		{
			case NORM_Y_NEG:
				return desc_BottomParamA;
			case NORM_Z:
				return desc_BackParamA;
			case NORM_Z_NEG:
				return desc_FrontParamA;
			case NORM_X:
				return desc_RightParamA;
			case NORM_X_NEG:
				return desc_LeftParamA;
			default:
			case NORM_Y:
				return desc_TopParamA;
		}
	}

	// Returns the second surface parameter property descriptor for the given face.
	const Reflection::PropertyDescriptor& Surfaces::getParamB(NormalId face) const
	{
		switch (face)
		{
			case NORM_Y_NEG:
				return desc_BottomParamB;
			case NORM_Z:
				return desc_BackParamB;
			case NORM_Z_NEG:
				return desc_FrontParamB;
			case NORM_X:
				return desc_RightParamB;
			case NORM_X_NEG:
				return desc_LeftParamB;
			default:
			case NORM_Y:
				return desc_TopParamB;
		}
	}

	Surfaces::Surfaces(PartInstance* partInstance)
	    : Top(partInstance, NORM_Y),
	      Bottom(partInstance, NORM_Y_NEG),
	      Left(partInstance, NORM_X_NEG),
	      Right(partInstance, NORM_X),
	      Front(partInstance, NORM_Z_NEG),
	      Back(partInstance, NORM_Z)
	{
	}

	const bool Surfaces::isStandardPart() const
	{
		return Bottom.getSurfaceType() == INLET && Front.getSurfaceType() == NO_SURFACE &&
		    Back.getSurfaceType() == NO_SURFACE && Left.getSurfaceType() == NO_SURFACE &&
		    Right.getSurfaceType() == NO_SURFACE;
	}

	namespace Reflection
	{
		template <>
		const Type& Type::singleton<Surface>()
		{
			static Type type("Surface", typeid(Surface), "Complex");
			return type;
		}

		// INFERRED: stand-in, no exe counterpart.
		template <>
		const Type& Type::singleton<Tuple>()
		{
			static Type type("Tuple", typeid(Tuple), "Complex");
			return type;
		}

		// INFERRED: stand-in, no exe counterpart.
		template <>
		const Type& Type::singleton<PartInstance::FormFactor>()
		{
			static Type type("FormFactor", typeid(PartInstance::FormFactor), "Enum");
			return type;
		}
	}

	template <>
	bool StringConverter<SurfaceType>::convertToValue(const std::string& text, SurfaceType& value)
	{
		return Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(text, value);
	}

	template <>
	std::string StringConverter<SurfaceType>::convertToString(const SurfaceType& value)
	{
		return Reflection::EnumDesc<SurfaceType>::singleton().convertToString(value);
	}

	template <>
	bool StringConverter<Controller::InputType>::convertToValue(const std::string& text, Controller::InputType& value)
	{
		return Reflection::EnumDesc<Controller::InputType>::singleton().convertToValue(text, value);
	}

	template <>
	std::string StringConverter<Controller::InputType>::convertToString(const Controller::InputType& value)
	{
		return Reflection::EnumDesc<Controller::InputType>::singleton().convertToString(value);
	}

	extern const char sPVInstance[] = "PVInstance";

	Reflection::PropDescriptor<PVInstance, G3D::CoordinateFrame> desc_CoordFrame(
	    "CoordinateFrame", "Data", NULL, &PVInstance::setPVGridOffsetLegacy, Reflection::PropertyDescriptor::LEGACY);
	Reflection::PropDescriptor<PVInstance, bool> prop_ControllerFlagShown("ControllerFlagShown", "Appearance",
	    &PVInstance::getShowControllerFlag, &PVInstance::setShowControllerFlag,
	    Reflection::PropertyDescriptor::STANDARD);

	const Reflection::EnumPropDescriptor<PVInstance, Controller::ControllerType> PVInstance::prop_ControllerType(
	    "Controller", "Behavior", &PVInstance::getControllerType, &PVInstance::setControllerType,
	    Reflection::PropertyDescriptor::STANDARD);

#pragma warning(push)
#pragma warning(disable : 4355) // 'this' : used in base member initializer list

	PVInstance::PVInstance(const char* name)
	    : Base(name),
	      IsControllable(this, &PVInstance::computeIsControllable),
	      IsTopFlag(this, &PVInstance::computeIsTopFlag),
	      TopPVController(this, &PVInstance::computeTopPVController),
	      controllerType(Controller::NO_CONTROLLER),
	      showControllerFlag(true),
	      legacyOffset(NULL)
	{
	}

#pragma warning(pop)

	bool PVInstance::computeIsTopFlag() const
	{
		if (!IsControllable.getValue() || controllerType == Controller::NO_CONTROLLER)
			return false;

		if (isTopLevelPVInstance())
			return true;

		return static_cast<const PVInstance*>(getParent())->getTopPVController()->getControllerType() ==
		       Controller::NO_CONTROLLER;
	}

	void PVInstance::setPVGridOffsetLegacy(const G3D::CoordinateFrame& _offset)
	{
		if (!legacyOffset)
		{
			legacyOffset.reset(new G3D::CoordinateFrame());
			*legacyOffset = _offset;
		}
	}

	// Works out which controller applies, inheriting the parent's unless overridden.
	G3D::ReferenceCountedPointer<Controller> PVInstance::computeTopPVController() const
	{
		if (!isTopLevelPVInstance())
		{
			G3D::ReferenceCountedPointer<Controller> parentController =
			    static_cast<const PVInstance*>(getParent())->TopPVController;

			if (parentController.notNull() && parentController->getControllerType() != Controller::NO_CONTROLLER)
			{
				if (!parentController->isUserController())
					return parentController.getPointer();
			}
		}

		ControllerService* service = ServiceProvider::create<ControllerService>(this);
		return service ? service->getController(getControllerType(), this) : G3D::ReferenceCountedPointer<Controller>();
	}

	// Toggles showing the controller flag and reports the property change.
	void PVInstance::setShowControllerFlag(bool _showControllerFlag)
	{
		if (showControllerFlag != _showControllerFlag)
		{
			showControllerFlag = _showControllerFlag;
			raisePropertyChanged(prop_ControllerFlagShown);
		}
	}

	void PVInstance::moveToPoint(G3D::Vector3 point)
	{
		Workspace* workspace = Workspace::findWorkspace(this);
		if (workspace)
			workspace->moveToPoint(this, point);
	}

	void PVInstance::clearLegacyOffset()
	{
		legacyOffset.reset();

		for (size_t i = 0; i < numChildren(); ++i)
		{
			PVInstance* pvChild = dynamic_cast<PVInstance*>(getChild(i));
			if (pvChild)
				pvChild->clearLegacyOffset();
		}
	}

	// A "Feature" element whose name attribute is "Part" or "Item".
	void PVInstance::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		if (propertyElement->getTag() == "Feature")
		{
			const Name* name = NULL;
			propertyElement->findAttributeValue(name_name, name);

			if (*name == "Part")
			{
				readProperties(propertyElement, binder);
				return;
			}
			if (*name == "Item")
			{
				readProperties(propertyElement, binder);
				return;
			}
		}

		Instance::readProperty(propertyElement, binder);
	}

	// Marks this object and all its PV ancestors dirty after a descendant's controller changes.
	void PVInstance::onChildControllerChanged()
	{
		dirtyAll();

		PVInstance* pvParent = queryTypedParent<PVInstance>();
		if (pvParent)
			pvParent->onChildControllerChanged();
	}

	// Marks this object and all its PV descendants dirty after an ancestor's controller changes.
	void PVInstance::onParentControllerChanged()
	{
		dirtyAll();

		for (size_t i = 0; i < numChildren(); ++i)
		{
			PVInstance* pvChild = dynamic_cast<PVInstance*>(getChild(i));
			if (pvChild)
				pvChild->onParentControllerChanged();
		}
	}

	// Marks cached controller and top-level flags stale.
	void PVInstance::dirtyAll()
	{
		TopPVController.setDirty();
		IsControllable.setDirty();
		IsTopFlag.setDirty();
	}

	void PVInstance::onDescendentAdded(Instance* instance)
	{
		Instance::onDescendentAdded(instance);

		dirtyAll();
	}

	void PVInstance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		dirtyAll();

		Instance::onDescendentRemoving(instance);
	}

	// Returns true if any direct child is a controllable object.
	bool PVInstance::computeIsControllable() const
	{
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const IControllable* controllableChild = dynamic_cast<const IControllable*>(getChild(i));
			if (controllableChild)
			{
				if (controllableChild->isControllable())
					return true;
			}
		}

		return false;
	}

	// Refreshes controller state for a newly added PV child.
	void PVInstance::onChildAdded(Instance* instance)
	{
		PVInstance* pvInstance = dynamic_cast<PVInstance*>(instance);
		if (pvInstance)
		{
			pvInstance->onChildControllerChanged();
			pvInstance->onParentControllerChanged();
		}
	}

	// Refreshes controller state on a child being removed.
	void PVInstance::onChildRemoving(Instance* instance)
	{
		PVInstance* pvInstance = dynamic_cast<PVInstance*>(instance);
		if (pvInstance)
		{
			pvInstance->onChildControllerChanged();
			pvInstance->onParentControllerChanged();
		}
	}

	void PVInstance::renderCoordinateFrame(Adorn* adorn)
	{
		adorn->setObjectToWorldMatrix(getLocation());
		adorn->axes(G3D::Color3::red(), G3D::Color3::green(), G3D::Color3::blue(), 10.0f);
	}

	// Passes an extents change up to the PV parent.
	void PVInstance::onExtentsChanged() const
	{
		const PVInstance* pvParent = queryTypedParent<PVInstance>();
		if (pvParent)
			pvParent->onExtentsChanged();
	}

	void PVInstance::setControllerType(Controller::ControllerType _control)
	{
		if (controllerType != _control)
		{
			controllerType = _control;
			onChildControllerChanged();
			onParentControllerChanged();
			raisePropertyChanged(prop_ControllerType);
		}
	}

	// empty body; member teardown gives it: legacyOffset (scoped_ptr +0x19c), TopPVController (+0x170), then
	// Instance::~Instance 0055a540. INFERRED: no explicit statements needed.
	PVInstance::~PVInstance() {}

	// Walks up to the outermost placeable parent.
	PVInstance* PVInstance::getTopLevelPVParent()
	{
		PVInstance* part = this;
		while (!part->isTopLevelPVInstance())
			part = static_cast<PVInstance*>(part->getParent());
		return part;
	}
}

#include "v8datamodel/DebugSettings.h"
#include "RenderLib/RenderSpecData.h"
#include "util/Sound.h"
#include "CRenderSettings.h"
#include "GlobalSettingsValues.h"
#include <setupapi.h>
#include <G3D/RegistryUtil.h>

#include "util/FileSystem.h"
#include "v8xml/SerializerV2.h"
#include <fstream>
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/Visit.h"
#include "util/Http.h"
#include <boost/thread.hpp>
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
namespace RBX
{
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_ShowWorldCoords;
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_30FpsThrottle;
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_DistributedPhysics;

	// INFERRED: process-wide settings read by these accessors.

	double DebugSettings::getProfilerWindow() const
	{
		return profilerWindow;
	}

	double DebugSettings::getProfilerBucketTimeSpan() const
	{
		return profilerBucketTimeSpan;
	}

	bool DebugSettings::getDistributedPhysics() const
	{
		return distributedPhysics;
	}

	bool DebugSettings::get30FpsThrottle() const
	{
		return throttleAt30Fps;
	}

	void DebugSettings::setProfilerWindow(double value)
	{
		profilerWindow = std::max(value, 0.001);
	}

	void DebugSettings::setProfilerBucketTimeSpan(double value)
	{
		profilerBucketTimeSpan = std::max(value, 0.001);
	}

	// Toggles drawing of world coordinate frames and reports the property change.
	void DebugSettings::setShowWorldCoordinateFrames(bool value)
	{
		if (value != Workspace::showWorldCoord)
		{
			Workspace::showWorldCoord = value;
			raisePropertyChanged(prop_ShowWorldCoords);
		}
	}

	// Toggles distributed physics and reports the property change.
	void DebugSettings::setDistributedPhysics(bool value)
	{
		if (value != distributedPhysics)
		{
			distributedPhysics = value;
			raisePropertyChanged(prop_DistributedPhysics);
		}
	}

	// Toggles the 30 fps throttle and reports the property change.
	void DebugSettings::set30FpsThrottle(bool value)
	{
		if (value != throttleAt30Fps)
		{
			throttleAt30Fps = value;
			raisePropertyChanged(prop_30FpsThrottle);
		}
	}

	const char sDebugSettings[] = "DebugSettings";

	// Registers the error reporting mode names.
	Reflection::EnumDesc<DebugSettings::ErrorReporting>::EnumDesc()
	    : EnumDescriptor("ErrorReporting", typeid(DebugSettings::ErrorReporting))
	{
		addPair(DebugSettings::DontReport, "DontReport");
		addPair(DebugSettings::Prompt, "Prompt");
		addPair(DebugSettings::Report, "Report");
	}

	// Registers the physics throttle mode names.
	Reflection::EnumDesc<World::EThrottle>::EnumDesc()
	    : EnumDescriptor("EnviromentalPhysicsThrottle", typeid(World::EThrottle))
	{
		addPair(World::DefaultAuto, "DefaultAuto");
		addPair(World::Disabled, "Disabled");
		addPair(World::Random, "Random");
		addPair(World::Always, "Always");
	}

	Reflection::EnumDesc<Debugable::AssertAction>::EnumDesc()
	    : EnumDescriptor("AssertAction", typeid(Debugable::AssertAction))
	{
		addPair(Debugable::CrashOnAssert, "CrashOnAssert");
		addPair(Debugable::IgnoreAssert, "IgnoreAssert");
	}

	static Reflection::PropDescriptor<DebugSettings, float> prop_ShaderModel(
	    "ShaderModel", "Profile", &DebugSettings::shaderModel, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_VideoMemory(
	    "VideoMemory", "Profile", &DebugSettings::videoMemory, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_CpuSpeed(
	    "CpuSpeed", "Profile", &DebugSettings::cpuSpeed, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_CpuCount(
	    "CpuCount", "Profile", &DebugSettings::cpuCount, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_OsPlatformId(
	    "OsPlatformId", "Profile", &DebugSettings::osPlatformId, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_OsVer(
	    "OsVer", "Profile", &DebugSettings::osVer, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_SystemProductName("SystemProductName", "Profile",
	    &DebugSettings::systemProductName, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_GlVendor(
	    "GlVendor", "Profile", &DebugSettings::glVendor, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_GfxCard(
	    "GfxCard", "Profile", &DebugSettings::gfxcard, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_CPU(
	    "CPU", "Profile", &DebugSettings::cpu, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_RAM(
	    "RAM", "Profile", &DebugSettings::ram, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_Resolution(
	    "Resolution", "Profile", &DebugSettings::resolution, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoundWarnings(
	    "SoundWarnings", "Errors", &DebugSettings::soundWarnings, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_StackTracingEnabled("stackTracingEnabled", "Scripts",
	    &DebugSettings::stackTracingEnabled, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_IoEnabled(
	    "ioEnabled", "Scripts", &DebugSettings::ioEnabled, Reflection::PropertyDescriptor::STREAMING);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowAnchors("ShowAnchors", "Display",
	    &DebugSettings::getShowAnchoredParts, &DebugSettings::setShowAnchoredParts,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowPartCoords("ShowPartCoords", "Display",
	    &DebugSettings::getShowPartCoordinateFrames, &DebugSettings::setShowPartCoordinateFrames,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowUnalignedParts("ShowUnalignedParts", "Display",
	    &DebugSettings::getShowUnalignedParts, &DebugSettings::setShowUnalignedParts,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowModelCoords("ShowModelCoords", "Display",
	    &DebugSettings::getShowModelCoordinateFrames, &DebugSettings::setShowModelCoordinateFrames,
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_ShowWorldCoords("ShowWorldCoords", "Display",
	    &DebugSettings::getShowWorldCoordinateFrames, &DebugSettings::setShowWorldCoordinateFrames,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, World::EThrottle> prop_PhysicsEnviromentalThrottle(
	    "PhysicsEnviromentalThrottle", "Throttle", &DebugSettings::getEnvironmentalThrottle,
	    &DebugSettings::setEnvironmentalThrottle, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_30FpsThrottle("30FpsThrottle", "Throttle",
	    &DebugSettings::get30FpsThrottle, &DebugSettings::set30FpsThrottle, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_DistributedPhysics("DistributedPhysics", "Throttle",
	    &DebugSettings::getDistributedPhysics, &DebugSettings::setDistributedPhysics,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, double> prop_ProfilerWindow("ProfilerWindow", "Profiling",
	    &DebugSettings::getProfilerWindow, &DebugSettings::setProfilerWindow, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, double> prop_ProfilerBucketTimeSpan("ProfilerBucketTimeSpan",
	    "Profiling", &DebugSettings::getProfilerBucketTimeSpan, &DebugSettings::setProfilerBucketTimeSpan,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ValidatingDebug("ValidatingDebug", "Errors",
	    &DebugSettings::getValidatingDebug, &DebugSettings::setValidatingDebug,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, Debugable::AssertAction> prop_AssertAction("AssertAction",
	    "Errors", &DebugSettings::getAssertAction, &DebugSettings::setAssertAction,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, DebugSettings::ErrorReporting> prop_ErrorReporting(
	    "errorReporting", "Errors", &DebugSettings::getErrorReporting, &DebugSettings::setErrorReporting,
	    Reflection::PropertyDescriptor::STANDARD);

	DebugSettings::DebugSettings()
	    : stackTracingEnabled(true),
	      ioEnabled(false),
	      soundWarnings(false),
	      errorReporting(Prompt)
	{
		setName("Diagnostics");
	}

	bool DebugSettings::getValidatingDebug() const
	{
		return Debugable::validatingDebug;
	}

	Debugable::AssertAction DebugSettings::getAssertAction() const
	{
		return Debugable::assertAction;
	}

	bool DebugSettings::getShowAnchoredParts() const
	{
		return PartInstance::showAnchoredParts;
	}

	bool DebugSettings::getShowUnalignedParts() const
	{
		return PartInstance::showUnalignedParts;
	}

	bool DebugSettings::getShowPartCoordinateFrames() const
	{
		return PartInstance::showPartCoord;
	}

	bool DebugSettings::getShowModelCoordinateFrames() const
	{
		return ModelInstance::showModelCoord;
	}

	// Toggles highlighting of anchored parts.
	void DebugSettings::setShowAnchoredParts(bool value)
	{
		if (value != PartInstance::showAnchoredParts)
		{
			PartInstance::showAnchoredParts = value;
			raisePropertyChanged(prop_ShowAnchors);
		}
	}

	// Toggles highlighting of unaligned parts (the shipped code reports ShowPartCoords, not ShowUnalignedParts).
	void DebugSettings::setShowUnalignedParts(bool value)
	{
		if (value != PartInstance::showUnalignedParts)
		{
			PartInstance::showUnalignedParts = value;
			raisePropertyChanged(prop_ShowPartCoords);
		}
	}

	// Toggles drawing of part coordinate frames.
	void DebugSettings::setShowPartCoordinateFrames(bool value)
	{
		if (value != PartInstance::showPartCoord)
		{
			PartInstance::showPartCoord = value;
			raisePropertyChanged(prop_ShowPartCoords);
		}
	}

	// Toggles drawing of model coordinate frames.
	void DebugSettings::setShowModelCoordinateFrames(bool value)
	{
		if (value != ModelInstance::showModelCoord)
		{
			ModelInstance::showModelCoord = value;
			raisePropertyChanged(prop_ShowModelCoords);
		}
	}

	// Toggles extra validation checks.
	void DebugSettings::setValidatingDebug(bool value)
	{
		if (value != Debugable::validatingDebug)
		{
			Debugable::validatingDebug = value;
			raisePropertyChanged(prop_ValidatingDebug);
		}
	}

	void DebugSettings::setAssertAction(Debugable::AssertAction value)
	{
		if (value != Debugable::assertAction)
		{
			Debugable::assertAction = value;
			raisePropertyChanged(prop_AssertAction);
		}
	}

	World::EThrottle DebugSettings::getEnvironmentalThrottle() const
	{
		return World::environmentalThrottle;
	}

	// Sets how physics is throttled.
	void DebugSettings::setEnvironmentalThrottle(World::EThrottle value)
	{
		if (value != World::environmentalThrottle)
		{
			World::environmentalThrottle = value;
			raisePropertyChanged(prop_PhysicsEnviromentalThrottle);
		}
	}

	// Sets how errors are reported.
	void DebugSettings::setErrorReporting(ErrorReporting value)
	{
		if (value != errorReporting)
		{
			errorReporting = value;
			raisePropertyChanged(prop_ErrorReporting);
		}
	}

	float DebugSettings::shaderModel() const
	{
		return Render::SpecData().shaderModel;
	}

	int DebugSettings::ram(void) const
	{
		return Render::SpecData().ram;
	}

	int DebugSettings::cpuSpeed() const
	{
		return Render::SpecData().CPUSpeed;
	}

	int DebugSettings::cpuCount() const
	{
		return Render::SpecData().cpuCount;
	}

	int DebugSettings::videoMemory() const
	{
		return Render::SpecData().videoMemory;
	}

	// Returns the graphics card name.
	std::string DebugSettings::gfxcard() const
	{
		DISPLAY_DEVICEA display;
		memset(&display, 0, sizeof(display));
		display.cb = sizeof(display);
		EnumDisplayDevicesA(NULL, 0, &display, 0);
		SP_CLASSIMAGELIST_DATA images;
		memset(&images, 0, sizeof(images));
		SetupDiDestroyClassImageList(&images);
		images = SP_CLASSIMAGELIST_DATA();
		images.cbSize = sizeof(images);
		SetupDiGetClassImageList(&images);
		SP_DEVINFO_DATA device = {0};
		char name[64] = {0};
		HDEVINFO devices = SetupDiGetClassDevsA(NULL, NULL, NULL, DIGCF_PROFILE | DIGCF_ALLCLASSES | DIGCF_PRESENT);
		if (devices == INVALID_HANDLE_VALUE)
			return "";
		short index = 0;
		device.cbSize = sizeof(device);
		while (SetupDiEnumDeviceInfo(devices, index, &device))
		{
			char className[MAX_PATH] = "";
			int imageIndex = 0;
			DWORD required;
			if (SetupDiGetDeviceRegistryPropertyA(
			        devices, &device, SPDRP_CLASS, NULL, reinterpret_cast<PBYTE>(className), sizeof(className) - 1, NULL) &&
			    SetupDiGetClassImageIndex(&images, &device.ClassGuid, &imageIndex) &&
			    SetupDiGetClassDescriptionA(&device.ClassGuid, className, MAX_PATH, &required))
			{
				if (SetupDiGetDeviceRegistryPropertyA(
				        devices, &device, SPDRP_FRIENDLYNAME, NULL, reinterpret_cast<PBYTE>(name), sizeof(name) - 1, NULL))
				{
					if (strcmp(name, display.DeviceString) == 0)
						break;
				}
				else if (SetupDiGetDeviceRegistryPropertyA(
				             devices, &device, SPDRP_DEVICEDESC, NULL, reinterpret_cast<PBYTE>(name), sizeof(name) - 1, NULL))
				{
					if (strcmp(name, display.DeviceString) == 0)
						break;
				}
			}
			++index;
		}
		std::string driverKey("unknown");
		char driver[64] = {0};
		device.cbSize = sizeof(device);
		if (SetupDiGetDeviceRegistryPropertyA(
		        devices, &device, SPDRP_DRIVER, NULL, reinterpret_cast<PBYTE>(driver), sizeof(driver) - 1, NULL))
			driverKey = driver;
		std::string version("?");
		G3D::RegistryUtil::readString(
		    "HKEY_LOCAL_MACHINE\\SYSTEM\\CurrentControlSet\\Control\\Class\\" + driverKey + "\\DriverVersion", version);
		return std::string(display.DeviceString) + " drv=" + version;
	}

	// Returns the computer's product name from the BIOS registry key.
	std::string DebugSettings::systemProductName() const
	{
		std::string name;
		if (G3D::RegistryUtil::readString(
		        "HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\BIOS\\SystemProductName", name))
			return name;
		else
			return "?";
	}

	// Returns the Windows platform ID.
	int DebugSettings::osPlatformId() const
	{
		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		return osvi.dwPlatformId;
	}

	// Returns the Windows version as a dotted string.
	std::string DebugSettings::osVer() const
	{
		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		return G3D::format(
		    "%d.%d.%d.%d", osvi.dwOSVersionInfoSize, osvi.dwMajorVersion, osvi.dwMinorVersion, osvi.dwBuildNumber);
	}

	bool DebugSettings::getShowWorldCoordinateFrames() const
	{
		return Workspace::showWorldCoord;
	}

	namespace Reflection
	{
		template<>
		std::string TypedPropertyDescriptor<double>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<double>::convertToString(getValue(instance));
		}

		// Parses text into a double property.
		template<>
		bool TypedPropertyDescriptor<double>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			double value;
			if (StringConverter<double>::convertToValue(text, value))
			{
				setValue(instance, value);
				return true;
			}
			return false;
		}
	}

// INFERRED: layout and callee signatures reconstructed from the disassembly.

	std::string DebugSettings::glVendor() const
	{
		return Render::SpecData().glVendor;
	}

	std::string DebugSettings::cpu() const
	{
		return Render::SpecData().cpu;
	}

	std::string DebugSettings::resolution() const
	{
		return Render::SpecData().resolution;
	}

	const char sGlobalSettings[] = "GlobalSettings";

	// Returns the path of the settings file in the user's application data folder.
	static std::string getSettingsFileName()
	{
		std::string result = FileSystem::getUserAppDataDirectory(true, NULL);
		if (result.size() > 0)
			result += "\\GlobalSettings7.xml";
		return result;
	}

	ServiceProvider::ServiceProvider() {}

	// INFERRED: shared_ptr control block (0x14 bytes: vtable, both counts 1, ptr = arg1). INFERRED: arg2 is the unused
	// Creatable<Instance>::Deleter.

	// Template members util/Object.h only declares.

	void GlobalSettings::eraseSettingsStore()
	{
		::DeleteFileA(getSettingsFileName().c_str());
	}

	// Reads the settings file, if present, into the settings tree.
	void GlobalSettings::loadState()
	{
		std::string fileName = getSettingsFileName();
		if (fileName.empty())
			return;
		try
		{
			std::ifstream stream(fileName.c_str(), std::ios_base::in | std::ios_base::binary);
			TextXmlParser parser(stream.rdbuf());
			std::auto_ptr<XmlElement> root(parser.parse());
			boost::recursive_mutex::scoped_lock lock(mutex);
			MergeBinder binder;
			readChildren(root.get(), binder);
			binder.resolveRefs();
		}
		catch (std::exception& e)
		{
			StandardOut::singleton()->print(MESSAGE_INFO, "Exception thrown in loadState %s", e.what());
		}
	}

	// Writes the settings tree to the settings file.
	void GlobalSettings::saveState()
	{
		std::string fileName = getSettingsFileName();
		if (fileName.empty())
			return;
		std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
		writeChildren(root.get());
		std::ofstream stream(fileName.c_str(), std::ios_base::out | std::ios_base::binary);
		TextXmlWriter writer(stream);
		writer.serialize(root.get());
	}

	// Returns the one shared settings object, creating it on first use.
	boost::shared_ptr<GlobalSettings> GlobalSettings::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		static boost::shared_ptr<GlobalSettings> sing = Creatable<Instance>::create<GlobalSettings>();
		return sing;
	}

	MergeBinder::MergeBinder() {}

	boost::recursive_mutex GlobalSettings::mutex;

	bool distributedPhysics = false;
	bool throttleAt30Fps = true;
	double profilerBucketTimeSpan = 0.01;
	double profilerWindow = 3.0;
	long instanceCount = 0;
	bool shadowsEnabled = false;          // 0096de64 (.bss; INFERRED name, ViewBase2008.h)
	int spatialHashLevels = 4;            // 009625a8 (.data, initial 4; INFERRED name, SpatialHash2008.h)
	int renderMode = 0;                   // INFERRED: address unknown, zero-initialised

	namespace ViewNew
	{
		bool useBevels = true;
		bool buildingBevel = false;
		float currentBevel = 0.0f;
	}

	namespace RenderNew
	{
		bool shadeGroupCreated = false; // INFERRED: address unknown, zero-initialised
	}

	const char sGameSettings[] = "GameSettings";

	// the 2008 item names itself after its class and refuses a second instance.

	// Creates the item on first use and parents it to the GlobalSettings service; the constructor publishes it through
	// sing.

	static Reflection::BoundProp<bool, 1> prop_FunnyPhysics(
	    "FunnyPhysics", "Debug", &GameSettings::funnyPhysics, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ChatHistory(
	    "ChatHistory", "Online", &GameSettings::chatHistory, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ChatScrollLength(
	    "ChatScrollLength", "Online", &GameSettings::chatScrollLength, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoundEnabled(
	    "SoundEnabled", "Sound", &GameSettings::soundEnabled, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoftwareSound(
	    "SoftwareSound", "Sound", &GameSettings::softwareSound, Reflection::PropertyDescriptor::STANDARD);

	GameSettings::GameSettings()
	    : chatHistory(50),
	      chatScrollLength(5),
	      soundEnabled(true),
	      softwareSound(false),
	      funnyPhysics(false)
	{
		setName("Game Options");
	}

	char sVisit[] = "Visit";

	// INFERRED: security value 4 is pushed by the initializers 007f5ba0 / 007f5bd0 / 007f5c00; function.h names only 0 and
	// 1.
	static Reflection::BoundFuncDesc<Visit, void(std::string), 1> UploadUrlFunction(
	    &Visit::setUploadUrl, "SetUploadUrl", "url", (Reflection::FunctionDescriptor::Security)4);
	static Reflection::BoundFuncDesc<Visit, std::string(void), 0> getUploadUrl(
	    &Visit::getUploadUrl, "GetUploadUrl", (Reflection::FunctionDescriptor::Security)4);
	static Reflection::BoundFuncDesc<Visit, void(std::string, int), 2> desc_setPing(
	    &Visit::setPing, "SetPing", "pingUrl", "interval", (Reflection::FunctionDescriptor::Security)4);

	namespace
	{
		// INFERRED: file-local mirror of the Http layout; the original inlines its constructor and destructor.
		struct PingHttp
		{
			std::string url;
			std::string extra;

			PingHttp(const std::string& u) : url(u), extra() {}
		};
	}

	// Fetches the URL, ignoring failures, sleeps for the interval and asks to run again.
	worker_thread::work_result Visit::ping(std::string url, int interval)
	{
		try
		{
			std::string message;
			PingHttp h(url);
			reinterpret_cast<Http*>(&h)->get(message);
		}
		catch (...)
		{
			// INFERRED: the 2008 handler is an empty catch(...) that resumes at 005c464b (no failure message)
		}

		boost::xtime xt;
		boost::xtime_get(&xt, boost::TIME_UTC);

		xt.sec += interval;

		boost::thread::sleep(xt);

		return worker_thread::more;
	}

	// Template members the shared headers only declare.

	Visit::Visit() : uploadUrl("NoVisit")
	{
		setName("Visit");
	}

	Visit::~Visit() {}

	// Starts the ping thread for the URL, or stops it when the URL is empty.
	void Visit::setPing(std::string url, int interval)
	{
		if (url != "")
		{
			pingThread.reset(new worker_thread(boost::bind(&Visit::ping, url, interval), "rbx_visit"));
		}
		else
		{
			pingThread.reset();
		}
	}
}
