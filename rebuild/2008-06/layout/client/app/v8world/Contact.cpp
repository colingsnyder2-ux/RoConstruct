// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8world/Primitive2008.h"
#include "v8world/Ball2008.h"
#include "v8world/Block2008.h"
#include "leaves2008/BlockBlockContact2008.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/Constants.h"

namespace RBX
{
	static const IStage::StageType kernelStageType = static_cast<IStage::StageType>(7);

	// their own).
	inline Ball* BallBlockContact::ball()
	{
		return static_cast<Ball*>(ballPrim()->getGeometry());
	}

	inline Block* BallBlockContact::block()
	{
		return static_cast<Block*>(blockPrim()->getGeometry());
	}

	inline Block* BlockBlockContact::block(int i)
	{
		return static_cast<Block*>(getPrimitive(i)->getGeometry());
	}

	bool BlockBlockContact::getBestPlaneEdge(float overlapIgnored)
	{
		float bestPlaneLength = Math::inf();
		float bestEdgeLength = Math::inf();
		float lastPlaneLength = Math::inf();
		int lastFeature[2] = {feature[0], feature[1]};
		bool checkLastFeature =
		    (lastFeature[0] >= 0 && lastFeature[0] < 6) || (lastFeature[1] >= 0 && lastFeature[1] < 6);

		for (int i = cachedBody; i < cachedBody + 2; i++)
		{
			int baseId = i % 2;
			int testId = (i + 1) % 2;

			const G3D::CoordinateFrame& primPV0 = getPrimitive(baseId)->getBody()->getPVUnsafe().position;
			const G3D::CoordinateFrame& primPV1 = getPrimitive(testId)->getBody()->getPVUnsafe().position;
			const G3D::Vector3* eBase = &block(baseId)->getExtent();
			const G3D::Vector3* eTest = &block(testId)->getExtent();

			G3D::Vector3 delta = primPV1.translation - primPV0.translation;
			G3D::Vector3 rotTransMul = delta * primPV0.rotation;

			for (int j = cachedAxis; j < cachedAxis + 3; j++)
			{
				int axisId = j % 3;

				float what = Math::taxiCabMagnitude(primPV0.rotation.getColumn(axisId) * primPV1.rotation * *eTest) +
				             (*eBase)[axisId] - fabs(rotTransMul[axisId]);

				if (what > overlapIgnored)
				{
					if (checkLastFeature && lastFeature[baseId] % 3 == axisId)
						lastPlaneLength = what;

					if (what < bestPlaneLength)
					{
						bestPlaneLength = what;
						feature[baseId] = rotTransMul[axisId] > 0.0f ? axisId : axisId + 3;
						feature[testId] = -1;
						cachedBody = baseId;
						cachedAxis = axisId;
						planeContact = true;
					}
				}
				else
				{
					cachedBody = baseId;
					cachedAxis = axisId;
					Contact::contactFeatureMatches++;
					return false;
				}
			}
		}
		Contact::contactFeatureMisses++;

		if (checkLastFeature)
		{
			if (feature[0] != lastFeature[0] || feature[1] != lastFeature[1])
			{
				if (!(bestPlaneLength * 1.01f < lastPlaneLength))
				{
					bestPlaneLength = lastPlaneLength;
					feature[0] = lastFeature[0];
					feature[1] = lastFeature[1];
				}
			}
		}

		const G3D::CoordinateFrame& primPV0 = getPrimitive(0)->getBody()->getPVUnsafe().position;
		const G3D::CoordinateFrame& primPV1 = getPrimitive(1)->getBody()->getPVUnsafe().position;
		const G3D::Vector3* e0 = &block(0)->getExtent();
		const G3D::Vector3* e1 = &block(1)->getExtent();

		G3D::Vector3 p0p1 = primPV1.translation - primPV0.translation;

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				G3D::Vector3 crossAxis = primPV0.rotation.getColumn(i).cross(primPV1.rotation.getColumn(j));
				if (crossAxis.unitize() <= 0.001f)
					return planeContact;

				float p0p1inCrossAxis = crossAxis.dot(p0p1);

				G3D::Vector3 crossAxisMulPV0rot = crossAxis * primPV0.rotation;
				G3D::Vector3 crossAxisMulPV1rot = crossAxis * primPV1.rotation;

				float what = Math::taxiCabMagnitude(crossAxisMulPV0rot * *e0) +
				             Math::taxiCabMagnitude(crossAxisMulPV1rot * *e1) - fabs(p0p1inCrossAxis);
				if (what > overlapIgnored)
				{
					if (what < bestEdgeLength)
					{
						bestEdgeLength = what;

						if (what * 10.0f < bestPlaneLength)
						{
							if (p0p1inCrossAxis > 0.0f)
							{
								feature[0] = block(0)->getClosestEdge(primPV0.rotation, (NormalId)i, crossAxis) + 6;
								feature[1] = block(1)->getClosestEdge(primPV1.rotation, (NormalId)j, -crossAxis) + 6;
							}
							else
							{
								feature[0] = block(0)->getClosestEdge(primPV0.rotation, (NormalId)i, -crossAxis) + 6;
								feature[1] = block(1)->getClosestEdge(primPV1.rotation, (NormalId)j, crossAxis) + 6;
							}
							planeContact = false;
						}
					}
				}
				else
				{
					return false;
				}
			}
		}
		return true;
	}

	bool BlockBlockContact::computeIsColliding(float overlapIgnored)
	{
		return Primitive::aaBoxCollide(*getPrimitive(0), *getPrimitive(1)) && getBestPlaneEdge(overlapIgnored);
	}

	ContactConnector* BlockBlockContact::matchContactConnector(
	    Body* b0, Body* b1, GeoPairType _pairType, int param0, int param1)
	{
		for (int i = 0; i < matched.size(); i++)
		{
			if (matched[i] == false)
			{
				if (connectors[i]->match(b0, b1, _pairType, param0, param1))
				{
					matched[i] = true;
					Contact::contactPairMatches++;
					connectors[i]->setBody(0, b0);
					connectors[i]->setBody(1, b1);
					return connectors[i];
				}
			}
		}

		Contact::contactPairMisses++;
		ContactConnector* connector = createConnector(b0, b1);
		connectors.append(connector);
		matched.append(true);
		return connector;
	}

	void BlockBlockContact::loadGeoPairEdgeEdgePlane(int edgeBody, int planeBody, int edge0, int edge1)
	{
		NormalId edgeNormal0 = block(edgeBody)->getEdgeNormal(edge0);
		NormalId edgeNormal1 = block(planeBody)->getEdgeNormal(edge1);

		ContactConnector* matched = matchContactConnector(getPrimitive(edgeBody)->getBody(),
		    getPrimitive(planeBody)->getBody(), EDGE_EDGE_PLANE_PAIR, edgeNormal0, edgeNormal1);

		const G3D::Vector3& gridSize = getPrimitive(edgeBody)->getGeometry()->getGridSize();
		float edgeLength = gridSize[edgeNormal0 % 3];
		NormalId plane = planeID;

		matched->setEdgeEdgePlane(block(edgeBody)->getEdgeVertex(edge0), block(planeBody)->getEdgeVertex(edge1),
		    edgeNormal0, edgeNormal1, plane, edgeLength);
	}

	int BlockBlockContact::intersectRectQuad(G3D::Vector2& planeRect, G3D::Vector2 (&otherQuad)[4])
	{
		bool quadCrossRect[4][4];

		bool quadIn[4] = {true, true, true, true};

		int foundCounter = 0;

		for (int i = 3; i >= 0; i--)
		{
			if (otherQuad[i].y <= planeRect.y)
			{
				quadCrossRect[0][i] = true;
			}
			else
			{
				quadCrossRect[0][i] = false;
				quadIn[i] = false;
			}

			if (otherQuad[i].x >= -planeRect.x)
			{
				quadCrossRect[1][i] = true;
			}
			else
			{
				quadCrossRect[1][i] = false;
				quadIn[i] = false;
			}

			if (otherQuad[i].y >= -planeRect.y)
			{
				quadCrossRect[2][i] = true;
			}
			else
			{
				quadCrossRect[2][i] = false;
				quadIn[i] = false;
			}

			if (otherQuad[i].x <= planeRect.x)
			{
				quadCrossRect[3][i] = true;
			}
			else
			{
				quadCrossRect[3][i] = false;
				quadIn[i] = false;
			}
		}

		for (int i = 3; i >= 0; i--)
		{
			if (quadIn[i])
			{
				loadGeoPairPointPlane(bOther, bPlane, i, otherPlaneID, planeID);
				foundCounter++;
			}
		}

		if (foundCounter == 4)
			return foundCounter;
		else
		{
			bool rectCrossQuad[4][4];
			G3D::Vector2 rect[4];
			rect[0] = G3D::Vector2(planeRect.x, planeRect.y);
			rect[1] = G3D::Vector2(-planeRect.x, planeRect.y);
			rect[2] = G3D::Vector2(-planeRect.x, -planeRect.y);
			rect[3] = G3D::Vector2(planeRect.x, -planeRect.y);

			bool rectIn[4] = {true, true, true, true};

			for (int i = 3; i >= 0; i--)
			{
				G3D::Vector2& current = otherQuad[i];
				G3D::Vector2& currentO = otherQuad[(i + 3) % 4];
				for (int j = 0; j < 4; j++)
				{
					G3D::Vector2 math1 = rect[j] - current;
					G3D::Vector2 math2 = currentO - current;

					if ((math2.x * math1.y) - (math2.y * math1.x) >= 0.0f)
					{
						rectCrossQuad[i][j] = true;
					}
					else
					{
						rectCrossQuad[i][j] = false;
						rectIn[j] = false;
					}
				}
			}

			int wasZero = foundCounter == 0;

			for (int i = 0; i < 4; i++)
			{
				if (rectIn[i])
				{
					loadGeoPairPointPlane(bPlane, bOther, i, planeID, otherPlaneID);
					foundCounter++;
				}
			}

			if (wasZero && foundCounter == 4)
				return foundCounter;
			else
			{
				for (int i = 0; i < 4; i++)
				{
					for (int j = 3; j >= 0; j--)
					{
						if (quadCrossRect[i][j] != quadCrossRect[i][(j + 3) % 4] &&
						    rectCrossQuad[j][i] != rectCrossQuad[j][(i + 1) % 4])
						{
							loadGeoPairEdgeEdgePlane(bOther, bPlane,
							    block(bOther)->faceVertexToEdge(otherPlaneID, (j + 3) % 4),
							    block(bPlane)->faceVertexToEdge(planeID, i));
							foundCounter++;
						}
					}
				}
				return foundCounter;
			}
		}
	}

	int BlockBlockContact::computePlaneContact()
	{
		if (feature[0] >= 0)
		{
			planeID = (NormalId)feature[0];
			bPlane = 0;
			bOther = 1;
		}
		else
		{
			planeID = (NormalId)feature[1];
			bPlane = 1;
			bOther = 0;
		}
		const G3D::CoordinateFrame& otherFrame = getPrimitive(bOther)->getBody()->getPVUnsafe().position;
		const G3D::CoordinateFrame& planeFrame = getPrimitive(bPlane)->getBody()->getPVUnsafe().position;
		G3D::CoordinateFrame otherToPlane = planeFrame.inverse() * otherFrame;
		Block& otherBlock = *block(bOther);
		Block& planeBlock = *block(bPlane);
		G3D::Vector3 n = Math::getWorldNormal(planeID, planeFrame);
		otherPlaneID = Math::getClosestObjectNormalId(-n, otherFrame.rotation);
		G3D::Vector2 planeRect = planeBlock.getProjectedVertex(*planeBlock.getFaceVertex(planeID, 0), planeID);
		G3D::Vector2 otherQuad[4];
		for (int i = 0; i < 4; i++)
		{
			const G3D::Vector3& v = *otherBlock.getFaceVertex(otherPlaneID, i);
			G3D::Vector3 world = otherToPlane.pointToWorldSpace(v);
			otherQuad[i] = otherBlock.getProjectedVertex(world, planeID);
		}
		return intersectRectQuad(planeRect, otherQuad);
	}

	bool BlockBlockContact::stepContact()
	{
		if (Primitive::aaBoxCollide(*getPrimitive(0), *getPrimitive(1)) && getBestPlaneEdge(0.0f))
			separation = -1.0f;
		else
			separation = 1e9f;
		updateConnectors();
		return separation <= 0.0f;
	}

	// own).
	inline Ball* BallBallContact::ball(int i)
	{
		return static_cast<Ball*>(getPrimitive(i)->getGeometry());
	}

	bool BallBallContact::computeIsColliding(float overlapIgnored)
	{
		float b0Radius = ball(0)->getRadius();
		float b1Radius = ball(1)->getRadius();

		G3D::Vector3 delta = getPrimitive(1)->getBody()->getPVUnsafe().position.translation -
		                     getPrimitive(0)->getBody()->getPVUnsafe().position.translation;
		float b0b1RadiusSum = b0Radius + b1Radius;

		if (b0b1RadiusSum > Math::longestVector3Component(delta))
			return delta.magnitude() < (b0b1RadiusSum - overlapIgnored);
		else
			return false;
	}

	bool BallBallContact::stepContact()
	{
		if (BallBallContact::computeIsColliding(0.0f))
		{
			if (inStage(kernelStageType))
			{
				if (!ballBallConnector)
					ballBallConnector = createConnector(getPrimitive(0)->getBody(), getPrimitive(1)->getBody());

				ballBallConnector->setBallBall(ball(0)->getRadius(), ball(1)->getRadius());
			}
			return true;
		}
		else
		{
			deleteAllConnectors();
		}

		return false;
	}

	Contact::Contact(Primitive* prim0, Primitive* prim1)
	    : Edge(prim0, prim1),
	      lastContactStep(-1),
	      steppingIndex(-1),
	      jointK(0),
	      elasticJointK(0),
	      kFriction(0)
	{
	}

	void Contact::deleteConnector(ContactConnector*& c)
	{
		getKernel()->removeConnector(c);
		delete c;
		c = NULL;
	}

	ContactConnector::ContactConnector(float _k, float _kNeg, float _kFriction) : geoPair()
	{
		k = _k;
		kNeg = _kNeg;
		kFriction = _kFriction;
		frictionOffset = G3D::Vector3::zero();
		firstApproach = 0;
		threshold = 0;
		forceMagLast = 0;
	}

	bool BallBlockContact::computeIsColliding(float overlapIgnored)
	{
		int onBorder;
		G3D::Vector3int16 clip;
		G3D::Vector3 projectionInBlock;
		return computeIsColliding(onBorder, clip, projectionInBlock, overlapIgnored);
	}

	void Contact::onPrimitiveContactParametersChanged()
	{
		Primitive* prim0 = getPrimitive(0);
		Primitive* prim1 = getPrimitive(1);

		kFriction = std::min(prim0->getFriction(), prim1->getFriction());
		float elasticity = std::min(prim0->getElasticity(), prim1->getElasticity());

		jointK = std::min(prim0->getJointK(), prim1->getJointK());
		elasticJointK = Constants::getElasticMultiplier(elasticity) * jointK;
	}

	int Contact::contactPairMatches;    // 0097b880 (++ by BlockBlockContact 00607d3b)
	int Contact::contactPairMisses;     // 0097b884 (++ by 00607d07)
	int Contact::contactFeatureMatches; // 0097b888 (++ by 00607588)
	int Contact::contactFeatureMisses;  // 0097b88c (++ by 00607548)

	float BlockBlockContact::contactPairHitRatio()
	{
		int sum = contactPairMatches + contactPairMisses;
		if (sum == 0)
			return -1.0f;
		else
			return (float)contactPairMatches / sum;
	}

	float BlockBlockContact::contactFeatureHitRatio()
	{
		int n = contactFeatureMatches + contactFeatureMisses;
		if (n == 0)
			return -1.0f;
		return (float)contactFeatureMatches / n;
	}

	ContactConnector* Contact::createConnector(Body* b0, Body* b1)
	{
		ContactConnector* answer = new ContactConnector(jointK, elasticJointK, kFriction);
		answer->setBody(0, b0);
		answer->setBody(1, b1);
		getKernel()->insertConnector(answer);
		return answer;
	}

	bool Contact::step(int uiStepId)
	{
		bool result = stepContact();
		if (result)
		{
			if (lastContactStep == -1)
				Primitive::onNewTouch(getPrimitive(0), getPrimitive(1));
			lastContactStep = uiStepId;
		}
		else if (lastContactStep < uiStepId)
		{
			lastContactStep = -1;
		}
		return result;
	}

	bool Contact::computeIsAdjacent(float spaceAllowed)
	{
		if (computeIsColliding(spaceAllowed))
			return false;
		else
			return computeIsColliding(-spaceAllowed);
	}

	// their own).

	bool BallBlockContact::computeIsColliding(
	    int& onBorder, G3D::Vector3int16& clip, G3D::Vector3& projectionInBlock, float overlapIgnored)
	{
		Primitive* ballPrimitive = ballPrim();
		Primitive* blockPrimitive = blockPrim();

		if (Primitive::aaBoxCollide(*ballPrimitive, *blockPrimitive))
		{
			Body* ballBody = ballPrimitive->getBody();
			Body* blockBody = blockPrimitive->getBody();

			const PV& ballPV = ballBody->getPVUnsafe();
			const PV& blockPV = blockBody->getPVUnsafe();

			G3D::Vector3 blockToBall = ballPV.position.translation - blockPV.position.translation;

			projectionInBlock = blockPV.position.rotation.transpose() * blockToBall;

			block()->projectToFace(projectionInBlock, clip, onBorder);

			G3D::Vector3 blockPtWorld = blockPV.position.pointToWorldSpace(projectionInBlock);

			return (blockPtWorld - ballPV.position.translation).magnitude() < ball()->getRadius() - overlapIgnored;
		}

		return false;
	}

	bool BallBlockContact::stepContact()
	{
		G3D::Vector3int16 clip(0, 0, 0);
		G3D::Vector3 projectionInBlock(0.0f, 0.0f, 0.0f);
		int onBorder;

		if (BallBlockContact::computeIsColliding(onBorder, clip, projectionInBlock, 0.0f))
		{
			if (inStage(kernelStageType))
			{
				if (!ballBlockConnector)
					ballBlockConnector = createConnector(ballPrim()->getBody(), blockPrim()->getBody());

				const G3D::Vector3* offset;
				NormalId normId;
				GeoPairType ballInsideType;

				if (onBorder)
					ballInsideType = block()->getBallBlockInfo(onBorder, clip, offset, normId);
				else
					ballInsideType = block()->getBallInsideInfo(projectionInBlock, offset, normId);

				ballBlockConnector->setBallBlock(ball()->getRadius(), offset, normId, ballInsideType);
			}
			return true;
		}
		else
		{
			deleteAllConnectors();
		}

		return false;
	}

	void BlockBlockContact::loadGeoPairPointPlane(
	    int pointBody, int planeBody, int pointID, NormalId pointFaceID, NormalId planeFaceID)
	{
		ContactConnector* matched = matchContactConnector(getPrimitive(pointBody)->getBody(),
		    getPrimitive(planeBody)->getBody(), POINT_PLANE_PAIR, pointID, planeFaceID);

		matched->getGeoPair().setPointPlane(planeFaceID, pointID,
		    static_cast<Block*>(getPrimitive(pointBody)->getGeometry())->getFaceVertex(pointFaceID, pointID),
		    static_cast<Block*>(getPrimitive(planeBody)->getGeometry())->getFaceVertex(planeFaceID, 0));
	}

