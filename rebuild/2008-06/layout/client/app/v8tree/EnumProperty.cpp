// EnumProperty.cpp
// Converts property and script values between types, and reads them from text and XML.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/MeshId.h"
#include "util/TextureId.h"
#include "util/Sound.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "reflection/type.inl"

namespace boost
{
	template<>
	G3D::Vector3 any_cast<G3D::Vector3>(const any&);
}

namespace RBX
{
	namespace Reflection
	{
		// Converts a stored value to a string.
		template<>
		std::string& Value::convert<std::string>()
		{
			if (isType<bool>())
			{
				value = StringConverter<bool>::convertToString(cast<bool>());
				_type = &Type::singleton<bool>();
			}
			if (isType<int>())
			{
				value = StringConverter<int>::convertToString(cast<int>());
				_type = &Type::singleton<int>();
			}
			if (isType<float>())
			{
				value = StringConverter<float>::convertToString(cast<float>());
				_type = &Type::singleton<float>();
			}
			if (isType<double>())
			{
				value = StringConverter<double>::convertToString(cast<double>());
				_type = &Type::singleton<double>();
			}
			if (isType<G3D::Vector3>())
			{
				value = StringConverter<G3D::Vector3>::convertToString(
				    boost::any_cast<G3D::Vector3>(static_cast<const boost::any&>(value)));
				_type = &Type::singleton<G3D::Vector3>();
			}
			std::string* result = boost::any_cast<std::string>(&value);
			if (!result)
				throw std::runtime_error("Unable to cast value to std::string");
			return *result;
		}

		template<>
		std::string TypedPropertyDescriptor<bool>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<bool>::convertToString(getValue(instance));
		}

		// Parses text into a boolean property.
		template<>
		bool TypedPropertyDescriptor<bool>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			bool value;
			if (StringConverter<bool>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template<>
		std::string TypedPropertyDescriptor<float>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<float>::convertToString(getValue(instance));
		}

