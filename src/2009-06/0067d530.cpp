// from server: 100% by Yeetserama
// from server: 96% by Xemicl
// roc 2009-06 0067d530  unit: RBX::JointsService  size: 62 bytes
// Make this compile to the exact bytes below, then: roc check 2009-06 0067d530
//
// 0067d530  56                   push esi
// 0067d531  57                   push edi
// 0067d532  8b7c240c             mov edi, dword ptr [esp + 0xc]
// 0067d536  8b07                 mov eax, dword ptr [edi]
// 0067d538  6a00                 push 0
// 0067d53a  68e0289f00           push 0x9f28e0
// 0067d53f  6840be9d00           push 0x9dbe40
// 0067d544  6a00                 push 0
// 0067d546  50                   push eax
// 0067d547  8bf1                 mov esi, ecx
// 0067d549  e82cc70900           call 0x719c7a
// 0067d54e  83c414               add esp, 0x14
// 0067d551  85c0                 test eax, eax
// 0067d553  740c                 je 0x67d561
// 0067d555  50                   push eax
// 0067d556  8d8e8c000000         lea ecx, [esi + 0x8c]
// 0067d55c  e8ffa7ffff           call 0x677d60
// 0067d561  57                   push edi
// 0067d562  8bce                 mov ecx, esi
// 0067d564  e88746f5ff           call 0x5d1bf0
// 0067d569  5f                   pop edi
// 0067d56a  5e                   pop esi
// 0067d56b  c20400               ret 4

// from server: 100% by EspClaude
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
namespace boost {
template<class T> class shared_ptr {
public:
    T* px; void* pn;
    T* get() const { return px; }
};
}
namespace RBX {
class Instance { public: virtual ~Instance(); };
class IRenderable { public: virtual ~IRenderable(); };
class IRenderableBucket {
public:
    void onRemoving(IRenderable* r);
};
class RootInstance : public Instance {
public:
    char pad[0x88];
    virtual void onDescendentRemoving(const boost::shared_ptr<Instance>& instance);
};
class Workspace : public RootInstance {
public:
    IRenderableBucket bucket;
    virtual void onDescendentRemoving(const boost::shared_ptr<Instance>& instance);
};
void Workspace::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
{
    if (IRenderable* r = dynamic_cast<IRenderable*>(instance.get()))
        bucket.onRemoving(r);
    RootInstance::onDescendentRemoving(instance);
}
}
