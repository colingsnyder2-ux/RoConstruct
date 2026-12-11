// =============================================================================
// ScriptContext__Unit_005b03b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptContext__Unit_005b03b0.cpp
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

#include <boost/function.hpp>
#include <boost/bind.hpp>
struct lua_State;
unsigned noArguments();void noResults();
struct ScriptContext{typedef boost::function1<unsigned,lua_State*> Push;typedef boost::function2<void,lua_State*,unsigned> Read;void execute(int,const char*,const char*,Push,Read);void execute(int,const char*,const char*);};
void ScriptContext::execute(int identity,const char* script,const char* name){execute(identity,script,name,boost::bind(&noArguments),boost::bind(&noResults));}
