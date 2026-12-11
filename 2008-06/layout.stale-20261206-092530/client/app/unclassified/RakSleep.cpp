// =============================================================================
// RakSleep2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/RakSleep2008.cpp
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

#if defined(_CONSOLE_1)
#include "Console1Includes.h"
#elif defined(_WIN32)
#include <windows.h> // Sleep
#elif defined(_CONSOLE_2)
#include "Console2Includes.h"
#else
#include <unistd.h> // usleep
#endif

void RakSleep(unsigned int ms)
{
#ifdef _WIN32
	Sleep(ms);
#elif defined(_CONSOLE_2)
	// Use the version of usleep on the console here, this is a macro
	_CONSOLE_2_usleep(ms * 1000);
#else
	usleep(ms * 1000);
#endif
}
