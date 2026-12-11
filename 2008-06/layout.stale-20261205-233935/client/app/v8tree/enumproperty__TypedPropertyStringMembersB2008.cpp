// =============================================================================
// enumproperty__TypedPropertyStringMembersB2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/enumproperty__TypedPropertyStringMembersB2008.cpp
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
#include "util/ContentProvider.h"
#include "util/MeshId.h"
#include <G3D/Color3.h>
#include <G3D/Color3uint8.h>
#include <G3D/Vector3.h>
#include <G3D/Vector2int16.h>
#include "util/TextureId.h"
#include "util/Sound.h"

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

template<>
std::string TypedPropertyDescriptor<G3D::Color3>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<G3D::Color3>::convertToString(getValue(instance));
}

template<>
bool TypedPropertyDescriptor<G3D::Color3>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	G3D::Color3 value;
	if (StringConverter<G3D::Color3>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

template<>
std::string TypedPropertyDescriptor<ContentId>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<ContentId>::convertToString(getValue(instance));
}

template<>
bool TypedPropertyDescriptor<ContentId>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	ContentId value;
	if (StringConverter<ContentId>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

template<>
std::string TypedPropertyDescriptor<MeshId>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<MeshId>::convertToString(getValue(instance));
}

template<>
bool TypedPropertyDescriptor<MeshId>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	MeshId value;
	if (StringConverter<MeshId>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

template<>
std::string TypedPropertyDescriptor<std::string>::getStringValue(const DescribedBase* instance) const
{
	return getValue(instance);
}

template<>
std::string TypedPropertyDescriptor<G3D::Vector3>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<G3D::Vector3>::convertToString(getValue(instance));
}

template<>
std::string TypedPropertyDescriptor<Soundscape::SoundId>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<Soundscape::SoundId>::convertToString(getValue(instance));
}

template<>
bool TypedPropertyDescriptor<Soundscape::SoundId>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	Soundscape::SoundId value;
	if (StringConverter<Soundscape::SoundId>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

template<>
void TypedPropertyDescriptor<G3D::Color3>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	G3D::Color3uint8 color(getValue(instance));
	element->setValue((unsigned)(0xff000000 + (color.r << 16) + (color.g << 8) + color.b));
}

template<>
void TypedPropertyDescriptor<G3D::Color3>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		unsigned packed;
		if (element->getValue(packed))
		{
			G3D::Color3uint8 bytes;
			bytes.r = (unsigned char)(packed >> 16);
			bytes.g = (unsigned char)(packed >> 8);
			bytes.b = (unsigned char)packed;
			G3D::Color3 value(bytes);
			getset->setValue(instance, value);
		}
		else
		{
			const XmlElement* R = element->findFirstChildByTag(tag_R);
			const XmlElement* G = element->findFirstChildByTag(tag_G);
			const XmlElement* B = element->findFirstChildByTag(tag_B);
			G3D::Color3 legacy;
			R->getValue(legacy.r);
			G->getValue(legacy.g);
			B->getValue(legacy.b);
			getset->setValue(instance, legacy);
		}
	}
}

template<>
void TypedPropertyDescriptor<G3D::Vector2int16>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		const XmlElement* X = element->findFirstChildByTag(tag_X);
		const XmlElement* Y = element->findFirstChildByTag(tag_Y);
		int x, y;
		X->getValue(x);
		Y->getValue(y);
		G3D::Vector2int16 value((short)x, (short)y);
		getset->setValue(instance, value);
	}
}

template<>
void TypedPropertyDescriptor<G3D::Vector2int16>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	XmlElement* X = element->addChild(tag_X);
	XmlElement* Y = element->addChild(tag_Y);
	G3D::Vector2int16 value = getValue(instance);
	X->setValue((int)value.x);
	Y->setValue((int)value.y);
}

template<>
void TypedPropertyDescriptor<G3D::Vector3>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	XmlElement* X = element->addChild(tag_X);
	XmlElement* Y = element->addChild(tag_Y);
	XmlElement* Z = element->addChild(tag_Z);
	G3D::Vector3 value = getValue(instance);
	X->setValue(value.x);
	Y->setValue(value.y);
	Z->setValue(value.z);
}

template<>
void TypedPropertyDescriptor<ContentId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		ContentId value;
		if (element->getValue(value))
			getset->setValue(instance, value);
	}
}

template<>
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

template<>
void TypedPropertyDescriptor<TextureId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		ContentId contentId;
		if (element->getValue(contentId))
		{
			TextureId value(contentId);
			getset->setValue(instance, value);
		}
	}
}

template<>
void TypedPropertyDescriptor<MeshId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		ContentId contentId;
		if (element->getValue(contentId))
		{
			MeshId value(contentId);
			getset->setValue(instance, value);
		}
	}
}

template<>
void TypedPropertyDescriptor<Soundscape::SoundId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		ContentId contentId;
		if (element->getValue(contentId))
		{
			Soundscape::SoundId value(contentId);
			getset->setValue(instance, value);
		}
	}
}

}
}
