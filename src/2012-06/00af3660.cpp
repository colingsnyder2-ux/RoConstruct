// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct MemberDescriptor { char pad[0x40]; ~MemberDescriptor(); };
extern MemberDescriptor preferredDesc;
struct Attributes { bool isDeprecated; bool isX; const MemberDescriptor* preferred;
 Attributes():isDeprecated(false),isX(false),preferred(0){}
 static Attributes deprecated(const MemberDescriptor& p){ Attributes a; a.isDeprecated=true; a.preferred=&p; return a; } };
struct EventDescriptor { EventDescriptor(int offset, const char* name, const char* arg, Attributes a); ~EventDescriptor(); char pad[0x30]; };
static EventDescriptor desc(0x68, "childAdded", "child", Attributes::deprecated(preferredDesc));
