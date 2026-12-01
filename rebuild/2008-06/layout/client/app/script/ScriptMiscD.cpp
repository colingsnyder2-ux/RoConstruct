// 006329e0: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Gyro.h"
#include "reflection/Function.h"
#include <G3D/Vector3.h>
#include <boost/cast.hpp>
#include <boost/any.hpp>

template class RBX::Reflection::BoundFuncDesc<RBX::BodyVelocity, G3D::Vector3(void), 0>;

#include "G3D/CoordinateFrame.h"
#include "util/Utilities.h"

namespace RBX {
template<> std::string StringConverter<G3D::CoordinateFrame>::convertToString(const G3D::CoordinateFrame& value) {
 std::string result = StringConverter<G3D::Vector3>::convertToString(value.translation);
 for (int r = 0; r < 3; ++r) {
  for (int c = 0; c < 3; ++c) {
   result += ", ";
   result += StringConverter<float>::convertToString(value.rotation[r][c]);
  }
 }
 return result;
}
}

// 005aba10: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

struct S;

int __cdecl invoke(S* s, int x)
{
	return (*reinterpret_cast<int (__cdecl **)(int)>(s))(x);
}
