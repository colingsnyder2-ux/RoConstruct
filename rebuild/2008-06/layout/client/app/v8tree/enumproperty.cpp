// =============================================================================
// enumproperty.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/enumproperty.cpp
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

// 0056f0b0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Utilities.h"
#include "G3D/Vector3.h"
#include "reflection/type.h"
#include "reflection/member.h"
#include "util/Name.h"
#include "G3D/Color3.h"
#include "G3D/Vector2int16.h"
#include "v8datamodel/BrickColor.h"

namespace boost { template<> G3D::Vector3 any_cast<G3D::Vector3>(const any&); }

namespace RBX { namespace Reflection {

template<> std::string& Value::convert<std::string>() {
	if (isType<bool>()) {
		value = StringConverter<bool>::convertToString(cast<bool>());
		_type = &Type::singleton<bool>();
	}
	if (isType<int>()) {
		value = StringConverter<int>::convertToString(cast<int>());
		_type = &Type::singleton<int>();
	}
	if (isType<float>()) {
		value = StringConverter<float>::convertToString(cast<float>());
		_type = &Type::singleton<float>();
	}
	if (isType<double>()) {
		value = StringConverter<double>::convertToString(cast<double>());
		_type = &Type::singleton<double>();
	}
	if (isType<G3D::Vector3>()) {
		value = StringConverter<G3D::Vector3>::convertToString(boost::any_cast<G3D::Vector3>(static_cast<const boost::any&>(value)));
		_type = &Type::singleton<G3D::Vector3>();
	}
	std::string* result = boost::any_cast<std::string>(&value);
	if (!result) throw std::runtime_error("Unable to cast value to std::string");
	return *result;
}

// Value::get<T>() const (type.h declares it only): the stored value when the type matches (out-of-line
// any_cast<const T&>), else convert<T>() on a copy. Instances used by TypedPropertyDescriptor<T>::setVariant:
//   Color3 0059b650 (typeid 009463a4, any_cast 0059a880; see ValueGetVector3_0059b650.cpp), Vector3 0059b730 (typeid 00946364, any_cast 0059a910),
//   double 005641e0 (typeid 0092bee8, any_cast 00563f60, convert<double> 0056ee50; DebugSettings unit caller 0056429a),
//   Vector2int16 00445e50 (typeid 00931034, any_cast 004459f0, caller 00445fd3), BrickColor 0048c5e0 (typeid 00935398,
//   any_cast 0048b690, caller 0048ca83)
template<class T> T Value::get() const
{
	if (isType<T>())
		return boost::any_cast<const T&>(value);
	Value copy(*this);
	return copy.convert<T>();
}
// get<G3D::Color3> 0059b650 is defined once, in ValueGetVector3_0059b650.cpp (explicit specialization).
template G3D::Vector3 Value::get<G3D::Vector3>() const;
template double Value::get<double>() const;
template G3D::Vector2int16 Value::get<G3D::Vector2int16>() const;
template BrickColor Value::get<BrickColor>() const;
template boost::shared_ptr<DescribedBase> Value::get<boost::shared_ptr<DescribedBase> >() const;   // 004917f0 (typeid 00937010, any_cast 00491690), byte-proved

} }

// TypedPropertyDescriptor<T> string / XML members for bool, int, float, G3D::Vector3, G3D::Vector2int16 and
// RBX::BrickColor that no other native unit defines. Flags line copied from the sibling specialization unit
// TypedPropertySpecializations2008.cpp (same 0056e0c0..0056e900 run). Identity: registry decorated names
// (?getStringValue@?$TypedPropertyDescriptor@_N@..., ?writeValue@?$TypedPropertyDescriptor@M@..., etc.); each body
// calls its type's StringConverter (005bde30 / 005bde60 bool, 005be040 float, 005bdef0 / 005be5a0 int, 005bebb0
// Vector3, 005be8a0 Vector2int16) or the XmlNameValuePair accessors (getValue float 0057c610, int 0057c4f0,
// clearValue 0057c2d0, isXsiNil 0057c810) and the getset vtable slots +8 (getValue) / +0xc (setValue).
#include "reflection/property.h"
#include "v8xml/XmlElement.h"
#include <G3D/Vector3.h>
#include <G3D/Vector2int16.h>

namespace RBX {
namespace Reflection {

// 0056e100
template<>
std::string TypedPropertyDescriptor<bool>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<bool>::convertToString(getValue(instance));
}

// 0056e140
template<>
bool TypedPropertyDescriptor<bool>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	bool value;
	if (StringConverter<bool>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

// 0056e180
template<>
std::string TypedPropertyDescriptor<float>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<float>::convertToString(getValue(instance));
}

// 0056e290
template<>
std::string TypedPropertyDescriptor<int>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<int>::convertToString(getValue(instance));
}

