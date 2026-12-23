// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/MaterialFactory2008.h"
#include "RenderLib/Material2008.h"
#include <map>

bool RBX::ViewNew::MaterialFactory::Attributes::operator<(const Attributes& other) const
{
	if (color < other.color)
		return true;
	if (color > other.color)
		return false;
	if (transparency < other.transparency)
		return true;
	if (transparency > other.transparency)
		return false;
	return reflectance < other.reflectance;
}

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX

template class std::map<RBX::ViewNew::MaterialFactory::Attributes,
    G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase> >;
template G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>::WeakReferenceCountedPointer(
    const G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>&);
template G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>& G3D::WeakReferenceCountedPointer<
    RBX::RenderBase::MaterialBase>::operator=(const G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase>&);
