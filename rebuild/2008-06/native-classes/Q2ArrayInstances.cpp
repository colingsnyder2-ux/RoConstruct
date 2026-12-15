// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
// q2 batch (inactive): G3D::Array<Vector4> copy helpers 00496ef0 (_copy) / 00576f90 (operator=) and
// G3D::Array<RBX::Primitive*>::resize 00599a70, from the G3D 6.09 Array.h template, explicitly instantiated.
#include "G3D/Array.h"
#include "G3D/Vector4.h"
namespace RBX { class Primitive; }
template void G3D::Array<G3D::Vector4>::_copy(const G3D::Array<G3D::Vector4>&);
template G3D::Array<G3D::Vector4>& G3D::Array<G3D::Vector4>::operator=(const G3D::Array<G3D::Vector4>&);
template void G3D::Array<RBX::Primitive*>::resize(int, bool);
