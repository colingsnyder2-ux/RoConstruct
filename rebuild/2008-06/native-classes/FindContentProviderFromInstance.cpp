// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// func_00465210 (original 00465210): walk Instance parents to the ServiceProvider, then tail-jump to
// ServiceProvider::find<ContentProvider>() (original 0041eea0). The mined stub (src/2008-06/00465210.cpp) ended in a
// generic finish() that the link aliased to find<RunService>, so every caller got a RunService as ContentProvider.
namespace RBX {
class ContentProvider;
class Instance { public: virtual ~Instance(); char pad[0x100]; Instance* next; };
class ServiceProvider : public Instance { public: template<class T> T* find() const; };
template<> ContentProvider* ServiceProvider::find<ContentProvider>() const;
}
RBX::ServiceProvider* func_00465210(RBX::Instance* p) {
    while (p) {
        if (RBX::ServiceProvider* q = dynamic_cast<RBX::ServiceProvider*>(p))
            return (RBX::ServiceProvider*)q->find<RBX::ContentProvider>();
        p = p->next;
    }
    return 0;
}
