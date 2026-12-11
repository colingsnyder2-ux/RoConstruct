// Recovered 2008 AssemblyStage edge callbacks, mined byte-exact from donor units
// roc_unit_66ac0c2604711628 and roc_unit_8c97cddee26372e7.
#include "AppUnit66C/AssemblyStage.h"
#include "AppUnit658/Edge.h"
#include "v8world/Contact2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"

namespace RBX
{
	void AssemblyStage::onEdgeAdded(Edge* edge)
	{
		Assembly* a0 = edge->getPrimitive(0)->getAssembly();
		Assembly* a1 = edge->getPrimitive(1)->getAssembly();
		*reinterpret_cast<bool*>(reinterpret_cast<char*>(a0) + 0x14) = true;
		*reinterpret_cast<bool*>(reinterpret_cast<char*>(a1) + 0x14) = true;
		edge->putInStage(this);
		if (edge->getEdgeType() == Edge::CONTACT)
		{
			Joint* joint = Primitive::getJoint(edge->getPrimitive(0), edge->getPrimitive(1));
			if (joint && joint->downstreamOfStage(this))
				return;
			getDownstreamWS()->onEdgeAdded(edge);
		}
		else
		{
			Contact* contact = Primitive::getContact(edge->getPrimitive(0), edge->getPrimitive(1));
			if (contact && contact->downstreamOfStage(this))
				getDownstreamWS()->onEdgeRemoving(contact);
			getDownstreamWS()->onEdgeAdded(edge);
			Joint* joint = static_cast<Joint*>(edge);
			if (joint->canStepUi())
				joints.insert(joint);
		}
	}

	void AssemblyStage::onEdgeRemoving(Edge* edge)
	{
		Assembly* a0 = edge->getPrimitive(0)->getAssembly();
		Assembly* a1 = edge->getPrimitive(1)->getAssembly();
		*reinterpret_cast<bool*>(reinterpret_cast<char*>(a0) + 0x14) = true;
		*reinterpret_cast<bool*>(reinterpret_cast<char*>(a1) + 0x14) = true;
		if (edge->downstreamOfStage(this))
			getDownstreamWS()->onEdgeRemoving(edge);
		if (edge->getEdgeType() != Edge::CONTACT)
		{
			Joint* joint = static_cast<Joint*>(edge);
			joints.erase(joint);
			joint->canStepUi();
			Contact* contact = Primitive::getContact(edge->getPrimitive(0), edge->getPrimitive(1));
			if (contact && contact->inStage(getStageType()))
				getDownstreamWS()->onEdgeAdded(contact);
		}
		edge->removeFromStage(this);
	}
}
