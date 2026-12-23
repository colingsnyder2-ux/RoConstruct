// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "v8datamodel/Value.h"

namespace RBX
{
	extern char sDoubleValue[]; // 0095d9f0 (doDeclare 006331f0, classDescriptor 00636b50)

	// Template members the shared headers only declare (same definitions as ClickDetector.cpp / Tool.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	namespace Reflection
	{
		template<typename S>
		SignalDescImpl<1, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper)
			: wrapper(wrapper)
		{
		}

		template<typename S>
		boost::signals::connection SignalDescImpl<1, S>::connectGeneric(SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
		}
	}

	template<typename ValueType, const char* ClassName>
	Value<ValueType, ClassName>::Value()
		: value()
	{
		setName("Value");
	}

	template<typename ValueType, const char* ClassName>
	bool Value<ValueType, ClassName>::askSetParent(const Instance*) const
	{
		return true;
	}

	template<typename ValueType, const char* ClassName>
	void Value<ValueType, ClassName>::onValueChanged(const Reflection::PropertyDescriptor&)
	{
		desc_ValueChanged.fire(this, value);
	}

	template<>
	Reflection::BoundProp<double, 1> DoubleValue::desc_Value(
		"Value",
		"Data",
		&DoubleValue::value,
		&DoubleValue::onValueChanged,
		Reflection::PropertyDescriptor::STANDARD);
	template<>
	Reflection::SignalDesc<DoubleValue, void(double)> DoubleValue::desc_ValueChanged("Changed", "value");

	template class Value<double, sDoubleValue>;

	template boost::shared_ptr<DoubleValue> Creatable<Instance>::create<DoubleValue>();
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class boost::signal1<void,double,boost::last_value<void>,int,std::less<int>,
    boost::function<void(double),std::allocator<void> > >;

template class RBX::Reflection::TSignalDesc<void(double)>;
template class boost::function<void(double),std::allocator<void> >;
template void RBX::Name::callDoDeclare<RBX::sDoubleValue>();
