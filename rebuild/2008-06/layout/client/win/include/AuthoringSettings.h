// AuthoringSettings.h
// Declares AuthoringSettings.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8datamodel/GlobalSettings.h"

// Inactive layout recovery. RTTI .?AVAuthoringSettings@@ (global namespace) via
// GlobalSettingsItem<AuthoringSettings, sAuthoringSettings>. Creatable<Instance>::create 0040d410
// allocates 0x134; constructor 0040d140 stores +0x130=0 and +0x131=1. Bound bool properties
// "ShowDepricatedObjects" (+0x130, spelled so in the binary) and "ShowPreliminaryObjects" (+0x131),
// category "Browsing", from dynamic initializers 007ee980/007ee950. The binary's ClassName
// parameter is const char* const*; the shared donor templates take const char** (mangling only).
extern const char sAuthoringSettings[]; // 2008 RTTI names mangle the template arg as 3QBDB (const char[], .rdata), see ??_R0 GlobalSettingsItem<...>
class AuthoringSettings : public RBX::GlobalSettingsItem<AuthoringSettings, sAuthoringSettings> {
public:
    bool showDepricatedObjects;
    bool showPreliminaryObjects;
    AuthoringSettings();
    ~AuthoringSettings() {}
};
