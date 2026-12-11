// =============================================================================
// MegaDragger__DragPrimitiveBounds.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/MegaDragger__DragPrimitiveBounds.cpp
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

#include "tool/Dragger.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/Primitive.h"
#include "util/Math.h"
namespace RBX
{
void DragUtilities::clean(PartInstance* part)
{
    if (part->aligned()) {
        const G3D::CoordinateFrame& coord = part->getCoordinateFrame();
        G3D::CoordinateFrame snapped = Math::snapToGrid(coord, 0.1f);

        if (snapped != coord) {
            part->setCoordinateFrame(snapped);
        }
    }
}

void DragUtilities::clean(const std::vector<boost::weak_ptr<PartInstance> >& parts)
{
    for (unsigned int i = 0; i < parts.size(); i++) {
        boost::shared_ptr<PartInstance> part = parts[i].lock();

        if (part) {
            clean(part.get());
        }
    }
}

void DragUtilities::move(const std::vector<boost::weak_ptr<PartInstance> >& parts, G3D::CoordinateFrame from, G3D::CoordinateFrame to)
{
    for (unsigned int i = 0; i < parts.size(); i++) {
        boost::shared_ptr<PartInstance> part = parts[i].lock();

        if (part) {
            G3D::CoordinateFrame meInFrom = from.toObjectSpace(part->getCoordinateFrame());
            Math::orthonormalizeIfNecessary(meInFrom.rotation);
            part->setCoordinateFrame(to * meInFrom);
        }
    }
}

__declspec(noinline) void collectPrimitives(const Instance* object, std::vector<Primitive*>& output) {
    if (const PartInstance* part = dynamic_cast<const PartInstance*>(object))
        output.push_back(const_cast<Primitive*>(part->getPrimitive()));
    for (size_t i = 0; i < object->numChildren(); ++i)
        collectPrimitives(object->getChild(i), output);
}
void DragUtilities::getPrimitives(const Instance* object, std::vector<Primitive*>& output) {
    collectPrimitives(object, output);
}
Extents Dragger::computeExtents(const std::vector<Primitive*>& primitives) {
    Extents result = Extents::negativeInfiniteExtents();
    for (unsigned i = 0; i < primitives.size(); ++i) {
        Primitive* primitive = primitives[i];
        G3D::Vector3 half = primitive->getGeometry()->getGridSize() * 0.5f;
        Extents world = Extents(-half, half).toWorldSpace(primitive->getCoordinateFrame());
        result.unionWith(world);
    }
    return result;
}
}

template class std::_Vector_const_iterator<RBX::Primitive *,std::allocator<RBX::Primitive *> >;
template class std::_Vector_iterator<RBX::Primitive *,std::allocator<RBX::Primitive *> >;
