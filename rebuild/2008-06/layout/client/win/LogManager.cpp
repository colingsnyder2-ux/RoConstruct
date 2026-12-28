// LogManager.cpp
// Per-thread logs, crash reporter, assert handling and log file cleanup.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// mfc-noinline-pcxstr: 00427ab4 calls CSimpleStringT::operator PCXSTR out of line (mfc90 #910).
#include "AppLeaves2008/RobloxCrashReporter2008.h"
#include "VersionInfo.h"
#include "CRobloxApp.h"
#include "util/FileSystem.h"
#include "util/standardout.h"
#include <direct.h>
#include <afxdisp.h>
#include <atlcom.h>
#include <G3D/Log.h>
#include "util/Guid.h"
#include <G3D/debugAssert.h>
#include <boost/thread/tss.hpp>
#include "LogReports.h"

bool silentCrashReport;

// Set by MainLogManager construction and cleared during its destruction.
MainLogManager* mainLogManager = 0;

CString __stdcall logDirectory()
{
	std::string directory = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
	return directory.c_str();
}

inline CrashReporter::CrashReporter()
{
	singleton = this;
}

// Configures crash dump settings, including the dump path, app name and version.
RobloxCrashReporter::RobloxCrashReporter(const char* pathToMinidump, const char* appName, MINIDUMP_TYPE minidumpType)
{
	controls.minidumpType = minidumpType;
	controls.actionToTake = 0xc;
	strcpy(controls.pathToMinidump, pathToMinidump);
	strcpy(controls.appName, appName);
	CVersionInfo info;
	info.Load(ATL::_AtlBaseModule.GetModuleInstance());
	CString version = info.GetFileVersionAsString();
	strcpy(controls.appVersion, version);
}

// Writes the crash dump, then shows one apology message unless running silently.
LONG RobloxCrashReporter::ProcessException(EXCEPTION_POINTERS* ExceptionInfo)
{
	LONG result = CrashReporter::ProcessException(ExceptionInfo);
	static bool messageShown = silentCrashReport;
	if (!messageShown)
	{
		messageShown = true;
		MessageBoxA(
		    NULL, "An unexpected error occurred and ROBLOX needs to quit.  We're sorry!", "ROBLOX Crash", MB_OK);
	}
	return result;
}

std::string MoveRelative(const char* path, std::string directory);

// Closes the thread's log and moves it to the error or archive folder.
LogManager::~LogManager()
{
	if (log)
	{
		std::string path(log->logFile);
		RBX::Log::Severity severity = log->worstSeverity;
		delete log;
		log = 0;
		if (severity == RBX::Log::Error)
			MoveRelative(path.c_str(), "error\\");
		else
			MoveRelative(path.c_str(), "archive\\");
	}
}

extern bool loggingEnabled;

// Returns the log, creating it on first use if logging is enabled.
RBX::Log* LogManager::getLog()
{
	if (!loggingEnabled)
		return 0;
	if (!log)
		log = new RBX::Log(getLogPath().c_str(), name.c_str());
	return log;
}

// Writes a status message to standard out at the matching severity.
void __cdecl reportWorkspaceStatus(unsigned short status, const char* message)
{
	switch (status)
	{
		case 0:
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
			break;
		case 1:
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
			break;
		case 4:
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
			break;
		case 8:
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
			break;
		case 16:
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
			break;
	}
}

// Logs an exception and reports it as a COM error.
HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const std::exception& e)
{
	const char* message = e.what();
	reportWorkspaceStatus(1, message);
	return ATL::AtlReportError(context, message, 0, NULL, IID_NULL, 0);
}

MainLogManager* LogManager::getMainLogManger()
{
	return mainLogManager;
}

ATL::CPath LogManager::GetLogPath() const
{
	std::string result = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
	return result.c_str();
}

// True if any crash dump files are waiting in the log folder.
bool MainLogManager::hasCrashLogs() const
{
	ATL::CPath path = GetLogPath();
	path.AddBackslash();

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.dmp", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			{
				return true;
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	return false;
}

// Moves a file into a subfolder next to it, creating the folder.
std::string MoveRelative(const char* fileName, std::string path)
{
	ATL::CPath dir(fileName);
	dir.RemoveFileSpec();
	dir.Append(path.c_str());
	if (!dir.FileExists())
		_mkdir(dir);
	ATL::CPath file(fileName);
	file.StripPath();
	dir.Append(file);
	if (!MoveFile(fileName, dir))
		DeleteFile(fileName);
	return std::string(dir);
}

