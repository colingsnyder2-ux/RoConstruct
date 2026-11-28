#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "Network/Players.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {
template<class Class, class Event>
void Notifier<Class, Event>::raise(Event event, Listener<Class, Event>* listener) const
{
    try
    {
        listener->onEvent(this, event);
    }
    catch (std::exception& e)
    {
        // INFERRED: named local string so c_str() is evaluated directly from the frame object
        std::string msg(e.what());
        StandardOut::singleton()->print(MESSAGE_ERROR, "Exception caught in onEvent. %s",
                                        msg.c_str());
    }
}
}
template class RBX::Notifier<RBX::Network::Players,RBX::Network::ChatMessage>;
