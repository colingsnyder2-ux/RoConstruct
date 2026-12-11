// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /D_SECURE_SCL=0
#include <map>
struct Desc { bool isA(const Desc* other) const; };
const Desc* getDesc();

struct A { char pad[0x1c]; };
struct B {
    char pad[0xc];
    const Desc* desc;
    bool matches() const { const Desc* d = desc; return d->isA(getDesc()); }
};
struct Instance : A, B {};

struct Ptr { Instance* p; Instance* get() const { return p; } };

struct Connection { void disconnect(); };
typedef std::map<Instance*, Connection> Map;
struct S {
    char pad[0xf0];
    Map connections;
    void onRemoved(Instance* child);
    void f(const Ptr& child);
};

void S::f(const Ptr& child) {
    Instance* raw = child.get();
    B* base = raw ? static_cast<B*>(raw) : 0;
    Instance* inst = (base && base->matches()) ? static_cast<Instance*>(base) : 0;
    if (inst) {
        onRemoved(inst);
        Map::iterator it = connections.find(child.get());
        it->second.disconnect();
        connections.erase(it);
    }
}
