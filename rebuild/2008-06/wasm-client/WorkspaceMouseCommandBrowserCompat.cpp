#include <vector>
#include "v8datamodel/Workspace.h"
#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Selection.h"
#include "tool/DecalTool.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Stats.h"
#include "Network/Players.h"
#include "script/ScriptContext.h"
#include "RbxGraphics/Adorn.h"
#include "util/ILocation.h"
#include "util/MovementKeys.h"
#include <G3D/AABox.h>
#include "tool/NullTool.h"
#include "tool/ToolsArrow.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/PartInstance.h"
#include "script/Script.h"
#include "v8datamodel/Flag.h"
#include "humanoid/Humanoid.h"
#include "v8world/World.h"
#include "v8xml/SerializerV2.h"
#include "v8xml/XmlSerializer.h"
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include "util/Profiling.h"

namespace RBX
{
	MouseCommand* newNullTool(Workspace* workspace);

	// BROWSER: a tool's script can drop or swap the tool while the tool's own mouse command handles the click. setMouseCommand then deleted the
	// command which was still running, and process() put the returned pointer (the deleted command itself) back as the current one: every
	// later key, mouse and heartbeat event used freed memory. A replaced command now stays alive until the event ends.
	static int commandCalls = 0;
	static std::vector<MouseCommand*> retiredCommands;

	struct CommandCall
	{
		CommandCall() { ++commandCalls; }
		~CommandCall()
		{
			if (--commandCalls)
				return;
			std::vector<MouseCommand*> dead;
			dead.swap(retiredCommands);
			for (size_t i = 0; i < dead.size(); ++i)
				delete dead[i];
		}
	};

	static void retireCommand(MouseCommand* command)
	{
		if (commandCalls && command)
			retiredCommands.push_back(command);
		else
			delete command;
	}

	// what the handler returned, or the command that replaced it meanwhile
	static MouseCommand* nextCommand(MouseCommand* returned, MouseCommand* before, MouseCommand* now)
	{
		return returned == before ? now : returned;
	}

	void Workspace::setMouseCommand(MouseCommand* newMouseCommand)
	{
		if (!newMouseCommand)
		{
			if (!stickyCommand.get() || (newMouseCommand = stickyCommand->isSticky(), !newMouseCommand))
			{
				if (!Network::Players::findLocalPlayer(this))
					newMouseCommand = new ArrowTool(this);
				else
					newMouseCommand = newNullTool(this);
			}
		}

		if (newMouseCommand != currentCommand.get())
		{
			MouseCommand* old = currentCommand.release();
			currentCommand.reset(newMouseCommand);
			retireCommand(old);

			MouseCommand* sticky = newMouseCommand->isSticky();
			if (sticky)
			{
				MouseCommand* oldSticky = stickyCommand.release();
				stickyCommand.reset(sticky);
				retireCommand(oldSticky);
			}

			Notifier<Workspace, ToolChanged>::raise(ToolChanged());
		}
	}

	void Workspace::setDefaultMouseCommand()
	{
		retireCommand(stickyCommand.release());
		setMouseCommand(NULL);
	}

	void Workspace::setNullMouseCommand()
	{
		retireCommand(stickyCommand.release());
		MouseCommand* old = currentCommand.release();
		currentCommand.reset(newNullTool(this));
		retireCommand(old);
	}

	GuiResponse Workspace::process(const GuiEvent& event)
	{
		// Range test (cmp 1 / cmp 7), not the donor's seven-way UIEvent::isMouseEvent() chain.
		if (event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN && event.eventType <= UIEvent::MOUSE_IDLE)
		{
			idleMouseEvent = event;
			idleMouseEvent.eventType = UIEvent::MOUSE_IDLE;
		}

		CommandCall call;
		MouseCommand* before = currentCommand.get();
		switch (event.eventType)
		{
		// Event types 12 and 13 are past the donor UIEvent enum (KEY_UP = 11); the 2008 enumerator names are not
		// recovered (header proposal for util/UIEvent.h). Both raise DrawChanged and leave mouselook.
		case 12:
		case 13:
			raiseDrawChanged();
		case UIEvent::MOUSE_RIGHT_BUTTON_UP:
			{
				UserInputBase* userInput = event.userInput;
				inMouselookMode = false;
				userInput->setWrapMode(UserInputBase::WRAP_AUTO);
			}
			break;
		case UIEvent::KEY_DOWN:
			before->onPeekKeyDown(event);
			before = currentCommand.get();
			if (!currentCommand->captured())
				return GuiResponse::notUsed();
			{
				MouseCommand* next = before->onKeyDown(event);
				setMouseCommand(nextCommand(next, before, currentCommand.get()));
			}
			break;
		case UIEvent::MOUSE_RIGHT_BUTTON_DOWN:
			{
				UserInputBase* userInput = event.userInput;
				inMouselookMode = true;
				userInput->setWrapMode(UserInputBase::WRAP_CENTER);
			}
			break;
		case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
			if (!currentCommand->captured())
				{
				MouseCommand* next = before->onMouseDown(event);
				setMouseCommand(nextCommand(next, before, currentCommand.get()));
			}
			break;
		case UIEvent::MOUSE_MOVE:
			if (currentCommand->captured())
				currentCommand->onMouseMove(event);
			else
				currentCommand->onMouseHover(event);
			break;
		case UIEvent::MOUSE_DELTA:
			if (currentCommand->captured())
				currentCommand->onMouseDelta(event);
			break;
		case UIEvent::MOUSE_LEFT_BUTTON_UP:
			{
				MouseCommand* next = before->onMouseUp(event);
				setMouseCommand(nextCommand(next, before, currentCommand.get()));
			}
			break;
		default:
			return GuiResponse::notUsed();
		}

		return GuiResponse::used(currentCommand->captured() ? this : NULL);
	}

	void Workspace::onEvent(const RunService*, Heartbeat)
	{
		onMovingHeartbeat();

		if (idleMouseEvent.eventType == UIEvent::MOUSE_IDLE)
		{
			CommandCall call;
			currentCommand->onMouseIdle(idleMouseEvent);
		}

		if (!Network::Players::findLocalCharacter(this))
		{
			if (ControllerService* controllerService = ServiceProvider::find<ControllerService>(this))
			{
				if (UserInputBase* userInput = controllerService->getHardwareDevice())
				{
					MovementKeys keys;
					userInput->getMovementKeys(keys);
					if (keys.any())
						getCamera()->moveWithKeys(keys, movementKeyRepeatCount++);
					else
						movementKeyRepeatCount = 0;
				}
			}
		}
	}
}
