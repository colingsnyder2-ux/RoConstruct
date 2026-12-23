// =============================================================================
// GUI.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/GUI.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "gui/Gui.h"

#include "RbxGraphics/Adorn.h"
#include "gui/EquationDisplay.h"

namespace RBX
{
	void GuiRoot::render2dItem(Adorn* adorn, GuiItem* item)
	{
		setCanvasSize(G3D::Vector2(G3D::Vector2int16(adorn->getWidth(), adorn->getHeight())));
		item->render2d(adorn);
	}

	void RelativePanel::init(const Layout& layout)
	{
		setName("RelativePanel");
		layoutStyle = layout.layoutStyle;
		backdropColor = layout.backdropColor;
		xLocation = layout.xLocation;
		yLocation = layout.yLocation;
		offset = layout.offset;
	}

	G3D::Vector2 RelativePanel::getPosition() const
	{
		Rect canvas(GuiRoot::getCanvasSize());
		Rect me(getSize());
		canvas = canvas.inset(offset);
		return canvas.positionChild(me, xLocation, yLocation).low;
	}

	G3D::Vector2 PercentPanel::getPosition() const
	{
		Rect canvas(GuiRoot::getCanvasSize());
		G3D::Vector2 pixelPosition = GuiRoot::toPixelSize(position);
		return canvas.positionPoint(pixelPosition, xLocation, yLocation);
	}

	PercentPanel::PercentPanel(Rect::Location xLoc, Rect::Location yLoc, const G3D::Vector2 pos)
		: TopMenuBar(), xLocation(xLoc), yLocation(yLoc), position(pos)
	{
	}

	int TextDisplay::getFontSize() const
	{
		return fontSize;
	}

	std::string TextDisplay::getLabel() const
	{
		return label;
	}

	void TextDisplay::render2d(Adorn* adorn)
	{
		label2d(adorn, getLabel(), fontColor, borderColor, align);
	}

	void TextDisplay::init()
	{
		setGuiSize(G3D::Vector2(180.0f, 30.0f));
		fontSize = 18;
		fontColor = G3D::Color3::purple();
		borderColor = G3D::Color4::zero();
		align = Adorn::XALIGN_LEFT;
	}

	TextDisplay::TextDisplay(const std::string& name, const std::string& text)
	{
		init();
		setName(name);
		label = text;
	}

	GuiRoot::GuiRoot()
		: GuiItem()
	{
		setName("GuiRoot");
	}

	G3D::Vector2 GuiRoot::toPixelSize(const G3D::Vector2& percent)
	{
		G3D::Vector2 pixelSize(0, 0);
		if (canvasSize.y > 0.75f * canvasSize.x)
			pixelSize = (0.01f * percent) * G3D::Vector2(canvasSize.x, 0.75f * canvasSize.x);
		else
			pixelSize = (0.01f * percent) * G3D::Vector2(1.33f * canvasSize.y, canvasSize.y);
		return pixelSize;
	}

	class Instance;
	namespace Network
	{
		class Player;
		class Client { public: static bool clientIsPresent(const Instance* context, bool testInDatamodel); };
		class Server { public: static bool serverIsPresent(const Instance* context, bool testInDatamodel); };
		class Players { public: static Player* findLocalPlayer(const Instance* context); };
	}
}

using namespace RBX;
using namespace RBX::Network;

// INFERRED: ABI is cdecl with one Instance* arg (arg read at [esp+0x10] after 3 pushes, plain ret)
extern "C" int fn_00574fe0(const Instance* context)
{
	bool client = Client::clientIsPresent(context, true);
	bool server = Server::serverIsPresent(context, true);
	bool hasPlayer = Players::findLocalPlayer(context) != 0;
	if (server)
		return 0;
	if (client)
		return hasPlayer ? 1 : 2;
	return hasPlayer ? 3 : 4;
}

namespace RBX
{
	EquationDisplay::EquationDisplay(const std::string& name, const std::string& equation)
		: TextDisplay(name, name),
		equation(equation)
	{
	}

	void GuiRoot::render2d(Adorn* adorn)
	{
		setCanvasSize(G3D::Vector2(G3D::Vector2int16(adorn->getWidth(), adorn->getHeight())));

		for (unsigned int i = 0; i < numChildren(); ++i)
		{
			Instance* instance = getChild(i);   // native Instance.h: (*children)[i].get()
			GuiItem* item = dynamic_cast<GuiItem*>(instance);

			if (item != NULL)
				item->render2d(adorn);
		}
	}
}
