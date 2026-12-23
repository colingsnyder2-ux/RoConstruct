// =============================================================================
// ScriptMouseCommandBodies.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ScriptMouseCommandBodies.cpp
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

#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/Mouse.h"

namespace RBX
{
	ScriptMouseCommand::~ScriptMouseCommand()
	{
		mouse->setCommand(NULL);

		mouse->disconnect_all_slots();
	}

	TextureId ScriptMouseCommand::getCursorId() const
	{
		return mouse->getIcon();
	}

	void ScriptMouseCommand::onMouseHover(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
	}

	void ScriptMouseCommand::onMouseIdle(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
	}

	MouseCommand* ScriptMouseCommand::onMouseDown(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}

	MouseCommand* ScriptMouseCommand::onMouseUp(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}

	MouseCommand* ScriptMouseCommand::onPeekKeyDown(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}
}
