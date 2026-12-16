// native-flags: /O2 /GS- /EHsc /MD
// 0065b060 / 0065b070. Parent pointer at +0x10, the object at +0x0c counts anchors at +0x80.
// INFERRED: field names; offsets read from the 2008-06 code.
namespace RBX {
class Assembly {
public:
    const Assembly* getRootAssemblyConst() const;
    bool getAnchored() const;
    char unknown0[0x0c];
    struct Body { char unknown0[0x80]; int anchorCount; }* body;
    Assembly* parent;
};
const Assembly* Assembly::getRootAssemblyConst() const { return parent ? parent->getRootAssemblyConst() : this; }
bool Assembly::getAnchored() const { return (parent ? getRootAssemblyConst() : this)->body->anchorCount != 0; }
}
