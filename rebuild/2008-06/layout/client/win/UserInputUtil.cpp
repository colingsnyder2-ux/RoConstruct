// UserInputUtil.cpp
// Mouse wrapping at the window edges, and translation of DirectInput key codes to SDL key codes.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: a file of its own, name included. 004692f0-0046a1b0 follow every DxUserInput function, and applyMouseDelta
// only matches when the wrap helpers are defined elsewhere.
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
	float value = (float)(int)data.dwData;
	if (data.dwOfs == 0)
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
		table[1] = (SDLKey)0x1b;
		table[2] = (SDLKey)'1';
		table[3] = (SDLKey)'2';
		table[4] = (SDLKey)'3';
		table[5] = (SDLKey)'4';
		table[6] = (SDLKey)'5';
		table[7] = (SDLKey)'6';
		table[8] = (SDLKey)'7';
		table[9] = (SDLKey)'8';
		table[10] = (SDLKey)'9';
		table[11] = (SDLKey)'0';
		table[12] = (SDLKey)'-';
		table[13] = (SDLKey)'=';
		table[14] = (SDLKey)8;
		table[15] = (SDLKey)9;
		table[16] = (SDLKey)'q';
		table[17] = (SDLKey)'w';
		table[18] = (SDLKey)'e';
		table[19] = (SDLKey)'r';
		table[20] = (SDLKey)'t';
		table[21] = (SDLKey)'y';
		table[22] = (SDLKey)'u';
		table[23] = (SDLKey)'i';
		table[24] = (SDLKey)'o';
		table[25] = (SDLKey)'p';
		table[26] = (SDLKey)'[';
		table[27] = (SDLKey)']';
		table[28] = (SDLKey)0xd;
		table[29] = (SDLKey)0x132;
		table[30] = (SDLKey)'a';
		table[31] = (SDLKey)'s';
		table[32] = (SDLKey)'d';
		table[33] = (SDLKey)'f';
		table[34] = (SDLKey)'g';
		table[35] = (SDLKey)'h';
		table[36] = (SDLKey)'j';
		table[37] = (SDLKey)'k';
		table[38] = (SDLKey)'l';
		table[39] = (SDLKey)';';
		table[40] = (SDLKey)'\'';
		table[41] = (SDLKey)'`';
		table[42] = (SDLKey)0x130;
		table[43] = (SDLKey)'\\';
		table[86] = (SDLKey)'\\';
		table[44] = (SDLKey)'z';
		table[45] = (SDLKey)'x';
		table[46] = (SDLKey)'c';
		table[47] = (SDLKey)'v';
		table[48] = (SDLKey)'b';
		table[49] = (SDLKey)'n';
		table[50] = (SDLKey)'m';
		table[51] = (SDLKey)',';
		table[52] = (SDLKey)'.';
		table[53] = (SDLKey)'/';
		table[54] = (SDLKey)0x12f;
		table[55] = (SDLKey)0x10c;
		table[56] = (SDLKey)0x134;
		table[57] = (SDLKey)' ';
		table[58] = (SDLKey)0x12d;
		table[59] = (SDLKey)0x11a;
		table[60] = (SDLKey)0x11b;
		table[61] = (SDLKey)0x11c;
		table[62] = (SDLKey)0x11d;
		table[63] = (SDLKey)0x11e;
		table[64] = (SDLKey)0x11f;
		table[65] = (SDLKey)0x120;
		table[66] = (SDLKey)0x121;
		table[67] = (SDLKey)0x122;
		table[68] = (SDLKey)0x123;
		table[69] = (SDLKey)0x12c;
		table[70] = (SDLKey)0x12e;
		table[71] = (SDLKey)0x107;
		table[72] = (SDLKey)0x108;
		table[73] = (SDLKey)0x109;
		table[74] = (SDLKey)0x10d;
		table[75] = (SDLKey)0x104;
		table[76] = (SDLKey)0x105;
		table[77] = (SDLKey)0x106;
		table[78] = (SDLKey)0x10e;
		table[79] = (SDLKey)0x101;
		table[80] = (SDLKey)0x102;
		table[81] = (SDLKey)0x103;
		table[82] = (SDLKey)0x100;
		table[83] = (SDLKey)0x10a;
		table[87] = (SDLKey)0x124;
		table[88] = (SDLKey)0x125;
		table[100] = (SDLKey)0x126;
		table[101] = (SDLKey)0x127;
		table[102] = (SDLKey)0x128;
		table[141] = (SDLKey)0x110;
		table[156] = (SDLKey)0x10f;
		table[157] = (SDLKey)0x131;
		table[181] = (SDLKey)0x10b;
		table[183] = (SDLKey)0x13d;
		table[184] = (SDLKey)0x133;
		table[197] = (SDLKey)0x13;
		table[199] = (SDLKey)0x116;
		table[200] = (SDLKey)0x111;
		table[201] = (SDLKey)0x118;
		table[203] = (SDLKey)0x114;
		table[205] = (SDLKey)0x113;
		table[207] = (SDLKey)0x117;
		table[208] = (SDLKey)0x112;
		table[209] = (SDLKey)0x119;
		table[210] = (SDLKey)0x115;
		table[211] = (SDLKey)0x7f;
		table[219] = (SDLKey)0x136;
		table[220] = (SDLKey)0x135;
		table[221] = (SDLKey)0x13f;
		initialized = true;
	}
	return table[key];
}

