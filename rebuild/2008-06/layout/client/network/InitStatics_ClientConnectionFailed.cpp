// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"
#include "reflection/signal.h"
#include "util/Name.h"

namespace RBX { namespace Reflection {
		// INFERRED: reflection/signal.h stops at two arguments; the binary's RTTI names SignalDescImpl<3, void(std::string, int, std::string)>.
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

		// 004a0150 constructor: name and three argument names
		template<typename Class>
		class SignalDesc<Class, void(std::string, int, std::string)> : public SignalDescImpl<3, void(std::string, int, std::string)>
		{
			typedef void CallbackSignature(std::string, int, std::string);
		public:
			SignalDesc(const char* name, const char* arg1name, const char* arg2name, const char* arg3name)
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

#include "Network/Client2008.h"

// 00970bb4 (dynamic initializer 007f1c20)
RBX::Reflection::SignalDesc<RBX::Network::Client, void(std::string, int, std::string)> RBX::Network::Client::event_ConnectionFailed(
	"ConnectionFailed", "peer", "code", "reason");
