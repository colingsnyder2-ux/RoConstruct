// MouseCommand::getSearchRay(const Ray&) 006158f0: the native header declares it `static inline` while its body lives in
// MouseCommand.cpp, so other units (AppUnit609_2008Extents.cpp, drag utilities) reference an out-of-line copy the 2008
// binary has at 006158f0. Same body as MouseCommand.cpp; the address-taking keeps the inline definition emitted.
#include <G3D/Ray.h>
#include "v8datamodel/MouseCommand.h"

namespace RBX {
G3D::Ray MouseCommand::getSearchRay(const G3D::Ray& unitRay)
{
	return G3D::Ray::fromOriginAndDirection(unitRay.origin, unitRay.direction * 2048.0f);
}
}
__attribute__((used)) static G3D::Ray (*keepSearchRay)(const G3D::Ray&) = &RBX::MouseCommand::getSearchRay;
