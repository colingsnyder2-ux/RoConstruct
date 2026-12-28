// UIEvent.h
// An input event: mouse, keyboard or focus.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/UserInputBase.h"
#include <SDL.h>
#include <G3D/Vector2int16.h>

namespace RBX
{
	class UIEvent
	{
	public:
		enum EventType
		{
			NO_EVENT,
			MOUSE_RIGHT_BUTTON_DOWN,
			MOUSE_RIGHT_BUTTON_UP,
			MOUSE_LEFT_BUTTON_DOWN,
			MOUSE_LEFT_BUTTON_UP,
			MOUSE_MOVE,
			MOUSE_DELTA,
			MOUSE_IDLE,
			MOUSE_WHEEL_FORWARD,
			MOUSE_WHEEL_BACKWARD,
			KEY_DOWN,
			KEY_UP,
			// INFERRED names: DxUserInput 00468b90 posts 0xc for WM_KILLFOCUS and 0xd for WM_SETFOCUS
			FOCUS_LOST,
			FOCUS_GAINED
		};

		EventType eventType;
		UserInputBase* userInput;
		union
		{
			struct
			{
				G3D::Vector2int16 mousePosition;
				G3D::Vector2int16 mouseDelta;
			};
			struct
			{
				SDLKey key;
				SDLMod mod;
			};
		};
		G3D::Vector2int16 windowSize;

		// 004672a0 (out of line): position and delta zero, windowSize = argument
		UIEvent(UserInputBase* userInput, EventType eventType, G3D::Vector2int16 windowSize);

		// inlined by DxUserInput 004684a0: all three vectors given
		UIEvent(UserInputBase* userInput, EventType eventType, const G3D::Vector2int16& mousePosition,
				const G3D::Vector2int16& mouseDelta, const G3D::Vector2int16& windowSize)
			: eventType(eventType),
			  userInput(userInput),
			  mousePosition(mousePosition),
			  mouseDelta(mouseDelta),
			  windowSize(windowSize)
		{
		}

		// inlined by DxUserInput 004681b0: key events carry a zero windowSize
		UIEvent()
			: userInput(NULL),
			  eventType(NO_EVENT)
		{
		}
		UIEvent(UserInputBase* userInput, EventType eventType, SDLKey key, SDLMod mod)
			: eventType(eventType),
			  userInput(userInput),
			  key(key),
			  mod(mod),
			  windowSize(0, 0)
		{
		}
	};
}
