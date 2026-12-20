// =============================================================================
// BoostSlot_SignalDescImpl_CoordinateFrame.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/BoostSlot_SignalDescImpl_CoordinateFrame.cpp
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

// INFERRED: std::allocator<void> (signal path: caller 00639d10) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "G3D/CoordinateFrame.h"
typedef RBX::Reflection::SignalDescImpl<1,void (G3D::CoordinateFrame)>::GenericSlotAdapter F;
// STOPGAP: explicit instantiation of boost::function1<void, G3D::CoordinateFrame, std::allocator< ctor removed (VC9 C2770/C3190); see helper at end of unit.

// STOPGAP (not in the 2008 binary): implicit instantiation of the function ctor(s) above (VC9 C2770/C3190).
void Func_00638ef0_instantiateCtors(const void* p0)
{
	boost::function1<void, G3D::CoordinateFrame, std::allocator<void> > a0(*static_cast<const F*>(p0));
}
