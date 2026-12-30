// AuthoringSettings.h
// Declares AuthoringSettings.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8datamodel/GlobalSettings.h"

extern const char sAuthoringSettings[]; // 2008 RTTI names mangle the template arg as 3QBDB (const char[], .rdata), see ??_R0 GlobalSettingsItem<...>
class AuthoringSettings : public RBX::GlobalSettingsItem<AuthoringSettings, sAuthoringSettings> {
public:
    bool showDepricatedObjects;
    bool showPreliminaryObjects;
    AuthoringSettings();
    ~AuthoringSettings() {}
};
