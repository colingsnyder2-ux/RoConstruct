// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DataModel.h"
#include "reflection/reflection.h"
#include <string>

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 3>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 3>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, const char* arg3Name, typename BoundFuncDesc<Class, Function, 3>::Arg3 default3,
		    Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2(),
		      default3(default3)
		{
			declareSignature(arg1Name, arg2Name, arg3Name);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 3>::declareSignature(
		    const char* arg1Name, const char* arg2Name, const char* arg3Name)
		{
			signature.resultType = &Type::singleton<typename result_type>();
			signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
			signature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);
			signature.addArgument(Name::declare(arg3Name, -1), Type::singleton<typename Arg3>(), default3);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 3>::execute(DescribedBase* instance, Arguments& arguments) const
		{
			Value arg1 = default1;
			arguments.get(1, arg1);
			Value arg2 = default2;
			arguments.get(2, arg2);
			Value arg3 = default3;
			arguments.get(3, arg3);

			Class* o = dynamic_cast<Class*>(instance);
			if (!o)
				throw std::bad_cast();

			call<typename result_type>(o, arguments.returnValue, arg1, arg2, arg3);
		}

		template class BoundFuncDesc<DataModel, std::string(std::string, std::string, bool), 3>;
	}

	// 007f3570: dynamic initializer of the "HttpPost" descriptor (object 00975158; atexit 007fd4f0). INFERRED: the security value 4
	static Reflection::BoundFuncDesc<DataModel, std::string(std::string, std::string, bool), 3> f_httpPost(
	    &DataModel::httpPost, "HttpPost", "url", "data", "synchronous", false,
	    (Reflection::FunctionDescriptor::Security)4);
}
