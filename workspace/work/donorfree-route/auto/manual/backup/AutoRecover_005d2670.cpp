// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <vector>
#include <boost/shared_ptr.hpp>

namespace RBX {
class Instance {
public:
    void setParent(Instance* parent);
};
}

namespace boost {
void call_once(void (*f)(), long& flag);
}

// INFERRED: owner class with a vector of shared_ptr<Instance>; vector begin lands at +0x19c
struct ChildHolder {
    char pad[0x19c];
    std::vector<boost::shared_ptr<RBX::Instance> > children;
};

// INFERRED: thiscall helper (ecx = this, no stack args)
extern "C" RBX::Instance* __fastcall fn_005d2530(ChildHolder* self, int unusedEdx);
// INFERRED: cdecl, writes a shared_ptr through its out pointer
extern "C" int fn_005c2e10(boost::shared_ptr<RBX::Instance>* out);
extern "C" unsigned int fn_005d1d70(void);
extern "C" void fn_005d2170(void);
extern long g_00979da4;

extern "C" RBX::Instance* __fastcall fn_005d2670(ChildHolder* self, int unusedEdx)
{
    RBX::Instance* existing = fn_005d2530(self, 0);
    if (existing)
        return existing;

    boost::shared_ptr<RBX::Instance> p;
    fn_005c2e10(&p);
    boost::call_once(fn_005d2170, g_00979da4);
    unsigned int idx = fn_005d1d70();
    self->children[idx] = p;
    p->setParent(reinterpret_cast<RBX::Instance*>(self));
    return p.get();
}
