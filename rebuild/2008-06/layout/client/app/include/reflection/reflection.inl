// reflection.inl
// Inline implementations for Reflection descriptors and member lookup.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "reflection/reflection.h"
#include "reflection/type.inl"
#include "util/Object.inl"
#include "v8tree/Instance.h"
#include "util/Handle.h"
#include "v8xml/XmlElement.h"
#include "v8xml/IReferenceBinder.h"
#include <boost/cast.hpp>

// INFERRED: bodies of the templates reflection/reflection.h declares; the binary holds one copy per described class or member. The file name is inferred.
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

	namespace Reflection
	{
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 1>::FunctionSig function, const char* name, const char* arg1Name,
		    typename BoundFuncDesc<Class, Function, 1>::Arg1 default1, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(default1)
		{
			declareSignature(arg1Name);
		}

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 2>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2()
		{
			declareSignature(arg1Name, arg2Name);
		}

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 2>::FunctionSig function, const char* name, const char* arg1Name,
		    typename BoundFuncDesc<Class, Function, 2>::Arg1 default1, const char* arg2Name,
		    typename BoundFuncDesc<Class, Function, 2>::Arg2 default2, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(default1),
		      default2(default2)
		{
			declareSignature(arg1Name, arg2Name);
		}

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 3>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 3>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, const char* arg3Name, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2(),
		      default3()
		{
			declareSignature(arg1Name, arg2Name, arg3Name);
		}

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 3>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 3>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, const char* arg3Name, typename BoundFuncDesc<Class, Function, 3>::Arg3 default3,
		    Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2(),
		      default3(default3)
		{
			declareSignature(arg1Name, arg2Name, arg3Name);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 3>::declareSignature(
		    const char* arg1Name, const char* arg2Name, const char* arg3Name)
		{
			signature.resultType = &Type::singleton<typename result_type>();
			signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
			signature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);
			signature.addArgument(Name::declare(arg3Name, -1), Type::singleton<typename Arg3>(), default3);
		}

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

		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 4>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 4>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, const char* arg3Name, typename BoundFuncDesc<Class, Function, 4>::Arg3 default3,
		    const char* arg4Name, typename BoundFuncDesc<Class, Function, 4>::Arg4 default4, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2(),
		      default3(default3),
		      default4(default4)
		{
			declareSignature(arg1Name, arg2Name, arg3Name, arg4Name);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 4>::declareSignature(
		    const char* arg1Name, const char* arg2Name, const char* arg3Name, const char* arg4Name)
		{
			signature.resultType = &Type::singleton<typename result_type>();
			signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
			signature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);
			signature.addArgument(Name::declare(arg3Name, -1), Type::singleton<typename Arg3>(), default3);
			signature.addArgument(Name::declare(arg4Name, -1), Type::singleton<typename Arg4>(), default4);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 4>::execute(DescribedBase* instance, Arguments& arguments) const
		{
			Value arg1 = default1;
			arguments.get(1, arg1);
			Value arg2 = default2;
			arguments.get(2, arg2);
			Value arg3 = default3;
			arguments.get(3, arg3);
			Value arg4 = default4;
			arguments.get(4, arg4);

			Class* o = dynamic_cast<Class*>(instance);
			if (!o)
				throw std::bad_cast();

			(o->*function)(arg1.convert<typename Arg1>(), arg2.convert<typename Arg2>(), arg3.convert<typename Arg3>(),
			    arg4.convert<typename Arg4>());
		}

		template<class T>
		bool TypedPropertyDescriptor<T>::isWriteOnly() const
		{
			return getset->isWriteOnly();
		}

		template<class T>
		void TypedPropertyDescriptor<T>::getVariant(const DescribedBase* instance, Value& value) const
		{
			value = getset->getValue(instance);
		}

		template<class T>
		void TypedPropertyDescriptor<T>::setVariant(DescribedBase* instance, const Value& value) const
		{
			getset->setValue(instance, value.get<T>());
		}

		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::isWriteOnly() const
		{
			return getset->isWriteOnly();
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::getVariant(const DescribedBase* instance, Value& value) const
		{
			boost::shared_ptr<DescribedBase> sp = shared_from(getset->getValue(instance));
			value = sp;
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setVariant(DescribedBase* instance, const Value& value) const
		{
			boost::shared_ptr<DescribedBase> sp = value.cast<boost::shared_ptr<DescribedBase> >();
			setRefValue(instance, sp.get());
		}

		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::isReadOnly() const
		{
			return getset->isReadOnly();
		}

		template<typename Class, typename ReturnType>
		ReturnType* RefPropDescriptor<Class, ReturnType>::getValue(const DescribedBase* object) const
		{
			return getset->getValue(object);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setValue(DescribedBase* object, ReturnType* value) const
		{
			getset->setValue(object, value);
		}

		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template<typename Class, typename ReturnType>
		DescribedBase* RefPropDescriptor<Class, ReturnType>::getRefValue(const DescribedBase* object) const
		{
			return getValue(object);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setRefValue(DescribedBase* object, DescribedBase* value) const
		{
			ReturnType* typed = value ? boost::polymorphic_cast<ReturnType*>(value) : NULL;
			setValue(object, typed);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			binder.announceIDREF(element, instance, this);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(InstanceHandle(getset->getValue(instance)));
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::assignIDREF(DescribedBase* instance, const InstanceHandle& handle) const
		{
			boost::shared_ptr<Instance> target = handle.getTarget();
			getset->setValue(instance, static_cast<ReturnType*>(target.get()));
		}
	}
}
