// =============================================================================
// TSignalInstance_ctor_dtor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/TSignalInstance_ctor_dtor.cpp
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

#include "v8tree/Instance.h"
#include "reflection/signal.h"
#include "util/Name.h"

namespace RBX { namespace Reflection {
		// INFERRED: 004a0150 names SignalDesc3 with arity-3 SignalDescImpl; headers stop at arity 2, so supply the arity-3 impl and
		template<typename CallbackSignature>
		class SignalDescImpl<3, CallbackSignature> : public TSignalDesc<CallbackSignature>
		{
		public:
			class GenericSlotAdapter
			{
				boost::shared_ptr<GenericSlotWrapper> wrapper;
			public:
				GenericSlotAdapter(GenericSlotWrapper*);
				void operator()(
					typename boost::function_traits<CallbackSignature>::arg1_type,
					typename boost::function_traits<CallbackSignature>::arg2_type,
					typename boost::function_traits<CallbackSignature>::arg3_type);
			};
		protected:
			SignalDescImpl(ClassDescriptor& classDescriptor, const char* name) : TSignalDesc(classDescriptor, name) {}
			virtual boost::signals::connection connectGeneric(SignalInstance*, GenericSlotWrapper*, boost::signals::connect_position) const;
		};

		template<typename Class, typename CallbackSignature>
		class SignalDesc3 : public SignalDescImpl<3, CallbackSignature>
		{
		public:
			SignalDesc3(const char* name, const char* arg1name, const char* arg2name, const char* arg3name)
				: SignalDescImpl<3, CallbackSignature>(Class::classDescriptor(), name)
			{
				SignatureDescriptor::Item a1 = {&Name::declare(arg1name, -1), &Type::singleton<boost::function_traits<CallbackSignature>::arg1_type>()};
				signature.arguments.push_back(a1);
				SignatureDescriptor::Item a2 = {&Name::declare(arg2name, -1), &Type::singleton<boost::function_traits<CallbackSignature>::arg2_type>()};
				signature.arguments.push_back(a2);
				SignatureDescriptor::Item a3 = {&Name::declare(arg3name, -1), &Type::singleton<boost::function_traits<CallbackSignature>::arg3_type>()};
				signature.arguments.push_back(a3);
			}
		};

		static SignalDesc3<Instance, void(std::string, int, std::string)> sig_ConnectionFailed("ConnectionFailed", "peer", "code", "reason");
	} }

namespace RBX { namespace Reflection {
		// n22: definitions for the arity-3 specialization declared above (connectGeneric<3> provider).
		// connectGeneric body shape = <1>/<2> specializations (AppUnit480_2008PlayerTemplates.cpp:97-101).
		template<typename CallbackSignature>
		SignalDescImpl<3, CallbackSignature>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* w)
			: wrapper(w) {}

		template<typename CallbackSignature>
		void SignalDescImpl<3, CallbackSignature>::GenericSlotAdapter::operator()(
			typename boost::function_traits<CallbackSignature>::arg1_type a1,
			typename boost::function_traits<CallbackSignature>::arg2_type a2,
			typename boost::function_traits<CallbackSignature>::arg3_type a3)
		{
			std::vector<boost::any> args(3);
			args[0] = a1;
			args[1] = a2;
			args[2] = a3;
			wrapper->execute(args);
		}

		template<typename CallbackSignature>
		boost::signals::connection SignalDescImpl<3, CallbackSignature>::connectGeneric(
			SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<CallbackSignature>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
		}
	} }
