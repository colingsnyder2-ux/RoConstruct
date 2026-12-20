#pragma once
// slingshot-load/util/ContentId.h: units built with /I{headers}/slingshot-load take ContentId from the donor
// ContentProvider.h (through the forwarder next to this file, which adds the 2008 fromAssets(const char*) overload).
// util/ContentId.h (split out of util/ContentProvider.h on 2026-11-25) defines the same class for every other unit;
// reached from these units it was a second definition (C2011 'RBX::ContentId' in ContentIdAssets.cpp,
// DataModelRecovery_00579c10.cpp, AppUnit58CXmlSerializer.cpp and the other slingshot-load units).
#include "ContentProvider.h"
