// UserInputUtil.cpp
// Mouse wrapping at the window edges, and translation of DirectInput key codes to SDL key codes.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: a file of its own, name included: applyMouseDelta compiles correctly only when
// the wrap helpers are defined elsewhere.
#include <algorithm>
#include "util/Rect.h"
#include "util/DxUserInput.h"

// Free cursor mode: accumulates movement and reports no wrap delta.
void wrapMouseFree(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last)
{
	const G3D::Vector2& zero = G3D::Vector2::zero();
	output.x = zero.x;
	output.y = zero.y;
	last.x = input.x + last.x;
	last.y = input.y + last.y;
}

void wrapMouseCenter(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last)
{
	output.x += input.x;
	output.y += input.y;
}

// Converts one mouse axis reading into a 2D delta.
G3D::Vector2 mouseDataToDelta(const DxDeviceObjectData& data)
{
	G3D::Vector2 result(0.0f, 0.0f);
	float value = (float)static_cast<int>(data.dwData);
	if (data.dwOfs == 0) // DIMOFS_X
		result.x = value;
	else
		result.y = value;
	return result;
}

// Translates a DirectInput scan code to an SDL key.
// INFERRED: name from the body
SDLKey dikToSDLKey(int key)
{
	static bool initialized = false;
	static SDLKey table[256];
	if (!initialized)
	{
		for (int i = 0; i < 256; ++i)
			table[i] = (SDLKey)0;
		table[1] = SDLK_ESCAPE;
		table[2] = SDLK_1;
		table[3] = SDLK_2;
		table[4] = SDLK_3;
		table[5] = SDLK_4;
		table[6] = SDLK_5;
		table[7] = SDLK_6;
		table[8] = SDLK_7;
		table[9] = SDLK_8;
		table[10] = SDLK_9;
		table[11] = SDLK_0;
		table[12] = SDLK_MINUS;
		table[13] = SDLK_EQUALS;
		table[14] = SDLK_BACKSPACE;
		table[15] = SDLK_TAB;
		table[16] = SDLK_q;
		table[17] = SDLK_w;
		table[18] = SDLK_e;
		table[19] = SDLK_r;
		table[20] = SDLK_t;
		table[21] = SDLK_y;
		table[22] = SDLK_u;
		table[23] = SDLK_i;
		table[24] = SDLK_o;
		table[25] = SDLK_p;
		table[26] = SDLK_LEFTBRACKET;
		table[27] = SDLK_RIGHTBRACKET;
		table[28] = SDLK_RETURN;
		table[29] = SDLK_LCTRL;
		table[30] = SDLK_a;
		table[31] = SDLK_s;
		table[32] = SDLK_d;
		table[33] = SDLK_f;
		table[34] = SDLK_g;
		table[35] = SDLK_h;
		table[36] = SDLK_j;
		table[37] = SDLK_k;
		table[38] = SDLK_l;
		table[39] = SDLK_SEMICOLON;
		table[40] = SDLK_QUOTE;
		table[41] = SDLK_BACKQUOTE;
		table[42] = SDLK_LSHIFT;
		table[43] = SDLK_BACKSLASH;
		table[86] = SDLK_BACKSLASH;
		table[44] = SDLK_z;
		table[45] = SDLK_x;
		table[46] = SDLK_c;
		table[47] = SDLK_v;
		table[48] = SDLK_b;
		table[49] = SDLK_n;
		table[50] = SDLK_m;
		table[51] = SDLK_COMMA;
		table[52] = SDLK_PERIOD;
		table[53] = SDLK_SLASH;
		table[54] = SDLK_RSHIFT;
		table[55] = SDLK_KP_MULTIPLY;
		table[56] = SDLK_LALT;
		table[57] = SDLK_SPACE;
		table[58] = SDLK_CAPSLOCK;
		table[59] = SDLK_F1;
		table[60] = SDLK_F2;
		table[61] = SDLK_F3;
		table[62] = SDLK_F4;
		table[63] = SDLK_F5;
		table[64] = SDLK_F6;
		table[65] = SDLK_F7;
		table[66] = SDLK_F8;
		table[67] = SDLK_F9;
		table[68] = SDLK_F10;
		table[69] = SDLK_NUMLOCK;
		table[70] = SDLK_SCROLLOCK;
		table[71] = SDLK_KP7;
		table[72] = SDLK_KP8;
		table[73] = SDLK_KP9;
		table[74] = SDLK_KP_MINUS;
		table[75] = SDLK_KP4;
		table[76] = SDLK_KP5;
		table[77] = SDLK_KP6;
		table[78] = SDLK_KP_PLUS;
		table[79] = SDLK_KP1;
		table[80] = SDLK_KP2;
		table[81] = SDLK_KP3;
		table[82] = SDLK_KP0;
		table[83] = SDLK_KP_PERIOD;
		table[87] = SDLK_F11;
		table[88] = SDLK_F12;
		table[100] = SDLK_F13;
		table[101] = SDLK_F14;
		table[102] = SDLK_F15;
		table[141] = SDLK_KP_EQUALS;
		table[156] = SDLK_KP_ENTER;
		table[157] = SDLK_RCTRL;
		table[181] = SDLK_KP_DIVIDE;
		table[183] = SDLK_SYSREQ;
		table[184] = SDLK_RALT;
		table[197] = SDLK_PAUSE;
		table[199] = SDLK_HOME;
		table[200] = SDLK_UP;
		table[201] = SDLK_PAGEUP;
		table[203] = SDLK_LEFT;
		table[205] = SDLK_RIGHT;
		table[207] = SDLK_END;
		table[208] = SDLK_DOWN;
		table[209] = SDLK_PAGEDOWN;
		table[210] = SDLK_INSERT;
		table[211] = SDLK_DELETE;
		table[219] = SDLK_LMETA;
		table[220] = SDLK_RMETA;
		table[221] = SDLK_MENU;
		initialized = true;
	}
	return table[key];
}