// 0056e2d0
template<>
bool TypedPropertyDescriptor<int>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	int value;
	if (StringConverter<int>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

// 0056e350
template<>
bool TypedPropertyDescriptor<G3D::Vector3>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	G3D::Vector3 value;
	if (StringConverter<G3D::Vector3>::convertToValue(text, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

// 0056e510
template<>
std::string TypedPropertyDescriptor<G3D::Vector2int16>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<G3D::Vector2int16>::convertToString(getValue(instance));
}

// 0056e660
template<>
void TypedPropertyDescriptor<float>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		float value;
		if (element->getValue(value))
			getset->setValue(instance, value);
	}
}

// 0056e6a0
template<>
void TypedPropertyDescriptor<float>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	element->setValue(getValue(instance));
}

// 0056e7b0
template<>
void TypedPropertyDescriptor<bool>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	element->setValue(getValue(instance));
}

// 0056e820
template<>
void TypedPropertyDescriptor<int>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	element->setValue(getValue(instance));
}

// 0056f750: reads the colour number (getValue(int&) 0057c4f0) and converts it with BrickColor(int) 005b6090.
template<>
void TypedPropertyDescriptor<BrickColor>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		int value;
		if (element->getValue(value))
			setValue(instance, BrickColor(value));
	}
}

// 0056f7a0: stores the colour number as an INT (type 5) value.
template<>
void TypedPropertyDescriptor<BrickColor>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	element->setValue(getValue(instance).asInt());
}

// 00445b10: equalValues for float. The target reads a first and compares the second value against the stored
// float (fcomp dword, which needs /fp:fast), the same shape as the double specialization in TPD_double.cpp. Kept
// inline like the in-class property.h body so other units' COMDAT copies do not collide at link time.
template<>
inline bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
{
	const float value = getValue(a);
	return getValue(b) == value;
}

template class TypedPropertyDescriptor<float>; // emits the equalValues specialization through the vtable (as TPD_double.cpp)

}
}

// 2008-06 native TypedPropertyDescriptor<std::string>::readValue (0056e5a0) and
// TypedPropertyDescriptor<G3D::Vector3>::readValue (0056e850), inactive. Flags line copied from the sibling
// TypedPropertyDescriptor specializations unit (TypedPropertySpecializations2008.cpp).
// Identity: registry decorated names
//   ?readValue@?$TypedPropertyDescriptor@V?$basic_string@...@Reflection@RBX@@EBEXPAVDescribedBase@23@PBVXmlElement@@AAVIReferenceBinder@3@@Z
//   ?readValue@?$TypedPropertyDescriptor@VVector3@G3D@@@Reflection@RBX@@EBEXPAVDescribedBase@23@PBVXmlElement@@AAVIReferenceBinder@3@@Z
// Both sit in the 0056e0c0..0056e900 TypedPropertyDescriptor specialization run (Vector2int16 readValue 0056e3a0,
// bool 0056e6e0, int 0056e7e0, Vector3 writeValue 0056e900) and call XmlElement::isXsiNil 0057c810; the string
// one reads through XmlNameValuePair::getValue(std::string&) 0057c210, the Vector3 one finds tag_X / tag_Y /
// tag_Z (0975334 / 0975380 / 0975318) with findFirstChildByTag 0057c230 and reads floats with 0057c610.
// Bodies follow donor v8tree/EnumProperty.cpp.

namespace RBX {
namespace Reflection {

// 0056e5a0
template<>
void TypedPropertyDescriptor<std::string>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		std::string value;
		if (element->getValue(value))
		{
			setValue(instance, value);
		}
	}
}

// 0056e630 ?writeValue@?$TypedPropertyDescriptor@V?$basic_string@...@std@@@Reflection@RBX@@EBEXPBVDescribedBase@23@PAVXmlElement@@@Z
// (registry identity-closure, 9 vtable references). Right after the string readValue 0056e5a0: the value comes from the
// out-of-line getValue 0061a7b0 built straight into the by-value argument of XmlNameValuePair::setValue(std::string)
// 00495dd0 on the element's XmlNameValuePair base (+0x10).
template<>
void TypedPropertyDescriptor<std::string>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	element->setValue(getValue(instance));
}