// Moves crash dumps into the archive and returns their new paths.
std::vector<std::string> MainLogManager::archiveCrashLogs()
{
	std::vector<std::string> result;

	ATL::CPath path = GetLogPath();
	path.AddBackslash();

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.dmp", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			{
				result.push_back(MoveRelative(path + FindFileData.cFileName, "archive\\"));

				std::string wildCard = FindFileData.cFileName;
				wildCard = wildCard.substr(0, 9) + "*.*";

				WIN32_FIND_DATA FindOtherFileData;
				HANDLE hFindOther = FindFirstFile(path + wildCard.c_str(), &FindOtherFileData);
				if (hFindOther != INVALID_HANDLE_VALUE)
				{
					do
					{
						if (!(FindOtherFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
						{
							result.push_back(MoveRelative(path + FindOtherFileData.cFileName, "archive\\"));
						}
					} while (FindNextFile(hFindOther, &FindOtherFileData));
				}
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	return result;
}

// Builds a log file path from the session id and a suffix.
std::string MainLogManager::MakeLogFileName(const char* prefix)
{
	ATL::CPath path = GetLogPath();

	std::string fileName = "log_";
	fileName += logIdentity;

	fileName.erase(12);
	fileName.erase(4, 3);
	fileName += prefix;
	fileName += ".txt";

	path.Append(fileName.c_str());

	return (LPCSTR)path;
}

// Prints an event to standard out with a severity matching its type.
void LogManager::ReportEvent(WORD type, const char* message)
{
	switch (type)
	{
	case EVENTLOG_SUCCESS:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case EVENTLOG_ERROR_TYPE:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
		break;
	case EVENTLOG_INFORMATION_TYPE:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case EVENTLOG_AUDIT_SUCCESS:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case EVENTLOG_AUDIT_FAILURE:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
		break;
	}
}

// Logs a failed assertion and optionally asks the user what to do.
bool MainLogManager::handleDebugAssert(const char* expression, const std::string& message, const char* filename,
    int lineNumber, bool& ignoreAlways, bool useGuiPrompt)
{
	CString eventMessage;
	if (message.length() > 0)
	{
		eventMessage.Format(
		    "Assertion failed: %s\n\nMessage: %s\n\n%s(%d)", expression, message.c_str(), filename, lineNumber);
	}
	else
	{
		eventMessage.Format("Assertion failed: %s\n%s(%d)", expression, filename, lineNumber);
	}
	ReportEvent(EVENTLOG_WARNING_TYPE, eventMessage);

	return false;
}

// Formats a G3D assertion failure into a message and reports it.
bool MainLogManager::handleG3DFailure(const char* expression, const std::string& message, const char* filename,
    int lineNumber, bool& ignoreAlways, bool useGuiPrompt)
{
	CString eventMessage;
	if (message.length() > 0)
	{
		eventMessage.Format(
		    "G3D Error: %s\n\nMessage: %s\n\n%s(%d)", expression, message.c_str(), filename, lineNumber);
	}
	else
	{
		eventMessage.Format("G3D Error: %s\n%s(%d)", expression, filename, lineNumber);
	}
	ReportEvent(EVENTLOG_ERROR_TYPE, eventMessage);

	int* p = NULL;
	*p = p[1];

	return false;
}

const char* currentThreadName();

LogManager::LogManager(const char* label) : log(0), threadId(GetCurrentThreadId()), name(label) {}

ThreadLogManager::ThreadLogManager() : LogManager(currentThreadName()) {}

namespace
{
	boost::thread_specific_ptr<ThreadLogManager>* threadLogs;
	boost::once_flag threadLogsOnce = BOOST_ONCE_INIT;

	void initializeThreadLogs()
	{
		static boost::thread_specific_ptr<ThreadLogManager> storage;
		threadLogs = &storage;
	}
}

// Returns the calling thread's log manager, creating it on first use.
ThreadLogManager* currentThreadLogManager()
{
	boost::call_once(initializeThreadLogs, threadLogsOnce);
	ThreadLogManager* manager = threadLogs->get();
	if (!manager)
	{
		manager = new ThreadLogManager;
		threadLogs->reset(manager);
	}
	return manager;
}

// Formats an HRESULT with file and line and sends it to the status log.
void __cdecl reportWorkspaceHResult(int severity, HRESULT code, const char* file, int line)
{
	COleException error;
	char buffer[1024];
	error.m_sc = code;
	error.COleException::GetErrorMessage(buffer, 1024, 0);
	CStringA message;
	message.Format("HRESULT = %d: %s\n%s(%d)", code, buffer, file, line);
	reportWorkspaceStatus((unsigned short)severity, message);
}

// Returns this session's main log file path.
std::string MainLogManager::getLogPath()
{
	CString directory = logDirectory();
	std::string filename("log_");
	filename += logIdentity;
	filename.erase(12, std::string::npos);
	filename.erase(4, 3);
	filename += ".txt";
	const char* text = filename.c_str();
	char* buffer = directory.GetBuffer(CString::StringLength(text) + directory.GetLength() + 1);
	PathAppendA(buffer, text);
	directory.ReleaseBuffer();
	return std::string(static_cast<const char*>(directory));
}

// Returns the main log or the current thread's own log.
RBX::Log* MainLogManager::provideLog()
{
	if (GetCurrentThreadId() == threadId)
		return LogManager::getLog();
	return currentThreadLogManager()->getLog();
}

// Reports a pure virtual call and then crashes deliberately.
void __cdecl purecallHandler()
{
	CString eventMessage;
	eventMessage.Format("Pure Call Error");
	reportWorkspaceStatus(1, eventMessage);

	int* p = NULL;
	*p = p[1];
}

// Adds the thread name and id to the main log file name.
std::string ThreadLogManager::getLogPath()
{
	std::string result = mainLogManager->getLogPath();
	CString suffix;
	suffix.Format("_%s_%d", name.c_str(), threadId);
	result.insert(result.size() - 4, static_cast<const char*>(suffix));
	return result;
}

void LogManager::ReportException(const std::exception& error)
{
	RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, error.what());
}

extern const CLSID workspaceSiteErrorContext = {
    0xabb1fabf, 0xe42e, 0x45b8, {0x81, 0xb4, 0x39, 0xb1, 0xcf, 0x16, 0x01, 0x42}};

HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const char* message, HRESULT result)
{
	reportWorkspaceStatus(1, message);
	return ATL::AtlReportError(context, message, 0, NULL, IID_NULL, result);
}

