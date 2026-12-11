// =============================================================================
// AutoRecover_006bdec0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006bdec0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no class header was provided, so the classes are declared locally.
// The target is the compiler-generated vector deleting destructor of a class derived
// from CXTPNotifySinkImpl<CXTPCalendarControl, CXTPCalendarControl::C_m_Sink_DP_Informator>.
// The previous draft compiled the constructor instead of this function, so the deleting
// destructor is written out directly here: a non-virtual call to the base destructor
// (0x6bdce0), then the global operator delete when bit 0 of the flags argument is set.

class CXTPCalendarControl
{
public:
    class C_m_Sink_DP_Informator;
};

template <class T, class S>
class CXTPNotifySinkImpl
{
public:
    CXTPNotifySinkImpl();
    virtual ~CXTPNotifySinkImpl();
};

typedef CXTPNotifySinkImpl<CXTPCalendarControl, CXTPCalendarControl::C_m_Sink_DP_Informator> Local_006bdec0;

extern "C" Local_006bdec0* __fastcall fn_006bdec0(Local_006bdec0* self, int unusedEdx, unsigned int flags)
{
    self->Local_006bdec0::~Local_006bdec0();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
