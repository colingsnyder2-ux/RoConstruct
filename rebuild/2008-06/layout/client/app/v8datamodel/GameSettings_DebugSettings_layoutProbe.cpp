// =============================================================================
// GameSettings_DebugSettings_layoutProbe.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/GameSettings_DebugSettings_layoutProbe.cpp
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

#include <stddef.h>
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/DebugSettings.h"

struct NativeSettingsItemsLayout
{
	typedef char GameChatHistory[offsetof(RBX::GameSettings, chatHistory) == 0x130 ? 1 : -1];
	typedef char GameChatScrollLength[offsetof(RBX::GameSettings, chatScrollLength) == 0x134 ? 1 : -1];
	typedef char GameSoundEnabled[offsetof(RBX::GameSettings, soundEnabled) == 0x138 ? 1 : -1];
	typedef char GameSoftwareSound[offsetof(RBX::GameSettings, softwareSound) == 0x139 ? 1 : -1];
	typedef char GameFunnyPhysics[offsetof(RBX::GameSettings, funnyPhysics) == 0x13a ? 1 : -1];
	typedef char DebugStackTracing[offsetof(RBX::DebugSettings, stackTracingEnabled) == 0x130 ? 1 : -1];
	typedef char DebugIoEnabled[offsetof(RBX::DebugSettings, ioEnabled) == 0x131 ? 1 : -1];
	typedef char DebugValidatingDebug[offsetof(RBX::DebugSettings, validatingDebug) == 0x132 ? 1 : -1];
	typedef char DebugSoundWarnings[offsetof(RBX::DebugSettings, soundWarnings) == 0x133 ? 1 : -1];
	typedef char DebugErrorReporting[offsetof(RBX::DebugSettings, errorReporting) == 0x134 ? 1 : -1];
};

size_t nativeGameSettingsSize() { return sizeof(RBX::GameSettings); }
size_t nativeDebugSettingsSize() { return sizeof(RBX::DebugSettings); }

template boost::shared_ptr<RBX::DebugSettings> RBX::Creatable<RBX::Instance>::create<RBX::DebugSettings>();
