// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/uievent-native
#include "util/DxUserInput.h"

namespace RBX
{
	// 004672a0 (registry placeholder func_004672a0): eventType +0, userInput +4, mouse position and delta zero
	// (four 16-bit stores), windowSize +0x10; ret 0xc. Union members in the initialiser list, as the 2007 openrbx
	// util/UIEvent.h position/size constructor writes them.
	UIEvent::UIEvent(UserInputBase* userInput, EventType eventType, G3D::Vector2int16 windowSize)
		: eventType(eventType),
		  userInput(userInput),
		  mousePosition(0, 0),
		  mouseDelta(0, 0),
		  windowSize(windowSize)
	{
	}

}
