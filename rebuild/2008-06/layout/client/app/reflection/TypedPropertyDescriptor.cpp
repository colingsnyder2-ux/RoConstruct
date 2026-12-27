// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/PartInstance.h"
#include "util/Sound.h"
#include "util/TextureId.h"
#include "util/MeshId.h"
#include "reflection/type.inl"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "AppLeaves2008/DHTMLWindow2008.h"

namespace RBX
{
	namespace Reflection
	{
		// INFERRED: reproduce original getValue argument order for bool.
		template<>
		bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		template class TypedPropertyDescriptor<bool>;

		// INFERRED: reproduce original getValue argument order for float.
		template<>
		bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		template class TypedPropertyDescriptor<float>;

		// INFERRED: reproduce original getValue argument order for BrickColor.
		template<>
		bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template<>
		bool TypedPropertyDescriptor<BrickColor>::hasStringValue() const
		{
			return false;
		}
		template class TypedPropertyDescriptor<BrickColor>;

		// INFERRED: reproduce original getValue argument order for G3D::CoordinateFrame.
		template<>
		bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template<>
		bool TypedPropertyDescriptor<G3D::CoordinateFrame>::hasStringValue() const
		{
			return false;
		}
		template class TypedPropertyDescriptor<G3D::CoordinateFrame>;

		template<>
		void TypedPropertyDescriptor<bool>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				bool value;
				if (element->getValue(value))
					getset->setValue(instance, value);
			}
		}

		template<>
		std::string TypedPropertyDescriptor<G3D::Vector3>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<G3D::Vector3>::convertToString(getValue(instance));
		}

		template<>
		void TypedPropertyDescriptor<RBX::Soundscape::SoundId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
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

		template<>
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

		bool TypedPropertyDescriptor<G3D::Vector2int16>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			G3D::Vector2int16 value(0, 0);
			if (StringConverter<G3D::Vector2int16>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template<>
		void TypedPropertyDescriptor<G3D::Vector2int16>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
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

		template<>
		std::string TypedPropertyDescriptor<std::string>::getStringValue(const DescribedBase* object) const
		{
			return getValue(object);
		}

		template<>
		void TypedPropertyDescriptor<G3D::Vector2int16>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			XmlElement* x = element->addChild(tag_X);
			XmlElement* y = element->addChild(tag_Y);
			G3D::Vector2int16 value = getValue(instance);
			x->setValue((int)value.x);
			y->setValue((int)value.y);
		}

		template<>
		void TypedPropertyDescriptor<int>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				int value;
				if (element->getValue(value))
					getset->setValue(instance, value);
			}
		}

		template<>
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

		// INFERRED: TextureId properties are typed as ContentId (original ctor 005978a0 evaluates singleton<ContentId>()).
		template<> inline const Type& Type::singleton<TextureId>() { return Type::singleton<ContentId>(); }

		template<> void TypedPropertyDescriptor<TextureId>::getVariant(const DescribedBase* instance, Value& value) const;
		template<> void TypedPropertyDescriptor<TextureId>::setVariant(DescribedBase* instance, const Value& value) const;
		template<class T> bool TypedPropertyDescriptor<T>::isWriteOnly() const { return getset->isWriteOnly(); }
		template<class T> void TypedPropertyDescriptor<T>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); }
		template<class T> void TypedPropertyDescriptor<T>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<T>()); }
#define INSTANTIATE(T) template bool TypedPropertyDescriptor<T>::isWriteOnly() const; template void TypedPropertyDescriptor<T>::getVariant(const DescribedBase*,Value&) const; template void TypedPropertyDescriptor<T>::setVariant(DescribedBase*,const Value&) const;
		INSTANTIATE(RBX::MeshId)
		INSTANTIATE(RBX::BrickColor)
