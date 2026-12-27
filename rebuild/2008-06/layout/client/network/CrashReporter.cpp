// CrashReporter.cpp
// Crash reporter: handles unhandled exceptions and writes crash dumps.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
//  - PreventSetUnhandledExceptionFilter 0049e4a0 (CrashReporter unit): the standard "patch SetUnhandledExceptionFilter with a
//    jmp to a dummy" hook: LoadLibrary("kernel32.dll"), GetProcAddress("SetUnhandledExceptionFilter"), then write
//    E9 <rel32 to the dummy> over its entry with WriteProcessMemory(GetCurrentProcess()). The exe's dummy target 005f2310 is a
//    folded `xor eax,eax; ret 4`.
// INFERRED: the dummy filter follows the disassembly; no original source.
#include "Network/CrashReporter.h"

bool WriteFileWithDirectories(const char* path, char* data, unsigned dataLength);
void AddSlash(char* input);

enum
{
	AOC_WRITE_TO_DISK = 4,
	AOC_SILENT_MODE = 8
};

// RobloxCrashReporter::ProcessException 00427b00). Frame 0x318 = eInfo + three MAX_PATH buffers.
LONG CrashReporter::ProcessException(_EXCEPTION_POINTERS* ExceptionInfo)
{
	_MINIDUMP_EXCEPTION_INFORMATION eInfo;
	char dumpFilepath[MAX_PATH];
	char appDescriptor[MAX_PATH];
	char dumpFilename[MAX_PATH];

	if (!(controls.actionToTake & AOC_SILENT_MODE))
	{
		sprintf(appDescriptor, "%s has crashed.\nGenerate a report?", controls.appName);
		if (MessageBox(NULL, appDescriptor, "Crash Reporter", MB_YESNO) == IDNO)
		{
			return EXCEPTION_CONTINUE_SEARCH;
		}
	}

	sprintf(appDescriptor, "%s %s", controls.appName, controls.appVersion);

	if (controls.actionToTake & AOC_WRITE_TO_DISK)
	{
		strcpy(dumpFilepath, controls.pathToMinidump);
		WriteFileWithDirectories(dumpFilepath, NULL, 0);
		AddSlash(dumpFilepath);

		strcpy(dumpFilename, appDescriptor);
		unsigned int length = strlen(appDescriptor);
		for (unsigned int i = 0; i < length; i++)
		{
			if (dumpFilename[i] == ':')
			{
				dumpFilename[i] = '.';
			}
		}

		strcat(dumpFilepath, dumpFilename);
		strcat(dumpFilepath, ".dmp");

		HANDLE hFile =
		    CreateFile(dumpFilepath, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			return EXCEPTION_CONTINUE_SEARCH;
		}

		eInfo.ThreadId = GetCurrentThreadId();
		eInfo.ExceptionPointers = ExceptionInfo;
		eInfo.ClientPointers = FALSE;

		LONG result = EXCEPTION_EXECUTE_HANDLER;
		if (!MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), hFile, (MINIDUMP_TYPE)controls.minidumpType,
		        ExceptionInfo ? &eInfo : NULL, NULL, NULL))
		{
			result = EXCEPTION_CONTINUE_SEARCH;
		}

		CloseHandle(hFile);
		return result;
	}

	return EXCEPTION_EXECUTE_HANDLER;
}

LPTOP_LEVEL_EXCEPTION_FILTER WINAPI MyDummySetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER)
{
	return NULL;
}

// Patches SetUnhandledExceptionFilter so later callers cannot replace the crash handler.
BOOL PreventSetUnhandledExceptionFilter()
{
	HMODULE kernel = LoadLibraryA("kernel32.dll");
	if (!kernel)
		return FALSE;
	void* entry = GetProcAddress(kernel, "SetUnhandledExceptionFilter");
	if (!entry)
		return FALSE;
	unsigned char jump[100];
	DWORD relative = (DWORD)&MyDummySetUnhandledExceptionFilter - ((DWORD)entry + 5);
	jump[0] = 0xE9;
	memcpy(&jump[1], &relative, sizeof(relative));
	SIZE_T written;
	return WriteProcessMemory(GetCurrentProcess(), entry, jump, sizeof(relative) + 1, &written);
}

LONG WINAPI CrashExceptionFilter(_EXCEPTION_POINTERS* ExceptionInfo)
{
	return CrashReporter::singleton->ProcessException(ExceptionInfo);
}

#pragma auto_inline(off)

void CrashReporter::Start()
{
	SetUnhandledExceptionFilter(CrashExceptionFilter);
	PreventSetUnhandledExceptionFilter();
}

#pragma auto_inline(on)

CrashReporter* CrashReporter::singleton = 0;
