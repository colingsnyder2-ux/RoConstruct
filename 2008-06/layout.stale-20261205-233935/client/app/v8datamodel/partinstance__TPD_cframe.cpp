// =============================================================================
// partinstance__TPD_cframe.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/partinstance__TPD_cframe.cpp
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
#include "G3D/CoordinateFrame.h"
#include "v8xml/XmlElement.h"

// INFERRED: 0059aeb0 builds each child in place (tag at +0x10, FLOAT 7 at +0x14, float at +0x18) with no call and no
inline XmlNameValuePair::XmlNameValuePair(const RBX::Name& tag, float value)
	: tag(tag),
	  valueType(FLOAT),
	  floatValue(value)
{
}

namespace RBX
{
namespace Reflection
{

template<>
void TypedPropertyDescriptor<G3D::CoordinateFrame>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		G3D::CoordinateFrame frame;
		float value;
		element->findFirstChildByTag(tag_X)->getValue(value);
		frame.translation.x = value;
		element->findFirstChildByTag(tag_Y)->getValue(value);
		frame.translation.y = value;
		element->findFirstChildByTag(tag_Z)->getValue(value);
		frame.translation.z = value;
		element->findFirstChildByTag(tag_R00)->getValue(value);
		frame.rotation[0][0] = value;
		element->findFirstChildByTag(tag_R01)->getValue(value);
		frame.rotation[0][1] = value;
		element->findFirstChildByTag(tag_R02)->getValue(value);
		frame.rotation[0][2] = value;
		element->findFirstChildByTag(tag_R10)->getValue(value);
		frame.rotation[1][0] = value;
		element->findFirstChildByTag(tag_R11)->getValue(value);
		frame.rotation[1][1] = value;
		element->findFirstChildByTag(tag_R12)->getValue(value);
		frame.rotation[1][2] = value;
		element->findFirstChildByTag(tag_R20)->getValue(value);
		frame.rotation[2][0] = value;
		element->findFirstChildByTag(tag_R21)->getValue(value);
		frame.rotation[2][1] = value;
		element->findFirstChildByTag(tag_R22)->getValue(value);
		frame.rotation[2][2] = value;
		getset->setValue(instance, frame);
	}
}

template<>
void TypedPropertyDescriptor<G3D::CoordinateFrame>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	G3D::CoordinateFrame frame = getValue(instance);
	element->addChild(new XmlElement(tag_X, frame.translation.x));
	element->addChild(new XmlElement(tag_Y, frame.translation.y));
	element->addChild(new XmlElement(tag_Z, frame.translation.z));
	element->addChild(new XmlElement(tag_R00, frame.rotation[0][0]));
	element->addChild(new XmlElement(tag_R01, frame.rotation[0][1]));
	element->addChild(new XmlElement(tag_R02, frame.rotation[0][2]));
	element->addChild(new XmlElement(tag_R10, frame.rotation[1][0]));
	element->addChild(new XmlElement(tag_R11, frame.rotation[1][1]));
	element->addChild(new XmlElement(tag_R12, frame.rotation[1][2]));
	element->addChild(new XmlElement(tag_R20, frame.rotation[2][0]));
	element->addChild(new XmlElement(tag_R21, frame.rotation[2][1]));
	element->addChild(new XmlElement(tag_R22, frame.rotation[2][2]));
}

}
}
