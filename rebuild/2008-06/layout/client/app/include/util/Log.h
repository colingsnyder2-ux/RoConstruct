// =============================================================================
// Log.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/Log.h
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

#pragma once
#include "util/Debug.h"
#include <string>
#include <fstream>

namespace RBX
{
	class Log;

	class ILogProvider
	{
	public:
		virtual Log* provideLog() = 0;
	};

	class Log
	{
	public:
		enum Severity
		{
			Information,
			Warning,
			Error
		};

	public:
		std::string name;
		Severity worstSeverity;
		const std::string logFile;
	private:
		std::ofstream stream;
	public:
		static Severity aggregateWorstSeverity;
	private:
		static ILogProvider* provider;

	public:
		void writeEntry(Severity severity, const char* message);
		void timeStamp(bool);
	public:
		Log(const char* logFile, const char* name);
		virtual ~Log();

	public:
		static std::string formatMem(unsigned bytes);
		static std::string formatTime(double time);
		static void setLogProvider(ILogProvider* provider);
		static Log* current()
		{
			return provider ? provider->provideLog() : NULL;
		}
	private:
		static std::ofstream& currentStream()
		{
			RBXASSERT(provider->provideLog());
			return provider->provideLog()->stream;
		}
	};
}
