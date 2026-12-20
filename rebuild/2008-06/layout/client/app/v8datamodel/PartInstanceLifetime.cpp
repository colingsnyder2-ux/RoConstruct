// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/part-embedded
// =============================================================================
// PartInstance__PartInstanceLifetime.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/PartInstanceLifetime.cpp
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

#undef _RELEASEASSERT
#include "v8datamodel/PartInstance.h"

namespace RBX
{
PartInstance::PartInstance()
    : Base("Part"), partType(Part::BLOCK_PART), formFactor(BRICK),
      color(BrickColor::lego_194), transparency(0.0f), reflectance(0.0f), locked(false),
      surfaces(this), renderImportance(0.0f), primitive(Geometry::GEOMETRY_BLOCK),
      myWorld(NULL), alphaModifier(1.0f),
      PersistentPart(this, &PartInstance::computePersistentPart),
      SurfacesNeedAdorn(this, &PartInstance::computeSurfacesNeedAdorn)
{
    primitive.setSurfaceType(NORM_Y, STUDS);
    primitive.setSurfaceType(NORM_Y_NEG, INLET);
    primitive.setGridSize(G3D::Vector3(4.0f, 1.2f, 2.0f));
    primitive.setFriction(0.3f);
    primitive.setElasticity(0.5f);
    primitive.setAnchor(false);
    primitive.setCanSleep(false);
    primitive.setOwner(this);
    registerGuid();
    primitive.setGuid(guid);
}

PartInstance* PartInstance::fromPrimitive(Primitive* p)
{
    if (p)
        return static_cast<PartInstance*>(p->getOwner());
    else
        return NULL;
}

void PartInstance::primitivesToParts(const G3D::Array<Primitive*>& primitives, G3D::Array<boost::shared_ptr<PartInstance> >& parts)
{
    for (int i = 0; i < primitives.size(); i++) {
        PartInstance* part = fromPrimitive(primitives[i]);
        parts.append(shared_from(part));
    }
}

#ifndef NATIVE_PART_INSTANCE_EXTERNAL_DESTRUCTOR
#endif
}

template class RBX::ComputeProp<RBX::Part,RBX::PartInstance>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::PartInstance,RBX::CanAggregateChanged> *> >;
template class std::vector<RBX::Listener<RBX::PartInstance,RBX::CanAggregateChanged> *,std::allocator<RBX::Listener<RBX::PartInstance,RBX::CanAggregateChanged> *> >;
