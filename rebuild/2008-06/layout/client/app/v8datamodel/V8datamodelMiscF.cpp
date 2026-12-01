// 00577630 / 00577670: boost::function invokers for bound string(*)(string) and string(*)(string,string),
// instantiated by DataModel.cpp (library rbxgs v8datamodel/DataModel.cpp).
#include <string>
#include <boost/bind.hpp>
#include <boost/function.hpp>

typedef boost::_bi::bind_t<
    std::string,
    std::string (__cdecl*)(std::string),
    boost::_bi::list1<boost::_bi::value<std::string> > > RbxBindStr1;
typedef boost::_bi::bind_t<
    std::string,
    std::string (__cdecl*)(std::string, std::string),
    boost::_bi::list2<boost::_bi::value<std::string>, boost::_bi::value<std::string> > > RbxBindStr2;

template struct boost::detail::function::void_function_obj_invoker0<RbxBindStr1, void>;
template struct boost::detail::function::void_function_obj_invoker0<RbxBindStr2, void>;

// 2008-06 boost::function0<void> holding bind(string(*)(string), string): invoke thunks 00577630 / 00577670.

std::string rbxStringFnA(std::string s);
std::string rbxStringFnB(std::string s);

void assignStringBindA(boost::function0<void>& f, const std::string& s)
{
	f = boost::bind(&rbxStringFnA, s);
}

void assignStringBindB(boost::function0<void>& f, const std::string& s)
{
	f = boost::bind(&rbxStringFnB, s);
}