// Translates an SDL key to a DirectInput scan code.
// INFERRED: name from the body
int sdlKeyToDIK(SDLKey key)
{
	static int table[323];
	static bool initialized;
	if (!initialized)
	{
		for (int i = 0; i < 323; ++i)
			table[i] = 0;
		table[27] = 0x01;
		table[49] = 0x02;
		table[50] = 0x03;
		table[51] = 0x04;
		table[52] = 0x05;
		table[53] = 0x06;
		table[54] = 0x07;
		table[55] = 0x08;
		table[56] = 0x09;
		table[57] = 0x0a;
		table[48] = 0x0b;
		table[45] = 0x0c;
		table[61] = 0x0d;
		table[8] = 0x0e;
		table[9] = 0x0f;
		table[113] = 0x10;
		table[119] = 0x11;
		table[101] = 0x12;
		table[114] = 0x13;
		table[116] = 0x14;
		table[121] = 0x15;
		table[117] = 0x16;
		table[105] = 0x17;
		table[111] = 0x18;
		table[112] = 0x19;
		table[91] = 0x1a;
		table[93] = 0x1b;
		table[13] = 0x1c;
		table[306] = 0x1d;
		table[97] = 0x1e;
		table[115] = 0x1f;
		table[100] = 0x20;
		table[102] = 0x21;
		table[103] = 0x22;
		table[104] = 0x23;
		table[106] = 0x24;
		table[107] = 0x25;
		table[108] = 0x26;
		table[59] = 0x27;
		table[39] = 0x28;
		table[96] = 0x29;
		table[304] = 0x2a;
		table[92] = 0x56;
		table[122] = 0x2c;
		table[120] = 0x2d;
		table[99] = 0x2e;
		table[118] = 0x2f;
		table[98] = 0x30;
		table[110] = 0x31;
		table[109] = 0x32;
		table[44] = 0x33;
		table[46] = 0x34;
		table[47] = 0x35;
		table[303] = 0x36;
		table[268] = 0x37;
		table[308] = 0x38;
		table[32] = 0x39;
		table[301] = 0x3a;
		table[282] = 0x3b;
		table[283] = 0x3c;
		table[284] = 0x3d;
		table[285] = 0x3e;
		table[286] = 0x3f;
		table[287] = 0x40;
		table[288] = 0x41;
		table[289] = 0x42;
		table[290] = 0x43;
		table[291] = 0x44;
		table[300] = 0x45;
		table[302] = 0x46;
		table[263] = 0x47;
		table[264] = 0x48;
		table[265] = 0x49;
		table[269] = 0x4a;
		table[260] = 0x4b;
		initialized = true;
		table[261] = 0x4c;
		table[262] = 0x4d;
		table[270] = 0x4e;
		table[257] = 0x4f;
		table[258] = 0x50;
		table[259] = 0x51;
		table[256] = 0x52;
		table[266] = 0x53;
		table[292] = 0x57;
		table[293] = 0x58;
		table[294] = 0x64;
		table[295] = 0x65;
		table[296] = 0x66;
		table[272] = 0x8d;
		table[271] = 0x9c;
		table[305] = 0x9d;
		table[267] = 0xb5;
		table[317] = 0xb7;
		table[307] = 0xb8;
		table[19] = 0xc5;
		table[278] = 0xc7;
		table[273] = 0xc8;
		table[280] = 0xc9;
		table[276] = 0xcb;
		table[275] = 0xcd;
		table[279] = 0xcf;
		table[274] = 0xd0;
		table[281] = 0xd1;
		table[277] = 0xd2;
		table[127] = 0xd3;
		table[310] = 0xdb;
		table[309] = 0xdc;
		table[319] = 0xdd;
	}
	return table[key];
}