// 0056e0e0 ?setStringValue@?$TypedPropertyDescriptor@V?$basic_string@...@std@@@Reflection@RBX@@UBE_NPAVDescribedBase@23@ABV...@@Z
// (registry identity-closure, 9 vtable references): getset slot 3 (+0xc) setValue, then true.
template<>
bool TypedPropertyDescriptor<std::string>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	setValue(instance, text);
	return true;
}

// 0056e850
template<>
void TypedPropertyDescriptor<G3D::Vector3>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		if (const XmlElement* X = element->findFirstChildByTag(tag_X))
		{
			const XmlElement* Y = element->findFirstChildByTag(tag_Y);
			const XmlElement* Z = element->findFirstChildByTag(tag_Z);

			G3D::Vector3 value;

			X->getValue(value.x);
			Y->getValue(value.y);
			Z->getValue(value.z);

			setValue(instance, value);
		}
	}
}

}
}

namespace RBX {
namespace Reflection {

// The reconstructed Value::operator=<DescribedBase*> instantiates the matching
// Type singleton. The original 2008 client used the shared_ptr<DescribedBase>
// "Object" type instead, but this header's getRefValue() returns a raw
// DescribedBase*, so provide the raw-pointer singleton using the same authentic
// explicit-specialization pattern as AppUnit564_2008Type.cpp (0056ca70).
template<>
const Type& Type::singleton<DescribedBase*>()
{
    static Type type("Object", typeid(DescribedBase*));
    return type;
}

bool RefPropertyDescriptor::isWriteOnly() const
{
    return false;
}

void RefPropertyDescriptor::getVariant(const DescribedBase* instance, Value& value) const
{
    value = getRefValue(instance);
}

void RefPropertyDescriptor::setVariant(DescribedBase* instance, const Value& value) const
{
    setRefValue(instance, value.cast<DescribedBase*>());
}

}
}

// TypedPropertyDescriptor<T> string / XML members that no other native unit defines (donor-free trial,
// rebuild/2008-06/out/donorfree/report-all-native.json). Addresses from each type's RTTI vtable (vtable slots
// 7 getStringValue, 8 setStringValue, 10 writeValue, 11 readValue; work/donorfree-route/rtti_vtable.py). Same shapes as the
// sibling specializations in TypedPropertyScalarMembers.cpp (flags line copied from it).
#include "util/ContentProvider.h"
#include "util/MeshId.h"
#include <G3D/Color3.h>
#include <G3D/Color3uint8.h>
#include "util/TextureId.h"
#include "util/Sound.h"

namespace RBX {
namespace Reflection {

// 0056e7e0 (vtable 00815908 slot 11)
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

// 0056e6e0 (vtable 0080b9e8 slot 11)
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

// 0056e1c0 (vtable 00815dd4 slot 8)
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

// 0056f560 (vtable 00832bf4 slot 7)
template<>
std::string TypedPropertyDescriptor<G3D::Color3>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<G3D::Color3>::convertToString(getValue(instance));
}

// 0056f5a0 (vtable 00832bf4 slot 8)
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

// 00597b50 (vtable 008312e0 slot 7)
template<>
std::string TypedPropertyDescriptor<ContentId>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<ContentId>::convertToString(getValue(instance));
}

// 00597bd0 (vtable 008312e0 slot 8)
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

// 00597b50 (vtable 00833318 slot 7) - identical-code folded with ContentId
template<>
std::string TypedPropertyDescriptor<MeshId>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<MeshId>::convertToString(getValue(instance));
}

// 00597bd0 (vtable 00833318 slot 8)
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

// 0056e0c0 (vtable 008158d4 slot 7)
template<>
std::string TypedPropertyDescriptor<std::string>::getStringValue(const DescribedBase* instance) const
{
	return getValue(instance);
}

// 0056e310 (vtable 00832c28 slot 7)
template<>
std::string TypedPropertyDescriptor<G3D::Vector3>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<G3D::Vector3>::convertToString(getValue(instance));
}

// 00597b50 (vtable 00837810 slot 7) - identical-code folded with ContentId
template<>
std::string TypedPropertyDescriptor<Soundscape::SoundId>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<Soundscape::SoundId>::convertToString(getValue(instance));
}

// 00597bd0 (vtable 00837810 slot 8)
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

// 0056f6e0 (vtable 00832bf4 slot 10): the colour is stored as an unsigned 0xFFRRGGBB (XmlElement type 6 = UINT).
template<>
void TypedPropertyDescriptor<G3D::Color3>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	G3D::Color3uint8 color(getValue(instance));
	element->setValue((unsigned)(0xff000000 + (color.r << 16) + (color.g << 8) + color.b));
}

