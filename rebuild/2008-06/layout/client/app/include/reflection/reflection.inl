// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "reflection/reflection.h"
#include "util/Object.inl"

// INFERRED: body of the constructor reflection/reflection.h declares; one copy per described class in the binary. The file name is inferred.
namespace RBX
{
	template<class Class, class DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable()
	    : Reflection::Described<Class, ClassName, FactoryProduct<Class, DerivedClass, ClassName> >()
	{
	}
}
