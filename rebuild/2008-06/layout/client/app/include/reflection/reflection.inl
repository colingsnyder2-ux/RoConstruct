// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "reflection/reflection.h"
#include "util/Object.inl"
#include "v8tree/Instance.h"

// INFERRED: body of the constructor reflection/reflection.h declares; one copy per described class in the binary. The file name is inferred.
namespace RBX
{
	// The object that registers each reflected product class with the factory.
	template<class Class, class DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator
	    FactoryProduct<Class, DerivedClass, ClassName>::creator;

	template<class Class, class DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable()
	    : Reflection::Described<Class, ClassName, FactoryProduct<Class, DerivedClass, ClassName> >()
	{
	}
}
