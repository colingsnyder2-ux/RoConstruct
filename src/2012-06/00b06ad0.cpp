// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct MemberDescriptor;
struct Attributes { bool isDeprecated; bool isX; const MemberDescriptor* preferred;
 Attributes():isDeprecated(false),isX(false),preferred(0){} };
struct AH { Attributes a; int y; AH():y(0){} };
struct ClassDescriptor;
ClassDescriptor& classDescriptor();
struct Base {
    Base(ClassDescriptor& c, const char* name, int z, Attributes a);
    virtual ~Base();
    char pad[0x24];
    int off; int pad2; int f1; int f2;
};
struct Derived : Base {
    Derived() : Base(classDescriptor(), "MouseButton1Click", 0, AH().a) { off = 0x270; f1 = 0; f2 = 1; }
    virtual ~Derived() {}
};
static Derived desc;
