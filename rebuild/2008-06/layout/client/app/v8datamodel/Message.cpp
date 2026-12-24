// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Message.h"
#include "util/Object.h"
#include "util/Rect.h"
#include "Network/Player.h" // native Network::Player (render2d dynamic_casts the parent to it)
#include "Network/Players.h"
#include "reflection/reflection.inl"

namespace RBX
{
	char sMessage[] = "Message"; // 009542a0 (classDescriptor 004a3cd0)
	char sHint[] = "Hint";       // 009542a8 (classDescriptor 004a3dd0)

	// DescribedCreatable(Arg0Type) is defined inline in reflection/reflection.h.

	template class FactoryProduct<Hint, Message, sHint>;
	template DescribedCreatable<Hint, Message, sHint>::DescribedCreatable();

	static Reflection::PropDescriptor<Message, std::string> desc_Text(
	    "Text", "Appearance", &Message::getText, &Message::setText, Reflection::PropertyDescriptor::STANDARD);

	Message::Message() : Base("Message") {}

	void Message::setText(const std::string& value)
	{
		if (text != value)
		{
			text = value;
			raisePropertyChanged(desc_Text);
		}
	}

	void Message::renderFullScreen(Adorn* adorn)
	{
		G3D::Rect2D rect = adorn->getViewport();
		Rect translucentArea = rect;
		G3D::Vector2 textPos = translucentArea.center();

		adorn->rect2d(translucentArea.toRect2D(), G3D::Color4(0.5f, 0.5f, 0.5f, 0.5f));
		adorn->drawFont2D(text, textPos, 14.0, G3D::Color3::white(), G3D::Color3::black(), Adorn::XALIGN_CENTER,
		    Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
	}

	void Message::renderPersonalMsg(Adorn* adorn)
	{
		G3D::Rect2D rect = adorn->getViewport();
		Rect area(rect);
		area.low.x = rect.x0() + 30.0f;
		area.low.y = rect.y0() + 30.0f;
		area.high.x = rect.x1() * 0.25f + 30.0f;
		area.high.y = rect.y1() * 0.25f + 30.0f;
		G3D::Vector2 textPos = area.center();

		adorn->rect2d(area.toRect2D(), G3D::Color4(0.5f, 0.5f, 0.5f, 0.5f));
		adorn->drawFont2D(text, textPos, 14.0, G3D::Color3::white(), G3D::Color3::black(), Adorn::XALIGN_CENTER,
		    Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
	}

	void Hint::render2d(Adorn* adorn)
	{
		G3D::Rect2D rect = adorn->getViewport();
		Rect area(rect);
		area.low.x = rect.x0();
		area.low.y = rect.y1() - 20.0f;
		area.high.x = rect.x1();
		area.high.y = rect.y1();
		G3D::Vector2 textPos = area.center();

		adorn->rect2d(area.toRect2D(), G3D::Color3::black());
		adorn->drawFont2D(text, textPos, 14.0, G3D::Color3::white(), G3D::Color4::clear(), Adorn::XALIGN_CENTER,
		    Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
	}

	void Message::render2d(Adorn* adorn)
	{
		if (text.size() > 0)
		{
			if (!dynamic_cast<Network::Player*>(getParent()))
			{
				renderFullScreen(adorn);
			}
			else
			{
				renderPersonalMsg(adorn);
			}
		}
	}
}

template boost::shared_ptr<RBX::Message> RBX::Creatable<RBX::Instance>::create<RBX::Message>();
template boost::shared_ptr<RBX::Hint> RBX::Creatable<RBX::Instance>::create<RBX::Hint>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Message, RBX::Instance,
    RBX::sMessage>::Creator::create() const;
template void RBX::Name::callDoDeclare<RBX::sMessage>();
