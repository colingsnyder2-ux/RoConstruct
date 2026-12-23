// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-import-length /I{headers}/variants/std-noinline-string
// mfc-noinline-pcxstr: 00427ab4 calls CSimpleStringT::operator PCXSTR out of line (mfc90 #910), as in AppLeftovers.cpp.
#include <afxwin.h>
#include <string.h>
#include <atlbase.h>
#include "AppLeaves2008/RobloxCrashReporter2008.h"
#include "VersionInfo.h"
#include "CRobloxApp.h"
#include <exception>
#include "util/FileSystem.h"
#include "util/standardout.h"
#include <direct.h>
#include <shlwapi.h>
#include <windows.h>
#include <afxdisp.h>
#include <atlcom.h>

// 00427a20 inlines the CrashReporter base constructor: its only effect is the store of this to CrashReporter::singleton
// declares CrashReporter() out of line and no native header defines it, so this unit supplies the definition as an
// inline member function (legal for a member declared without inline; it must precede its use). Codegen analog of
// the original inline base constructor, not a claim about its declaration.
inline CrashReporter::CrashReporter()
{
    singleton = this;
}

// 00427a20 (MainLogManager::startCrashReporter 00428180 news 0x7d0 and calls it): minidumpType +0x7cc, vptr 00810320,
// actionToTake = 0xc, pathToMinidump +0x108 and appName +8 copied, appVersion +0x88 from
// CVersionInfo(_AtlBaseModule.m_hInst 0097f2ac).GetFileVersionAsString().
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

LONG RobloxCrashReporter::ProcessException(EXCEPTION_POINTERS* ExceptionInfo)
{
    LONG result = CrashReporter::ProcessException(ExceptionInfo);
    static bool messageShown = silentCrashReport;
    if (!messageShown)
    {
        messageShown = true;
        MessageBoxA(NULL, "An unexpected error occurred and ROBLOX needs to quit.  We're sorry!", "ROBLOX Crash", MB_OK);
    }
    return result;
}

std::string archiveFile(const char* path, std::string directory);

LogManager::~LogManager()
{
    if (log) {
        std::string path(log->logFile);
        RBX::Log::Severity severity = log->worstSeverity;
        delete log;
        log = 0;
        if (severity == RBX::Log::Error)
            archiveFile(path.c_str(), "error\\");
        else
            archiveFile(path.c_str(), "archive\\");
    }
}

extern bool loggingEnabled;

RBX::Log* LogManager::getLog()
{
    if (!loggingEnabled)
        return 0;
    if (!log)
        log = new RBX::Log(getLogPath().c_str(), name.c_str());
    return log;
}

extern void __cdecl reportWorkspaceStatus(unsigned short, const char*);
namespace ATL {
HRESULT __stdcall AtlReportError(REFCLSID, const char*, DWORD, const char*, REFIID, HRESULT);
}

HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const std::exception& e) {
    const char* message = e.what();
    reportWorkspaceStatus(1, message);
    return ATL::AtlReportError(context, message, 0, NULL, IID_NULL, 0);
}

// Recovered log manager methods; pending provider and ABI proof.

extern MainLogManager* mainLogManager;
MainLogManager* LogManager::getMainLogManger() { return mainLogManager; }

ATL::CPath LogManager::GetLogPath() const
{
	std::string result = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
	return result.c_str();
}