// Translates an SDL key to a DirectInput scan code.
// INFERRED: name from the body
int sdlKeyToDIK(SDLKey key)
{
	static int table[SDLK_LAST];
	static bool initialized;
	if (!initialized)
	{
		for (int i = 0; i < SDLK_LAST; ++i)
			table[i] = 0;
		table[SDLK_ESCAPE] = 0x01;
		table[SDLK_1] = 0x02;
		table[SDLK_2] = 0x03;
		table[SDLK_3] = 0x04;
		table[SDLK_4] = 0x05;
		table[SDLK_5] = 0x06;
		table[SDLK_6] = 0x07;
		table[SDLK_7] = 0x08;
		table[SDLK_8] = 0x09;
		table[SDLK_9] = 0x0a;
		table[SDLK_0] = 0x0b;
		table[SDLK_MINUS] = 0x0c;
		table[SDLK_EQUALS] = 0x0d;
		table[SDLK_BACKSPACE] = 0x0e;
		table[SDLK_TAB] = 0x0f;
		table[SDLK_q] = 0x10;
		table[SDLK_w] = 0x11;
		table[SDLK_e] = 0x12;
		table[SDLK_r] = 0x13;
		table[SDLK_t] = 0x14;
		table[SDLK_y] = 0x15;
		table[SDLK_u] = 0x16;
		table[SDLK_i] = 0x17;
		table[SDLK_o] = 0x18;
		table[SDLK_p] = 0x19;
		table[SDLK_LEFTBRACKET] = 0x1a;
		table[SDLK_RIGHTBRACKET] = 0x1b;
		table[SDLK_RETURN] = 0x1c;
		table[SDLK_LCTRL] = 0x1d;
		table[SDLK_a] = 0x1e;
		table[SDLK_s] = 0x1f;
		table[SDLK_d] = 0x20;
		table[SDLK_f] = 0x21;
		table[SDLK_g] = 0x22;
		table[SDLK_h] = 0x23;
		table[SDLK_j] = 0x24;
		table[SDLK_k] = 0x25;
		table[SDLK_l] = 0x26;
		table[SDLK_SEMICOLON] = 0x27;
		table[SDLK_QUOTE] = 0x28;
		table[SDLK_BACKQUOTE] = 0x29;
		table[SDLK_LSHIFT] = 0x2a;
		table[SDLK_BACKSLASH] = 0x56;
		table[SDLK_z] = 0x2c;
		table[SDLK_x] = 0x2d;
		table[SDLK_c] = 0x2e;
		table[SDLK_v] = 0x2f;
		table[SDLK_b] = 0x30;
		table[SDLK_n] = 0x31;
		table[SDLK_m] = 0x32;
		table[SDLK_COMMA] = 0x33;
		table[SDLK_PERIOD] = 0x34;
		table[SDLK_SLASH] = 0x35;
		table[SDLK_RSHIFT] = 0x36;
		table[SDLK_KP_MULTIPLY] = 0x37;
		table[SDLK_LALT] = 0x38;
		table[SDLK_SPACE] = 0x39;
		table[SDLK_CAPSLOCK] = 0x3a;
		table[SDLK_F1] = 0x3b;
		table[SDLK_F2] = 0x3c;
		table[SDLK_F3] = 0x3d;
		table[SDLK_F4] = 0x3e;
		table[SDLK_F5] = 0x3f;
		table[SDLK_F6] = 0x40;
		table[SDLK_F7] = 0x41;
		table[SDLK_F8] = 0x42;
		table[SDLK_F9] = 0x43;
		table[SDLK_F10] = 0x44;
		table[SDLK_NUMLOCK] = 0x45;
		table[SDLK_SCROLLOCK] = 0x46;
		table[SDLK_KP7] = 0x47;
		table[SDLK_KP8] = 0x48;
		table[SDLK_KP9] = 0x49;
		table[SDLK_KP_MINUS] = 0x4a;
		table[SDLK_KP4] = 0x4b;
		table[SDLK_KP5] = 0x4c;
		table[SDLK_KP6] = 0x4d;
		table[SDLK_KP_PLUS] = 0x4e;
		table[SDLK_KP1] = 0x4f;
		table[SDLK_KP2] = 0x50;
		table[SDLK_KP3] = 0x51;
		table[SDLK_KP0] = 0x52;
		table[SDLK_KP_PERIOD] = 0x53;
		table[SDLK_F11] = 0x57;
		table[SDLK_F12] = 0x58;
		table[SDLK_F13] = 0x64;
		table[SDLK_F14] = 0x65;
		table[SDLK_F15] = 0x66;
		table[SDLK_KP_EQUALS] = 0x8d;
		table[SDLK_KP_ENTER] = 0x9c;
		table[SDLK_RCTRL] = 0x9d;
		table[SDLK_KP_DIVIDE] = 0xb5;
		table[SDLK_SYSREQ] = 0xb7;
		table[SDLK_RALT] = 0xb8;
		table[SDLK_PAUSE] = 0xc5;
		table[SDLK_HOME] = 0xc7;
		table[SDLK_UP] = 0xc8;
		table[SDLK_PAGEUP] = 0xc9;
		table[SDLK_LEFT] = 0xcb;
		table[SDLK_RIGHT] = 0xcd;
		table[SDLK_END] = 0xcf;
		table[SDLK_DOWN] = 0xd0;
		table[SDLK_PAGEDOWN] = 0xd1;
		table[SDLK_INSERT] = 0xd2;
		table[SDLK_DELETE] = 0xd3;
		table[SDLK_LMETA] = 0xdb;
		table[SDLK_RMETA] = 0xdc;
		table[SDLK_MENU] = 0xdd;
		initialized = true;
	}
	return table[key];
}

