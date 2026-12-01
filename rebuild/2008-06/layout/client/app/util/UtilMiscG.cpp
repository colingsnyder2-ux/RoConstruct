// 005e3dd0: explicit instantiation of the class the body at 005e3dd0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "util/Object.h"
#include "v8datamodel/JointInstance.h"

template class RBX::FactoryProduct<class RBX::Motor,class RBX::JointInstance,RBX::sMotor>;
namespace RBX { template RBX::FactoryProduct<class RBX::Motor,class RBX::JointInstance,RBX::sMotor>::FactoryProduct(Joint*); }

// INFERRED: sub_004b26a0 (placeholder name for 004b26a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004b26a0()
{
	return Creatable<Instance>::create<Weld>();
}

}

// INFERRED: sub_004b32d0 (placeholder name for 004b32d0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8tree/Instance.h"
#include "V8DataModel/JointInstance.h"

namespace RBX {

boost::shared_ptr<RBX::Object> __stdcall sub_004b32d0()
{
    return RBX::Creatable<RBX::Instance>::create<RBX::Motor>();
}

}

// 005e3b30: explicit instantiation of the class the body at 005e3b30 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>;
namespace RBX { template RBX::FactoryProduct<class RBX::Snap,class RBX::JointInstance,RBX::sSnap>::FactoryProduct(Joint*); }

// 005e3ba0: explicit instantiation of the class the body at 005e3ba0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::Weld,class RBX::JointInstance,RBX::sWeld>;
namespace RBX { template RBX::FactoryProduct<class RBX::Weld,class RBX::JointInstance,RBX::sWeld>::FactoryProduct(Joint*); }

// 005e3c10: explicit instantiation of the class the body at 005e3c10 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::Glue,class RBX::JointInstance,RBX::sGlue>;
namespace RBX { template RBX::FactoryProduct<class RBX::Glue,class RBX::JointInstance,RBX::sGlue>::FactoryProduct(Joint*); }

// 005e3c80: explicit instantiation of the class the body at 005e3c80 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::Rotate,class RBX::JointInstance,RBX::sRotate>;
namespace RBX { template RBX::FactoryProduct<class RBX::Rotate,class RBX::JointInstance,RBX::sRotate>::FactoryProduct(Joint*); }

// 005e3cf0: explicit instantiation of the class the body at 005e3cf0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::RotateP,class RBX::JointInstance,RBX::sRotateP>;
namespace RBX { template RBX::FactoryProduct<class RBX::RotateP,class RBX::JointInstance,RBX::sRotateP>::FactoryProduct(Joint*); }

// 005e3d60: explicit instantiation of the class the body at 005e3d60 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FactoryProduct<class RBX::RotateV,class RBX::JointInstance,RBX::sRotateV>;
namespace RBX { template RBX::FactoryProduct<class RBX::RotateV,class RBX::JointInstance,RBX::sRotateV>::FactoryProduct(Joint*); }

// 2008-06 native RBX::Log (inactive), declared in native-headers/leaves2008/Log2008.h. Original unit 005a6bb0..005a6fa2
// (setLogProvider, formatMem, formatTime, the file-local timeStamp, Log(), ~Log(), writeEntry) and the scalar
// deleting destructor 005a6fb0. Verified by tests/record_native_leaves2008.py.
#define _CRT_SECURE_NO_DEPRECATE
#include "leaves2008/Log2008.h"
#include <windows.h>

// 005a6d10 (file-local; /O2 passes the stream in esi): the timestamp format strings 00834198 / 00834180.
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

	sprintf(buffer, "%02u:%02u:%02u.%03u ", systemTime.wHour, systemTime.wMinute, systemTime.wSecond, systemTime.wMilliseconds);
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

	std::string Log::formatMem(unsigned bytes)
	{
		char buffer[64];
		if (bytes < 1000)
			sprintf(buffer, "%dB", bytes);
		else if (bytes < 1000*1000)
			sprintf(buffer, "%dKB", bytes / 1000);
		else if (bytes < 1000*1000*1000)
			sprintf(buffer, "%dMB", bytes / (1000*1000));
		else
			sprintf(buffer, "%dGB", bytes / (1000*1000*1000));

		return buffer;
	}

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
	static const char* warning     = " Warning: ";
	static const char* error       = " Error:   ";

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
