// Handle.h
// Declares InstanceHandle.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#ifndef UTIL_HANDLE_H
#define UTIL_HANDLE_H

#include <boost/shared_ptr.hpp>

namespace RBX
{

class Instance;

class InstanceHandle
{
private:
	boost::shared_ptr<Instance> target; // 0x00

public:
	InstanceHandle() {}
	InstanceHandle(Instance* target);
	InstanceHandle(boost::shared_ptr<Instance>);
	InstanceHandle(const InstanceHandle& other) : target(other.target) {}

	InstanceHandle& operator=(const InstanceHandle& other)
	{
		target = other.target;
		return *this;
	}

	InstanceHandle& operator=(boost::shared_ptr<Instance>);

	bool empty() const;

	boost::shared_ptr<Instance> getTarget() const { return target; }

	void linkTo(boost::shared_ptr<Instance> target);

	bool operator==(const InstanceHandle&) const;
	bool operator!=(const InstanceHandle&) const;
	bool operator<(const InstanceHandle& other) const { return operatorLess(other); }
	bool operator>(const InstanceHandle&) const;

protected:
	bool operatorEqual(const InstanceHandle&) const;
	bool operatorLess(const InstanceHandle& other) const;
	bool operatorGreater(const InstanceHandle&) const;
public:
	// ~InstanceHandle is compiler-generated; the binary has it out of line only as an emitted COMDAT (core header fix 2026-11-22).
};

} // namespace RBX

#endif // UTIL_HANDLE_H
