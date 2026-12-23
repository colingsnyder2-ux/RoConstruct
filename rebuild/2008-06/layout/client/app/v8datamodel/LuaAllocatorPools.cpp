// =============================================================================
// LuaAllocatorPools.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/LuaAllocatorPools.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: template args from the exe's mangled instance() names ($0CA@ = 0x20, $0BA@ = 0x10).
#include <boost/pool/singleton_pool.hpp>
class LuaAllocator;
typedef boost::singleton_pool<LuaAllocator, 32, boost::default_user_allocator_new_delete, boost::details::pool::win32_mutex, 32> LuaPool32;
typedef boost::singleton_pool<LuaAllocator, 16, boost::default_user_allocator_new_delete, boost::details::pool::win32_mutex, 32> LuaPool16;
#pragma auto_inline(off)
void* touch_luapool32_007f5c30() { return LuaPool32::malloc(); }
void* touch_luapool16_007f5c40() { return LuaPool16::malloc(); }
