// 0056ab60: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../../../native-classes/Boostnamed_slot_map.cpp"

// INFERRED: 0056ab60 is a 5-byte jump to std::_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0>::~_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_0056ab60 : std::_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0> { ~Thunk_0056ab60(); };
Thunk_0056ab60::~Thunk_0056ab60() {}

// 2008-06 native Boostnamed_slot_map (inactive): upstream tools/libs/boost_1_34_1/libs/signals/src/named_slot_map.cpp, verbatim.
// Boost.Signals library

// Copyright Douglas Gregor 2001-2004. Use, modification and
// distribution is subject to the Boost Software License, Version
// 1.0. (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

// For more information, see http://www.boost.org

#define BOOST_SIGNALS_SOURCE

#include <boost/signals/detail/named_slot_map.hpp>
#include <cassert>
#include <map>
#include <list>
#include <typeinfo>

namespace boost { namespace BOOST_SIGNALS_NAMESPACE { namespace detail {

typedef std::list<connection_slot_pair> group_list;
typedef group_list::iterator slot_pair_iterator;
typedef std::map<stored_group, group_list, compare_type> slot_container_type;
typedef slot_container_type::iterator group_iterator;
typedef slot_container_type::const_iterator const_group_iterator;


#if BOOST_WORKAROUND(_MSC_VER, <= 1400)
void named_slot_map_iterator::decrement() { assert(false); }
void named_slot_map_iterator::advance(difference_type) { assert(false); }
#endif










} } }
