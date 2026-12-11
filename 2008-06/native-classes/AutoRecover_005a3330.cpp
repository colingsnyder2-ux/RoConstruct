// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: type descriptors 0x92907c (source) / 0x92e15c (target) are unnamed; stand-in polymorphic classes.
struct Node {
    virtual ~Node() {}
    char pad[0x100];   // INFERRED: pad so parent sits at +0x104 (vptr at +0)
    Node* parent;
};
struct FoundNode : Node {};

namespace RBX {
class ControllerService;
class ServiceProvider {
public:
    template<class T> T* create() const;
};
template<> ControllerService* ServiceProvider::create<ControllerService>() const;
}
// ServiceProvider::create<ControllerService>() const @0x45de20 (canonical.rsp alias)

// INFERRED: walks parent chain to first ancestor castable to FoundNode, returns fn_0045de20(it)
extern "C" void* fn_005a3330(Node* node)
{
    for (; node; node = node->parent) {
        FoundNode* hit = dynamic_cast<FoundNode*>(node);
        if (hit)
            return reinterpret_cast<RBX::ServiceProvider*>(hit)->create<RBX::ControllerService>();
    }
    return 0;
}
