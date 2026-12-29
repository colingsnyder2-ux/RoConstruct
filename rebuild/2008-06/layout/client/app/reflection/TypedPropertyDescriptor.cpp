// TypedPropertyDescriptor.cpp
// Typed property descriptors and per-object signal instances.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Sound.h"
#include "util/TextureId.h"
#include "util/MeshId.h"
#include "script/LuaEnumBridge.h"
#include "DHTMLWindow.h"

namespace RBX
{
	namespace Reflection
	{
		// INFERRED: reproduce original getValue argument order for bool.
		template <>
		bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		template class TypedPropertyDescriptor<bool>;

		// INFERRED: reproduce original getValue argument order for float.
		template <>
		bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		template class TypedPropertyDescriptor<float>;

		// INFERRED: reproduce original getValue argument order for BrickColor.
		template <>
		bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template <>
		bool TypedPropertyDescriptor<BrickColor>::hasStringValue() const
		{
			return false;
		}
		template class TypedPropertyDescriptor<BrickColor>;

		// INFERRED: reproduce original getValue argument order for G3D::CoordinateFrame.
		template <>
		bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template <>
		bool TypedPropertyDescriptor<G3D::CoordinateFrame>::hasStringValue() const
		{
			return false;
		}
		template class TypedPropertyDescriptor<G3D::CoordinateFrame>;

		// Reads a bool property from XML.
		template <>
		void TypedPropertyDescriptor<bool>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				bool value;
				if (element->getValue(value))
					getset->setValue(instance, value);
			}
		}

		template <>
		std::string TypedPropertyDescriptor<G3D::Vector3>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<G3D::Vector3>::convertToString(getValue(instance));
		}

		// Reads a sound ID property from XML.
		template <>
		void TypedPropertyDescriptor<RBX::Soundscape::SoundId>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				RBX::Soundscape::SoundId value;
				if (element->getValue(value))
				{
					RBX::Soundscape::SoundId copy(value);
					setValue(instance, copy);
				}
			}
		}

		// Sets a float property from text, returning false if it does not parse.
		template <>
		bool TypedPropertyDescriptor<float>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			float value;
			if (StringConverter<float>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		// Sets a 2D int vector property from text, returning false if it does not parse.
		bool TypedPropertyDescriptor<G3D::Vector2int16>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			G3D::Vector2int16 value(0, 0);
			if (StringConverter<G3D::Vector2int16>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		// Reads a 2D int vector from its X and Y child elements.
		template <>
		void TypedPropertyDescriptor<G3D::Vector2int16>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				const XmlElement* xElement = element->findFirstChildByTag(tag_X);
				const XmlElement* yElement = element->findFirstChildByTag(tag_Y);
				int x;
				int y;
				xElement->getValue(x);
				yElement->getValue(y);
				setValue(instance, G3D::Vector2int16((G3D::int16)x, (G3D::int16)y));
			}
		}

		template <>
		std::string TypedPropertyDescriptor<std::string>::getStringValue(const DescribedBase* object) const
		{
			return getValue(object);
		}

		// Writes a 2D int vector as X and Y child elements.
		template <>
		void TypedPropertyDescriptor<G3D::Vector2int16>::writeValue(
		    const DescribedBase* instance, XmlElement* element) const
		{
			XmlElement* x = element->addChild(tag_X);
			XmlElement* y = element->addChild(tag_Y);
			G3D::Vector2int16 value = getValue(instance);
			x->setValue(value.x);
			y->setValue(value.y);
		}

		// Reads an int property from XML.
		template <>
		void TypedPropertyDescriptor<int>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				int value;
				if (element->getValue(value))
					getset->setValue(instance, value);
			}
		}

		// Writes a 3D vector as X, Y and Z child elements.
		template <>
		void TypedPropertyDescriptor<G3D::Vector3>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			XmlElement* x = element->addChild(tag_X);
			XmlElement* y = element->addChild(tag_Y);
			XmlElement* z = element->addChild(tag_Z);
			G3D::Vector3 value = getValue(instance);
			x->setValue(value.x);
			y->setValue(value.y);
			z->setValue(value.z);
		}

		// INFERRED: TextureId properties are typed as ContentId (original ctor 005978a0 evaluates
		// singleton<ContentId>()).
		template <>
		inline const Type& Type::singleton<TextureId>()
		{
			return Type::singleton<ContentId>();
		}
	}

	// String conversions and XML read/write for mesh IDs and other property types.
	template <>
	bool StringConverter<MeshId>::convertToValue(const std::string& text, MeshId& value)
	{
		value = MeshId(text);
		return true;
	}

	template <>
	std::string StringConverter<MeshId>::convertToString(const MeshId& value)
	{
		return value.toString();
	}

	template <>
	bool StringConverter<ContentId>::convertToValue(const std::string& text, ContentId& value)
	{
		value = ContentId(text);
		return true;
	}

	template <>
	std::string StringConverter<ContentId>::convertToString(const ContentId& value)
	{
		return value.toString();
	}

	template <>
	bool StringConverter<TextureId>::convertToValue(const std::string& text, TextureId& value)
	{
		value = TextureId(text);
		return true;
	}

	// INFERRED: a CFrame has no text form; folded with the other bodies that only return false
	template <>
	bool StringConverter<G3D::CoordinateFrame>::convertToValue(const std::string&, G3D::CoordinateFrame&)
	{
		return false;
	}

	template <>
	std::string StringConverter<TextureId>::convertToString(const TextureId& value)
	{
		return value.toString();
	}

	template <>
	std::string StringConverter<Soundscape::SoundId>::convertToString(const Soundscape::SoundId& value)
	{
		return value.toString();
	}

	namespace Reflection
	{
		template <>
		std::string TypedPropertyDescriptor<boost::shared_ptr<DescribedBase> >::getStringValue(
		    const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}
	}

	template <>
	std::string StringConverter<float>::convertToString(const float& value)
	{
		char buffer[32];
		if (value == std::numeric_limits<float>::infinity())
			return "INF";
		if (-std::numeric_limits<float>::infinity() == value)
			return "-INF";
		if (!(value < 0.0f || value >= 0.0f))
			return "NAN";
		_snprintf(buffer, 32, "%.9g", value);
		return buffer;
	}

	template <>
	std::string StringConverter<G3D::CoordinateFrame>::convertToString(const G3D::CoordinateFrame& value)
	{
		std::string result = StringConverter<G3D::Vector3>::convertToString(value.translation);
		for (int r = 0; r < 3; ++r)
		{
			for (int c = 0; c < 3; ++c)
			{
				result += ", ";
				result += StringConverter<float>::convertToString(value.rotation[r][c]);
			}
		}
		return result;
	}

	template <>
	std::string StringConverter<const Lua::AllEnumDescriptors*>::convertToString(
	    const Lua::AllEnumDescriptors* const& value)
	{
		return "Enums";
	}

	template <>
	std::string StringConverter<const Reflection::EnumDescriptor*>::convertToString(
	    const Reflection::EnumDescriptor* const& value)
	{
		return value->name.c_str();
	}

	template <>
	std::string StringConverter<const Reflection::EnumDescriptor::Item*>::convertToString(
	    const Reflection::EnumDescriptor::Item* const& value)
	{
		return value->name.c_str();
	}

	namespace Reflection
	{
		template <>
		std::string TypedPropertyDescriptor<G3D::CoordinateFrame>::getStringValue(const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		template <>
		std::string TypedPropertyDescriptor<BrickColor>::getStringValue(const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		template <>
		bool TypedPropertyDescriptor<BrickColor>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			hasStringValue();
			return false;
		}

		template <>
		bool TypedPropertyDescriptor<G3D::CoordinateFrame>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			hasStringValue();
			return false;
		}

		template <>
		bool TypedPropertyDescriptor<double>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			const double value = getValue(a);
			return getValue(b) == value;
		}

		template <>
		void TypedPropertyDescriptor<double>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		// Reads a double property from XML.
		template <>
		void TypedPropertyDescriptor<double>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				double value;
				if (element->getValue(value))
					getset->setValue(instance, value);
			}
		}
	}
}