// Direct geometry-pointer load: Edge::prim0[i] (+0xc) -> Primitive::geometry (+0x9c).
#define GEO_BLOCK(i) ((Block*)(*(char**)(*(char**)((char*)this + 0xc + 4 * (i)) + 0x9c)))

	void BlockBlockContact::loadGeoPairEdgeEdge(int b0, int b1, int edge0, int edge1)
	{
		NormalId edgeNormal0 = block(b0)->getEdgeNormal(edge0);
		NormalId edgeNormal1 = block(b1)->getEdgeNormal(edge1);

		Body* body1 = getPrimitive(b1)->getBody();
		Body* body0 = getPrimitive(b0)->getBody();
		ContactConnector* matched = matchContactConnector(body0, body1, EDGE_EDGE_PAIR, edgeNormal0, edgeNormal1);

		const G3D::Vector3* offset1 = GEO_BLOCK(b1)->getEdgeVertex(edge1);
		const G3D::Vector3* offset0 = GEO_BLOCK(b0)->getEdgeVertex(edge0);
		matched->setEdgeEdge(offset0, offset1, edgeNormal0, edgeNormal1);
	}
}

#pragma float_control(precise, on, push)
#include "v8world/ContactManager.h"
#include "v8world/SpatialHash.h"

namespace RBX
{
	BlockBlockContact::BlockBlockContact(Primitive* p0, Primitive* p1) : Contact(p0, p1)
	{
		separation = 1e9f;
		feature[0] = -1;
		feature[1] = -1;
		cachedBody = 0;
		cachedAxis = 0;
		separatingAxisId = 0;
		separatingBodyId = 0;
	}

