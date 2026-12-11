// =============================================================================
// signal__AutoRecover_00595230.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/base/rbx/signal__AutoRecover_00595230.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: boost 1.34.1 signals connection; header supplies layout (con at +4, controlling_connection at +8 of shared_count).
#include <boost/signals/connection.hpp>
#include <cassert>

namespace boost
{
  namespace signals
  {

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