// Reports an HRESULT with its message, file and line.
void LogManager::ReportEvent(WORD type, HRESULT hr, const char* file, int line)
{
	COleException exception;
	exception.m_sc = hr;
	char message[1024];
	exception.GetErrorMessage(message, 1024);

	CString text;
	text.Format("HRESULT = %d: %s\n%s(%d)", hr, message, file, line);
	ReportEvent(type, text);
}

HRESULT LogManager::ReportCOMError(const GUID& guid, const char* message, HRESULT hr)
{
	ReportEvent(EVENTLOG_ERROR_TYPE, message);
	return AtlReportError(guid, message, GUID_NULL, hr);
}

HRESULT LogManager::ReportExceptionAsCOMError(const GUID& guid, const std::exception& e)
{
	return ReportCOMError(guid, e.what(), S_OK);
}

bool loggingEnabled = true;

void reportDocumentException(const std::exception& error)
{
	RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, error.what());
}

// Moves the G3D log to the error or archive folder at shutdown.
MainLogManager::~MainLogManager()
{
	if (G3D::Log::common())
	{
		std::string path = G3D::Log::getCommonLogFilename();
		delete G3D::Log::common();
		if (RBX::Log::aggregateWorstSeverity == RBX::Log::Error)
			MoveRelative(path.c_str(), "error\\");
		else
			MoveRelative(path.c_str(), "archive\\");
	}
	::mainLogManager = 0;
}

// Assigns a session id, trims old logs and starts the G3D log.
MainLogManager::MainLogManager(const char* productName) : LogManager(productName)
{
	RBX::Guid::generateGUID(logIdentity);
	CullLogs("\\", 32);
	CullLogs("error\\", 32);
	CullLogs("archive\\", 32);

	std::string path = getLogPath();
	path.erase(path.size() - 4);
	path += "_G3D.txt";
	new G3D::Log(path);

	::mainLogManager = this;
	RBX::Log::setLogProvider(this);
	G3D::setAssertionHook(handleDebugAssert);
	G3D::setFailureHook(handleG3DFailure);
	_set_purecall_handler(purecallHandler);
}

// Starts the crash dump reporter.
void MainLogManager::startCrashReporter()
{
	std::string appName("log_");
	appName += logIdentity;
	appName.erase(12, std::string::npos);
	appName.erase(4, 3);
	crashReporter.reset(new RobloxCrashReporter(GetLogPath(), appName.c_str(), MiniDumpWithDataSegs));
	crashReporter->Start();
}

namespace
{
	struct DateCompare
	{
		ATL::CFileTime fileTime;

		DateCompare(const WIN32_FIND_DATA& data) : fileTime(data.ftCreationTime) {}

		bool operator()(WIN32_FIND_DATA data) const { return fileTime < ATL::CFileTime(data.ftCreationTime); }
	};
}

// Deletes the oldest files in a log folder beyond a maximum count.
void MainLogManager::CullLogs(const char* folder, int maxLogs)
{
	ATL::CPath path = GetLogPath();
	path.Append(folder);
	path.AddBackslash();

	std::list<WIN32_FIND_DATA> files;

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.*", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			{
				files.insert(std::find_if(files.begin(), files.end(), DateCompare(FindFileData)), FindFileData);
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	std::list<WIN32_FIND_DATA>::iterator iter = files.begin();
	for (size_t i = maxLogs; i < files.size(); ++i)
	{
		DeleteFile(path + iter->cFileName);
		++iter;
	}
}
