// native-profile: vendor
// native-flags: /O2 /GS- /EHsc /MD /I{headers} /I{libs}/boost_1_34_1 /I{libs}/g3d-6.09/source/include
// Descriptor::call: invokes a Tuple-returning member function pointer with one double argument (2008-06 005c9950,
// from the server's espeon reflectedtuplecall unit). Exact against the shipped binary.
#include "reflection/type.h"
#include <vector>
namespace RBX {namespace Reflection {struct Tuple:std::vector<Value> {};}}
struct __multiple_inheritance Object;
struct Descriptor {char prefix[56];RBX::Reflection::Tuple (Object::*method)(double);void call(Object*,RBX::Reflection::Value&,RBX::Reflection::Value&) const;};
void Descriptor::call(Object* o,RBX::Reflection::Value& result,RBX::Reflection::Value& arg) const {result=(o->*method)(arg.convert<double>());}
