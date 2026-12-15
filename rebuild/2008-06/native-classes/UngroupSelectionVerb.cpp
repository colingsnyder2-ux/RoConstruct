#include "StandardVerbs.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Players.h"
#include "util/Sound.h"
#include <boost/bind.hpp>
#include <stdexcept>

namespace RBX {
inline const Name& Verb::getName() const { return name; }
void recordCameraHistory(const char*, const Instance*);
namespace Network {
class Client { public: static bool clientIsPresent(const Instance*, bool); };
class Server { public: static bool serverIsPresent(const Instance*, bool); };
}
static __declspec(noinline) void checkRunPermissions(Instance* instance) {
    if (Network::Client::clientIsPresent(instance, true) && !Network::Server::serverIsPresent(instance, true)) {
        std::string message("Insufficinet permissions");
        throw std::runtime_error(message);
    }
}
struct UngroupOperation {
    std::vector<Instance*>* children;
    bool* changed;
    UngroupOperation(std::vector<Instance*>& c, bool& b) : children(&c), changed(&b) {}
    void operator()(const boost::shared_ptr<Instance>&) const;
};

// INFERRED: implementation shape consistent with ungroup semantics (move children up, clear model, mark changed); see experiments/overlays/studio-verbs-ungroup evidence copy.
void UngroupOperation::operator()(const boost::shared_ptr<Instance>& item) const {
    if (item->numChildren() > 0) {
        for (unsigned int i = 0; i < item->numChildren(); ++i) {
            Instance* child = item->getChild(i);
            children->push_back(child);
        }
        item->removeAllChildren();
        item->setParent(NULL);
        *changed = true;
    }
}

// dedup: RBX::UngroupSelectionVerb::doIt defined in Fn_00580d10.obj

















}
