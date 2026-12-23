// =============================================================================
// SecurityContext.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/security/SecurityContext.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "security/SecurityContext.h"

namespace RBX
{
	namespace Security
	{
		static const Permissions kPermission1 = static_cast<Permissions>(1);
		static const Permissions kPermission3 = static_cast<Permissions>(3);

		bool Context::isInRole(Identities identity, Permissions permission)
		{
			switch (identity)
			{
			case Anonymous:
			case GameScript:
				return permission == None;
			case LocalGUI:
			case CmdLine:
				return permission == None || permission == kPermission1;
			case Replicator:
				return permission == None || permission == kPermission3;
			case TrustedCOM:
			case TrustedWebService:
				return true;
			default:
				return false;
			}
		}
	}
}
