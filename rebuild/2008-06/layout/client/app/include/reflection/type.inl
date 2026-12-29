// type.inl
// Inline implementations for Reflection::Type and Value conversions.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <reflection/type.h>
#include <G3D/format.h>
#include <stdexcept>

// INFERRED: value conversion templates that reflection/type.h declares; the binary holds one copy per instantiation. The file name is inferred.
namespace RBX
{
	namespace Reflection
	{
		template<class T>
		T Value::get() const
		{
			if (isType<T>())
				return boost::any_cast<const T&>(value);
			Value copy(*this);
			return copy.convert<T>();
		}

		template<class T>
		T& Value::genericConvert()
		{
			T* id = boost::any_cast<T>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				T v;
				if (StringConverter<T>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<T>();
					return *boost::any_cast<T>(&value);
				}
			}
			throw std::runtime_error(
			    G3D::format("Unable to cast %s to %s", _type->tag.c_str(), Type::singleton<T>().tag.c_str()));
		}

	}
}
