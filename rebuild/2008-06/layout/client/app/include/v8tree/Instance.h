// Instance.h
// Declares AncestorChanged, Instance.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <boost/enable_shared_from_this.hpp>
#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>
#include "util/Guid.h"

namespace RBX {
namespace Network { class Replicator; }
// Original Instance RTTI has GuidItem<Instance> as its primary base.
// Virtual slot follows roc_instance_guid_callback_5e8a3f385d045a38.cpp; the active donor
// Instance stores Guid elsewhere and must not use this candidate yet.
template<class T>
class __declspec(novtable) GuidItem {
    friend class Network::Replicator;
public:
    GuidItem() : registeredGuid(false) {}
    ~GuidItem();
    void registerGuid();
    void unregisterGuid();
    // INFERRED: Replicator item writers 004b47b0/004b8620/004b6d10 call registerGuid (0049bba0) then read the guid inline (`lea ecx,[instance+8]`)
    const Guid& getGuid() const { const_cast<GuidItem*>(this)->registerGuid(); return guid; }
protected:
    virtual void onGuidChanged() {}
    bool registeredGuid;
    Guid guid;
	public:
		// INFERRED: 0049ba80 (cdecl): true with NULL for the null scope Name, else locks the registry mutex (singleton 009705e8 +0x20) and finds the Guid::Data.
		static bool sub_0049ba80(const RBX::Guid::Data& id, T*& item);
		static bool lookupByGuid(const RBX::Guid::Data& id, T*& item); // 0049ba80
		void sub_004b3dd0(const RBX::Guid::Data& data);   // INFERRED: 004b3dd0, placeholder name (identity tier), body byte-proved (Inferred_004b3dd0.cpp)
		void setGuid(const RBX::Guid::Data& data); // 004b3dd0
};
}
#include "util/Object.h"
#include "util/Events.h"
#include "util/Association.h"
#include "util/Utilities.h"
#include "util/Debug.h"
#include "reflection/reflection.h"

class XmlElement;

