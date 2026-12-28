// InsertMode.h
// Declares InsertMode, PromptMode.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once

namespace RBX
{
	enum InsertMode
	{
		INSERT_RAW,
		INSERT_TO_TREE,
		INSERT_TO_3D_VIEW
	};

	// NOTE: may not be intended for this file
	enum PromptMode
	{
		ALLOW_PROMPTS,
		SUPPRESS_PROMPTS
	};
}
