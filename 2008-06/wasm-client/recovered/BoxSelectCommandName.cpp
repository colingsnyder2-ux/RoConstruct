// native-flags: /I{headers}/selection-iterators /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 BoxSelectCommand name (companion of native-classes/AppUnit614BoxSelect.cpp, which defines the command's
// methods but not its name). sBoxSelectCommand 0095a9b8 "BoxSelect" (tool/ToolsArrow.h extern). getName: vtable
// 00843b6c slot 0 00616d80 = call_once(callDoDeclare<s>) then jmp doDeclare<s> (ICF-folded), i.e.
// Name::declare<sBoxSelectCommand>().
#include <iterator>
namespace std { typedef iterator<output_iterator_tag, void, void, void, void> _Outit; }   // MSVC base used by selection-iterators/Selection.h
#include "tool/ToolsArrow.h"

namespace RBX
{
	char sBoxSelectCommand[] = "BoxSelect";

	template<> const Name& Named<MouseCommand, sBoxSelectCommand>::getName() const
	{
		return Name::declare<sBoxSelectCommand>();
	}
}
