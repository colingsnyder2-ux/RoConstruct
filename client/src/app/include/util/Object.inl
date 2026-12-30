// Object.inl
// Inline helpers for Creatable<T> and Object instance construction.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/Object.h"

// INFERRED: the bodies of the factory templates util/Object.h declares; the binary holds one copy per product class, and the
// original kept them where every product's source file could instantiate them. The file name is inferred.
namespace RBX
{
	template<class Class, class DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::FactoryProduct() : DerivedClass()
	{
	}

	template<class Class, class DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::className()
	{
		return Name::declare<ClassName>();
	}

	// INFERRED: every product class registers its creator, and nothing else in the binary refers to it. The 2013 build
	// checks the creator here in an assertion, which leaves no code in a release build but still instantiates it.
	template<class Class, class DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::getClassName() const
	{
		(void)creator;
		return className();
	}

	template<class Class, class DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}

	template<class Class, class DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::Creator()
	{
		getCreators()[&className()] = this;
		isConstructed = 666;
	}

	template<class Class, class DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::~Creator()
	{
		getCreators().erase(&className());
	}

	template<class DerivedClass, const char* ClassName>
	const Name& NonFactoryProduct<DerivedClass, ClassName>::className()
	{
		return isNullClassName() ? Name::getNullName() : Name::declare<ClassName>();
	}

	template<class DerivedClass, const char* ClassName>
	const Name& NonFactoryProduct<DerivedClass, ClassName>::getClassName() const
	{
		return className();
	}
}
