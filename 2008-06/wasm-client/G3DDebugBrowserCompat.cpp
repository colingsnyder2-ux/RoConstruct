// Browser-compatible G3D assertion hooks.
//
// The recovered G3D build does not include debugAssert.cpp, which in the native
// client uses Win32 dialogs and the clipboard. Wasm has neither, so the three
// symbols the engine references are defined here as a console reporter plus
// no-op input-grab hooks.
//
// Failing "always" assertions are printed and then ignored (the hook returns
// false) instead of aborting the whole browser client. That keeps a recovered
// code path that trips a harmless debug assert from taking the tab down; the
// message still shows up on the developer console.
#include <cstdio>
#include <string>

#include "G3D/debugAssert.h"

namespace G3D
{
	namespace _internal
	{
		static bool report(
			const char* expression,
			const std::string& message,
			const char* filename,
			int lineNumber,
			bool& ignoreAlways,
			bool useGuiPrompt)
		{
			std::fprintf(stderr, "G3D assertion failed: (%s) %s at %s:%d\n",
				expression, message.c_str(), filename, lineNumber);
			ignoreAlways = false;
			return false;
		}

		AssertionHook _debugHook = report;
		AssertionHook _failureHook = report;

		void _releaseInputGrab_()
		{
		}

		void _restoreInputGrab_()
		{
		}
	}
}
