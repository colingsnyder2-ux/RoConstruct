// n23: out-of-line LaneDummy definitions for WorkspaceXmlWriter.cpp's EH-state
// placeholder (bdiff 0046b860). Kept in a separate TU so write() keeps its
// exact EH numbering (defining the members in the writer TU drops it to 99).
struct LaneDummy { ~LaneDummy(); void g(); };
LaneDummy::~LaneDummy() {}
void LaneDummy::g() {}