bool MainLogManager::hasCrashLogs() const
{
	ATL::CPath path = GetLogPath();
	path.AddBackslash();

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.dmp", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE) {
		do {
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
				return true;
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	return false;
}

inline std::string MoveRelative(const char* fileName, std::string path)
{
	ATL::CPath dir(fileName);
	dir.RemoveFileSpec();
	dir.Append(path.c_str());
	if (!PathFileExists(dir)) {
		_mkdir(dir);
	}
	ATL::CPath file(fileName);
	file.StripPath();
	dir.Append(file);
	MoveFile(fileName, dir);
	return (LPCSTR) dir;
}

std::vector<std::string> MainLogManager::archiveCrashLogs()
{
	std::vector<std::string> result;

	ATL::CPath path = GetLogPath();
	path.AddBackslash();

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.dmp", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE) {
		do {
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
				result.push_back(MoveRelative(path + FindFileData.cFileName, "archive\\"));

				std::string wildCard = FindFileData.cFileName;
				wildCard = wildCard.substr(0, 9) + "*.*";

				WIN32_FIND_DATA FindOtherFileData;
				HANDLE hFindOther = FindFirstFile(path + wildCard.c_str(), &FindOtherFileData);
				if (hFindOther != INVALID_HANDLE_VALUE) {
					do {
						if (!(FindOtherFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
							result.push_back(MoveRelative(path + FindOtherFileData.cFileName, "archive\\"));
						}
					} while (FindNextFile(hFindOther, &FindOtherFileData));
				}
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	return result;
}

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

	return (LPCSTR) path;
}

void LogManager::ReportEvent(WORD type, const char* message)
{
	switch (type) {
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

bool MainLogManager::handleDebugAssert(
	const char* expression,
	const std::string& message,
	const char* filename,
	int lineNumber,
	bool& ignoreAlways,
	bool useGuiPrompt
)
{
	CString eventMessage;
	if (message.length() > 0) {
		eventMessage.Format(
			"Assertion failed: %s\n\nMessage: %s\n\n%s(%d)", expression, message.c_str(), filename, lineNumber
		);
	}
	else {
		eventMessage.Format("Assertion failed: %s\n%s(%d)", expression, filename, lineNumber);
	}
	ReportEvent(EVENTLOG_WARNING_TYPE, eventMessage);

	return false;
}

// FUNCTION: WEBSERVICE 0x100031f0
// FUNCTION: ROBLOX 0x0042b2f0
bool MainLogManager::handleG3DFailure(
	const char* expression,
	const std::string& message,
	const char* filename,
	int lineNumber,
	bool& ignoreAlways,
	bool useGuiPrompt
)
{
	CString eventMessage;
	if (message.length() > 0) {
		eventMessage.Format(
			"G3D Error: %s\n\nMessage: %s\n\n%s(%d)", expression, message.c_str(), filename, lineNumber
		);
	}
	else {
		eventMessage.Format("G3D Error: %s\n%s(%d)", expression, filename, lineNumber);
	}
	ReportEvent(EVENTLOG_ERROR_TYPE, eventMessage);

	int* p = NULL;
	*p = p[1];

	return false;
}

// getLogPath matches; logDirectory remains an inactive draft.

static CString __stdcall logDirectory()
{
    std::string directory = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
    return directory.c_str();
}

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

ThreadLogManager* currentThreadLogManager();

RBX::Log* MainLogManager::provideLog()
{
    if (GetCurrentThreadId() == threadId)
        return LogManager::getLog();
    return currentThreadLogManager()->getLog();
}

// MainLogManager unit (LogManager.cpp) pure-call handler, emitted just before relocateLog 00428310.
// MainLogManagerRecovery.cpp installs it with _set_purecall_handler and declares it with external linkage, and no
// reports through LogManager::ReportEvent; the 2008 client calls reportWorkspaceStatus 00427c20 (push 1 / push msg).

extern void __cdecl reportWorkspaceStatus(unsigned short, const char*);

// 004282a0
void __cdecl purecallHandler()
{
	CString eventMessage;
	eventMessage.Format("Pure Call Error");
	reportWorkspaceStatus(1, eventMessage);

	int* p = NULL;
	*p = p[1];
}

extern MainLogManager* mainLogManager;

std::string ThreadLogManager::getLogPath()
{
    std::string result = mainLogManager->getLogPath();
    CString suffix;
    suffix.Format("_%s_%d", name.c_str(), threadId);
    result.insert(result.size() - 4, static_cast<const char*>(suffix));
    return result;
}

struct StrVecRaw {
    void** proxy;
    int    pad4;   // INFERRED: unused by target
    char   alloc[4];
    char*  first;
    char*  last;
    char*  end;
};

// INFERRED: empty iterator/allocator tag structs passed by value, as in std::_Uninit_copy.
struct Tag {};

extern "C" bool __fastcall fn_00428e50(StrVecRaw* self, int unusedEdx, int count) throw(...);
extern "C" void __fastcall fn_004077d0(StrVecRaw* self) throw(...);
extern "C" char* fn_0048b720(char* first, char* last, char* dest, void* alloc, Tag t1, Tag t2) throw(...);
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

extern "C" StrVecRaw* __fastcall fn_004299c0(StrVecRaw* self, int unusedEdx, StrVecRaw* other)
{
    void** p = (void**)::operator new(4);
    self->proxy = p ? (*p = self, p) : 0;
    try {
        int junk;
        if (fn_00428e50(self, junk, (int)(other->last - other->first) / 28)) {
            char* lastp = other->last;
            if (other->first > lastp)
                _invalid_parameter_noinfo();
            char* firstp = other->first;
            if (firstp > other->last)
                _invalid_parameter_noinfo();
            Tag t;
            self->last = fn_0048b720(firstp, lastp, self->first, self->alloc, t, t);
        }
    } catch (...) {
        fn_004077d0(self);
        throw;
    }
    return self;
}

void LogManager::ReportException(const std::exception& error)
{
    RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, error.what());
}

extern void __cdecl reportWorkspaceStatus(unsigned short, const char*);

namespace ATL {
HRESULT __stdcall AtlReportError(REFCLSID, const char*, DWORD, const char*, REFIID, HRESULT);
}

extern const CLSID workspaceSiteErrorContext = {0xabb1fabf, 0xe42e, 0x45b8, {0x81, 0xb4, 0x39, 0xb1, 0xcf, 0x16, 0x01, 0x42}};

HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const char* message, HRESULT result) {
    reportWorkspaceStatus(1, message);
    return ATL::AtlReportError(context, message, 0, NULL, IID_NULL, result);
}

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
