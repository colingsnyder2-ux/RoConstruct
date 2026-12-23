// =============================================================================
// Notifier_raise.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Notifier_raise.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <exception>
#include <string>
#include <boost/shared_ptr.hpp>

namespace RBX
{

// INFERRED: minimal local declarations, since no class headers were given.
class World;

struct AutoJoin {
    // INFERRED: passed by value as a single dword
    int value;
};

enum MessageType { MESSAGE_OUTPUT = 0, MESSAGE_INFO = 1, MESSAGE_WARNING = 2, MESSAGE_ERROR = 2 };

class StandardOut {
public:
    static boost::shared_ptr<StandardOut> singleton();
    void print(MessageType type, const char* format, ...);
};

template<class Class, class Event> class Notifier;

template<class Class, class Event>
class Listener {
public:
    virtual void onEvent(const Notifier<Class, Event>* notifier, Event e) = 0;
};

template<class Class, class Event>
class Notifier {
protected:
    void raise(Event event, Listener<Class, Event>* listener) const;
};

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

namespace RBX {
template void Notifier<World, AutoJoin>::raise(AutoJoin, Listener<World, AutoJoin>*) const;
}
