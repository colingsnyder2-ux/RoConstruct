#include "StandardVerbs.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "Network/Players.h"
#include "util/Sound.h"
#include <stdexcept>
#include <boost/bind.hpp>

namespace RBX {

inline const Name& Verb::getName() const { return name; }
void recordCameraHistory(const char*, const Instance*);
void weldInstance(boost::shared_ptr<Instance>);
void snapInstance(boost::shared_ptr<Instance>);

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

// dedup: RBX::WeldSelectionVerb::doIt defined in Fn_00582990.obj









// dedup: RBX::SnapSelectionVerb::doIt defined in Fn_00582a70.obj









}
