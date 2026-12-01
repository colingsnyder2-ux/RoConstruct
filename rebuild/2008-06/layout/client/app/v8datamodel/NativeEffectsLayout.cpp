// =============================================================================
// Exact_NativeEffectsLayout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Exact_NativeEffectsLayout.cpp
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
#include "v8datamodel/Message.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/Sparkles.h"

struct NativeEffectsMessageProbe : RBX::Message
{
	static size_t textOffset() { return offsetof(NativeEffectsMessageProbe, text); }
};

size_t nativeMessageSize() { return sizeof(RBX::Message); }
size_t nativeHintSize() { return sizeof(RBX::Hint); }
size_t nativeSkySize() { return sizeof(RBX::Sky); }
size_t nativeSparklesSize() { return sizeof(RBX::Sparkles); }
size_t nativeEffectSize() { return sizeof(RBX::Effect); }
size_t nativeMessageRenderable() { return (size_t)static_cast<RBX::IRenderable*>((RBX::Message*)0x1000) - 0x1000; }
size_t nativeMessageText() { return NativeEffectsMessageProbe::textOffset(); }
size_t nativeSkyUp() { return offsetof(RBX::Sky, skyUp); }
size_t nativeSkyLf() { return offsetof(RBX::Sky, skyLf); }
size_t nativeSkyRt() { return offsetof(RBX::Sky, skyRt); }
size_t nativeSkyBk() { return offsetof(RBX::Sky, skyBk); }
size_t nativeSkyFt() { return offsetof(RBX::Sky, skyFt); }
size_t nativeSkyDn() { return offsetof(RBX::Sky, skyDn); }
size_t nativeSkyCelestial() { return offsetof(RBX::Sky, drawCelestialBodies); }
size_t nativeSkyStars() { return offsetof(RBX::Sky, numStars); }
size_t nativeSparklesRenderable() { return (size_t)static_cast<RBX::IRenderable*>((RBX::Sparkles*)0x1000) - 0x1000; }
size_t nativeSparklesEffect() { return (size_t)static_cast<RBX::Effect*>((RBX::Sparkles*)0x1000) - 0x1000; }
