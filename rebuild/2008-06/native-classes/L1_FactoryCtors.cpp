// L1 queue batch (inactive): FactoryProduct<C, Instance, sC> constructors 005543b0 (RunService) and 005cc180 (Camera).
// Generic definition as in Accoutrement.cpp (util/Object.h declares the ctor only).
#include "util/RunStateOwner.h"
#include "v8datamodel/Camera.h"
#include "util/Object.h"

namespace RBX
{
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}
}
template RBX::FactoryProduct<RBX::RunService, RBX::Instance, RBX::sRunService>::FactoryProduct();
template RBX::FactoryProduct<RBX::Camera, RBX::Instance, RBX::sCamera>::FactoryProduct();
