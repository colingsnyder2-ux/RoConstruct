// 00587590: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/ChangeHistoryFactory.cpp"

// INFERRED: 00587590 is a 5-byte jump to RBX::FactoryProduct<class RBX::ChangeHistoryService,class RBX::Instance,RBX::sChangeHistoryService>::~FactoryProduct<class RBX::ChangeHistoryService,class RBX::Instance,RBX::sChangeHistoryService>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_00587590 : RBX::FactoryProduct<class RBX::ChangeHistoryService,class RBX::Instance,RBX::sChangeHistoryService> { ~Thunk_00587590(); };
Thunk_00587590::~Thunk_00587590() {}

// 005a1520: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/SurfaceTool.cpp"

// INFERRED: 005a1520 is a 5-byte jump to RBX::SurfaceTool::~SurfaceTool: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_005a1520 : RBX::SurfaceTool { ~Thunk_005a1520(); };
Thunk_005a1520::~Thunk_005a1520() {}

// 0043d290 ?_Buynode@?$_Tree@V?$_Tmap_traits@PBVClassDescriptor@Reflection@RBX@@V?$vector@V?$shared_ptr@VInstance@RBX@@@b: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "reflection/Metadata.h"
#include "v8tree/Instance.h"
#include "util/Object.h"

template class std::_Tree<std::_Tmap_traits<RBX::Reflection::ClassDescriptor const *,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > >,std::less<RBX::Reflection::ClassDescriptor const *>,std::allocator<std::pair<RBX::Reflection::ClassDescriptor const * const,std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > > >,0> >;

// 00557f50 ??$getset@P8Instance@RBX@@BE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ@?$PropDescripto: explicit template instantiation (generic_templates.py, member form, byte-proved standalone)
#include "reflection/reflection.h"
#include "reflection/property.h"

template std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::GetSet> RBX::Reflection::PropDescriptor<RBX::Instance,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::getset<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > (__thiscall RBX::Instance::*)(void)const >(std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__thiscall RBX::Instance::*)(void)const ,int);

// 004a2030: explicit instantiation of the class the body at 004a2030 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "Network/Server2008.h"

template std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<int >::GetSet> RBX::Reflection::PropDescriptor<class RBX::Network::Server,int>::getset<int (__thiscall RBX::Network::Server::*)(void)const>(int (__thiscall RBX::Network::Server::*)(void)const, int);
