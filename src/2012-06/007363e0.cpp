// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct DescribedBase { int d; };
struct P1 { char pad[0x1c]; };
struct G { bool get() const; };
struct Class : P1, DescribedBase { void set(bool); };
struct GetSetBase {
    virtual void setValue(DescribedBase* object, const bool& value) const = 0;
};
struct GetSetImpl : GetSetBase {
    bool (G::*get)() const;
    void (Class::*set)(bool);
    virtual void setValue(DescribedBase* object, const bool& value) const;
};
void GetSetImpl::setValue(DescribedBase* object, const bool& value) const
{
    (static_cast<Class*>(object)->*set)(value);
}