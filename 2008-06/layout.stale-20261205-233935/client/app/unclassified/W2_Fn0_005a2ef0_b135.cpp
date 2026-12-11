// =============================================================================
// W2_Fn0_005a2ef0_b135.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/W2_Fn0_005a2ef0_b135.cpp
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

#pragma include_alias(<boost/function.hpp>, <roc_espeon_boost135functionheader672dcef995494068.cpp>)
#pragma include_alias(<boost/function/function0.hpp>, <roc_espeon_boost135functionheader57405a50c9beea11.cpp>)
#pragma include_alias(<boost/function/function1.hpp>, <roc_espeon_boost135functionheader54de262102ae7bc4.cpp>)
#pragma include_alias(<boost/function/function10.hpp>, <roc_espeon_boost135functionheader25854fd9e87eca57.cpp>)
#pragma include_alias(<boost/function/function2.hpp>, <roc_espeon_boost135functionheaderab3c4a9a8a29aee5.cpp>)
#pragma include_alias(<boost/function/function3.hpp>, <roc_espeon_boost135functionheader1d11d6b5b76997d8.cpp>)
#pragma include_alias(<boost/function/function4.hpp>, <roc_espeon_boost135functionheaderb9d89fa9f73a18fe.cpp>)
#pragma include_alias(<boost/function/function5.hpp>, <roc_espeon_boost135functionheaderc126e05698a03109.cpp>)
#pragma include_alias(<boost/function/function6.hpp>, <roc_espeon_boost135functionheader051609ba2d0c0985.cpp>)
#pragma include_alias(<boost/function/function7.hpp>, <roc_espeon_boost135functionheadere4e8b3783b4f4a3b.cpp>)
#pragma include_alias(<boost/function/function8.hpp>, <roc_espeon_boost135functionheader69f3516c99152e9d.cpp>)
#pragma include_alias(<boost/function/function9.hpp>, <roc_espeon_boost135functionheader91b96edc0e30e1e0.cpp>)
#pragma include_alias(<boost/function/function_base.hpp>, <roc_espeon_boost135functionheadera464fc73794f4fe5.cpp>)
#pragma include_alias(<boost/function/function_template.hpp>, <roc_espeon_boost135functionheader95fb4a51a884f45f.cpp>)
#pragma include_alias(<boost/function/detail/function_iterate.hpp>, <roc_espeon_boost135functionheader40cdef22debfc2b9.cpp>)
#pragma include_alias(<boost/function/detail/maybe_include.hpp>, <roc_espeon_boost135functionheaderb080037d4ec60e6a.cpp>)
#pragma include_alias(<boost/function/detail/prologue.hpp>, <roc_espeon_boost135functionheader1f7a0a92d6d4d42d.cpp>)
#include <string>
#include <vector>
#include <ostream>
#include <stddef.h>
#include <boost/shared_ptr.hpp>
#include <boost/noncopyable.hpp>
#include <boost/enable_shared_from_this.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
namespace RBX
{
class Name { public: static const Name& lookup(const std::string& sName); };
struct Instance;struct XmlElement;struct IReferenceBinder;struct ServiceProvider;
struct Guid:boost::noncopyable {struct Data {const Name*scope;int index;};Data data;};
template<class T>struct GuidItem {virtual ~GuidItem();bool registeredGuid;Guid guid;static bool lookupByGuid(const Guid::Data&,T*&);};
struct Object {virtual ~Object();};template<class T>struct Creatable:Object{};
template<class T>struct AbstractFactoryProduct:Creatable<T> {virtual const Name&getClassName()const=0;};
namespace Reflection
{
struct PropertyDescriptor;struct SignalSource {virtual ~SignalSource();void*signals;};
struct DescribedBase:SignalSource {void*descriptor;};
}
struct Debugable {virtual void dump(std::ostream&);};
struct RaiseRange;
template<class T,class Event>struct Listener;
template<class T,class Event>struct Notifier {
 virtual ~Notifier();std::vector<Listener<T,Event>*>listeners;RaiseRange*range;
 virtual void onAddListener(Listener<T,Event>*)const;virtual void onRemoveListener(Listener<T,Event>*)const;
};
struct ChildAdded;struct ChildRemoved;struct DescendentAdded;struct DescendentRemoving;struct PropertyChanged;struct AncestorChanged;
template<class T>struct Association {struct Item;std::vector<Item*>items;};
template<class T>struct CopyOnWrite:boost::noncopyable {boost::shared_ptr<T>object;};
struct Instance:GuidItem<Instance>,AbstractFactoryProduct<Instance>,Reflection::DescribedBase,Debugable,
 Notifier<Instance,ChildAdded>,Notifier<Instance,ChildRemoved>,Notifier<Instance,DescendentAdded>,Notifier<Instance,DescendentRemoving>,Notifier<Instance,AncestorChanged>,Notifier<Instance,PropertyChanged>,boost::enable_shared_from_this<Instance>,boost::noncopyable {
 virtual ~Instance();virtual void setName(const std::string&);
 virtual bool askAddChild(const Instance*)const;virtual bool askSetParent(const Instance*)const;
 virtual void onAncestorChanged(const AncestorChanged&);virtual void onDescendentAdded(Instance*);virtual void onDescendentRemoving(const boost::shared_ptr<Instance>&);
 virtual void onChildAdded(Instance*);virtual void onChildRemoving(Instance*);virtual void onChildRemoved(Instance*);virtual void onLastChildRemoved();
 virtual void readProperty(const XmlElement*,IReferenceBinder&);virtual void onServiceProvider(const ServiceProvider*,const ServiceProvider*);virtual boost::shared_ptr<Instance>createChild(const Name&);virtual XmlElement*write();virtual void onChildChanged(
     Instance*,
     const PropertyChanged&);
 Association<Instance>assoc;Instance*parent;CopyOnWrite<std::vector<boost::shared_ptr<Instance> > >children;std::string name;bool archivable;
 Instance* getParent() const {return parent;}
};
}
namespace RBX
{
namespace Profiling {class Profiler;class CodeProfiler;}
namespace Stats
{
// Native Stats::Item fields and interface. Constructor calls0045ebe0;
// all Instance base subobjects are the previously proved2008 hierarchy.
class Item : public Instance {
protected:
 double val;
 std::string sValue;
 virtual void update() {}
 virtual bool askAddChild(const Instance*) const;
public:
 Item();
 virtual const Name& getClassName() const;
 Item* createChildItem(const char*);
 template<class T> Item* createChildItem(const char*,boost::function0<T>);
 Item* createBoundChildItem(const Profiling::Profiler&);
};
}
template<class T> struct statsPtr { T* px; T& operator*() const { return *px; } };
struct StatsSleepView { char pad[0x1e0]; statsPtr<Profiling::Profiler> p1e0, p1e4, p1e8; };
template<class T> const T& statsField(const void* p,unsigned offset) {
 return *reinterpret_cast<const T*>(static_cast<const char*>(p)+offset);
}
} // close prelude namespace RBX
namespace RBX
{
struct AutoJoin;struct AutoDestroy;
class StatsWorldView : public Notifier<StatsWorldView,AutoJoin>, public Notifier<StatsWorldView,AutoDestroy> {public:
 int numPrimitives()const;
};
typedef char stats_world_pmf2[sizeof(int (StatsWorldView::*)()const)==8?1:-1];
}
typedef boost::_bi::bind_t<int, boost::_mfi::cmf0<int, RBX::StatsWorldView>,
    boost::_bi::list1<boost::_bi::value<const RBX::StatsWorldView*> > > SWVBind;
typedef boost::function0<int, std::allocator<boost::function_base> > Fn0;

Fn0 make_005a2ef0(SWVBind b) { return Fn0(b); }
Fn0 make2_005a2ef0(SWVBind b) { return Fn0(b); }
Fn0 make3_005a2ef0(SWVBind b) { return Fn0(b); }
Fn0 make4_005a2ef0(SWVBind b) { return Fn0(b); }