	int BlockBlockContact::numConnectors() const
	{
		return connectors.size();
	}

	ContactConnector* BlockBlockContact::getConnector(int i)
	{
		return connectors[i];
	}

	// 00607c60: Contact::deleteConnector 00606d10 inlined (same original unit), without its own null test.
	void BlockBlockContact::deleteAllConnectors()
	{
		for (int i = 0; i < connectors.size(); ++i)
		{
			ContactConnector*& c = connectors[i];
			getKernel()->removeConnector(c);
			delete c;
			c = NULL;
		}
		connectors.fastClear();
		matched.fastClear();
	}

	// 00607e00: from the last connector down; connector i is removed unless matched[i] and its GeoPair test
	// G3D::Array::fastRemove on both arrays (resize 006078f0 / 0047ff20 with shrink), then Contact::deleteConnector
	// 00606d10 inlined as in deleteAllConnectors: Kernel::removeConnector 005fb1f0 and the deleting destructor.
	void BlockBlockContact::deleteUnmatchedConnectors()
	{
		for (int i = connectors.size() - 1; i >= 0; i--)
		{
			if (!matched[i] || !connectors[i]->isGeoPairWithinTolerance())
			{
				ContactConnector* connector = connectors[i];
				connectors.fastRemove(i);
				matched.fastRemove(i);
				getKernel()->removeConnector(connector);
				delete connector;
			}
		}
	}

// the IPipelined2008.h inKernel inline (no RBXASSERT) under the opt-in kernel-stages IStage (native-flags).
// 006087a0: inKernel compares IPipelined::currentStage->getStageType() with 7, the 2008 KERNEL_STAGE, with no assertion:

	void BlockBlockContact::updateConnectors()
	{
		if (separation <= 0.0f)
		{
			if (inStage((IStage::StageType)7))
			{
				matched.resize(connectors.size(), false);
				for (int i = 0; i < connectors.size(); ++i)
					matched[i] = false;

				if (planeContact)
					computePlaneContact();
				else
					loadGeoPairEdgeEdge(0, 1, feature[0] - 6, feature[1] - 6);

				deleteUnmatchedConnectors();
			}
		}
		else
		{
			deleteAllConnectors();
			feature[0] = -1;
			feature[1] = -1;
		}
	}
}

void RBX::ContactManager::doStats()
{
	spatialHash->doStats();
}
#pragma float_control(pop)
