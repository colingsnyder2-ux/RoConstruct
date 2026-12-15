// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/datamodel-2008 /I{headers}/instance-ancestor-inline /I{headers}/slingshot-load
// 2008-06 native RBX::DataModel::processEvent(const UIEvent&) 00575ba0 (484 B, ret 4). Statement order from the donor
// tools/openrbx .../v8datamodel/DataModel.cpp (processEvent) with the 2008 additions read from the bytes: the real-time
// stopwatch around the call is accumulated into RunService +0x1e0, and the mouse position global is written for event
// types 1..7. Authentic declaration added to native-headers/v8datamodel/DataModel.h (INFERRED line).
#include "v8datamodel/DataModel.h"
#include "gui/GuiEvent.h"
#include "gui/Gui.h"
#include "util/RunStateOwner.h"
#include "Network/Player.h"
#include "v8datamodel/Workspace.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "AppUnit5F0_2008/RealTime2008.h"

namespace RBX {
// INFERRED: 00974d78/00974d7c, two floats written for mouse events (donor: g_unk0x0095a91c Vector2).
static float g_mouseX, g_mouseY;
static inline void setMousePosition(float x, float y) { g_mouseX = x; g_mouseY = y; }   // INFERRED: Vector2-style two-float store

void DataModel::processEvent(const UIEvent& event)
{
    double start = getRealTime();

    if (event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN && event.eventType <= UIEvent::MOUSE_IDLE)
        setMousePosition(event.windowSize.x, event.windowSize.y);   // INFERRED: bytes read +0x10/+0x12

    GuiEvent guiEvent(event, this);

    GuiResponse response = guiTarget ? guiTarget->process(guiEvent) : GuiResponse::notUsed();
    if (response.wasNotUsed())
        response = guiHooks->process(guiEvent);
    if (response.wasNotUsed())
        response = guiRoot->process(guiEvent);
    if (response.wasNotUsed())
        response = localBackpack->process(guiEvent);
    if (response.wasNotUsed())
        response = processAccelerators(guiEvent);

    forceArrowCursor = response.wasUsed() && guiTarget != static_cast<GuiTarget*>(workspace.get());

    if (response.wasNotUsed())
        response = workspace->process(guiEvent);

    if ((event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN && event.eventType <= UIEvent::MOUSE_IDLE) ||
        event.eventType == UIEvent::KEY_DOWN)
        Network::Player::onLocalPlayerNotIdle(this);

    guiTarget = response.getTarget();
    runService->unknown0x1e0 += getRealTime() - start;
}
}
