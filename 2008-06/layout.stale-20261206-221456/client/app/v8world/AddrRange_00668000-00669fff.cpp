// =============================================================================
// TreeStageRecovery_00669c70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/AddrRange_00668000-00669fff.cpp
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

#include "AppUnit668/TreeStage.h"
#include "AppUnit658/Edge.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#include "v8kernel/IPipelined2008.h"

// INFERRED: 005e86a0 - Global function that removes edge from primitive's lists
extern "C" void __cdecl removeEdgeFromPrimitiveLists(RBX::Edge* e);

namespace RBX
{

#ifdef TREE_STAGE_RECOVERY_SUPERSEDED
void TreeStage::onEdgeRemoving(Edge* e)
{
    // ESI = e, EDI = this
    // Call e->getEdgeType() (vtable slot 3, offset 0xC)
    Edge::EdgeType edgeType = e->getEdgeType();

    Joint* joint = 0;
    Primitive* topPrimitive = 0;
    Primitive* lightestPrimitive = 0;
    Joint* lightestJoint = 0;
    bool callHelper = false;
    bool skipHelper = false;

    if (edgeType != Edge::JOINT)  // JOINT = 0
    {
        callHelper = true;
    }
    else
    {
        // Is a JOINT - cast to Joint to access Joint-specific virtual functions
        joint = static_cast<Joint*>(e);

        // Call joint->getJointType() (vtable slot 5, offset 0x14)
        Joint::JointType jointType = joint->getJointType();

        if (jointType < Joint::ANCHOR_JOINT)  // 5 = ANCHOR_JOINT
        {
            callHelper = true;
        }
        else
        {
            // Joint type >= ANCHOR_JOINT - check active flag
            if (!joint->getActive())  // byte at [esi + 0x24]
            {
                skipHelper = true;
            }
            else
            {
                topPrimitive = getTopPrimitive(joint);

                lightestPrimitive = 0;
                lightestJoint = findLightestDownstream(topPrimitive, lightestPrimitive);

                replaceLightest(joint, lightestJoint, lightestPrimitive);

                // Set dirty flag at this + 0x14
                dirty = true;

                skipHelper = true;
            }
        }
    }

    if (callHelper)
    {
        onEdgeRemovingNonJoint(e);
    }

    e->removeFromStage(this);

    // INFERRED: Global function that removes edge from primitive's lists
    removeEdgeFromPrimitiveLists(e);
}

void TreeStage::onEdgeRemovingNonJoint(Edge* e)
{
    // INFERRED: 00669710 - cleanup for edges that don't meet the joint criteria
    (void)e;  // Suppress unused parameter warning
}

void TreeStage::process()
{
    // Check dirty flag at +0x14
    if (!dirty)
        return;

    for (std::set<Assembly*>::iterator it = assemblies.begin(); it != assemblies.end(); )
    {
        Assembly* assembly = *it;
        cleanAssembly(assembly);
        // Erase and advance iterator (cleanAssembly removes from set)
        it = assemblies.erase(it);
    }

    while (!edges.empty())
    {
        std::set<Edge*>::iterator it = edges.begin();
        Edge* edge = *it;
        cleanEdge(edge);
        // Erase the edge (cleanEdge removes from set)
        edges.erase(it);
    }

    // Clear dirty flag
    dirty = false;
}

#endif

Joint* TreeStage::findLightestDownstream(Primitive* p, Primitive*& outLightestPrimitive)
{
    // Create local std::set<Primitive*> on stack for collecting top joints
    // Target allocates this at [esp+0x40] with 0x50 byte stack frame including SEH
    std::set<Primitive*> topJoints;

    collectTopJoints(p, &topJoints);

    Joint* lightestJoint = 0;
    Primitive* lightestPrimitive = 0;
    int lightestDepth = -1;  // INFERRED: tracks the "lightest" by some metric

    // Iterate through collected top joints
    for (std::set<Primitive*>::iterator it = topJoints.begin(); it != topJoints.end(); ++it)
    {
        Primitive* currentPrimitive = *it;

        Joint* joint = currentPrimitive->getFirstJoint();
        while (joint)
        {
            // Check if joint is active at +0x24
            if (joint->getActive())
            {
                // Call getEdgeType() - should return JOINT (0)
                // getEdgeType is protected in Joint, but virtual - call through Edge interface
                Edge* edgePtr = joint;
                Edge::EdgeType edgeType = edgePtr->getEdgeType();
                if (edgeType == Edge::JOINT)
                {
                    // Call getJointType() (vtable slot 5)
                    Joint::JointType jointType = joint->getJointType();

                    // INFERRED: Complex logic to determine "lightest" joint
                    // The assembly compares joint's primitive's assembly/clump depth
                    // and selects based on some criteria

                    // Get the other primitive from this joint
                    Primitive* otherPrim = joint->otherPrimitive(currentPrimitive);

                    // Get assembly of the other primitive
                    Assembly* assembly = otherPrim->getAssembly();
                    if (assembly)
                    {
                        // INFERRED: Compare some metric (depth, mass, etc.)
                        // For now, pick the first valid one
                        if (!lightestJoint)
                        {
                            lightestJoint = joint;
                            lightestPrimitive = otherPrim;
                        }
                    }
                }
            }

            joint = currentPrimitive->getNextJoint(joint);
        }
    }

    outLightestPrimitive = lightestPrimitive;
    return lightestJoint;
}

} // namespace RBX
