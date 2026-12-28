// Utilities.cpp
// String conversions for bool, integer and double values.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Utilities.h"
#include <boost/lexical_cast.hpp>

namespace RBX
{
	template<>
	std::string StringConverter<bool>::convertToString(const bool& value)
	{
		return value ? "true" : "false";
	}

	// Parses true or false in the common capitalisations.
	template<>
	bool StringConverter<bool>::convertToValue(const std::string& text, bool& value)
	{
		if (text == "true" || text == "True" || text == "TRUE")
		{
			value = true;
			return true;
		}
		if (text == "false" || text == "False" || text == "FALSE")
		{
			value = false;
			return true;
		}
		return false;
	}

	// Formats an int as text.
	template<>
	std::string StringConverter<int>::convertToString(const int& value)
	{
		char buffer[16];
		_snprintf(buffer, 16, "%d", value);
		return buffer;
	}

	// Formats an unsigned int as text.
	template<>
	std::string StringConverter<unsigned int>::convertToString(const unsigned int& value)
	{
		char buffer[16];
		_snprintf(buffer, 16, "%u", value);
		return buffer;
	}

	// Parses an unsigned int, returning false on bad input.
	template<>
	bool StringConverter<unsigned int>::convertToValue(const std::string& text, unsigned int& value)
	{
		unsigned length = text.size();
		if (length)
		{
			try
			{
				value = boost::lexical_cast<unsigned int>(text);
				return true;
			}
			catch (...)
			{
			}
		}
		return false;
	}

	// Formats a double, spelling out infinity and NaN.
	template<>
	std::string StringConverter<double>::convertToString(const double& value)
	{
		char buffer[64];
		if (value == std::numeric_limits<double>::infinity())
			return "INF";
		if (-std::numeric_limits<double>::infinity() == value)
			return "-INF";
		if (!(value < 0.0 || value >= 0.0))
			return "NAN";
		_snprintf(buffer, 64, "%.20g", value);
		return buffer;
	}
}
