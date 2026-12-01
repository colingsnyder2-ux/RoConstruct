// 2008-06 native Minedxtp1122sharedmfcroccodexpendingvisiblereadonly28fdcf6581cac7d7 (inactive): mined exact source xtp-11.2.2-shared-mfc roc_codex_pending_visible_readonly_28fdcf6581cac7d7.cpp, verbatim.
#ifndef _CPPUNWIND
#define _CPPUNWIND 1
#endif
#define _AFXDLL 1
#define _XTP_STATICLINK 1
#include <afxwin.h>
#include <afxext.h>
#include <XTToolkitPro.h>
#include <map>
#include <set>
#include <intrin.h>
#include <typeinfo>
#include <stdexcept>

namespace boost {namespace detail {
class sp_counted_base {
 sp_counted_base(const sp_counted_base&);
 sp_counted_base&operator=(const sp_counted_base&);
 long use_count_,weak_count_;
public:
 sp_counted_base():use_count_(1),weak_count_(1){}
 virtual ~sp_counted_base(){}
 virtual void dispose()=0;
 virtual void destroy(){delete this;}
 virtual void*get_deleter(const std::type_info&)=0;
 void add_ref_copy(){_InterlockedIncrement(&use_count_);}
 void weak_release(){if(_InterlockedDecrement(&weak_count_)==0)destroy();}
 void release(){if(_InterlockedDecrement(&use_count_)==0){dispose();weak_release();}}
};
class shared_count {
 sp_counted_base*pi_;
public:
 shared_count():pi_(0){}
 shared_count(const shared_count&r):pi_(r.pi_){if(pi_)pi_->add_ref_copy();}
 shared_count&operator=(shared_count const&r){sp_counted_base*tmp=r.pi_;if(tmp!=pi_){if(tmp!=0)tmp->add_ref_copy();if(pi_!=0)pi_->release();pi_=tmp;}return*this;}
 ~shared_count(){if(pi_)pi_->release();}
 friend inline bool operator<(shared_count const&a,shared_count const&b){return std::less<sp_counted_base*>()(a.pi_,b.pi_);}
};
}
template<class T>class shared_ptr {
 T*px;detail::shared_count pn;
public:
 shared_ptr():px(0),pn(){}
 shared_ptr(const shared_ptr&r):px(r.px),pn(r.pn){}
 template<class Y>shared_ptr(const shared_ptr<Y>&r):px(r.px),pn(r.pn){}
 T*get()const{return px;}
 template<class Y>bool _internal_less(shared_ptr<Y>const&r)const{return pn<r.pn;}
 template<class Y>friend class shared_ptr;
};
}
namespace boost {template<class T,class U>inline bool operator<(shared_ptr<T>const&a,shared_ptr<U>const&b){return a._internal_less(b);}}
namespace boost {namespace noncopyable_ {class noncopyable {protected:noncopyable(){}~noncopyable(){}private:noncopyable(const noncopyable&);const noncopyable&operator=(const noncopyable&);};}typedef noncopyable_::noncopyable noncopyable;
class condition;struct xtime;
class thread_exception:public std::exception {protected:thread_exception();thread_exception(int);public:~thread_exception()throw();int native_error()const;private:int m_sys_err;};
class lock_error:public thread_exception {public:lock_error();lock_error(int);~lock_error()throw();virtual const char*what()const throw();};
namespace detail {namespace thread {
template <typename Mutex>
class lock_ops : private noncopyable
{
private:
    lock_ops() { }

public:
    typedef typename Mutex::cv_state lock_state;

    static void lock(Mutex& m)
    {
        m.do_lock();
    }
    static bool trylock(Mutex& m)
    {
        return m.do_trylock();
    }
    static bool timedlock(Mutex& m, const xtime& xt)
    {
        return m.do_timedlock(xt);
    }
    static void unlock(Mutex& m)
    {
        m.do_unlock();
    }
    static void lock(Mutex& m, lock_state& state)
    {
        m.do_lock(state);
    }
    static void unlock(Mutex& m, lock_state& state)
    {
        m.do_unlock(state);
    }
};

template <typename Mutex>
class scoped_lock : private noncopyable
{
public:
    typedef Mutex mutex_type;

    explicit scoped_lock(Mutex& mx, bool initially_locked=true)
        : m_mutex(mx), m_locked(false)
    {
        if (initially_locked) lock();
    }
    ~scoped_lock()
    {
        if (m_locked) unlock();
    }

    void lock()
    {
        if (m_locked) throw lock_error();
        lock_ops<Mutex>::lock(m_mutex);
        m_locked = true;
    }
    void unlock()
    {
        if (!m_locked) throw lock_error();
        lock_ops<Mutex>::unlock(m_mutex);
        m_locked = false;
    }

    bool locked() const { return m_locked; }
    operator const void*() const { return m_locked ? this : 0; }

private:
    friend class boost::condition;

