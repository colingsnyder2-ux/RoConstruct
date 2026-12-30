// Log.cpp
// RBX::Log file logger, property logging, and NormalId conversions.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/ContentProvider.h"

typedef boost::_bi::bind_t<RBX::worker_thread::work_result,
    boost::_mfi::mf0<RBX::worker_thread::work_result, RBX::ContentProvider>,
    boost::_bi::list1<boost::_bi::value<RBX::ContentProvider*> > > ContentProviderBind;
#include "util/Http.h"
#include "v8xml/SerializerV2.h"
#include <boost/iostreams/copy.hpp>
#include "util/LDrawMapRoot.h"
#include <atlpath.h>
#include "util/FileSystem.h"
#include "util/MD5Hasher.h"

#include "util/NormalId.h"

#include "util/Log.h"

// Returns the local time of day in seconds.
double getLocalTimeOfDay()
{
	SYSTEMTIME time;
	GetLocalTime(&time);
	return (time.wHour * 60 + time.wMinute) * 60 + time.wMilliseconds * 0.001f;
}

// INFERRED: name is cdecl and takes ConstProperty by value.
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

// the timestamp format strings.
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
	// Log::provider (setLogProvider 005a6bb0 stores it; the registry labels that address G3D::_internal::_debugHook)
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

	// the 2008 entry writes to its own stream and each severity prints one prefix (no fall-through).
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


using G3D::Matrix3;
using G3D::Vector3;

namespace RBX
{
	// Returns the face on the other side of the same axis.
	NormalId normalIdOpposite(NormalId normalId)
	{
		return (NormalId)((normalId + NORM_X_NEG) % NORM_UNDEFINED);
	}

	// Per-face uvw -> object transforms.
	template <>
	Vector3 uvwToObject<NORM_X>(const Vector3& v)
	{
		return Vector3(v.z, v.y, -v.x);
	}

	template <>
	Vector3 uvwToObject<NORM_Y>(const Vector3& v)
	{
		return Vector3(-v.x, v.z, v.y);
	}

	template <>
	Vector3 uvwToObject<NORM_Z>(const Vector3& v)
	{
		return v;
	}

	template <>
	Vector3 uvwToObject<NORM_X_NEG>(const Vector3& v)
	{
		return Vector3(-v.z, v.y, v.x);
	}

	template <>
	Vector3 uvwToObject<NORM_Y_NEG>(const Vector3& v)
	{
		return Vector3(v.x, -v.z, v.y);
	}

	template <>
	Vector3 uvwToObject<NORM_Z_NEG>(const Vector3& v)
	{
		return Vector3(-v.x, v.y, -v.z);
	}

	// Builds the unit vector pointing along a face normal.
	Vector3 normalIdToVector3Internal(NormalId normalId)
	{
		Vector3 answer;
		answer.x = 0.0f;
		answer.y = 0.0f;
		answer.z = 0.0f;
		int axis = normalId % 3;
		if (normalId < NORM_X_NEG)
			answer[axis] = 1.0f;
		else
			answer[axis] = -1.0f;
		return answer;
	}

	// Maps an axis unit vector back to its face normal id.
	NormalId Vector3ToNormalId(const Vector3& v)
	{
		if (v.x == 1.0f)
			return NORM_X;
		if (v.y == 1.0f)
			return NORM_Y;
		if (v.z == 1.0f)
			return NORM_Z;
		if (v.x == -1.0f)
			return NORM_X_NEG;
		if (v.y == -1.0f)
			return NORM_Y_NEG;
		return v.z == -1.0f ? NORM_Z_NEG : NORM_UNDEFINED;
	}

	NormalId Matrix3ToNormalId(const Matrix3& m)
	{
		return Vector3ToNormalId(m.getColumn(2));
	}