#include "reflection/object.h"
#include "reflection/signal.inl"

namespace RBX
{
	namespace Reflection
	{
		SignalDescriptor::SignalDescriptor(ClassDescriptor& classDescriptor, const char* name)
		    : MemberDescriptor(classDescriptor, name, "Signals"),
		      signalCreatedHook(NULL),
		      signature()
		{
			classDescriptor.SignalContainer::declare(this);
		}

		// Returns the source's instance of this signal, or null if none was created.
		SignalInstance* SignalDescriptor::findSignalInstance(const SignalSource* source) const
		{
			if (!source)
				return NULL;
			if (!source->signals)
				return NULL;
			std::map<const SignalDescriptor*, boost::shared_ptr<SignalInstance> >::const_iterator iter =
			    source->signals->find(this);
			if (iter == source->signals->end())
				return NULL;
			return iter->second.get();
		}

		// Returns the source's instance of this signal, creating the map and entry as needed.
		boost::shared_ptr<SignalInstance> SignalDescriptor::getSignalInstance(SignalSource& source) const
		{
			if (!source.signals)
			{
				source.signals.reset(new std::map<const SignalDescriptor*, boost::shared_ptr<SignalInstance> >);
			}
			else
			{
				std::map<const SignalDescriptor*, boost::shared_ptr<SignalInstance> >::iterator iter =
				    source.signals->find(this);
				if (iter != source.signals->end())
					return iter->second;
			}
			boost::shared_ptr<SignalInstance> signalInstance(newSignalInstance(source));
			(*source.signals)[this] = signalInstance;
			if (signalCreatedHook)
				signalCreatedHook(&source);
			return signalInstance;
		}

		boost::shared_ptr<SignalInstance> Signal::getSignalInstance() const
		{
			return descriptor->getSignalInstance(*instance);
		}

		SignalInstance::~SignalInstance() {}

		SignalSource::~SignalSource() {}

		void SignalSource::disconnect_all_slots()
		{
			signals.reset();
		}

		GenericSlotWrapper::~GenericSlotWrapper() {}

		template<class S>
		SignalDescImpl<0, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper) : wrapper(wrapper)
		{
		}

		template<class S>
		void SignalDescImpl<0, S>::GenericSlotAdapter::operator()()
		{
			GenericSlotWrapper* slot = wrapper.get();
			std::vector<boost::any> args;
			slot->execute(args);
		}

		template<class S>
		boost::signals::connection SignalDescImpl<0, S>::connectGeneric(
		    SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(
			    GenericSlotAdapter(wrapper), pos);
		}

		template class SignalDescImpl<0, void()>;
		template class SignalDescImpl<2, void(std::string, bool)>;
	}
}