// 0056f5f0 (vtable 00832bf4 slot 11): packed 0xFFRRGGBB unsigned first (XmlNameValuePair::getValue(unsigned&) 0057c550),
// else the older <R>/<G>/<B> float children (tag_R 0097536c, tag_G 0097533c, tag_B 00975340).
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

// 0056e3a0 (vtable 00815d90 slot 11): <X> / <Y> integer children.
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

// 0056e430 (vtable 00815d90 slot 10): the <X> and <Y> children are appended before the value is fetched.
template<>
void TypedPropertyDescriptor<G3D::Vector2int16>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	XmlElement* X = element->addChild(tag_X);
	XmlElement* Y = element->addChild(tag_Y);
	G3D::Vector2int16 value = getValue(instance);
	X->setValue((int)value.x);
	Y->setValue((int)value.y);
}

// 0056e900 (vtable 00832c28 slot 10): <X> <Y> <Z> float children, appended before the value is fetched.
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

// 0056f7e0 (vtable 008312e0 slot 11)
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

// 0056e550 (vtable 00815d90 slot 8)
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

// 005b8150 (vtable 00832494 slot 11): identical-code folded across the content-id types other than ContentId.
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

// 005b8150 (vtable 00833318 slot 11): identical-code folded across the content-id types other than ContentId.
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

// 005b8150 (vtable 00837810 slot 11): identical-code folded across the content-id types other than ContentId.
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

// 0056f8c0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8tree/Instance.h"

namespace RBX { namespace Reflection {

template<>
boost::shared_ptr<Instance>& Value::convert<boost::shared_ptr<Instance> >()
{
	if (isType<void>())
	{
		value = boost::shared_ptr<Instance>();
		_type = &Type::singleton<boost::shared_ptr<Instance> >();
	}
	if (isType<boost::shared_ptr<DescribedBase> >())
	{
		boost::shared_ptr<DescribedBase>* base = boost::any_cast<boost::shared_ptr<DescribedBase> >(&value);
		if (base)
		{
			Instance* instance = dynamic_cast<Instance*>(base->get());
			if (!instance)
				throw std::runtime_error("Unable to cast value to Object");

			value = shared_from(instance);
		}
		else
		{
			value = boost::shared_ptr<Instance>();
		}

		_type = &Type::singleton<boost::shared_ptr<Instance> >();
	}

	boost::shared_ptr<Instance>* val = boost::any_cast<boost::shared_ptr<Instance> >(&value);
	if (!val)
		throw std::runtime_error("Unable to cast value to Object");

	return *val;
}

}}

namespace RBX { namespace Reflection {
template<> float& Value::convert<float>() {
 if (isType<int>()) { value = (float)boost::any_cast<int>(value); _type = &Type::singleton<float>(); }
 if (isType<double>()) { value = (float)boost::any_cast<double>(value); _type = &Type::singleton<float>(); }
 if (isType<bool>()) { value = (float)(int)(boost::any_cast<bool>(value) != 0); _type = &Type::singleton<float>(); }
 return genericConvert<float>();
}
}}

// 0056e080: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/reflection.h"

namespace boost {

template<>
shared_ptr<RBX::Reflection::DescribedBase> __cdecl static_pointer_cast<RBX::Reflection::DescribedBase, RBX::Instance>(const shared_ptr<RBX::Instance>& r)
{
	return shared_ptr<RBX::Reflection::DescribedBase>(r, boost::detail::static_cast_tag());
}

}

// 0056f3b0: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace RBX {
class Instance;
namespace Reflection {
class DescribedBase;
}
}

// 0056e080 is boost::static_pointer_cast<DescribedBase, Instance> (TmplInst_0056e080.cpp / Inferred_0056e080.cpp), called
// out of line by 0056f3b0 (push source, push result slot, add esp 8).

namespace RBX {
namespace Reflection {

template<>
boost::shared_ptr<DescribedBase>& Value::convert<boost::shared_ptr<DescribedBase> >()
{
	typedef boost::shared_ptr<DescribedBase> Shared;
	typedef boost::shared_ptr<Instance> SourceShared;
	if (isType<void>()) {
		value = Shared();
		_type = &Type::singleton<Shared>();
	}
	if (isType<SourceShared>()) {
		SourceShared* source = boost::any_cast<SourceShared>(&value);
		if (source)
			value = boost::static_pointer_cast<DescribedBase>(*source);
		else
			value = Shared();
		_type = &Type::singleton<Shared>();
	}
	Shared* result = boost::any_cast<Shared>(&value);
	if (!result)
		throw std::runtime_error("Unable to cast value to Object");
	return *result;
}

}
}