	// Converts face-local UVW coordinates to object space for the given face.
	Vector3 uvwToObject(const Vector3& uvwPt, NormalId faceId)
	{
		switch (faceId)
		{
			case NORM_X:
				return uvwToObject<NORM_X>(uvwPt);
			case NORM_Y:
				return uvwToObject<NORM_Y>(uvwPt);
			case NORM_Z:
				return uvwToObject<NORM_Z>(uvwPt);
			case NORM_X_NEG:
				return uvwToObject<NORM_X_NEG>(uvwPt);
			case NORM_Y_NEG:
				return uvwToObject<NORM_Y_NEG>(uvwPt);
			case NORM_Z_NEG:
				return uvwToObject<NORM_Z_NEG>(uvwPt);
		}
		return Vector3::unitX();
	}

	// Converts object-space coordinates to face-local UVW for the given face.
	Vector3 objectToUvw(const Vector3& objectPt, NormalId faceId)
	{
		switch (faceId)
		{
			case NORM_X:
				return Vector3(-objectPt.z, objectPt.y, objectPt.x);
			case NORM_Y:
				return Vector3(-objectPt.x, objectPt.z, objectPt.y);
			case NORM_Z:
				return objectPt;
			case NORM_X_NEG:
				return Vector3(objectPt.z, objectPt.y, -objectPt.x);
			case NORM_Y_NEG:
				return Vector3(objectPt.x, objectPt.z, -objectPt.y);
			case NORM_Z_NEG:
				return Vector3(-objectPt.x, objectPt.y, -objectPt.z);
		}
		return Vector3::unitX();
	}

	// Returns the cached unit vector for a face normal.
	const Vector3& normalIdToVector3(NormalId normalId)
	{
		switch (normalId)
		{
			case NORM_X:
			{
				static const Vector3 x = normalIdToVector3Internal(NORM_X);
				return x;
			}
			case NORM_Y:
			{
				static const Vector3 y = normalIdToVector3Internal(NORM_Y);
				return y;
			}
			case NORM_Z:
			{
				static const Vector3 z = normalIdToVector3Internal(NORM_Z);
				return z;
			}
			case NORM_X_NEG:
			{
				static const Vector3 xn = normalIdToVector3Internal(NORM_X_NEG);
				return xn;
			}
			case NORM_Y_NEG:
			{
				static const Vector3 yn = normalIdToVector3Internal(NORM_Y_NEG);
				return yn;
			}
			case NORM_Z_NEG:
			{
				static const Vector3 zn = normalIdToVector3Internal(NORM_Z_NEG);
				return zn;
			}
		}
		return Vector3::zero();
	}

	Matrix3 normalIdToMatrix3Internal(NormalId normalId)
	{
		const Vector3 uInObject = uvwToObject(Vector3::unitX(), normalId);
		const Vector3 vInObject = uvwToObject(Vector3::unitY(), normalId);
		const Vector3 wInObject = uvwToObject(Vector3::unitZ(), normalId);
		return Matrix3(uInObject.x, vInObject.x, wInObject.x, uInObject.y, vInObject.y, wInObject.y, uInObject.z,
		    vInObject.z, wInObject.z);
	}

	// Returns the cached rotation matrix for a face normal.
	const Matrix3& normalIdToMatrix3(NormalId normalId)
	{
		switch (normalId)
		{
			case NORM_X:
			{
				static const Matrix3 x = normalIdToMatrix3Internal(NORM_X);
				return x;
			}
			case NORM_Y:
			{
				static const Matrix3 y = normalIdToMatrix3Internal(NORM_Y);
				return y;
			}
			case NORM_Z:
			{
				static const Matrix3 z = normalIdToMatrix3Internal(NORM_Z);
				return z;
			}
			case NORM_X_NEG:
			{
				static const Matrix3 xn = normalIdToMatrix3Internal(NORM_X_NEG);
				return xn;
			}
			case NORM_Y_NEG:
			{
				static const Matrix3 yn = normalIdToMatrix3Internal(NORM_Y_NEG);
				return yn;
			}
			case NORM_Z_NEG:
			{
				static const Matrix3 zn = normalIdToMatrix3Internal(NORM_Z_NEG);
				return zn;
			}
		}
		return Matrix3::identity();
	}

	Vector3 mapToUvw_Legacy(const Vector3& ptInObject, NormalId faceId)
	{
		return uvwToObject(ptInObject, faceId);
	}

	NormalId intToNormalId(int value)
	{
		return static_cast<NormalId>(value);
	}
}
