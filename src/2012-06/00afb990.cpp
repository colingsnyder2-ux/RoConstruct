// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Functionality { bool a; bool b; Functionality() : a(false), b(false) {} };
struct Holder { Functionality f; int x; Holder() : x(0) {} };
struct Desc { Desc(const char *name, int offset, const char *a, const char *b, const char *c, int z, Functionality f, int flag); ~Desc(); char pad[0x40]; };
static Desc desc("ConfirmationCallback", 0x88, "message", "placeId", "spawnName", 2, Holder().f, 0);
