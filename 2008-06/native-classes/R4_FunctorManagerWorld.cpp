// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// Recovered: boost::function functor_manager for bind(&World::<float getter>, const World*) 005a1220 (typeid 0094b7c8,
// bind_t<float,cmf0<float,World>,list1<value<const World*>>>) and the int getter variant 005a12a0 (typeid 0094b8c8). Types from RTTI registry names.
#include <boost/function.hpp>
#include <boost/bind.hpp>
namespace RBX { class World; }
typedef boost::_bi::bind_t<float, boost::_mfi::cmf0<float, RBX::World>, boost::_bi::list1<boost::_bi::value<const RBX::World*> > > R4BindF;
typedef boost::_bi::bind_t<int, boost::_mfi::cmf0<int, RBX::World>, boost::_bi::list1<boost::_bi::value<const RBX::World*> > > R4BindI;
template struct boost::detail::function::functor_manager<R4BindF, std::allocator<boost::function_base> >;
template struct boost::detail::function::functor_manager<R4BindI, std::allocator<boost::function_base> >;
