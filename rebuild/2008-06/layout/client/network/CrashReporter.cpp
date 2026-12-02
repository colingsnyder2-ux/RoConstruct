// =============================================================================
// CrashReporter.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/CrashReporter.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// 2008-06 native (inactive): CrashReporter::ProcessException 0049e290 plus two free functions the donor-free boot reaches.
// Names and bodies follow the openrbx 2007 analog Network/CrashReporter.cpp (MyDummySetUnhandledExceptionFilter included).
//  - PreventSetUnhandledExceptionFilter 0049e4a0 (CrashReporter unit): the standard "patch SetUnhandledExceptionFilter with a
//    jmp to a dummy" hook: LoadLibrary("kernel32.dll"), GetProcAddress("SetUnhandledExceptionFilter"), then write
//    E9 <rel32 to the dummy> over its entry with WriteProcessMemory(GetCurrentProcess()). The exe's dummy target 005f2310 is a
//    folded `xor eax,eax; ret 4`.
//  - RBX::SetThreadName 00595a80: a flag byte (00949874) guards an empty __try/__except(CONTINUE_EXECUTION) body; the usual
//    RaiseException(0x406D1388) thread-name notification is compiled out in this build.
// INFERRED: the dummy filter and the empty-body SetThreadName shape follow the disassembly; no original source.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "Network/CrashReporter.h"

// raknet30 FileOperations.h (openrbx Network/raknet30/Source): WriteFileWithDirectories 004a9a40, AddSlash 004a9b30.
bool WriteFileWithDirectories(const char* path, char* data, unsigned dataLength);
void AddSlash(char* input);

// openrbx Network/include/network/CrashReporter.h: the binary tests actionToTake (+4) with 8 and 4.
enum
{
	AOC_WRITE_TO_DISK = 4,
	AOC_SILENT_MODE = 8
};

// 0049e290: CrashReporter::ProcessException (openrbx Network/CrashReporter.cpp; called by
// RobloxCrashReporter::ProcessException 00427b00). Frame 0x318 = eInfo + three MAX_PATH buffers.
LONG CrashReporter::ProcessException(_EXCEPTION_POINTERS* ExceptionInfo)
{
	_MINIDUMP_EXCEPTION_INFORMATION eInfo;
	char dumpFilepath[MAX_PATH];
	char appDescriptor[MAX_PATH];
	char dumpFilename[MAX_PATH];

	if (!(controls.actionToTake & AOC_SILENT_MODE)) {
		sprintf(appDescriptor, "%s has crashed.\nGenerate a report?", controls.appName);
		if (MessageBox(NULL, appDescriptor, "Crash Reporter", MB_YESNO) == IDNO) {
			return EXCEPTION_CONTINUE_SEARCH;
		}
	}

	sprintf(appDescriptor, "%s %s", controls.appName, controls.appVersion);

	if (controls.actionToTake & AOC_WRITE_TO_DISK) {
		strcpy(dumpFilepath, controls.pathToMinidump);
		WriteFileWithDirectories(dumpFilepath, NULL, 0);
		AddSlash(dumpFilepath);

		strcpy(dumpFilename, appDescriptor);
		unsigned int length = strlen(appDescriptor);
		for (unsigned int i = 0; i < length; i++) {
			if (dumpFilename[i] == ':') {
				dumpFilename[i] = '.';
			}
		}

		strcat(dumpFilepath, dumpFilename);
		strcat(dumpFilepath, ".dmp");

		HANDLE hFile =
			CreateFile(dumpFilepath, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile == INVALID_HANDLE_VALUE) {
			return EXCEPTION_CONTINUE_SEARCH;
		}

		eInfo.ThreadId = GetCurrentThreadId();
		eInfo.ExceptionPointers = ExceptionInfo;
		eInfo.ClientPointers = FALSE;

		LONG result = EXCEPTION_EXECUTE_HANDLER;
		if (!MiniDumpWriteDump(
				GetCurrentProcess(),
				GetCurrentProcessId(),
				hFile,
				(MINIDUMP_TYPE) controls.minidumpType,
				ExceptionInfo ? &eInfo : NULL,
				NULL,
				NULL
			)) {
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

BOOL PreventSetUnhandledExceptionFilter()
{
    HMODULE kernel = LoadLibraryA("kernel32.dll");
    if (!kernel) return FALSE;
    void* entry = GetProcAddress(kernel, "SetUnhandledExceptionFilter");
    if (!entry) return FALSE;
    unsigned char jump[100];
    DWORD relative = (DWORD)&MyDummySetUnhandledExceptionFilter - ((DWORD)entry + 5);
    jump[0] = 0xE9;
    memcpy(&jump[1], &relative, sizeof(relative));
    SIZE_T written;
    return WriteProcessMemory(GetCurrentProcess(), entry, jump, sizeof(relative) + 1, &written);
}

namespace RBX
{
    bool threadNamingEnabled;   // 00949874
    void SetThreadName(DWORD, const char*)
    {
        if (threadNamingEnabled) {
            __try {
            } __except (EXCEPTION_CONTINUE_EXECUTION) {
            }
        }
    }
}

#include <G3D/GImage.h>
#include "util/ImageContent.h"

namespace RBX {
const Name& getMimeType(const char* filename)
{
    switch (G3D::GImage::resolveFormat(filename)) {
    case G3D::GImage::JPEG: return Name::declare("image/jpeg", -1);
    case G3D::GImage::BMP: return Name::declare("image/bmp", -1);
    case G3D::GImage::ICO: return Name::declare("image/vnd.microsoft.icon", -1);
    case G3D::GImage::PNG: return Name::declare("image/png", -1);
    default: return Name::getNullName();
    }
}
}
