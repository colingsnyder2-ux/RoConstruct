// UserInputBase.h
// Declares UserInputBase interface, WrapMode, and MovementKeys.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "RbxGraphics/TextureProxyBase.h"
#include "util/TextureId.h"
#include <G3D/Vector2.h>
#include <SDL.h>
namespace RBX {
// Original byte field order established by 005ce960 SDL key queries.
// Byte fields + bool predicate jointly reproduce reader, predicate and render caller.
// Descriptive type/member names; original symbols unproven.
struct MovementKeys {
    unsigned char up, down, left, right, w, s, a, d, space;
    MovementKeys() : up(false), down(false), left(false), right(false),
        w(false), s(false), a(false), d(false), space(false) {}
    bool arrowKeyDown() const { return up || down || left || right; }   // INFERRED: inlined in 005cb530
    bool any() const;
    // INFERRED names; bodies byte-proved, inline (the caller reloads ecx after each call), called by PlayerController::onEvent 005cb530.
    float leftRightASDW() const { if (a) return 1.0f; if (d) return -1.0f; return 0.0f; }   // 005ca3c0
    float leftRightArrow() const { if (left) return 1.0f; if (right) return -1.0f; return 0.0f; }   // 005ca3e0
    float forwardBackwardASDW() const { if (w) return 1.0f; if (s) return -1.0f; return 0.0f; }   // 005ca400
    bool anyASDW() const;   // INFERRED: 005a0160, placeholder name (identity tier), body byte-proved (Inferred_005a0160.cpp)
};
}

namespace RBX
{
	class Adorn;
	// INFERRED: __declspec(novtable) - the ctor 005ceaa0 never stores a vftable pointer (only the string member at +4,
	// ContentId +0x20 and currentCursor +0x24 are written); MSVC omits that store only for novtable classes.
	class __declspec(novtable) UserInputBase
	{
	public:
		enum WrapMode
		{
			WRAP_AUTO,
			WRAP_CENTER
		};

	private:
		ContentId currentCursorId;
		G3D::ReferenceCountedPointer<TextureProxyBase> currentCursor;

	protected:
		virtual G3D::Vector2 getCursorPosition() = 0;
		virtual G3D::ReferenceCountedPointer<TextureProxyBase> getGameCursor(Adorn*);
	public:
		UserInputBase();
	public:
		void init(Adorn*);
	public:
		~UserInputBase();
	public:
		virtual void setWrapMode(WrapMode) = 0;
		virtual WrapMode getWrapMode() const = 0;
		virtual void centerCursor() = 0;
		virtual bool keyDown(SDLKey) const = 0;
		void getMovementKeys(MovementKeys&) const;
		bool altKeyDown() const;
		bool shiftKeyDown() const;
		bool ctrlKeyDown() const;
		virtual void setKeyState(SDLKey, bool) = 0;
		virtual void setCursorId(Adorn*, const TextureId&);
		void renderGameCursor(Adorn*);
	public:
		bool isMovementKeyDown();   // INFERRED: 004674a0, placeholder name (identity tier), body byte-proved (Inferred_004674a0.cpp)
	};
}