// INFERRED: sub_005be8a0 (placeholder name for 005be8a0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX {

std::string sub_005be8a0(const short* values)
{
    std::string result = StringConverter<int>::convertToString(static_cast<int>(values[0]));
    result += ", ";
    result += StringConverter<int>::convertToString(static_cast<int>(values[1]));
    return result;
}

}

// 2008-06 native TypedPropertyDescriptor<T> string/XML members of the ContentId-derived property types (inactive).
// reflection/property.h declares getStringValue / writeValue without a generic body; the bodies below are the
// per-type members the registry names (identity-closure), flags/includes copied from Inferred_00597bd0.cpp (the
// TextureId setStringValue sibling).

namespace RBX {
namespace Reflection {

// 00597b50 ?getStringValue@?$TypedPropertyDescriptor@VTextureId@RBX@@@Reflection@RBX@@UBE?AV?$basic_string...
// getValue (out of line 0061a7b0, folded with the std::string instance) into a temporary, then
// StringConverter<TextureId>::convertToString (005b6940, folded with a string-copy helper), then ~TextureId.
template<>
std::string TypedPropertyDescriptor<TextureId>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<TextureId>::convertToString(getValue(instance));
}

// 00615640 ?writeValue@?$TypedPropertyDescriptor@VSoundId@Soundscape@RBX@@@Reflection@RBX@@EBEXPBVDescribedBase@23@PAVXmlElement@@@Z
// getValue (0061a7b0) into a temporary, a by-value ContentId copy of it (string copy + the +0x1c word) passed to
// XmlNameValuePair::setValue(ContentId) 0056c9e0 on the XmlElement base at +0x10, then the temporary's destructor.
template<>
void TypedPropertyDescriptor<Soundscape::SoundId>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	element->setValue(getValue(instance));
}

}
}

// TypedPropertyDescriptor<T>::equalValues for the class-typed properties std::string 00443490, TextureId 005861f0,
// G3D::CoordinateFrame 005846d0 and G3D::Vector3 0059b2a0 (registry decorated names
// ?equalValues@?$TypedPropertyDescriptor@...@Reflection@RBX@@UBE_NPBVDescribedBase@23@0@Z).
// Flags/includes: TPD_ids.cpp (TextureId through the donor util/TextureId.h) plus /fp:fast, which the x87 fcomp
// compares of 005846d0 / 0059b2a0 need (TypedPropertyScalarMembers.cpp float sibling).
// Evidence: all four targets read getValue(b) before getValue(a), as BrickColor 0048bb40 does: the comparison is
// getValue(a) == getValue(b) with a class operator== that evaluates its argument (or, for the free std::string /
// ContentId operator==, its right operand) first; the read-only in-class reflection/property.h body
// (getValue(b) == getValue(a)) reads a first for these types. Each unit therefore specializes the body inline, like
// AppUnit480_2008Player.cpp (BrickColor) and TypedPropertyScalarMembers.cpp (float), before the explicit class
// instantiation emits the vtable (header proposal: the generic body as getValue(a) == getValue(b) for class types).
#include "G3D/CoordinateFrame.h"
#include <string>

namespace RBX {
namespace Reflection {

// 00443490 (146 B): two getValue copies (0061a7b0), MSVCP90 operator==(string, string), both strings destroyed.
template<>
inline bool TypedPropertyDescriptor<std::string>::equalValues(const DescribedBase* a, const DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

// 005861f0 (145 B): the same shape with the string operator== copy at 0055bd70 on the TextureId copies.
template<>
inline bool TypedPropertyDescriptor<TextureId>::equalValues(const DescribedBase* a, const DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

// 005846d0 (114 B): out-of-line getValue 004acb30 twice, translation fcomp chain, then Matrix3::operator== 00513280.
template<>
inline bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(const DescribedBase* a, const DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

// 0059b2a0 (111 B): getset (+0x18) slot 2 into two stack Vector3s, three fcomp compares.
template<>
inline bool TypedPropertyDescriptor<G3D::Vector3>::equalValues(const DescribedBase* a, const DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

template class TypedPropertyDescriptor<std::string>;
template class TypedPropertyDescriptor<TextureId>;
template class TypedPropertyDescriptor<G3D::CoordinateFrame>;
template class TypedPropertyDescriptor<G3D::Vector3>;

}
}
