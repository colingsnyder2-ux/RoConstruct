// =============================================================================
// client__AppUnit4A0ClientDescriptors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/client__AppUnit4A0ClientDescriptors.cpp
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

#include "Network/Client2008.h"
#include <boost/shared_ptr.hpp>
#include <string>
#include <typeinfo>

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

		// BoundFuncDesc<C, F, 4> members reflection/reflection.h declares without a body.
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 4>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 4>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			const char* arg2Name,
			const char* arg3Name,
			typename BoundFuncDesc<Class, Function, 4>::Arg3 default3,
			const char* arg4Name,
			typename BoundFuncDesc<Class, Function, 4>::Arg4 default4,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(),
			  default2(),
			  default3(default3),
			  default4(default4)
		{
			declareSignature(arg1Name, arg2Name, arg3Name, arg4Name);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 4>::declareSignature(const char* arg1Name, const char* arg2Name,
			const char* arg3Name, const char* arg4Name)
		{
			signature.resultType = &Type::singleton<typename result_type>();
			signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
			signature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);
			signature.addArgument(Name::declare(arg3Name, -1), Type::singleton<typename Arg3>(), default3);
			signature.addArgument(Name::declare(arg4Name, -1), Type::singleton<typename Arg4>(), default4);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 4>::execute(DescribedBase* instance, Arguments& arguments) const
		{
			Value arg1 = default1;
			arguments.get(1, arg1);
			Value arg2 = default2;
			arguments.get(2, arg2);
			Value arg3 = default3;
			arguments.get(3, arg3);
			Value arg4 = default4;
			arguments.get(4, arg4);

			Class* o = dynamic_cast<Class*>(instance);
			if (!o)
				throw std::bad_cast();

			(o->*function)(arg1.convert<typename Arg1>(), arg2.convert<typename Arg2>(), arg3.convert<typename Arg3>(),
				arg4.convert<typename Arg4>());
		}
	}
}

typedef RBX::Network::Client NetworkClient;

template RBX::Reflection::SignalDesc<NetworkClient, void(std::string, boost::shared_ptr<RBX::Instance>)>::SignalDesc(
	const char*, const char*, const char*);
template RBX::Reflection::SignalDesc<NetworkClient, void(std::string)>::SignalDesc(const char*, const char*);
template RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4>::BoundFuncDesc(
	void (NetworkClient::*)(std::string, int, int, int), const char*, const char*, const char*, const char*, int,
	const char*, int, RBX::Reflection::FunctionDescriptor::Security);
template void RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4>::execute(
	RBX::Reflection::DescribedBase*, RBX::Reflection::FunctionDescriptor::Arguments&) const;
template RBX::Reflection::BoundFuncDesc<NetworkClient, void(int), 1>::BoundFuncDesc(void (NetworkClient::*)(int),
	const char*, const char*, int, RBX::Reflection::FunctionDescriptor::Security);
template void RBX::Reflection::BoundFuncDesc<NetworkClient, void(int), 1>::execute(RBX::Reflection::DescribedBase*,
	RBX::Reflection::FunctionDescriptor::Arguments&) const;

// 007f1b60 (object 00970be8; atexit 007fbb60): the "Connect" descriptor. INFERRED: argument names from the donor Client.cpp
static RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4> f_connect(&NetworkClient::connect, "Connect",
	"server", "serverPort", "clientPort", 0, "threadSleepTime", 30, RBX::Reflection::FunctionDescriptor::AnyCaller);