#undef INSTANTIATE
			}

			template<>
			bool StringConverter<MeshId>::convertToValue(const std::string& text, MeshId& value)
			{
				value = MeshId(text);
		return true;
	}

	template<>
	std::string StringConverter<MeshId>::convertToString(const MeshId& value)
	{
		return value.toString();
	}

	template<>
	bool StringConverter<ContentId>::convertToValue(const std::string& text, ContentId& value)
	{
		value = ContentId(text);
		return true;
	}

	template<>
	std::string StringConverter<ContentId>::convertToString(const ContentId& value)
	{
		return value.toString();
	}

	template<>
	bool StringConverter<TextureId>::convertToValue(const std::string& text, TextureId& value)
	{
		value = TextureId(text);
		return true;
	}

	// INFERRED: a CFrame has no text form; folded with the other bodies that only return false
	template<>
	bool StringConverter<G3D::CoordinateFrame>::convertToValue(const std::string&, G3D::CoordinateFrame&)
	{
		return false;
	}

	template<>
	std::string StringConverter<TextureId>::convertToString(const TextureId& value)
	{
		return value.toString();
	}

	template<>
	std::string StringConverter<Soundscape::SoundId>::convertToString(const Soundscape::SoundId& value)
	{
		return value.toString();
	}

	namespace Reflection
	{
		template<>
		std::string TypedPropertyDescriptor<boost::shared_ptr<DescribedBase> >::getStringValue(
		    const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}
	}

	template<>
	std::string StringConverter<float>::convertToString(const float& value)
	{
		volatile int state = 0;
		char buffer[32];
		if (std::numeric_limits<float>::infinity() == value)
			return "INF";
		if (-std::numeric_limits<float>::infinity() == value)
			return "-INF";
		if (!(value < 0.0f || value >= 0.0f))
			return "NAN";
		_snprintf(buffer, 32, "%.9g", value);
		return buffer;
	}

	template<>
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

	template<>
	std::string StringConverter<const Lua::AllEnumDescriptors*>::convertToString(
	    const Lua::AllEnumDescriptors* const& value)
	{
		return "Enums";
	}

	template<>
	std::string StringConverter<const Reflection::EnumDescriptor*>::convertToString(
	    const Reflection::EnumDescriptor* const& value)
	{
		return value->name.c_str();
	}

	template<>
	std::string StringConverter<const Reflection::EnumDescriptor::Item*>::convertToString(
	    const Reflection::EnumDescriptor::Item* const& value)
	{
		return value->name.c_str();
	}

	namespace Reflection
	{
		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 3>::execute(DescribedBase* instance, Arguments& arguments) const
		{
			Value arg1 = default1;
			arguments.get(1, arg1);
			Value arg2 = default2;
			arguments.get(2, arg2);
			Value arg3 = default3;
			arguments.get(3, arg3);

			Class* o = dynamic_cast<Class*>(instance);
			if (!o)
				throw std::bad_cast();

			call<typename result_type>(o, arguments.returnValue, arg1, arg2, arg3);
		}

		template void BoundFuncDesc<DHTMLWindow, void(boost::shared_ptr<Instance>, std::string, std::string),
		    3>::execute(DescribedBase*, Arguments&) const;

		template<>
		std::string TypedPropertyDescriptor<G3D::CoordinateFrame>::getStringValue(const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		template<>
		std::string TypedPropertyDescriptor<BrickColor>::getStringValue(const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		template<>
		bool TypedPropertyDescriptor<BrickColor>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			hasStringValue();
			return false;
		}

		template<>
		TextureId& Value::genericConvert<TextureId>()
		{
			TextureId* id = boost::any_cast<TextureId>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				Soundscape::SoundId v;
				if (StringConverter<Soundscape::SoundId>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<ContentId>();
					return *boost::any_cast<TextureId>(&value);
				}
			}
			throw std::runtime_error(G3D::format(
			    "Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<ContentId>().tag.name.c_str()));
		}
	}

	namespace boost_detail
	{
		extern boost::thread_specific_ptr<std::string>* foo; // 00975c90 (ThreadNameStorage.cpp)
		extern boost::once_flag once_init_foo;               // 00975c94
		void init_foo();                                     // 00596d50
	}

	void SetThreadName(DWORD dwThreadID, LPCSTR szThreadName); // 00595a80 (same unit, out of line)

	// INFERRED: the 2008 background_function 00597110 takes a thread priority (it binds run_in_background 00596ea0 with
	boost::function0<void> background_function(
	    const boost::function0<void>& threadfunc, const char* name, int priority);

	// 00596ea0 (ThreadPrioritySetter.cpp): INFERRED 2008 signature with the thread priority after the by-value name.
	void run_in_background(const boost::function0<void>& threadfunc, std::string name, int priority);

	worker_thread::worker_thread(const boost::function0<enum work_result>& work_function, const char* name)
	    : _data(new data()),
	      thread(background_function(boost::bind(&threadProc, _data, work_function), name, -1))
	{
	}

	worker_thread::~worker_thread()
	{
		boost::mutex::scoped_lock scoped_lock(_data->sync);
		_data->endRequest = true;
		_data->wakeCondition.notify_all();
	}

	void worker_thread::join()
	{
		{
			boost::mutex::scoped_lock scoped_lock(_data->sync);
			_data->endRequest = true;
			_data->wakeCondition.notify_all();
		}

		thread.join();
	}

	void worker_thread::wake()
	{
		boost::mutex::scoped_lock scoped_lock(_data->sync);
		_data->wakeCondition.notify_all();
	}

	void worker_thread::threadProc(
	    boost::shared_ptr<data> data, const boost::function0<enum work_result>& work_function)
	{
		while (!data->endRequest)
		{
			if (work_function() != more)
			{
				boost::mutex::scoped_lock scoped_lock(data->sync);
				data->wakeCondition.wait(scoped_lock);
			}
		}
	}

	boost::function0<void> background_function(const boost::function0<void>& threadfunc, const char* name, int priority)
	{
		return boost::bind(&run_in_background, threadfunc, std::string(name), priority);
	}

	void set_thread_name(const char* name)
	{
		std::string* value = new std::string(name);
		boost::call_once(&boost_detail::init_foo, boost_detail::once_init_foo);
		boost_detail::foo->reset(value);
		SetThreadName(GetCurrentThreadId(), name);
	}

	namespace Reflection
	{
		template<>
		bool TypedPropertyDescriptor<G3D::CoordinateFrame>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			hasStringValue();
			return false;
		}

		template<>
		bool TypedPropertyDescriptor<double>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			const double value = getValue(a);
			return getValue(b) == value;
		}

		template<>
		void TypedPropertyDescriptor<double>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		template<>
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

#define INSTANTIATE(T) template bool TypedPropertyDescriptor<T>::isWriteOnly() const; template void TypedPropertyDescriptor<T>::getVariant(const DescribedBase*,Value&) const; template void TypedPropertyDescriptor<T>::setVariant(DescribedBase*,const Value&) const;
		INSTANTIATE(std::string)
		INSTANTIATE(double)
#undef INSTANTIATE
}}

template bool RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>::isWriteOnly() const;
template bool RBX::Reflection::TypedPropertyDescriptor<RBX::ContentId>::isWriteOnly() const;
