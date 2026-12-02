// 2008-06 native Codejock PX_Enum<TEnum> instances (inactive): vendor Common/XTPPropExchange.h template (read-only,
// xtp-11.2.2), a tail call into PX_Int(pPX, name, (int&)value, (int)default); the exe keeps one 5-byte jmp thunk each.
//   XTPCalendarPatternEnd 00417b30, XTPTaskPanelItemLayout 00445b50, XTPTaskPanelItemType 00447e00
// Batch 51 (evidence against the two later addresses): 00447e00 jumps to 00447da0, the function-local-static singleton
// whose constructor is 00447060 ("AASamples", vftable 00815ec8), i.e. EnumDesc<CRenderSettings::AASamples>::
// callDoSingleton (Thunk_00447e70.cpp); 00445b50 jumps to ~FactoryProduct<CRenderSettings, GlobalSettings::Item,
// sRenderSettings> 00445410 and is called only by the unwind funclet 007c0f60 of GlobalSettingsItem<CRenderSettings>()
// 00448120 (state 0, the base at ebp-0x54), i.e. a CRenderSettings Described/DescribedCreatable base destructor. The
// XTPTaskPanelItemLayout / XTPTaskPanelItemType instances below therefore have no confirmed address.
#include "Common/XTPPropExchange.h"
#include "Calendar/XTPCalendarDefines.h"
#include "TaskPanel/XTPTaskPanelDefines.h"

template BOOL AFX_CDECL PX_Enum<XTPCalendarPatternEnd>(CXTPPropExchange*, LPCTSTR, XTPCalendarPatternEnd&, XTPCalendarPatternEnd);
template BOOL AFX_CDECL PX_Enum<XTPTaskPanelItemLayout>(CXTPPropExchange*, LPCTSTR, XTPTaskPanelItemLayout&, XTPTaskPanelItemLayout);
template BOOL AFX_CDECL PX_Enum<XTPTaskPanelItemType>(CXTPPropExchange*, LPCTSTR, XTPTaskPanelItemType&, XTPTaskPanelItemType);

struct Flag
{
    bool value;
};

// INFERRED: unknown global whose address is stored into *destination (vtable/type-info like object).
extern "C" char g_0092e9b8[];

// INFERRED: the call site pushes four stack args and the caller cleans up
// (add esp, 0x10 with no ecx setup), so this is declared __cdecl even though
// the suggested declaration says __thiscall/__fastcall.
extern "C" int __cdecl fn_0042b550(const void* source, void* destination, int operation, Flag flag);

// INFERRED: the target is a functor-manager style routine (source, destination, operation).
extern "C" void __cdecl fn_0042b870(const void* source, void* destination, int operation)
{
    if (operation != 3)
    {
        Flag flag = { false };
        fn_0042b550(source, destination, operation, flag);
    }
    else
    {
        *static_cast<const void**>(destination) = g_0092e9b8;
    }
}
