// INFERRED: boost 1.34.1 signals connection; header supplies layout (con at +4, controlling_connection at +8 of shared_count).
#include <boost/signals/connection.hpp>
#include <cassert>

namespace boost {
  namespace signals {

    void connection::disconnect() const
    {
      if (this->connected()) {
        // Hold a reference: 'this' may disappear during disconnect.
        shared_ptr<detail::basic_connection> local_con = con;

        void (*signal_disconnect)(void*, void*) = local_con->signal_disconnect;

        // Clear before calling to avoid infinite loop.
        local_con->signal_disconnect = 0;

        signal_disconnect(local_con->signal, local_con->signal_data);

        typedef std::list<detail::bound_object>::iterator iterator;
        for (iterator i = local_con->bound_objects.begin();
             i != local_con->bound_objects.end(); ++i) {
          assert(i->disconnect != 0);
          i->disconnect(i->obj, i->data);
        }
      }
    }

  }
}

// INFERRED: standalone stand-in types. The static's atexit destructor deletes the
// pointer at +0x18 (0x97ad8c - 0x97ad74) and then resets the vptr to the base vtable.
// INFERRED: operator delete is throw() as in the MSVC 2008 <new> header, so no EH frame is emitted.
void __cdecl operator delete(void*) throw();

namespace RBX {
namespace Reflection {

class PropBase {
public:
    int fields[5]; // INFERRED: pads the layout so the owned pointer lands at +0x18
    PropBase() {}
    virtual ~PropBase() {}
    virtual void anchor();
};

template <class T, int B>
class BoundProp : public PropBase {
public:
    T* owned; // INFERRED: heap-owned member freed in the destructor (operator delete)
    BoundProp() : owned(new T) {}
    virtual ~BoundProp() { delete owned; }
};

} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<int, 1> prop_StarCount;
};

Reflection::BoundProp<int, 1> Sky::prop_StarCount;

} // namespace RBX

// SoundChannel::preloadSound 005bc610 and SoundChannel::setSoundId 005bd360 now live in SoundChannel.cpp, the original
// util/Sound.cpp unit: setSoundId expands releaseChannel 005b97f0 inline, which needs the same translation unit.
// The earlier draft here called raw addresses and did not compile into either target; nothing is defined here now.
