// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct MemberDescriptor;
struct Attributes { bool isDeprecated; bool isX; const MemberDescriptor* preferred;
 Attributes():isDeprecated(false),isX(false),preferred(0){} };
struct AH { Attributes a; int y; AH():y(0){} };
struct Base {
    Base(int offset, const char* name, const char* cat, int z, Attributes a);
    virtual ~Base();
    char pad[0x30];
    int f1; int f2;
};
struct Derived : Base {
    Derived() : Base(0xb8, "MouseHoverLeave", "playerWhoHovered", 0, AH().a) { f1 = 0; f2 = 1; }
    virtual ~Derived() {}
};

static Derived desc;
