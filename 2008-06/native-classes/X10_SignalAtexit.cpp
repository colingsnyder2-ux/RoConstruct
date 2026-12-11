// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// STOPGAP: atexit (??__F) dtor thunks of reflection SignalDesc statics, 63 B each, built on unit-local stub classes
// (same ABI/layout as the exe's Client/Player/Humanoid/PartInstance/Instance/DHTMLWindow signals).
// 007fa760 DHTMLWindow::event_DocumentComplete(0096ce90)  007fb770 Player Chatted(0096fca0)
// 007fbae0 Client::event_ConnectionRejected(00970c7c)     007fcac0 DescendantRemoving(00973ca0)
// 007fdfa0 PartInstance::event_Touched(00976164)          007ff500 Humanoid::event_Strafing(0097a348)
#include "reflection/reflection.h"
#include <string>
#include <boost/shared_ptr.hpp>
namespace RBX { class Instance; namespace X10 {
#define STUB(N) struct N { static Reflection::ClassDescriptor& classDescriptor(); };
STUB(StubDHTML) STUB(StubPlayer) STUB(StubClient) STUB(StubInst) STUB(StubPart) STUB(StubHum)
Reflection::SignalDesc<StubDHTML, void(std::string)> ev_DocComplete("DocumentComplete", "url");
Reflection::SignalDesc<StubPlayer, void(std::string, boost::shared_ptr<Instance>)> ev_Chatted("Chatted", "message", "recipient");
Reflection::SignalDesc<StubClient, void(std::string)> ev_ConnRejected("ConnectionRejected", "peer");
Reflection::SignalDesc<StubInst, void(boost::shared_ptr<Instance>)> ev_DescRemoving("DescendantRemoving", "descendant");
Reflection::SignalDesc<StubPart, void(boost::shared_ptr<Instance>)> ev_Touched("Touched", "part");
Reflection::SignalDesc<StubHum, void(bool)> ev_Strafing("Strafing", "strafing");
} }
