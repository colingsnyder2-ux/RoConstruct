// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: no headers were provided, so the types are declared locally.
// INFERRED: the destructor is declared out-of-line so the compiler registers it via atexit.

namespace boost { template<class T> class shared_ptr; }

namespace RBX {
class Instance;
namespace Reflection {
template<class C, class Sig>
class SignalDesc {
public:
    // INFERRED: sizeof(SignalDesc<>) is 0x34 (52 bytes, 4-aligned: the real reflection/signal.h class). The exe ctor constructs the real
    // descriptor into this object, so the stand-in must not be smaller (an empty class overflowed the neighbouring data).
    int storage[13];
    SignalDesc(const char* name, const char* arg);
    ~SignalDesc();
};
}

class Instance {
public:
    static Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> event_childAdded;
};

Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> Instance::event_childAdded("ChildAdded", "child");
}
