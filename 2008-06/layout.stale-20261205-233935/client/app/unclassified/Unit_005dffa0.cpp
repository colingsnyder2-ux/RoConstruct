// =============================================================================
// Unit_005dffa0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Unit_005dffa0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

namespace G3D
{
class Color3
{
public:
    float r, g, b;

    Color3(const Color3& other) : r(other.r), g(other.g), b(other.b) {}
};
}

namespace RBX
{
namespace Reflection
{
class DescribedBase
{
public:
    virtual ~DescribedBase();
};

template<typename PropType>
class TypedPropertyDescriptor
{
public:
    class GetSet
    {
        char gap4[4];
    public:
        virtual bool isReadOnly() const = 0;
        virtual PropType getValue(const DescribedBase*) const = 0;
        virtual void setValue(DescribedBase*, const PropType&) const = 0;
    };
};

template<typename Class, typename ReturnType>
class PropDescriptor : public TypedPropertyDescriptor<ReturnType>
{
public:
    template<typename GetFunction, typename SetFunction>
    class GetSetImpl : public TypedPropertyDescriptor<ReturnType>::GetSet
    {
    private:
        GetFunction get;
        SetFunction set;

    public:
        virtual bool isReadOnly() const
        {
            return false;
        }
        virtual ReturnType getValue(const DescribedBase* object) const
        {
            Class* o = (Class*)object;
            return (o->*get)();
        }
        virtual void setValue(DescribedBase* object, const ReturnType& value) const
        {
            Class* o = (Class*)object;
            (o->*set)(value);
        }
    };
};
}

class Instance
{
    char data[0x10];
public:
    virtual ~Instance();
};

class Lighting : public Instance, public Reflection::DescribedBase
{
public:
    G3D::Color3 getTopAmbient() const;
    void setTopAmbient(G3D::Color3 value);
};
}

typedef RBX::Reflection::PropDescriptor<RBX::Lighting, G3D::Color3>::GetSetImpl<G3D::Color3 (RBX::Lighting::*)() const, void (RBX::Lighting::*)(G3D::Color3)> LightingColorGetSet;
template G3D::Color3 LightingColorGetSet::getValue(const RBX::Reflection::DescribedBase*) const;
