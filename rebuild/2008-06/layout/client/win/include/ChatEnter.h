// ChatEnter.h
// Declares ChatEnter.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include "gui/Gui.h"

class CChatPrompt;
class ChatEnter : public RBX::GuiItem {
public:
    CChatPrompt* owner;
    ChatEnter();
    virtual ~ChatEnter();
    virtual RBX::GuiResponse process(const RBX::GuiEvent& event);
};
