// 005756e0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "GuiHud2008/GuiBuilder2008.h"
#include "RbxGraphics/Adorn.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "util/Name.h"

namespace RBX {

void DataModel::buildGui(Adorn* adorn)
{
	GuiBuilder builder;
	builder.buildGui(adorn, this, workspace.get());
}

}

// 0057b040: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace RBX {

void __thiscall DataModel::onDescendentAdded(Instance* instance)
{
	ServiceProvider::onDescendentAdded(instance);
	setDirty(true);
}

}

// INFERRED: RBX::Workspace::sub_005a0e30 (placeholder name for 005a0e30 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8world/World.h"

void RBX::Workspace::sub_005a0e30()
{
    world->update();
}

// 2008-06 native StringConverter<T>::convertToValue instances (inactive). util/Utilities.h declares the member without a body.
//   int 005be5a0, float 005be790, double 005be680, BrickColor 005bf0a0, Vector2int16 005be950, Color3 005bed50, Vector3 005bea10 (toString) / 005bebb0
#include <limits>
#include <boost/lexical_cast.hpp>
#include "util/Utilities.h"
#include "v8datamodel/BrickColor.h"
#include "G3D/Vector2int16.h"
#include "G3D/Color3.h"
#include "G3D/Vector3.h"
#include <stdlib.h>
#include <stdio.h>

namespace RBX
{
	// Numbers: empty text fails, lexical_cast failure (bad_lexical_cast) fails.
	template<>
	bool StringConverter<int>::convertToValue(const std::string& text, int& value)
	{
		unsigned length = text.size();
		if (length)
		{
			try
			{
				value = boost::lexical_cast<int>(text);
				return true;
			}
			catch (...)
			{
			}
		}
		return false;
	}

	// Floating point text also accepts the INF / -INF / NAN spellings.
	template<>
	bool StringConverter<float>::convertToValue(const std::string& text, float& value)
	{
		unsigned length = text.size();
		if (!length)
			return false;
		if (text == "INF")
		{
			value = std::numeric_limits<float>::infinity();
			return true;
		}
		if (text == "-INF")
		{
			value = -std::numeric_limits<float>::infinity();
			return true;
		}
		if (text == "NAN")
		{
			value = std::numeric_limits<float>::quiet_NaN();
			return true;
		}
		try
		{
			value = boost::lexical_cast<float>(text);
			return true;
		}
		catch (...)
		{
			return false;
		}
	}

	template<>
	bool StringConverter<double>::convertToValue(const std::string& text, double& value)
	{
		unsigned length = text.size();
		if (!length)
			return false;
		if (text == "INF")
		{
			value = std::numeric_limits<double>::infinity();
			return true;
		}
		if (text == "-INF")
		{
			value = -std::numeric_limits<double>::infinity();
			return true;
		}
		if (text == "NAN")
		{
			value = std::numeric_limits<double>::quiet_NaN();
			return true;
		}
		try
		{
			value = boost::lexical_cast<double>(text);
			return true;
		}
		catch (...)
		{
			return false;
		}
	}

	template<>
	bool StringConverter<BrickColor>::convertToValue(const std::string& text, BrickColor& value)
	{
		value = BrickColor::parse(text.c_str());
		return true;
	}

	// "x,y" or "x;y": split at the first separator (data 00838460 is ",;").
	template<>
	bool StringConverter<G3D::Vector2int16>::convertToValue(const std::string& text, G3D::Vector2int16& value)
	{
		int separator = text.find_first_of(",;", 0, 2);
		if (separator < 0)
			return false;
		value.x = atoi(text.substr(0, separator).c_str());
		int next = separator + 1;
		if ((int)text.size() < next)
			return false;
		value.y = atoi(text.substr(next, text.size() - next).c_str());
		return true;
	}

	// Color3: "#rrggbb", "0xrrggbb" (hex bytes scaled by 1/255), or "r,g,b" / "r;g;b" floats.
	template<>
	bool StringConverter<G3D::Color3>::convertToValue(const std::string& text, G3D::Color3& value)
	{
		const float scale = 1.0f / 255.0f;
		if (text.c_str()[0] == '#')
		{
			if (text.size() != 7)
				return false;
			value.r = strtol(text.substr(1, 2).c_str(), 0, 16) * scale;
			value.g = strtol(text.substr(3, 2).c_str(), 0, 16) * scale;
			value.b = strtol(text.substr(5, 2).c_str(), 0, 16) * scale;
		}
		else if (text.substr(0, 2) == "0x")
		{
			if (text.size() != 8)
				return false;
			value.r = strtol(text.substr(2, 2).c_str(), 0, 16) * scale;
			value.g = strtol(text.substr(4, 2).c_str(), 0, 16) * scale;
			value.b = strtol(text.substr(6, 2).c_str(), 0, 16) * scale;
		}
		else
		{
			int first = text.find_first_of(",;", 0, 2);
			if (first < 0)
				return false;
			value.r = (float)atof(text.substr(0, first).c_str());
			int start = first + 1;
			int second = text.find_first_of(",;", start, 2);
			if (second < start)
				return false;
			value.g = (float)atof(text.substr(start, second - start).c_str());
			int next = second + 1;
			if ((int)text.size() < next)
				return false;
			value.b = (float)atof(text.substr(next, text.size() - next).c_str());
		}
		return true;
	}
	// 005bea10: "x, y, z" from the float converter (005be040) joined by ", " (00812e50).
	template<>
	std::string StringConverter<G3D::Vector3>::convertToString(const G3D::Vector3& value)
	{
		std::string result = StringConverter<float>::convertToString(value.x);
		result += ", ";
		result += StringConverter<float>::convertToString(value.y);
		result += ", ";
		result += StringConverter<float>::convertToString(value.z);
		return result;
	}

	// 005bebb0: "x,y,z" / "x;y;z" floats (separator set 00838460 ",;"), same split as the Color3 float branch.
	template<>
	bool StringConverter<G3D::Vector3>::convertToValue(const std::string& text, G3D::Vector3& value)
	{
		int first = text.find_first_of(",;", 0, 2);
		if (first < 0)
			return false;
		value.x = (float)atof(text.substr(0, first).c_str());
		int start = first + 1;
		int second = text.find_first_of(",;", start, 2);
		if (second < start)
			return false;
		value.y = (float)atof(text.substr(start, second - start).c_str());
		int next = second + 1;
		if ((int)text.size() < next)
			return false;
		value.z = (float)atof(text.substr(next, text.size() - next).c_str());
		return true;
	}

	// 005becc0: copies BrickColor::name() (005b61b0) into the result string.
	template<>
	std::string StringConverter<BrickColor>::convertToString(const BrickColor& value)
	{
		return value.name();
	}

	// 005becf0: _snprintf into a 64-byte buffer with "%g, %g, %g" (00838464).
	template<>
	std::string StringConverter<G3D::Color3>::convertToString(const G3D::Color3& value)
	{
		char szText[64];
		_snprintf(szText, 64, "%g, %g, %g", value.r, value.g, value.b);
		return szText;
	}
}