// Translates an SDL key to a Windows virtual key code.
// INFERRED: name from the body
int sdlKeyToVirtualKey(SDLKey key)
{
	static int keyMap[SDLK_LAST];
	static bool initialized = false;

	if (!initialized)
	{
		for (int i = 0; i < SDLK_LAST; ++i)
			keyMap[i] = 0;
		keyMap[SDLK_RETURN] = VK_RETURN;
		keyMap[SDLK_KP_ENTER] = VK_RETURN;
		keyMap[SDLK_PRINT] = VK_PRINT;
		keyMap[SDLK_SYSREQ] = VK_SNAPSHOT;
		keyMap[SDLK_ESCAPE] = VK_ESCAPE;
		keyMap[SDLK_BACKSPACE] = VK_BACK;
		keyMap[SDLK_TAB] = VK_TAB;
		keyMap[SDLK_LCTRL] = VK_LCONTROL;
		keyMap[SDLK_LSHIFT] = VK_LSHIFT;
		keyMap[SDLK_BACKSLASH] = VK_OEM_102;
		keyMap[SDLK_RSHIFT] = VK_RSHIFT;
		keyMap[SDLK_KP_MULTIPLY] = VK_MULTIPLY;
		keyMap[SDLK_LALT] = VK_LMENU;
		keyMap[SDLK_SPACE] = VK_SPACE;
		keyMap[SDLK_CAPSLOCK] = VK_CAPITAL;
		keyMap[SDLK_F1] = VK_F1;
		keyMap[SDLK_F2] = VK_F2;
		keyMap[SDLK_F3] = VK_F3;
		keyMap[SDLK_F4] = VK_F4;
		keyMap[SDLK_F5] = VK_F5;
		keyMap[SDLK_F6] = VK_F6;
		keyMap[SDLK_F7] = VK_F7;
		keyMap[SDLK_F8] = VK_F8;
		keyMap[SDLK_F9] = VK_F9;
		keyMap[SDLK_F10] = VK_F10;
		keyMap[SDLK_NUMLOCK] = VK_NUMLOCK;
		keyMap[SDLK_SCROLLOCK] = VK_SCROLL;
		keyMap[SDLK_KP7] = VK_NUMPAD7;
		keyMap[SDLK_KP8] = VK_NUMPAD8;
		keyMap[SDLK_KP9] = VK_NUMPAD9;
		keyMap[SDLK_KP_MINUS] = VK_SUBTRACT;
		keyMap[SDLK_KP4] = VK_NUMPAD4;
		keyMap[SDLK_KP5] = VK_NUMPAD5;
		keyMap[SDLK_KP6] = VK_NUMPAD6;
		keyMap[SDLK_KP_PLUS] = VK_ADD;
		keyMap[SDLK_KP1] = VK_NUMPAD1;
		keyMap[SDLK_KP2] = VK_NUMPAD2;
		keyMap[SDLK_KP3] = VK_NUMPAD3;
		keyMap[SDLK_KP0] = VK_NUMPAD0;
		keyMap[SDLK_KP_PERIOD] = VK_DECIMAL;
		keyMap[SDLK_F11] = VK_F11;
		keyMap[SDLK_F12] = VK_F12;
		keyMap[SDLK_F13] = VK_F13;
		keyMap[SDLK_F14] = VK_F14;
		keyMap[SDLK_F15] = VK_F15;
		keyMap[SDLK_RCTRL] = VK_RCONTROL;
		keyMap[SDLK_KP_DIVIDE] = VK_DIVIDE;
		keyMap[SDLK_RALT] = VK_RMENU;
		keyMap[SDLK_HOME] = VK_HOME;
		keyMap[SDLK_UP] = VK_UP;
		keyMap[SDLK_PAGEUP] = VK_PRIOR;
		keyMap[SDLK_LEFT] = VK_LEFT;
		keyMap[SDLK_RIGHT] = VK_RIGHT;
		keyMap[SDLK_END] = VK_END;
		keyMap[SDLK_DOWN] = VK_DOWN;
		keyMap[SDLK_PAGEDOWN] = VK_NEXT;
		keyMap[SDLK_INSERT] = VK_INSERT;
		keyMap[SDLK_DELETE] = VK_DELETE;
		keyMap[SDLK_LMETA] = VK_LWIN;
		keyMap[SDLK_RMETA] = VK_RWIN;
		keyMap[SDLK_MENU] = VK_APPS;
		initialized = true;
	}
	return keyMap[key];
}

