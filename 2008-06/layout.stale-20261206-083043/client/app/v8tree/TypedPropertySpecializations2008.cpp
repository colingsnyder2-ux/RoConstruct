// =============================================================================
// enumproperty__TypedPropertySpecializations2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/enumproperty__TypedPropertySpecializations2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/property.h"
#include "v8xml/XmlElement.h"
#include "util/Sound.h"

namespace RBX
{
namespace Reflection
{

template<>
void TypedPropertyDescriptor<bool>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		bool value;
		if (element->getValue(value))
			getset->setValue(instance, value);
	}
}

}
}

namespace RBX
{
namespace Reflection
{

template<>
std::string TypedPropertyDescriptor<G3D::Vector3>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<G3D::Vector3>::convertToString(getValue(instance));
}

} // namespace Reflection
} // namespace RBX

namespace RBX
{
namespace Reflection
{

template<>
void TypedPropertyDescriptor<RBX::Soundscape::SoundId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		RBX::Soundscape::SoundId value;
		if (element->getValue(value))
		{
			RBX::Soundscape::SoundId copy(value);
			setValue(instance, copy);
		}
	}
}

}
}

namespace RBX
{
namespace Reflection
{

template<>
bool TypedPropertyDescriptor<float>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	float value;
	if (StringConverter<float>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

}
}

namespace RBX
{
namespace Reflection
{

bool TypedPropertyDescriptor<G3D::Vector2int16>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	G3D::Vector2int16 value(0, 0);
	if (StringConverter<G3D::Vector2int16>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

}
}

namespace RBX
{
namespace Reflection
{

template<>
void TypedPropertyDescriptor<G3D::Vector2int16>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		const XmlElement* xElement = element->findFirstChildByTag(tag_X);
		const XmlElement* yElement = element->findFirstChildByTag(tag_Y);
		int x;
		int y;
		xElement->getValue(x);
		yElement->getValue(y);
		setValue(instance, G3D::Vector2int16((G3D::int16)x, (G3D::int16)y));
	}
}

}
}

namespace RBX
{
namespace Reflection
{

template<>
std::string TypedPropertyDescriptor<std::string>::getStringValue(const DescribedBase* object) const
{
	return getValue(object);
}

}
}

namespace RBX
{
namespace Reflection
{

template<>
void TypedPropertyDescriptor<G3D::Vector2int16>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	XmlElement* x = element->addChild(tag_X);
	XmlElement* y = element->addChild(tag_Y);
	G3D::Vector2int16 value = getValue(instance);
	x->setValue((int)value.x);
	y->setValue((int)value.y);
}

}
}

namespace RBX
{
namespace Reflection
{

template<>
void TypedPropertyDescriptor<int>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		int value;
		if (element->getValue(value))
			getset->setValue(instance, value);
	}
}

}
}

namespace RBX
{
namespace Reflection
{

template<>
void TypedPropertyDescriptor<G3D::Vector3>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	XmlElement* x = element->addChild(tag_X);
	XmlElement* y = element->addChild(tag_Y);
	XmlElement* z = element->addChild(tag_Z);
	G3D::Vector3 value = getValue(instance);
	x->setValue(value.x);
	y->setValue(value.y);
	z->setValue(value.z);
}

}
}
