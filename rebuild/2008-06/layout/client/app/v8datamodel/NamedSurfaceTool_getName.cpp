// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
// Named<...>::getName for classes no native unit instantiated yet (live undefs: DecalTool 005a1810, ToolMouseCommand).
// Same shape as ToolVerbFactories.cpp: a function-local Name declared once from the class-name literal.
#undef _RELEASEASSERT
#include "StandardVerbs.h"
#include "tool/DecalTool.h"
#include "v8datamodel/ToolMouseCommand.h"

namespace RBX
{
	char sDecalTool[] = "DecalTool"; // INFERRED: literal from the RTTI name .?AVDecalTool@RBX@@

	template<> struct NativeToolText<DecalTool>
	{
		static const char* get() { return sDecalTool; }
	};

	// 005a1810
	template<> const Name& Named<SurfaceTool, sDecalTool>::getName() const { return NativeToolName<DecalTool>::get(); }

	// INFERRED: ToolMouseCommand's name is declared through Name::declare<sToolMouseCommand> (Thunk_005fd800 instantiates callDoDeclare for it)
	template<> const Name& Named<ScriptMouseCommand, sToolMouseCommand>::getName() const { return Name::declare<sToolMouseCommand>(); }
}
