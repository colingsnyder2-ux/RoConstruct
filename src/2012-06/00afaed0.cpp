// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct V { int v; };
struct Owner : virtual V { void call(int); };
struct MemberDescriptor { char pad[0x40]; ~MemberDescriptor(); };
extern MemberDescriptor preferredDesc;
struct Attributes { bool isDeprecated; bool isX; const MemberDescriptor* preferred;
 Attributes():isDeprecated(false),isX(false),preferred(0){}
 static Attributes deprecated(const MemberDescriptor& p){ Attributes a; a.isDeprecated=true; a.preferred=&p; return a; } };
struct FuncDescriptor {
    typedef void (Owner::*Fn)(int);
    FuncDescriptor(Fn fn, const char* name, const char* a1, const char* a2, int security, Attributes attr);
    ~FuncDescriptor(); char pad[0x40];
};
static FuncDescriptor desc(&Owner::call, "resize", "normalId", "deltaAmount", 0, Attributes::deprecated(preferredDesc));
