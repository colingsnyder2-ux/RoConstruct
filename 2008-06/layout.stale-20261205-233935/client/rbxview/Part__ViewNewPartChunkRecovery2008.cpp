// =============================================================================
// Part__ViewNewPartChunkRecovery2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/Part__ViewNewPartChunkRecovery2008.cpp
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

// INFERRED: constructor signatures and callback spelling from unique RTTI, original calls, and byte/reference matches.
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "ViewNew/PartChunk.h"
#include "RenderLib/Material2008.h"
#include "RenderLib/ViewBase2008.h"
#include "RenderLib/SceneManager2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Workspace.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
namespace RBX
{
// INFERRED: body of the template the profile v8tree/Instance.h only declares; the shape follows that header's
template<class Function> void Instance::visitChildren(Function function) const
{
    if (children) {
        boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = children.read();
        std::vector<boost::shared_ptr<Instance> >::const_iterator end = c->end();
        std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin();
        for (; iter != end; iter++)
            function(*iter);
    }
}
}
namespace RBX { namespace ViewNew {
void PartChunk::onAncestorChanged(boost::shared_ptr<Instance> ancestor)
{
    Workspace* workspace = Workspace::findWorkspace(partInstance.get());
    Instance* parent;

    if (workspace == NULL ||
        (workspace != (parent = partInstance->getParent()) && (parent == NULL || !parent->isDescendentOf(workspace)))) {
        view->sceneManager->removeModel(this);
    }
}
void Texture::onTextureAncestorChanged(boost::shared_ptr<Instance> ancestor)
{
    Workspace* workspace = Workspace::findWorkspace(decal.get());
    Instance* parent;

    if (workspace == NULL ||
        (workspace != (parent = decal->getParent()) && (parent == NULL || !parent->isDescendentOf(workspace)))) {
        view->sceneManager->removeModel(this);
    }
}
void PartChunk::invalidateMesh() {
    if (partInstance) {
        mesh = NULL;
        view->sceneManager->invalidateModel(this, partInstance->getCanAggregate());
        if (!partInstance->getCanAggregate()) {
            if (getSortValue() < 0.5f) setSortValue(0.5f);
        } else if (getSortValue() < 1.0f) setSortValue(0.0f);
    }
}
void PartChunk::invalidateMaterial() {
    if (partInstance) {
        material = NULL;
        materialInvalid = true;
        view->sceneManager->invalidateModel(this, partInstance->getCanAggregate());
        if (!partInstance->getCanAggregate()) {
            if (getSortValue() < 0.5f) setSortValue(0.5f);
        } else if (getSortValue() < 1.0f) setSortValue(0.0f);
    }
}
void PartChunk::onPropertyChanged(const Reflection::PropertyDescriptor* descriptor) {
    if (descriptor == &PartInstance::prop_Size) { invalidateMesh(); invalidateMaterial(); }
    else if (descriptor == &PartInstance::prop_Transparency) invalidateMaterial();
    else if (descriptor == &PartInstance::prop_shapeXml) invalidateMesh();
    else if (Surfaces::isSurfaceDescriptor(*descriptor)) invalidateMesh();
    else if (descriptor == &PartInstance::prop_RenderImportance) {
        setSortValue(partInstance->getRenderImportance());
        if (!partInstance->getCanAggregate()) { if (getSortValue() < 0.5f) setSortValue(0.5f); }
        else if (getSortValue() < 1.0f) setSortValue(0.0f);
    }
}

PartChunk::PartChunk(float polygonOffset, const boost::shared_ptr<PartInstance>& partInstance, ViewBase* view)
    : RenderBase::Chunk(polygonOffset), partInstance(partInstance), view(view), materialInvalid(true), specialShape(NULL)
{
    view->sceneManager->addModel(this);
    childAddedConnection = Instance::event_childAdded.connect(partInstance.get(), boost::bind(&PartChunk::onChildAdded, this, _1), 10);
    childRemovedConnection = Instance::event_childRemoved.connect(
        partInstance.get(),
        boost::bind(&PartChunk::onChildRemoved, this, _1),
        10);
    ancestorChangedConnection = Instance::event_ancestryChanged.connect(
        partInstance.get(),
        boost::bind(&PartChunk::onAncestorChanged, this, _1),
        10);
    propertyChangedConnection = Instance::event_propertyChanged.connect(
        partInstance.get(),
        boost::bind(&PartChunk::onPropertyChanged, this, _1),
        10);
    if (partInstance) partInstance->visitChildren(boost::bind(&PartChunk::onChildAdded, this, _1));
}

Decal::Decal(RBX::Decal* decal, PartInstance* partInstance, ViewBase* view)
    : PartChunk(-0.2f, shared_from(partInstance), view), decal(shared_from(decal))
{
    decalAncestorChangedConnection = Instance::event_ancestryChanged.connect(
        decal,
        boost::bind(&Decal::onDecalAncestorChanged, this, _1),
        10);
    decalPropertyChangedConnection = Instance::event_propertyChanged.connect(
        decal,
        boost::bind(&Decal::onDecalPropertyChanged, this, _1),
        10);
}
Texture::Texture(RBX::Texture* decal, PartInstance* partInstance, ViewBase* view)
    : PartChunk(-0.1f, shared_from(partInstance), view), decal(shared_from(decal))
{
    textureAncestorChangedConnection = Instance::event_ancestryChanged.connect(
        decal,
        boost::bind(&Texture::onTextureAncestorChanged, this, _1),
        10);
    texturePropertyChangedConnection = Instance::event_propertyChanged.connect(
        decal,
        boost::bind(&Texture::onTexturePropertyChanged, this, _1),
        10);
}

void PartChunk::onSpecialShapeChanged() { invalidateMesh(); invalidateMaterial(); }

void Decal::onDecalAncestorChanged(boost::shared_ptr<Instance> ancestor)
{
    if (decal) {
        Workspace* workspace = Workspace::findWorkspace(decal.get());
        partInstance = shared_from(dynamic_cast<PartInstance*>(decal->getParent()));
        if (workspace && decal->isDescendentOf(workspace)) {
            invalidateMaterial();
            invalidateMesh();
        }
        if (!workspace || !decal->isDescendentOf(workspace))
            view->sceneManager->removeModel(this);
    }
}

void PartChunk::onChildRemoved(boost::shared_ptr<Instance> child)
{
    if (child.get() == reinterpret_cast<Instance*>(specialShape)) {
        shapePropertyChangedConnection.disconnect();
        specialShape = NULL;
        invalidateMesh();
    }
}

void PartChunk::onChildAdded(boost::shared_ptr<Instance> child)
{
    SpecialShape* specialShape = dynamic_cast<SpecialShape*>(child.get());

    if (specialShape != NULL) {
        this->specialShape = specialShape;

        shapePropertyChangedConnection = Instance::event_propertyChanged.connect(
            specialShape, boost::bind(&PartChunk::onSpecialShapeChanged, this), 10
        );

        invalidateMesh();
    }

    if (dynamic_cast<RBX::Decal*>(child.get())) {
        invalidateMesh();
        invalidateMaterial();
    }
}
} }
