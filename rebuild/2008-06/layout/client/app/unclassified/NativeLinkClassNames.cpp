// =============================================================================
// NativeLinkClassNames.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/NativeLinkClassNames.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// INFERRED: no exe symbol (the originals are string literals), so no byte proof; identifier == class name is the
namespace RBX
{
	extern const char* const sContentProvider = "ContentProvider";
	extern const char* const sChangeHistoryService = "ChangeHistoryService";
	namespace Network { extern const char* const sPlayer = "Player"; }
	namespace Metadata { extern const char* const sReflection = "Reflection"; }
	namespace Reflection
	{
		namespace Metadata
		{
			extern const char* const sClass = "Class";
			extern const char* const sClasses = "Classes";
			extern const char* const sEvents = "Events";
			extern const char* const sFunctions = "Functions";
			extern const char* const sMember = "Member";
			extern const char* const sProperties = "Properties";
		}
	}
}
extern const char* const sAuthoringSettings = "AuthoringSettings";
