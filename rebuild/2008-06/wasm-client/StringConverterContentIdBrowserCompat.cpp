// Browser-only RBX::StringConverter<RBX::ContentId> + <RBX::TextureId>.
//
// No recovered native-classes unit defines these specializations (the recovered
// units only reference them). The shapes match the recovered siblings:
// convertToString returns ContentId::toString(); convertToValue builds a
// ContentId/TextureId from the string (XmlNameValuePair::getValue(ContentId&)
// uses ContentId(const std::string&) the same way). TextureId derives from
// ContentId but is a distinct StringConverter specialization.
#include <string>
#include "util/Utilities.h"
#include "util/ContentId.h"
#include "util/TextureId.h"
#include "util/Sound.h"
#include "G3D/CoordinateFrame.h"

namespace RBX
{
	template<>
	std::string StringConverter<ContentId>::convertToString(const ContentId& value)
	{
		return value.toString();
	}

	template<>
	bool StringConverter<ContentId>::convertToValue(const std::string& text, ContentId& value)
	{
		value = ContentId(text);
		return true;
	}

	template<>
	std::string StringConverter<TextureId>::convertToString(const TextureId& value)
	{
		return value.toString();
	}

	// TypedPropertyDescriptor<SoundId>::getStringValue 00597b50 is identical-code folded with the ContentId one,
	// so the SoundId converter is the same ContentId::toString() (convertToValue: SoundStringConverter.cpp).
	template<>
	std::string StringConverter<Soundscape::SoundId>::convertToString(const Soundscape::SoundId& value)
	{
		return value.toString();
	}

	template<>
	bool StringConverter<TextureId>::convertToValue(const std::string& text, TextureId& value)
	{
		value = TextureId(text);
		return true;
	}

	// 0060a2f0 ?convertToValue@?$StringConverter@VCoordinateFrame@G3D@@@RBX@@ is `xor al, al; ret`: a CoordinateFrame
	// is never parsed from text (COMDAT-folded with Widget::canLoseFocus).
	template<>
	bool StringConverter<G3D::CoordinateFrame>::convertToValue(const std::string&, G3D::CoordinateFrame&)
	{
		return false;
	}
}
