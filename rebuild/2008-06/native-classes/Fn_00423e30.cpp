// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// hand-written: 00423e30 std::_Tree<_Tset_traits<shared_ptr<Instance>>>::_Insert (callee _Buynode 004238f0 is the shared_ptr<Instance> set; registry label names the G3D Chunk set)
// roc-sym: ?_Insert@?$_Tree@V?$_Tset_traits@V?$shared_ptr@VInstance@RBX@@@boost@@U?$less@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@4@$0A@@std@@@std@@IAE?AViterator@12@_NPAU_Node@?$_Tree_nod@V?$_Tset_traits@V?$shared_ptr@VInstance@RBX@@@boost@@U?$less@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@4@$0A@@std@@@2@ABV?$shared_ptr@VInstance@RBX@@@boost@@@Z
#include <set>
#include <boost/shared_ptr.hpp>
namespace RBX { class Instance; }

template std::_Tree<std::_Tset_traits<boost::shared_ptr<RBX::Instance>, std::less<boost::shared_ptr<RBX::Instance> >, std::allocator<boost::shared_ptr<RBX::Instance> >, false> >::iterator
std::_Tree<std::_Tset_traits<boost::shared_ptr<RBX::Instance>, std::less<boost::shared_ptr<RBX::Instance> >, std::allocator<boost::shared_ptr<RBX::Instance> >, false> >::_Insert(bool, std::_Tree_nod<std::_Tset_traits<boost::shared_ptr<RBX::Instance>, std::less<boost::shared_ptr<RBX::Instance> >, std::allocator<boost::shared_ptr<RBX::Instance> >, false> >::_Node*, const boost::shared_ptr<RBX::Instance>&);