// Maps a Windows mouse message to a UI event type.
// INFERRED: name from the body
int mouseMessageToEventType(int code)
{
	switch (code)
	{
		case WM_MOUSEMOVE:
			return RBX::UIEvent::MOUSE_MOVE;
		case WM_LBUTTONDOWN:
			return RBX::UIEvent::MOUSE_LEFT_BUTTON_DOWN;
		case WM_RBUTTONDOWN:
			return RBX::UIEvent::MOUSE_RIGHT_BUTTON_DOWN;
		case WM_LBUTTONUP:
			return RBX::UIEvent::MOUSE_LEFT_BUTTON_UP;
		case WM_RBUTTONUP:
			return RBX::UIEvent::MOUSE_RIGHT_BUTTON_UP;
		default:
			return RBX::UIEvent::NO_EVENT;
	}
}

// DirectInput scan codes (the toolchain has no dinput.h).
enum
{
	DikLeftControl = 0x1d,
	DikLeftShift = 0x2a,
	DikRightShift = 0x36,
	DikLeftAlt = 0x38,
	DikRightControl = 0x9d
};

// Builds SDL modifier flags from the keyboard state array. Both alt flags follow the left alt key.
// INFERRED: name from the body
int getSDLModState(const unsigned char* keys)
{
	int result = 0;
	if (keys[DikLeftShift] & 0x80)
		result = KMOD_LSHIFT;
	if (keys[DikRightShift] & 0x80)
		result |= KMOD_RSHIFT;
	if (keys[DikLeftControl] & 0x80)
		result |= KMOD_LCTRL;
	if (keys[DikRightControl] & 0x80)
		result |= KMOD_RCTRL;
	if (keys[DikLeftAlt] & 0x80)
		result |= KMOD_LALT;
	if (keys[DikLeftAlt] & 0x80)
		result |= KMOD_RALT;
	return result;
}