namespace RBX {
class Instance;
class ServiceProvider;
class IReferenceBinder;
class XmlState;
class Name;
class RaiseDescendentAdded2;
struct ChildAdded;
struct ChildRemoved;
struct DescendantAdded;
struct DescendantRemoving;
struct AncestorChanged {
    Instance* child;
    Instance* oldParent;
    Instance* newParent;
    AncestorChanged(Instance* child, Instance* oldParent, Instance* newParent)
        : child(child), oldParent(oldParent), newParent(newParent) {}
};
class PropertyChanged;
extern const char sInstance[];

// Native hierarchy from RTTI and the existing 004b9bd0 recovered source.
// Inactive until every virtual body, member lifetime and dependent ABI is proven.
class Instance : public boost::enable_shared_from_this<Instance>,
                 public GuidItem<Instance>,
                 public AbstractFactoryProduct<Instance>,
                 public Reflection::Described<Instance, sInstance, Reflection::DescribedBase>,
                 public Debugable,
                 public Notifier<Instance, ChildAdded>,
                 public Notifier<Instance, ChildRemoved>,
                 public Notifier<Instance, DescendantAdded>,
                 public Notifier<Instance, DescendantRemoving>,
                 public Notifier<Instance, AncestorChanged>,
                 public Notifier<Instance, PropertyChanged>,
                 public boost::noncopyable {
    friend class RaiseDescendentAdded2;
public:
    static Reflection::BoundProp<bool, 1> propArchivable;
    static const Reflection::RefPropDescriptor<Instance, Instance> propParent;
    static const Reflection::PropDescriptor<Instance, std::string> desc_Name;
    static Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> event_descendentAdded;
    static Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> event_descendentRemoving;
    static Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> event_ancestryChanged;
    static Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>, const Reflection::PropertyDescriptor*)> event_itemChanged;
    static Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> event_childAdded;     // 00973e90 (registry symbol)
    static Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> event_childRemoved;   // 00973c6c (registry symbol)
    static Reflection::SignalDesc<Instance, void(const Reflection::PropertyDescriptor*)> event_propertyChanged;   // 00973f48 (registry symbol; initializer 007f2bb0 "Changed", "property")
    Instance();
    explicit Instance(const char*);
    virtual ~Instance();
    virtual void setName(const std::string&);
    virtual bool askAddChild(const Instance*) const;
    virtual bool askSetParent(const Instance*) const;
    virtual void onAddListener(Listener<Instance, ChildAdded>*) const;
    virtual void onAddListener(Listener<Instance, DescendantAdded>*) const;
    virtual void onAncestorChanged(const AncestorChanged&);
    virtual void onDescendentAdded(Instance*);
    virtual void onDescendentRemoving(const boost::shared_ptr<Instance>&);
    virtual void onChildAdded(Instance*);
    virtual void onChildRemoving(Instance*);
    virtual void onChildRemoved(Instance*);
    virtual void onLastChildRemoved();
    virtual void readProperty(const XmlElement*, IReferenceBinder&);
    virtual void onServiceProvider(const ServiceProvider*, const ServiceProvider*);
    virtual boost::shared_ptr<Instance> createChild(const Name&);
    const std::string& getName() const { return name; }
    bool isACompat(std::string className); // additive Lua IsA compatibility; non-virtual
    std::string getFullName() const;
    Instance* getParent() const { return parent; }
    // INFERRED: 2007 donor v8tree/Instance.h defines both inline; the recursion keeps an out-of-line copy:
    const Instance* getRootAncestor() const { return parent ? parent->getRootAncestor() : this; }
    Instance* getRootAncestor() { return parent ? parent->getRootAncestor() : this; }
    bool isDescendentOf(const Instance*) const; // 00422ae0
private:
    void predelete();   // 0055b060 ?predelete@Instance@RBX@@AAEXXZ (private, registry symbol)
    static void predelete(Instance*);   // INFERRED: 0055b770 (Deleter::operator() calls it; 2008 mangling CAXPAV12@@Z = private static)
    template<class T> friend class Creatable;   // INFERRED: Creatable<Instance>::Deleter 00405e30 calls the private predelete above
public:
    // 00423700; name provisional
    bool canAcceptChildren(std::vector<boost::shared_ptr<Instance> >::const_iterator,
                           std::vector<boost::shared_ptr<Instance> >::const_iterator);
    size_t numChildren() const
    {
        return children ? children->size() : 0;
    }
    const Instance* getChild(size_t i) const { return (*children)[i].get(); }
    Instance* getChild(size_t i) { return (*children)[i].get(); }
		template<typename Function>
		void visitDescendents(Function func) const
		{
			if (children)
			{
				boost::shared_ptr<const std::vector<boost::shared_ptr<Instance>>> c = children.read();
				std::vector<boost::shared_ptr<Instance>>::const_iterator end = c->end();
				std::vector<boost::shared_ptr<Instance>>::const_iterator iter = c->begin();

				for (; iter != end; iter++)
				{
					func(*iter);
					(*iter)->visitDescendents(func);
				}
			}
		}
    template<typename Function> void visitChildren(Function func) const   // 0044bca0 (void(*)(shared_ptr<Instance>) instance)
    {
        if (children) {
            boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = children.read();
            std::vector<boost::shared_ptr<Instance> >::const_iterator end = c->end();
            for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != end; iter++)
                func(*iter);
        }
    }
    template<class Type> Type* findFirstChildOfType() const {
        if (children) {
            std::vector<boost::shared_ptr<Instance> >::const_iterator end = children->end();
            std::vector<boost::shared_ptr<Instance> >::const_iterator it = children->begin();
            for (; it != end; ++it) {
                if (Type* result = dynamic_cast<Type*>(it->get())) return result;
            }
        }
        return NULL;
    }
    template<class Type> Type* findFirstDescendantOfType() const {
        if (children) {
            std::vector<boost::shared_ptr<Instance> >::const_iterator end = children->end();
            std::vector<boost::shared_ptr<Instance> >::const_iterator it = children->begin();
            for (; it != end; ++it) {
                Instance* child = it->get();
                if (Type* result = dynamic_cast<Type*>(child)) return result;
                if (Type* result = child->findFirstDescendantOfType<Type>()) return result;
            }
        }
        return NULL;
    }
    template<class Function> void for_eachChild(Function func) const {
        if (children) {
            boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > values = children.read();
            std::vector<boost::shared_ptr<Instance> >::const_iterator end = values->end();
            std::vector<boost::shared_ptr<Instance> >::const_iterator it = values->begin();
            for (; it != end; ++it) func(it->get());
        }
    }
    template<class T> const T* getTypedParent() const { return rbx_static_cast<const T*>(parent); }
    template<class T> T* getTypedParent() { return rbx_static_cast<T*>(parent); }
    // INFERRED: noinline + iterative body (as pv-parent/v8tree/Instance.h). The original keeps getTypedRoot<PVInstance> out of
    // line at 005836d0 (registry: decorated-signature + unique-body) as a dynamic_cast loop (mov esi,eax; jne back); the donor's
    // recursive form compiles to a self tail-jmp (0.68 vs original without asserts), this form to 1.00 (heap5 objcmp).
    template<class T> __declspec(noinline) const T* getTypedRoot() const {
        RBXASSERT(dynamic_cast<const T*>(this));
        const Instance* current = this;
        const T* typedParent = dynamic_cast<const T*>(current->parent);
        while (typedParent) { current = typedParent; typedParent = dynamic_cast<const T*>(current->parent); }
        return static_cast<const T*>(current);
    }
    template<class T> const T* queryTypedParent() const { return dynamic_cast<T*>(parent); }
    template<class T> T* queryTypedParent() { return dynamic_cast<T*>(parent); }
    bool canAddChild(const Instance*) const;
    void setParent(Instance*);
    int findChildIndex(const Instance* child) const;   // INFERRED name (00558ac0): index of child in the children vector
    void setParent2(boost::shared_ptr<Instance> instance) { setParent(instance.get()); } // INFERRED: donor inline, out of line copy 004ab530
    bool isAncestorOf(const Instance*) const;   // 004c9c50
    static void signalDescendentRemoving(const boost::shared_ptr<Instance>&, Instance*, Instance*);   // 00558370
    static void signalDescendentAdded(Instance*, Instance*, Instance*);   // 00558220
    bool contains(const Instance*) const;
    void promoteChildren();
    void removeAllChildren();
    boost::shared_ptr<Instance> clone();  // ?clone@Instance@RBX@@QAE?AV?$shared_ptr@VInstance@RBX@@@boost@@XZ
    void remove();  // ?remove@Instance@RBX@@QAEXXZ
    struct AnchorAction { bool value; };  // provisional layout: nested struct passed by value below
    void applyAnchoredToChildren(AnchorAction);  // ?applyAnchoredToChildren@Instance@RBX@@QAEXUAnchorAction@12@@Z
    bool canSetParent(const Instance*) const; // 0041f390
    void raisePropertyChanged(const Reflection::PropertyDescriptor& descriptor); // 0040db00
    std::string getClassNameStr() const;
    Instance* findFirstChildByName(const std::string&) const;
    Instance* findFirstChildByNameRecursive(const std::string&) const;   // INFERRED: 005581b0 (header gap; no registry name; called by findFirstChildByName2 00558970)
    Instance* findFirstChildByClassName(std::string) const; // 0046ae30; name provisional.
    // Lua-bound wrappers of the reflection function descriptors (initializers 007f2910..007f2a30). INFERRED names:
    // donor tools/rbxgs include/v8tree/Instance.h (inline there; the 2008-06 binary has out-of-line bodies).
    boost::shared_ptr<Instance> findFirstChildByName2(std::string findName, bool recursive);   // registry symbol
    boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > getChildren2();   // 005580e0
    bool isDescendentOf2(boost::shared_ptr<Instance> ancestor);   // 00557890
    bool isAncestorOf2(boost::shared_ptr<Instance> descendent);   // 00557640
private:
    void readChild(const ::XmlElement*, IReferenceBinder&);
    void writeProperties(::XmlElement*) const;
public:
    void readProperties(const ::XmlElement*, IReferenceBinder&);   // INFERRED: 00557920 (header gap; registry ?readProperties@Instance@RBX@@QAEX...)
    void read(const ::XmlElement*, IReferenceBinder&);             // INFERRED: 0055b6f0 (header gap; registry ?read@Instance@RBX@@QAEX..., non-virtual)
    void readChildren(const ::XmlElement*, IReferenceBinder&);
    void writeChildren(::XmlElement*);
    virtual XmlElement* write();
    virtual void onChildChanged(Instance*, const PropertyChanged&);

    Association<Instance> assoc;
    Instance* parent;
    CopyOnWrite<std::vector<boost::shared_ptr<Instance> > > children;
    std::string name;
    bool archivable;
};
}
