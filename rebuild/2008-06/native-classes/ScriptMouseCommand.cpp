// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::ScriptMouseCommand destructor (inactive), flags copied from Mouse.cpp (same subsystem).
// Statement shape from the 2007 openrbx Client/App/v8datamodel/ScriptMouseCommand.cpp.
#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/Mouse.h"

namespace RBX
{
	// 00642fc0 (registry func_00642fc0): RTTI of the vtables it stores (0084a894 / 0084a87c) is
	// .?AVScriptMouseCommand@RBX@@; its deleting destructor is 006430c0 (vtable slot 0084a8c4). The inline
	// Mouse::setCommand(NULL) is the +0x164 store, SignalSource::disconnect_all_slots 0056bd60 runs on the Mouse's
	// SignalSource base (+0x14), then ~shared_ptr<Mouse> and ~MouseCommand 00615780.
	ScriptMouseCommand::~ScriptMouseCommand()
	{
		mouse->setCommand(NULL);

		mouse->disconnect_all_slots();
	}

	// 00643070 (registry func_00643070; ScriptMouseCommand vtable 0084a894 slot at 0084a8cc, the MouseCommand
	// getCursorId slot beside getCursorName 005a0f80): returns mouse (+0x1c)->getIcon() (Mouse::getIcon 00642f80,
	// called out of line). Statement shape from the 2007 openrbx ScriptMouseCommand.cpp.
	TextureId ScriptMouseCommand::getCursorId() const
	{
		return mouse->getIcon();
	}

	// 00643090 (placeholder func_00643090; ScriptMouseCommand vtable 0084a894 slots 0084a89c onMouseHover and 0084a8a0
	// onMouseIdle, both ICF-folded to this one body): mov ecx,[ecx+0x1c]; jmp Mouse::update 0064e660. Bodies and source
	// order from the rbxgs/openrbx ScriptMouseCommand.cpp (onMouseHover, onMouseIdle, onMouseDown, onMouseUp, onPeekKeyDown).
	void ScriptMouseCommand::onMouseHover(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
	}

	// 00643090 (folded with onMouseHover, vtable slot 0084a8a0).
	void ScriptMouseCommand::onMouseIdle(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
	}

	// 006430a0 (placeholder func_006430a0; vtable 0084a894 slots 0084a898 onMouseDown, 0084a8a8 onMouseUp and 0084a8b4
	// onPeekKeyDown, ICF-folded): Mouse::update 0064e660 on mouse (+0x1c), returns this.
	MouseCommand* ScriptMouseCommand::onMouseDown(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}

	// 006430a0 (folded with onMouseDown, vtable slot 0084a8a8).
	MouseCommand* ScriptMouseCommand::onMouseUp(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}

	// 006430a0 (folded with onMouseDown, vtable slot 0084a8b4).
	MouseCommand* ScriptMouseCommand::onPeekKeyDown(const UIEvent& uiEvent)
	{
		mouse->update(uiEvent);
		return this;
	}
}