// Keeps the cursor inside a screen margin and passes the overflow on as camera delta.
void wrapMouseBorder(const G3D::Vector2& mouseDelta, G3D::Vector2& cameraDelta, G3D::Vector2& position,
    const G3D::Vector2& size, int margin, float overflowKept)
{
	const G3D::Vector2 half = size * 0.5f;
	const G3D::Vector2 negative = -half;
	RBX::Rect r(negative, half);
	r.low.x += margin;
	r.low.y += margin;
	r.high.x -= margin;
	r.high.y -= margin;
	const G3D::Vector2 original = position;
	r.unionWith(RBX::Rect(original, original));
	const G3D::Vector2 desired = mouseDelta + original;
	const G3D::Vector2 clamped = desired.clamp(r.low, r.high);
	const G3D::Vector2 difference = desired - clamped;
	position = clamped + difference * overflowKept;
	cameraDelta += difference;
}

void wrapMouseDragging(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size)
{
	wrapMouseBorder(input, output, last, size, 6, 0.0f);
}

// Edge wrapping for full screen: only horizontal overflow moves the camera.
void wrapMouseFullScreen(const G3D::Vector2& mouseDelta, G3D::Vector2& cameraDelta, G3D::Vector2& position,
    const G3D::Vector2& size)
{
	float y = mouseDelta.y + position.y;
	wrapMouseBorder(mouseDelta, cameraDelta, position, size, 6, 0.0f);
	cameraDelta.y = 0.0f;
	position.y = y;
	float top = -(size.y * 0.5f - 2.0f);
	position.y = std::max(top, position.y);
}

// Edge wrapping for windowed mode with a wider margin.
void wrapMouseWindowed(const G3D::Vector2& mouseDelta, G3D::Vector2& cameraDelta, G3D::Vector2& position,
    const G3D::Vector2& size)
{
	float y = mouseDelta.y + position.y;
	wrapMouseBorder(mouseDelta, cameraDelta, position, size, 20, 0.05f);
	cameraDelta.y = 0.0f;
	position.y = y;
}
