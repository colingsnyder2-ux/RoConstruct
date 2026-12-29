// StandardOut.cpp
// Message output to the standard log and listeners, including exception reporting.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/standardout.h"
#include "util/Log.h"
#include <G3D/format.h>

namespace RBX
{
	void StandardOut::print(MessageType type, const std::exception& exp)
	{
		print(type, exp.what());
	}

	// Runs a function and logs any standard exception, optionally rethrowing it.
	void StandardOut::print_exception(const boost::function0<void>& f, MessageType type, bool rethrow)
	{
		try
		{
			f();
		}
		catch (std::exception& ex)
		{
			singleton()->print(type, ex);

			if (rethrow)
				throw;
		}
	}

	boost::shared_ptr<StandardOut> StandardOut::singleton()
	{
		static boost::shared_ptr<StandardOut> standardOut(new StandardOut());
		return standardOut;
	}

	StandardOut::StandardOut() {}

	// Formats a message and writes it to the log at the matching severity.
	void StandardOut::print(MessageType type, const char* format, ...)
	{
		va_list argsList;
		va_start(argsList, format);
		std::string message = G3D::vformat(format, argsList);
		va_end(argsList);

		if (Log::current())
		{
			if (type == MESSAGE_ERROR)
				Log::current()->writeEntry(Log::Error, message.c_str());
			else if (type == MESSAGE_WARNING)
				Log::current()->writeEntry(Log::Warning, message.c_str());
			else if (type == MESSAGE_INFO)
				Log::current()->writeEntry(Log::Information, message.c_str());
		}

		if (Notifier<StandardOut, StandardOutMessage>::hasListeners())
		{
			boost::mutex::scoped_lock lock(sync);
			if (Notifier<StandardOut, StandardOutMessage>::hasListeners())
				Notifier<StandardOut, StandardOutMessage>::raise(StandardOutMessage(type, message.c_str()));
		}
	}
}

#include "script/LuaEnumBridge.h"

namespace RBX
{
	void Debugable::dump(std::ostream& stream)
	{
		const std::type_info& type = typeid(*this);
		stream << type.name();
	}

	Debugable::AssertAction Debugable::assertAction = Debugable::IgnoreAssert; // 0094627c (.data, initial 1)
	bool Debugable::validatingDebug = false;                                   // 00974ac0 (.bss)
	Log::Severity Log::aggregateWorstSeverity = Log::Information; // INFERRED: address unknown, zero-initialised
}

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
