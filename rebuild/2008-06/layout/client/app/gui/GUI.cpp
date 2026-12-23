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

namespace RBX
{
	bool GuiRoot::askSetParent(const Instance*) const { return true; }
}

namespace RBX
{
	// 00573250: (0.7, 0.7, 0.7, 1) from 008288b8 and fld1.
	const G3D::Color4& GuiItem::menuSelect()
	{
		static G3D::Color4 c(0.7f, 0.7f, 0.7f, 1.0f);
		return c;
	}

	// 00573310: Rect(getPosition (slot 18), getPosition + getSize (slot 23)). Defined in this unit as in GUI.cpp: with
	// it visible, the inline GuiItem::getMyRect2D grows past the inliner and render2dMe calls it out of line (00573960).
	Rect GuiItem::getMyRect() const
	{
		G3D::Vector2 position = getPosition();
		return Rect(position, position + getSize());
	}

	// 00573360 (203 B, ret 0x14): ?label2d@GuiItem@RBX@@IBEXPAVAdorn@2@ABV?$basic_string@...@ABVColor4@G3D@@2W4XAlign@32@@Z
	// size/center (0.5f 00819bac); XALIGN_RIGHT high.x - 0.1f (0081e704) * size.x, XALIGN_LEFT low.x + ...;
	// getFontSize (slot 0x50), then Adorn::drawFont2D (slot 0x34) with YALIGN_CENTER (2), PROPORTIONAL_SPACING (0).
	// PARKED after 3 hypotheses (203 B, same size): only the x87 commutative mirror of center().x remains (target
	// fld st(2); fadd st(1) = high.x + low.x, candidate fld st(0); fadd st(3)). Rejected: (high + low) * 0.5f inline
	// (also mirrors y and swaps esi/edi, 201 B); center() before size() (fstp/fxch reshuffle in the switch).
	void GuiItem::label2d(Adorn* adorn, const std::string& label, const G3D::Color4& fill, const G3D::Color4& border,
		Adorn::XAlign align) const
	{
		if (label.size() == 0)
			return;

		Rect myRect = getMyRect();

		G3D::Vector2 size = myRect.size();
		G3D::Vector2 pos = myRect.center();

		switch (align)
		{
		case Adorn::XALIGN_LEFT:
		default:
			pos.x = myRect.low.x + size.x * 0.1f;
			break;

		case Adorn::XALIGN_RIGHT:
			pos.x = myRect.high.x - size.x * 0.1f;
			break;

		case Adorn::XALIGN_CENTER:
			break;
		}

		adorn->drawFont2D(label, pos, getFontSize(), fill, border, align, Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
	}

	// 005735a0: (0, 28.0f 0082f864).
	G3D::Vector2 UnifiedWidget::childOffset() const
	{
		return G3D::Vector2(0.0f, 28.0f);
	}

	// 00574050: backdrop rect2d (Adorn slot 0x2c) when backdropColor != Color4::clear() 007baf10, then children.
	// Moved from GuiPanels.cpp: byte-exact only in this unit, which also defines GuiItem::getMyRect 00573310 (the
	// original GUI.cpp), so the inline getMyRect2D is called out of line (00573960) as in the original.
	void TopMenuBar::render2d(Adorn* adorn)
	{
		if (isVisible())
		{
			if (backdropColor != G3D::Color4::clear())
				adorn->rect2d(getMyRect2D(), backdropColor);

			for (size_t i = 0; i < numChildren(); i++)
			{
				GuiItem* current = dynamic_cast<GuiItem*>(getChild(i));
				if (current)
					current->render2d(adorn);
			}
		}
	}

	// 00574170: adorn->rect2d (slot 11) / outlineRect2d (slot 10) of the out-of-line getMyRect2D 00573960, then
	// label2d 00573360 with Color3::black, Color4::clear (007baf10) and XAlign 2.
	void UnifiedWidget::render2dMe(Adorn* adorn)
	{
		adorn->rect2d(getMyRect2D(), menuState != NOTHING ? menuSelect() : G3D::Color4(G3D::Color3::white()));
		adorn->outlineRect2d(getMyRect2D(), 1.0f, G3D::Color3::black());
		label2d(adorn, getName(), G3D::Color3::black(), G3D::Color4::clear(), Adorn::XALIGN_CENTER);
	}

	// (showChildren, then render2d of every GuiItem child) and its only caller render2d 00574300 below; numChildren
	// 0048ae20, dynamic_cast Instance 0092907c -> GuiItem 0092b8d8, GuiItem::render2d vtable slot 0x60.
	void UnifiedWidget::render2dChildren(Adorn* adorn)
	{
		if (showChildren())
		{
			for (size_t i = 0; i < numChildren(); ++i)
			{
				GuiItem* item = dynamic_cast<GuiItem*>(getChild(i));
				if (item)
					item->render2d(adorn);
			}
		}
	}

	// 00574300: isVisible (slot 21), render2dMe (slot 28), render2dChildren 00574280.
	void UnifiedWidget::render2d(Adorn* adorn)
	{
		if (isVisible())
		{
			render2dMe(adorn);
			render2dChildren(adorn);
		}
	}

	// 00574330: canvas height GuiRoot::canvasSize.y (00974d7c), rows of size.y + 4 between 20 and canvas - 120.
	G3D::Vector2 UnifiedWidget::firstChildPosition() const
	{
		G3D::Vector2 position = getPosition();
		G3D::Vector2 size = getSize();
		position.x = (size.x + 4.0f) + position.x;
		int rowHeight = int(size.y) + 4;
		int maxRows = (int(GuiRoot::getCanvasSize().y) - 120) / rowHeight;
		int row = (int(position.y) - 20) / rowHeight;
		int half = int(numChildren()) / 2;
		maxRows -= half;
		row = std::max(half, row);
		row = std::min(maxRows, row);
		position.y = float((row - half) * rowHeight + 20);
		return position;
	}

	// 00574400: firstChildPosition (slot 26), then childOffset (slot 27) per GuiItem child before `child`.
	G3D::Vector2 UnifiedWidget::getChildPosition(const GuiItem* child) const
	{
		G3D::Vector2 position = firstChildPosition();
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const GuiItem* item = dynamic_cast<const GuiItem*>(getChild(i));
			if (item)
			{
				if (item == child)
					return position;
				position += childOffset();
			}
		}
		return position;
	}

	// 005cf4e0 (folded with Widget::onLoseFocus).
	void UnifiedWidget::onLoseFocus()
	{
		menuState = NOTHING;
	}
}
