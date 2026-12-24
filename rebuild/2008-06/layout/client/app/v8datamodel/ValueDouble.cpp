// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Value.h"
#include "reflection/reflection.inl"
#include "reflection/signal.inl"

namespace RBX
{
	extern char sDoubleValue[]; // 0095d9f0 (doDeclare 006331f0, classDescriptor 00636b50)

	template<typename ValueType, const char* ClassName>
	Value<ValueType, ClassName>::Value() : value()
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
	    "Value", "Data", &DoubleValue::value, &DoubleValue::onValueChanged, Reflection::PropertyDescriptor::STANDARD);
	template<>
	Reflection::SignalDesc<DoubleValue, void(double)> DoubleValue::desc_ValueChanged("Changed", "value");

	template class Value<double, sDoubleValue>;

	template boost::shared_ptr<DoubleValue> Creatable<Instance>::create<DoubleValue>();
}

template class boost::signal1<void, double, boost::last_value<void>, int, std::less<int>,
    boost::function<void(double), std::allocator<void> > >;

template class RBX::Reflection::TSignalDesc<void(double)>;
template class boost::function<void(double), std::allocator<void> >;
template void RBX::Name::callDoDeclare<RBX::sDoubleValue>();
