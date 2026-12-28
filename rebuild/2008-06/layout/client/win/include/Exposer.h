// Exposer.h
// Declares Exposer.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <PacketLogger.h>

// RTTI of vtable 00822d3c: Exposer : PacketLogger : PluginInterface (no other bases, no members). The only object
// is the stack Exposer of IDTOString 0049f180: PacketLogger::PacketLogger 004baa10 into a 0x20c-byte frame, then
// the vptr store 00822d3c (inline constructor), then ~PacketLogger 004baa40 (inline destructor). Slot 0 is ??_G
// 0049ed90 (~PacketLogger, then operator delete); slots 1..18 are inherited PacketLogger / PluginInterface entries.
class Exposer : protected PacketLogger
{
public:
    static const char* IDTOString(int id);   // 0049f180
};
