// Log.cpp
// Log file writing and formatting of times and memory sizes.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/property.h"
#include "leaves2008/Log2008.h"
#include <G3D/format.h>

// Returns the local time of day in seconds.
double getLocalTimeOfDay()
{
	SYSTEMTIME time;
	GetLocalTime(&time);
	return (time.wHour * 60 + time.wMinute) * 60 + time.wMilliseconds * 0.001f;
}

// PARKED: 225 B vs 233 B. Target loads getStringValue(), name c_str(), category and value into registers before pushing the format arguments.
// Rejected: inline args (225), named locals in that order (231), value in a named std::string (227). INFERRED: name is cdecl, ConstProperty by value.
void logProperty(RBX::Reflection::ConstProperty property)
{
	if (property.getDescriptor().hasStringValue())
	{
		RBX::Log::current()->writeEntry(
		    RBX::Log::Information, G3D::format("\t\t%s.%s: %s", property.getDescriptor().category.name.c_str(),
		                               property.getDescriptor().name.name.c_str(), property.getStringValue().c_str())
		                               .c_str());
	}
}

// 005a6d10: the timestamp format strings.
static void timeStamp(std::ofstream& stream, bool includeDate)
{
	char buffer[256];

	SYSTEMTIME systemTime;
	GetLocalTime(&systemTime);

	if (includeDate)
	{
		sprintf(buffer, "%02u.%02u.%u ", systemTime.wDay, systemTime.wMonth, systemTime.wYear);
		stream << buffer;
	}

	sprintf(buffer, "%02u:%02u:%02u.%03u ", systemTime.wHour, systemTime.wMinute, systemTime.wSecond,
	    systemTime.wMilliseconds);
	stream << buffer;

	stream.flush();
}

namespace RBX
{
	// 00976b4c: Log::provider (setLogProvider 005a6bb0 stores it; the registry labels that address G3D::_internal::_debugHook)
	ILogProvider* Log::provider;

	void Log::setLogProvider(ILogProvider* provider)
	{
		Log::provider = provider;
	}

	// Formats a byte count as B, KB, MB or GB.
	std::string Log::formatMem(unsigned bytes)
	{
		char buffer[64];
		if (bytes < 1000)
			sprintf(buffer, "%dB", bytes);
		else if (bytes < 1000 * 1000)
			sprintf(buffer, "%dKB", bytes / 1000);
		else if (bytes < 1000 * 1000 * 1000)
			sprintf(buffer, "%dMB", bytes / (1000 * 1000));
		else
			sprintf(buffer, "%dGB", bytes / (1000 * 1000 * 1000));

		return buffer;
	}

	// Formats a duration in seconds or milliseconds.
	std::string Log::formatTime(double time)
	{
		char buffer[64];
		if (time == 0.0)
			sprintf(buffer, "0s");

		if (time < 0.0)
			sprintf(buffer, "%.3gs", time);
		else if (time >= 0.1)
			sprintf(buffer, "%.3gs", time);
		else
			sprintf(buffer, "%.3gms", time * 1000.0);

		return buffer;
	}

	static const char* information = "          ";
	static const char* warning = " Warning: ";
	static const char* error = " Error:   ";

	// 005a6ef0: the 2008 entry writes to its own stream and each severity prints one prefix (no fall-through).
	void Log::writeEntry(Severity severity, const char* message)
	{
		::timeStamp(stream, false);

		switch (severity)
		{
		case Information:
			stream << information;
			break;
		case Warning:
			stream << warning;
			break;
		case Error:
			stream << error;
			break;
		}

		stream << message;
		stream << '\n';
		stream.flush();
	}

	// Opens the log file and writes a timestamped header with the log's name.
	Log::Log(const char* logFile, const char* name)
	    : name(name),
	      worstSeverity(Information),
	      logFile(logFile),
	      stream(logFile, 2, 64)
	{
		::timeStamp(stream, true);
		stream << "Log \"" << name << "\"\n";
		stream.flush();
	}

	Log::~Log()
	{
		::timeStamp(stream, true);
		stream << "End Log\n";
	}
}
