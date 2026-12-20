#ifndef UTIL_SCOPEDASSIGN_H
#define UTIL_SCOPEDASSIGN_H
// scratch copy: donor tools/openrbx util/scopedassign.h constructor body (`*this->value = newValue;` after storing
// the pointer), which changes the register allocation of Replicator::readInstanceDelete 004b0800 to the target's.
namespace RBX {
template <class T>
class ScopedAssign
{
public:
	ScopedAssign(T& value, const T& newValue) : value(&value), oldValue(value) { *this->value = newValue; }
	~ScopedAssign() { *value = oldValue; }
private:
	T* value;
	T oldValue;
};
}
#endif