// Translates an SDL key to a Windows virtual key code.
// INFERRED: name from the body
int sdlKeyToVirtualKey(SDLKey key)
{
	static int keyMap[0x143];
	static bool initialized = false;

	if (!initialized)
	{
		for (int i = 0; i < 0x143; ++i)
			keyMap[i] = 0;
		keyMap[0xd] = 0xd;
		keyMap[0x10f] = 0xd;
		keyMap[0x13c] = 0x2a;
		keyMap[0x13d] = 0x2c;
		keyMap[0x1b] = 0x1b;
		keyMap[0x8] = 0x8;
		keyMap[0x9] = 0x9;
		keyMap[0x132] = 0xa2;
		keyMap[0x130] = 0xa0;
		keyMap[0x5c] = 0xe2;
		keyMap[0x12f] = 0xa1;
		keyMap[0x10c] = 0x6a;
		keyMap[0x134] = 0xa4;
		keyMap[0x20] = 0x20;
		keyMap[0x12d] = 0x14;
		keyMap[0x11a] = 0x70;
		keyMap[0x11b] = 0x71;
		keyMap[0x11c] = 0x72;
		keyMap[0x11d] = 0x73;
		keyMap[0x11e] = 0x74;
		keyMap[0x11f] = 0x75;
		keyMap[0x120] = 0x76;
		keyMap[0x121] = 0x77;
		keyMap[0x122] = 0x78;
		keyMap[0x123] = 0x79;
		keyMap[0x12c] = 0x90;
		keyMap[0x12e] = 0x91;
		keyMap[0x107] = 0x67;
		keyMap[0x108] = 0x68;
		keyMap[0x109] = 0x69;
		keyMap[0x10d] = 0x6d;
		keyMap[0x104] = 0x64;
		keyMap[0x105] = 0x65;
		keyMap[0x106] = 0x66;
		keyMap[0x10e] = 0x6b;
		keyMap[0x101] = 0x61;
		keyMap[0x102] = 0x62;
		keyMap[0x103] = 0x63;
		keyMap[0x100] = 0x60;
		keyMap[0x10a] = 0x6e;
		keyMap[0x124] = 0x7a;
		keyMap[0x125] = 0x7b;
		keyMap[0x126] = 0x7c;
		keyMap[0x127] = 0x7d;
		keyMap[0x128] = 0x7e;
		keyMap[0x131] = 0xa3;
		keyMap[0x10b] = 0x6f;
		keyMap[0x133] = 0xa5;
		keyMap[0x116] = 0x24;
		keyMap[0x111] = 0x26;
		keyMap[0x118] = 0x21;
		keyMap[0x114] = 0x25;
		keyMap[0x113] = 0x27;
		keyMap[0x117] = 0x23;
		keyMap[0x112] = 0x28;
		keyMap[0x119] = 0x22;
		keyMap[0x115] = 0x2d;
		keyMap[0x7f] = 0x2e;
		keyMap[0x136] = 0x5b;
		keyMap[0x135] = 0x5c;
		keyMap[0x13f] = 0x5d;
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
	case 512:
		return 5;
	case 513:
		return 3;
	case 514:
		return 1;
	case 515:
		return 4;
	case 516:
		return 2;
	case 517:
		return 0;
	default:
		return 0;
	}
}

// Builds SDL modifier flags from the keyboard state array.
// INFERRED: name from the body
int getSDLModState(const unsigned char* keys)
{
	int result = 0;
	if (keys[0x2a] & 0x80)
		result = 1;
	if (keys[0x36] & 0x80)
		result |= 2;
	if (keys[0x1d] & 0x80)
		result |= 0x40;
	if (keys[0x9d] & 0x80)
		result |= 0x80;
	if (keys[0x38] & 0x80)
		result |= 0x100;
	if (keys[0x38] & 0x80)
		result |= 0x200;
	return result;
}

// Keeps the cursor inside a screen margin and passes the overflow on as camera delta.
void wrapMouseBorder(
    const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d, int margin, float f)
{
	const G3D::Vector2 half = d * 0.5f;
	const G3D::Vector2 negative = -half;
	RBX::Rect r(negative, half);
	// INFERRED: the Rect is laid out as { Vector2 min; Vector2 max; }
	G3D::Vector2* corners = reinterpret_cast<G3D::Vector2*>(&r);
	corners[0].x += margin;
	corners[0].y += margin;
	corners[1].x -= margin;
	corners[1].y -= margin;
	const G3D::Vector2 original = c;
	r.unionWith(RBX::Rect(original, original));
	const G3D::Vector2 desired = a + original;
	const G3D::Vector2 clamped = desired.clamp(corners[0], corners[1]);
	const G3D::Vector2 difference = desired - clamped;
	c = clamped + difference * f;
	b += difference;
}

void wrapMouseDragging(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size)
{
	wrapMouseBorder(input, output, last, size, 6, 0.0f);
}

// Edge wrapping for full screen: only horizontal overflow moves the camera.
void wrapMouseFullScreen(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
	float t = a.y + c.y;
	wrapMouseBorder(a, b, c, d, 6, 0.0f);
	b.y = 0.0f;
	c.y = t;
	float v = -(d.y * 0.5f - 2.0f);
	c.y = std::max(v, c.y);
}

// Edge wrapping for windowed mode with a wider margin.
void wrapMouseWindowed(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
	float y = a.y + c.y;
	wrapMouseBorder(a, b, c, d, 20, 0.05f);
	b.y = 0.0f;
	c.y = y;
}