		template<>
		std::string TypedPropertyDescriptor<int>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<int>::convertToString(getValue(instance));
		}

		// Parses text into an integer property.
		template<>
		bool TypedPropertyDescriptor<int>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			int value;
			if (StringConverter<int>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		// Parses text into a vector property.
		template<>
		bool TypedPropertyDescriptor<G3D::Vector3>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			G3D::Vector3 value;
			if (StringConverter<G3D::Vector3>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template<>
		std::string TypedPropertyDescriptor<G3D::Vector2int16>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<G3D::Vector2int16>::convertToString(getValue(instance));
		}

		// Loads a float property from XML.
		template<>
		void TypedPropertyDescriptor<float>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				float value;
				if (element->getValue(value))
					getset->setValue(instance, value);
			}
		}

		template<>
		void TypedPropertyDescriptor<float>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		template<>
		void TypedPropertyDescriptor<bool>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		template<>
		void TypedPropertyDescriptor<int>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		// Loads a brick colour property from XML as its number.
		template<>
		void TypedPropertyDescriptor<BrickColor>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				int value;
				if (element->getValue(value))
					setValue(instance, BrickColor(value));
			}
		}

		template<>
		void TypedPropertyDescriptor<BrickColor>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance).asInt());
		}

		template<>
		inline bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			const float value = getValue(a);
			return getValue(b) == value;
		}

		// Loads a string property from XML.
		template<>
		void TypedPropertyDescriptor<std::string>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				std::string value;
				if (element->getValue(value))
				{
					setValue(instance, value);
				}
			}
		}

		template<>
		void TypedPropertyDescriptor<std::string>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		template<>
		bool TypedPropertyDescriptor<std::string>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			setValue(instance, text);
			return true;
		}

		// Loads a vector property from its X, Y and Z child elements.
		template<>
		void TypedPropertyDescriptor<G3D::Vector3>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				if (const XmlElement* X = element->findFirstChildByTag(tag_X))
				{
					const XmlElement* Y = element->findFirstChildByTag(tag_Y);
					const XmlElement* Z = element->findFirstChildByTag(tag_Z);

					G3D::Vector3 value;

					X->getValue(value.x);
					Y->getValue(value.y);
					Z->getValue(value.z);

					setValue(instance, value);
				}
			}
		}

		template<>
		const Type& Type::singleton<DescribedBase*>()
		{
			static Type type("Object", typeid(DescribedBase*));
			return type;
		}

		template<>
		std::string TypedPropertyDescriptor<G3D::Color3>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<G3D::Color3>::convertToString(getValue(instance));
		}

		// Parses text into a colour property.
		template<>
		bool TypedPropertyDescriptor<G3D::Color3>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			G3D::Color3 value;
			if (StringConverter<G3D::Color3>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template<>
		std::string TypedPropertyDescriptor<ContentId>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<ContentId>::convertToString(getValue(instance));
		}

		// Parses text into a content ID property.
		template<>
		bool TypedPropertyDescriptor<ContentId>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			ContentId value;
			if (StringConverter<ContentId>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		// Parses text into a texture ID property.
		template<>
		bool TypedPropertyDescriptor<TextureId>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			TextureId value;
			if (StringConverter<TextureId>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template<>
		std::string TypedPropertyDescriptor<MeshId>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<MeshId>::convertToString(getValue(instance));
		}

		// Parses text into a mesh ID property.
		template<>
		bool TypedPropertyDescriptor<MeshId>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			MeshId value;
			if (StringConverter<MeshId>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template<>
		std::string TypedPropertyDescriptor<Soundscape::SoundId>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<Soundscape::SoundId>::convertToString(getValue(instance));
		}

		// Parses text into a sound ID property.
		template<>
		bool TypedPropertyDescriptor<Soundscape::SoundId>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			Soundscape::SoundId value;
			if (StringConverter<Soundscape::SoundId>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template<>
		void TypedPropertyDescriptor<G3D::Color3>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			G3D::Color3uint8 color(getValue(instance));
			element->setValue((unsigned)(0xff000000 + (color.r << 16) + (color.g << 8) + color.b));
		}

		// Loads a colour from a packed integer or from R, G and B child elements.
		template<>
		void TypedPropertyDescriptor<G3D::Color3>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				unsigned packed;
				if (element->getValue(packed))
				{
					G3D::Color3uint8 bytes;
					bytes.r = (unsigned char)(packed >> 16);
					bytes.g = (unsigned char)(packed >> 8);
					bytes.b = (unsigned char)packed;
					G3D::Color3 value(bytes);
					getset->setValue(instance, value);
				}
				else
				{
					const XmlElement* R = element->findFirstChildByTag(tag_R);
					const XmlElement* G = element->findFirstChildByTag(tag_G);
					const XmlElement* B = element->findFirstChildByTag(tag_B);
					G3D::Color3 legacy;
					R->getValue(legacy.r);
					G->getValue(legacy.g);
					B->getValue(legacy.b);
					getset->setValue(instance, legacy);
				}
			}
		}

		// Loads a content ID property from XML.
		template<>
		void TypedPropertyDescriptor<ContentId>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				ContentId value;
				if (element->getValue(value))
					getset->setValue(instance, value);
			}
		}

		// Loads a texture ID property from XML.
		template<>
		void TypedPropertyDescriptor<TextureId>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				ContentId contentId;
				if (element->getValue(contentId))
				{
					TextureId value(contentId);
					getset->setValue(instance, value);
				}
			}
		}

		// Loads a mesh ID property from XML.
		template<>
		void TypedPropertyDescriptor<MeshId>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				ContentId contentId;
				if (element->getValue(contentId))
				{
					MeshId value(contentId);
					getset->setValue(instance, value);
				}
			}
		}

		// Converts a stored value to an instance pointer.
		template<>
		boost::shared_ptr<Instance>& Value::convert<boost::shared_ptr<Instance> >()
		{
			if (isType<void>())
			{
				value = boost::shared_ptr<Instance>();
				_type = &Type::singleton<boost::shared_ptr<Instance> >();
			}
			if (isType<boost::shared_ptr<DescribedBase> >())
			{
				boost::shared_ptr<DescribedBase>* base = boost::any_cast<boost::shared_ptr<DescribedBase> >(&value);
				if (base)
				{
					Instance* instance = dynamic_cast<Instance*>(base->get());
					if (!instance)
						throw std::runtime_error("Unable to cast value to Object");

					value = shared_from(instance);
				}
				else
				{
					value = boost::shared_ptr<Instance>();
				}

				_type = &Type::singleton<boost::shared_ptr<Instance> >();
			}

			boost::shared_ptr<Instance>* val = boost::any_cast<boost::shared_ptr<Instance> >(&value);
			if (!val)
				throw std::runtime_error("Unable to cast value to Object");

			return *val;
		}

		// Converts a stored number to float.
		template<>
		float& Value::convert<float>()
		{
			if (isType<int>())
			{
				value = (float)boost::any_cast<int>(value);
				_type = &Type::singleton<float>();
			}
			if (isType<double>())
			{
				value = (float)boost::any_cast<double>(value);
				_type = &Type::singleton<float>();
			}
			if (isType<bool>())
			{
				value = (float)(int)(boost::any_cast<bool>(value) != 0);
				_type = &Type::singleton<float>();
			}
			return genericConvert<float>();
		}
	}
}

