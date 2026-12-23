// =============================================================================
// ToolsPart.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8datamodel/ToolsPart.h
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

#pragma once

#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/BrickColor.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	class PartTool : public MouseCommand
	{
	private:
		boost::shared_ptr<PartInstance> partInstance;

	protected:
		virtual void render3dAdorn(Adorn*);
		virtual void onMouseHover(const UIEvent&);
	public:
		PartTool(Workspace*);
	};

	class FillToolColor : public Notifier<FillToolColor, BrickColor>
	{
	private:
		BrickColor color;

	public:
		FillToolColor();
		BrickColor get() const { return color; }
		void set(const BrickColor&);
	};

	extern char sFillTool[];

	class FillTool : public Named<PartTool, sFillTool>
	{
	public:
		static FillToolColor color;

	protected:
		virtual MouseCommand* onMouseDown(const UIEvent&);
		virtual const std::string getCursorName() const;
	public:
		FillTool(Workspace* workspace) : Named<PartTool, sFillTool>(workspace) {}
		virtual MouseCommand* isSticky() const;
	};

	extern char sDropperTool[];

	class DropperTool : public Named<PartTool, sDropperTool>
	{
	protected:
		virtual MouseCommand* onMouseDown(const UIEvent&);
		virtual const std::string getCursorName() const;
	public:
		DropperTool(Workspace* workspace) : Named<PartTool, sDropperTool>(workspace) {}
	};

	extern char sModelSetPrimaryPartTool[];

	class ModelSetPrimaryPartTool : public Named<PartTool, sModelSetPrimaryPartTool>
	{
	protected:
		virtual MouseCommand* onMouseDown(const UIEvent&);
	public:
		ModelSetPrimaryPartTool(Workspace* workspace) : Named<PartTool, sModelSetPrimaryPartTool>(workspace) {}
	};
};