    Mutex& m_mutex;
    bool m_locked;
};

}}class recursive_mutex:private noncopyable {public:friend class detail::thread::lock_ops<recursive_mutex>;typedef detail::thread::scoped_lock<recursive_mutex> scoped_lock;recursive_mutex();~recursive_mutex();private:typedef std::size_t cv_state;void do_lock();void do_unlock();void do_lock(cv_state&);void do_unlock(cv_state&);void*m_mutex;bool m_critical_section;unsigned long m_count;};}

namespace RBX {class Instance;class PropertyChanged;struct ChildAdded;struct ChildRemoved;namespace Reflection {class ClassDescriptor;}
template<class C,class E>class __declspec(novtable) Listener {protected:virtual void onEvent(const C*,E)=0;Listener&operator=(const Listener&);virtual~Listener(){}};
}

namespace RBX {class DataModel;class Selection;}
class CRobloxTreeCtrlNode;
class CRobloxTreeCtrl:public CXTTreeCtrl {
public:
 virtual RBX::Selection*getSelection()=0;
 virtual boost::shared_ptr<RBX::DataModel>getDataModel()=0;
 virtual void onNodeCreated(CRobloxTreeCtrlNode*)=0;
 virtual void onNodeChanged(CRobloxTreeCtrlNode*)=0;
 virtual void onNodeDeleted(CRobloxTreeCtrlNode*)=0;
 virtual void refreshTree();
 CRobloxTreeCtrlNode*root;
 std::map<RBX::Instance*,CRobloxTreeCtrlNode*>nodes;
 bool changing;
 CImageList images;
 boost::recursive_mutex mutex;
};
struct NativeTreeWriteGuard {
 boost::shared_ptr<boost::recursive_mutex>mutex;
 boost::recursive_mutex::scoped_lock*lock;
 NativeTreeWriteGuard(boost::shared_ptr<const RBX::DataModel>);
 ~NativeTreeWriteGuard();
};
extern int nativeTreeSortPriority(RBX::Instance*);
class CRobloxTreeCtrlNode:
 public RBX::Listener<RBX::Instance,RBX::PropertyChanged>,
 public RBX::Listener<RBX::Instance,RBX::ChildAdded>,
 public RBX::Listener<RBX::Instance,RBX::ChildRemoved> {
public:
 boost::shared_ptr<RBX::Instance>instance;
 std::map<RBX::Instance*,CRobloxTreeCtrlNode*>children;
 std::set<CRobloxTreeCtrlNode*>removedChildren;
 bool expanded:1;
 bool expandedOnce:1;
 bool changing;
 CRobloxTreeCtrl*tree;
 CRobloxTreeCtrlNode*parent;
 std::set<boost::shared_ptr<RBX::Instance> >pendingChildren;
 HTREEITEM item;
 int priority;
 const RBX::Reflection::ClassDescriptor*descriptor;
 CRobloxTreeCtrlNode(CRobloxTreeCtrlNode*,boost::shared_ptr<RBX::Instance>,CRobloxTreeCtrl*);
 virtual~CRobloxTreeCtrlNode();
 virtual void onEvent(const RBX::Instance*,RBX::PropertyChanged);
 virtual void onEvent(const RBX::Instance*,RBX::ChildAdded);
 virtual void onEvent(const RBX::Instance*,RBX::ChildRemoved);
 virtual void updateSelection();
 virtual void createItem();
 virtual void updateExpansion(int);
 virtual void getDisplayInfo(NMTVDISPINFOA*);
 virtual HTREEITEM insertItem();
 __declspec(noalias) __declspec(noinline) CRobloxTreeCtrlNode* findChild(const boost::shared_ptr<RBX::Instance>&);
 void prepareTreeItem();void updateTreeItem();void finishTreeItem();
};

struct NativeScopedFlag {
 bool&flag;bool previous;
 NativeScopedFlag(bool&v,bool value):flag(v){previous=v;v=value;}
 ~NativeScopedFlag(){flag=previous;}
};
class NativeSelectionTimer:public CRobloxTreeCtrl {
public:char nativeGapD0[16];bool flagE0;bool flagE1;std::set<boost::shared_ptr<RBX::Instance> > pendingRoots;void refreshPending();void onTimer(UINT_PTR);__declspec(noalias) __declspec(noinline) CRobloxTreeCtrlNode*findNode(const boost::shared_ptr<RBX::Instance>&);void processPendingRoots();
};
void NativeSelectionTimer::onTimer(UINT_PTR argument){
 CRobloxTreeCtrlNode*selected=0;
 typedef std::set<CRobloxTreeCtrlNode*> DirtyNodes;
 DirtyNodes&dirty=*reinterpret_cast<DirtyNodes*>(reinterpret_cast<char*>(this)+0x104);
 boost::detail::thread::lock_ops<boost::recursive_mutex>::lock(mutex);
 if(dirty.size()>0)selected=*dirty.begin();
 boost::detail::thread::lock_ops<boost::recursive_mutex>::unlock(mutex);
 if(selected){
  NativeScopedFlag outer(*reinterpret_cast<bool*>(reinterpret_cast<char*>(this)+0xe1),true);
  selected->prepareTreeItem();
  selected->updateSelection();
  {NativeScopedFlag inner(*reinterpret_cast<bool*>(reinterpret_cast<char*>(this)+0xe0),true);selected->updateTreeItem();}
  selected->finishTreeItem();
  {boost::recursive_mutex::scoped_lock lock(mutex);if(selected->pendingChildren.empty())onNodeDeleted(selected);}
 }
 refreshPending();
 CXTTreeCtrl::OnTimer(argument);
}

