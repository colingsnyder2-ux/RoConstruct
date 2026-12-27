// Surface.cpp
// Part surface properties: surface type, controller input and parameters.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/PartInstance.h"
#include <sys/stat.h>
#include "reflection/reflection.h"

namespace RBX
{
	// Loads a surface from XML, accepting the legacy tag names for type, input and parameters.
	// 005f17a0
	void Surface::readValue(const XmlElement* element, IReferenceBinder& binder)
	{
		static const Name& desc_LegacyType = Name::declare("Type", -1);
		static const Name& desc_LegacySurfaceInput = Name::declare("SurfaceInput", -1);
		static const Name& desc_LegacyParamA = Name::declare("ParamA", -1);
		static const Name& desc_LegacyParamB = Name::declare("ParamB", -1);
		static const Name& desc_LegacyConstraint = Name::declare("Constraint", -1);

		const XmlElement* child = element->firstChild();
		while (child)
		{
			const Name* name = NULL;
			if (!child->isXsiNil() && child->findAttributeValue(name_name, name))
			{
				if (name == &desc_LegacyType)
				{
					std::string sValue;
					if (child->getValue(sValue))
					{
						SurfaceType e;
						if (Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(
						        Name::lookup(sValue.c_str()), e))
							setSurfaceType(e);
						else
							setSurfaceType(NO_SURFACE);
					}
				}
				else if (name == &desc_LegacySurfaceInput)
				{
					std::string sValue;
					if (child->getValue(sValue))
					{
						Controller::InputType e;
						if (Reflection::EnumDesc<Controller::InputType>::singleton().convertToValue(
						        Name::lookup(sValue.c_str()), e))
							setSurfaceInput(e);
					}
				}
				else if (name == &desc_LegacyParamA)
				{
					float value;
					if (child->getValue(value))
						setParamA(value);
				}
				else if (name == &desc_LegacyParamB)
				{
					float value;
					if (child->getValue(value))
						setParamB(value);
				}
				else if (name == &desc_LegacyConstraint)
				{
					std::string sValue;
					if (child->getValue(sValue))
					{
						SurfaceType e;
						if (Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(sValue.c_str(), e) &&
						    e != NO_SURFACE)
							setSurfaceType(e);
					}
				}
			}
			child = child->nextSibling();
		}
	}

	Surface::Surface(PartInstance* partInstance, NormalId surfId) : partInstance(partInstance), surfId(surfId) {}

	// True if the surface input is player driven.
	bool Surface::isControllable() const
	{
		Controller::InputType inputType = getInput();
		return inputType != Controller::NO_INPUT && inputType != Controller::CONSTANT_INPUT &&
		       inputType != Controller::SIN_INPUT;
	}

	// Resets the face to no surface and default input settings.
	void Surface::flat()
	{
		if (partInstance->primitive.getSurfaceType(surfId) != NO_SURFACE)
		{
			partInstance->primitive.setSurfaceType(surfId, NO_SURFACE);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceType(surfId));
		}
		setSurfaceInput(SurfaceData::empty().inputType);
		setParamA(SurfaceData::empty().paramA);
		setParamB(SurfaceData::empty().paramB);
	}

	SurfaceType Surface::getSurfaceType() const
	{
		return partInstance->primitive.getSurfaceType(surfId);
	}

	// Changes the face's surface type and notifies the part.
	void Surface::setSurfaceType(SurfaceType type)
	{
		if (type != partInstance->primitive.getSurfaceType(surfId))
		{
			partInstance->primitive.setSurfaceType(surfId, type);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceType(surfId));
		}
	}

	// Changes the face's input type and notifies the part.
	void Surface::setSurfaceInput(Controller::InputType value)
	{
		SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
		if (value != data.inputType)
		{
			data.inputType = value;
			partInstance->primitive.setSurfaceData(surfId, data);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceInput(surfId));
		}
	}

	// Changes surface parameter A and notifies the part.
	void Surface::setParamA(float value)
	{
		SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
		if (data.paramA != value)
		{
			data.paramA = value;
			partInstance->primitive.setSurfaceData(surfId, data);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getParamA(surfId));
		}
	}

	// Changes surface parameter B and notifies the part.
	void Surface::setParamB(float value)
	{
		SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
		if (data.paramB != value)
		{
			data.paramB = value;
			partInstance->primitive.setSurfaceData(surfId, data);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getParamB(surfId));
		}
	}

// 005ef7a0: true when the first file is at least as new as the second.

	// Returns true if the cached file is at least as new as the source, deleting it if stale.
	// 005ef7a0
	bool isCachedFileCurrent(const std::string& cachedFile, const std::string& sourceFile)
	{
		struct _stat cachedStat;
		if (_stat(cachedFile.c_str(), &cachedStat) != 0)
			return false;

		struct _stat sourceStat;
		_stat(sourceFile.c_str(), &sourceStat);

		bool current = cachedStat.st_mtime >= sourceStat.st_mtime;
		if (!current)
			_unlink(cachedFile.c_str());
		return current;
	}

// INFERRED: despite the __thiscall hint, the code reads 8 stack args and returns with plain ret (cdecl).

	// Returns the face's input type.
	Controller::InputType Surface::getInput() const
	{
		const Primitive& prim = partInstance->primitive;
		NormalId id = surfId;
		const SurfaceData& d = prim.getSurfaceData(id);
		return d.inputType;
	}

	// Returns the face's parameter A.
	float Surface::getParamA() const
	{
		const Primitive& prim = partInstance->primitive;
		NormalId id = surfId;
		const SurfaceData& d = prim.getSurfaceData(id);
		return d.paramA;
	}

	// Returns the face's parameter B.
	float Surface::getParamB() const
	{
		const Primitive& prim = partInstance->primitive;
		NormalId id = surfId;
		const SurfaceData& d = prim.getSurfaceData(id);
		return d.paramB;
	}

	template<NormalId face, typename Enum>
	class SurfaceEnumPropDescriptor : public Reflection::EnumPropertyDescriptor
	{
	private:
		std::auto_ptr<typename Reflection::TypedPropertyDescriptor<Enum>::GetSet> getset;

	public:
		template<typename GetFunction, typename SetFunction>
		SurfaceEnumPropDescriptor(char const* name, char const* category, GetFunction get, SetFunction set,
		    Reflection::PropertyDescriptor::Functionality flags)
		    : Reflection::EnumPropertyDescriptor(
		          PartInstance::classDescriptor(), Reflection::EnumDesc<Enum>::singleton(), name, category, flags),
		      getset(new GetSetImpl<GetFunction, SetFunction>(get, set))
		{
		}

		virtual bool isReadOnly() const { return getset->isReadOnly(); }

		virtual bool isWriteOnly() const { return getset->isWriteOnly(); }

		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			value = getset->getValue(instance);
		}

		// Sets a surface enum property from its index, if the index is valid.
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
	};
}
