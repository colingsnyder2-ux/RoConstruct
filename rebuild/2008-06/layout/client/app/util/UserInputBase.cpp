// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/UserInputBase.h"
#include "AppDraw/Textures.h"

namespace RBX
{
	void UserInputBase::getMovementKeys(MovementKeys& keys) const
	{
		keys.up = keyDown(SDLK_UP);
		keys.down = keyDown(SDLK_DOWN);
		keys.left = keyDown(SDLK_LEFT);
		keys.right = keyDown(SDLK_RIGHT);
		keys.w = keyDown(SDLK_w);
		keys.s = keyDown(SDLK_s);
		keys.a = keyDown(SDLK_a);
		keys.d = keyDown(SDLK_d);
		keys.space = keyDown(SDLK_SPACE);
	}

	void UserInputBase::init(Adorn* adorn)
	{
		setCursorId(adorn, TextureId(ContentId::fromAssets("Textures\\ArrowCursor.png")));
	}

	G3D::ReferenceCountedPointer<TextureProxyBase> UserInputBase::getGameCursor(Adorn* adorn)
	{
		if (!currentCursor.notNull())
		{
			currentCursor = Textures::getTextureProxy(adorn, currentCursorId);
			if (!currentCursor.notNull())
				currentCursor = Textures::getTextureProxy(adorn, ContentId::fromAssets("Textures\\ArrowCursor.png"));
		}
		return currentCursor;
	}

	void UserInputBase::setCursorId(Adorn*, const TextureId& id)
	{
		if (currentCursorId != id)
		{
			currentCursorId = id;
			currentCursor = NULL;
		}
	}

#pragma float_control(precise, off, push)

	void UserInputBase::renderGameCursor(Adorn* adorn)
	{
		G3D::ReferenceCountedPointer<TextureProxyBase> texture = getGameCursor(adorn);
		if (texture.notNull())
		{
			G3D::Rect2D rect = adorn->getTextureSize(texture);
			rect = (rect - rect.center()) + getCursorPosition();
			adorn->setTexture(0, texture);
			adorn->rect2d(rect, G3D::Color4(1, 1, 1, 1));
			adorn->setTexture(0, G3D::ReferenceCountedPointer<TextureProxyBase>());
		}
	}

#pragma float_control(pop)
}

bool RBX::UserInputBase::isMovementKeyDown()
{
	return keyDown(SDLK_w) || keyDown(SDLK_s) || keyDown(SDLK_a) || keyDown(SDLK_d) || keyDown(SDLK_UP) ||
	       keyDown(SDLK_DOWN) || keyDown(SDLK_LEFT) || keyDown(SDLK_RIGHT);
}

namespace RBX
{
	bool UserInputBase::ctrlKeyDown() const
	{
		return keyDown(SDLK_RCTRL) || keyDown(SDLK_LCTRL);
	}
}

typedef char NativeUserInputBaseSize[sizeof(RBX::UserInputBase) == 0x28 ? 1 : -1];

namespace RBX
{
	UserInputBase::UserInputBase() : currentCursor(NULL) {}

	UserInputBase::~UserInputBase() {}
}