typedef char pending_offset[offsetof(NativeSelectionTimer,pendingRoots)==0xe4?1:-1];


// 00426100: metadata filter, mutex-protected child map, construct and create absent child.
class PendingMetadata {public:int priority();};
class PendingRegistry {public:PendingMetadata*lookup(const RBX::Reflection::ClassDescriptor*,bool);};
extern boost::shared_ptr<PendingRegistry> __cdecl pendingRegistry();
CRobloxTreeCtrlNode* CRobloxTreeCtrlNode::findChild(const boost::shared_ptr<RBX::Instance>& item){
 boost::shared_ptr<PendingRegistry> info=pendingRegistry();
 const RBX::Reflection::ClassDescriptor* desc=*reinterpret_cast<const RBX::Reflection::ClassDescriptor*const*>(reinterpret_cast<const char*>(item.get())+0x1c);
 PendingMetadata* metadata=info.get()->lookup(desc,true);
 if(!metadata||metadata->priority()<0)return 0;
 {
  boost::recursive_mutex::scoped_lock lock(tree->mutex);
  std::map<RBX::Instance*,CRobloxTreeCtrlNode*>::iterator it=children.find(item.get());
  if(it!=children.end())return it->second;
 }
 CRobloxTreeCtrlNode* node=new CRobloxTreeCtrlNode(this,item,tree);
 node->createItem();
 return node;
}

// 00426780: mutex-protected nodes.find, recursive parent lookup, then 00426100.
extern boost::shared_ptr<RBX::Instance> __cdecl nativeTreeShared(RBX::Instance*);
CRobloxTreeCtrlNode* NativeSelectionTimer::findNode(const boost::shared_ptr<RBX::Instance>& item){
 if(!item.get())return 0;
 {
  boost::recursive_mutex::scoped_lock lock(mutex);
  std::map<RBX::Instance*,CRobloxTreeCtrlNode*>::iterator it=nodes.find(item.get());
  if(it!=nodes.end())return it->second;
 }
 RBX::Instance* parent=*reinterpret_cast<RBX::Instance*const*>(reinterpret_cast<const char*>(item.get())+0x104);
 CRobloxTreeCtrlNode* parentNode=findNode(nativeTreeShared(parent));
 if(!parentNode)return 0;
 return parentNode->findChild(item);
}

void NativeSelectionTimer::processPendingRoots(){
 for(int i=0;i<10;++i){
  boost::shared_ptr<RBX::Instance> item;
  {
   boost::recursive_mutex::scoped_lock lock(mutex);
   std::set<boost::shared_ptr<RBX::Instance> >::iterator it=pendingRoots.begin();
   if(it==pendingRoots.end())
    return;
   item=*it;
   pendingRoots.erase(it);
  }
  findNode(item);
 }
}

// INFERRED: 0x0069ffae is a linker import thunk (jmp [__imp_...]) into rgmain.dll.
// The real body lives in rgmain.dll. This forwarder is a tail call through a
// dllimport member with the same thiscall signature, so /O2 emits a bare
// "jmp dword ptr [__imp_...]". The import symbol name is a codegen analog only.
namespace Ogre {
class MovableObjectFactory;

class __declspec(dllimport) MovableObjectImport {
public:
    void _notifyCreator(MovableObjectFactory* fact);
};

class MovableObject {
public:
    virtual void _notifyCreator(MovableObjectFactory* fact);
};

void MovableObject::_notifyCreator(MovableObjectFactory* fact)
{
    reinterpret_cast<MovableObjectImport*>(this)->_notifyCreator(fact);
}
}

// 0069fd02 is an import thunk: a single "jmp dword ptr [0x804468]" to the imported
// Ogre::Node::getWorldOrientation. There is no body to recover.
// INFERRED: no Ogre headers are available, so Ogre::Node and Ogre::Quaternion are declared minimally here.
// INFERRED: the previous draft's __fastcall pointer forced "xor edx, edx". To keep ecx (this) untouched and
// emit no extra instructions, the thunk is modelled as a tail call to a __thiscall dllimport member.

namespace Ogre
{
	class Quaternion;

	// INFERRED: stand-in for the imported __thiscall member (IAT slot 0x804468). The real import is
	// Ogre::Node::getWorldOrientation, which cannot be declared dllimport inside the class it is defined in.
	class NodeImport
	{
	public:
		__declspec(dllimport) const Quaternion& getWorldOrientation() const;
	};

	class Node
	{
	public:
		virtual const Quaternion& getWorldOrientation() const;
	};
}

const Ogre::Quaternion& Ogre::Node::getWorldOrientation() const
{
	return reinterpret_cast<const Ogre::NodeImport*>(this)->getWorldOrientation();
}
