// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
struct DescribedBase;
struct IReferenceBinder;
struct XmlNameValuePair {
    bool getValue(std::string& value) const;
};
struct XmlElement {
    char pad[0x10];
    XmlNameValuePair nv;
    bool isXsiNil() const;
    bool getValue(std::string& value) const { return nv.getValue(value); }
};
struct GetSet {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void setValue(DescribedBase* object, const std::string& value) const;
};
struct Descriptor {
    virtual void readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const;
    char pad[0x24];
    GetSet* getset;
};
void Descriptor::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
    if (!element->isXsiNil()) {
        std::string value;
        if (element->getValue(value))
            getset->setValue(instance, value);
    }
}