namespace boost
{
	template<>
	shared_ptr<RBX::Reflection::DescribedBase> __cdecl static_pointer_cast<RBX::Reflection::DescribedBase,
	    RBX::Instance>(const shared_ptr<RBX::Instance>& r)
	{
		return shared_ptr<RBX::Reflection::DescribedBase>(r, boost::detail::static_cast_tag());
	}
}

namespace RBX
{
	class Instance;

	namespace Reflection
	{
		class DescribedBase;

		// Converts a stored value to a reflected object pointer.
		template<>
		boost::shared_ptr<DescribedBase>& Value::convert<boost::shared_ptr<DescribedBase> >()
		{
			typedef boost::shared_ptr<DescribedBase> Shared;
			typedef boost::shared_ptr<Instance> SourceShared;
			if (isType<void>())
			{
				value = Shared();
				_type = &Type::singleton<Shared>();
			}
			if (isType<SourceShared>())
			{
				SourceShared* source = boost::any_cast<SourceShared>(&value);
				if (source)
					value = boost::static_pointer_cast<DescribedBase>(*source);
				else
					value = Shared();
				_type = &Type::singleton<Shared>();
			}
			Shared* result = boost::any_cast<Shared>(&value);
			if (!result)
				throw std::runtime_error("Unable to cast value to Object");
			return *result;
		}

		template<>
		std::string TypedPropertyDescriptor<TextureId>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<TextureId>::convertToString(getValue(instance));
		}

		template<>
		void TypedPropertyDescriptor<Soundscape::SoundId>::writeValue(
		    const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		template<>
		inline bool TypedPropertyDescriptor<std::string>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template<>
		inline bool TypedPropertyDescriptor<TextureId>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template<>
		inline bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template<>
		inline bool TypedPropertyDescriptor<G3D::Vector3>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		// Registers the face names for part surfaces.
		template<>
		EnumDesc<NormalId>::EnumDesc() : EnumDescriptor("NormalId", typeid(NormalId))
		{
			addPair(NORM_Y, "Top");
			addPair(NORM_Y_NEG, "Bottom");
			addPair(NORM_Z, "Back");
			addPair(NORM_Z_NEG, "Front");
			addPair(NORM_X, "Right");
			addPair(NORM_X_NEG, "Left");
		}
	}
}

using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;

namespace RBX
{
	namespace Lua
	{
		// Formats an enum item as "Enum.Type.Name" for Lua tostring.
		template<>
		int Bridge<EnumDescriptorItemPtr, false>::on_tostring(const EnumDescriptorItemPtr& object, lua_State* L)
		{
			std::string name = G3D::format("Enum.%s.%s", object->owner.name.c_str(), object->name.c_str());
			lua_pushstring(L, name.c_str());
			return 1;
		}
	}
}
