// =============================================================================
// ProfanityFilter__InitStatics_NetworkServer.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/ProfanityFilter__InitStatics_NetworkServer.cpp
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

#include "Network/Server2008.h"
#include "reflection/reflection.h"
namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 1>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			typename BoundFuncDesc<Class, Function, 1>::Arg1 default1,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(default1)
		{
			declareSignature(arg1Name);
		}

#ifdef SERVER_HEADER_DECLARES_START
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 2>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			typename BoundFuncDesc<Class, Function, 2>::Arg1 default1,
			const char* arg2Name,
			typename BoundFuncDesc<Class, Function, 2>::Arg2 default2,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(default1),
			  default2(default2)
		{
			declareSignature(arg1Name, arg2Name);
		}
#endif
	}
}
#ifdef SERVER_HEADER_DECLARES_START
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, void(int, int), 2> f_start(
	&RBX::Network::Server::start,
	"Start",
	"port",
	0,
	"threadSleepTime",
	20,
	RBX::Reflection::FunctionDescriptor::AnyCaller);
#endif
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, void(int), 1> f_stop(&RBX::Network::Server::stop, "Stop", "blockDuration", 1000, RBX::Reflection::FunctionDescriptor::AnyCaller);   // 00970ef0

RBX::Reflection::SignalDesc<RBX::Network::Server, void(std::string, boost::shared_ptr<RBX::Instance>)> RBX::Network::Server::event_IncommingConnection(
	"IncommingConnection",
	"peer",
	"replicator");
