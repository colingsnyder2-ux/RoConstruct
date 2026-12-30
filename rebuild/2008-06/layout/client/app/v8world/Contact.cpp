// Contact.cpp
// RunningAverageState, Contact, BlockBlockContact, BallBallContact, and BallBlockContact.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Joint.h"
#include "v8world/ContactManager.h"
#include "v8world/SleepStage.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/DebugSettings.h"
#include "v8kernel/Kernel.h"
#include "v8world/SpatialHash.h"
#include "v8world/SimJobStage.h"
#include "v8world/ClumpStage.h"
#include "v8world/JointStage.h"
#include <intrin.h>
#include "v8world/Ball.h"
#include "v8world/Block.h"


namespace RBX
{
	class Joint;
	class Primitive;

	// Forward declaration for JointBuilder::canJoin.
	class JointBuilder
	{
	public:
		static Joint* canJoin(Primitive* p0, Primitive* p1);
	};

	void RunningAverageState::update(const G3D::CoordinateFrame& cofm, float radius)
	{
		float weightNew = 1.0f - 0.75f;
		position = 0.75f * position + weightNew * cofm.translation;
		angles = (angles * 0.75f) + (Quaternion(cofm.rotation) * (weightNew * radius));
	}

	// Reports whether a body has stayed within tolerance of its average pose.
	bool RunningAverageState::withinTolerance(const G3D::CoordinateFrame& cofm, float radius, float tolerance)
	{
		G3D::Vector3 deltaPos = Math::vector3Abs(position - cofm.translation);
		if (Math::maxAxisLength(deltaPos) > tolerance)
			return false;
		Quaternion deltaAngles = Quaternion(cofm.rotation) * radius;
		if ((angles - deltaAngles).maxComponent() > tolerance)
			return false;
		return true;
	}

	// Compares the parts' facing surfaces and returns a suitable new joint, or null.
	Joint* JointBuilder::canJoin(Primitive* p0, Primitive* p1)
	{
		const Extents& extents0 = p0->getFastFuzzyExtents();
		const Extents& extents1 = p1->getFastFuzzyExtents();

		if (extents0.separatedByMoreThan(extents1, 0.05f))
		{
			return NULL;
		}

		const G3D::CoordinateFrame& c0 = p0->getCoordinateFrame();
		const G3D::CoordinateFrame& c1 = p1->getCoordinateFrame();

		for (int i = 0; i < 6; i++)
		{
			int axis = i % 3;
			G3D::Vector3 faceNormal;
			faceNormal.x = c0.rotation[0][axis];
			faceNormal.y = c0.rotation[1][axis];
			faceNormal.z = c0.rotation[2][axis];
			faceNormal *= ((i / 3) * -2 + 1);

			NormalId nId1 = Math::getClosestObjectNormalId(-faceNormal, c1.rotation);
			Joint* joint = RotateJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = WeldJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = SnapJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;

			joint = GlueJoint::canBuildJoint(p0, p1, (NormalId)i, nId1);

			if (joint)
				return joint;
		}
		return NULL;
	}

	// True if this pair already covers the same bodies and features.
	inline bool GeoPair::match(Body* _b0, Body* _b1, GeoPairType _pairType, int id0, int id1)
	{
		if (_pairType == POINT_PLANE_PAIR)
		{
			return _b0 == body0 && _b1 == body1 && id0 == pairData.point0ID && id1 == pairData.normalID1;
		}
		else if (_pairType == EDGE_EDGE_PLANE_PAIR)
		{
			return _b0 == body0 && _b1 == body1 && id0 == pairData.normalID0 && id1 == pairData.normalID1;
		}
		else
		{
			return (_b0 == body0 && _b1 == body1 && id0 == pairData.normalID0 && id1 == pairData.normalID1) ||
			       (_b0 == body1 && _b1 == body0 && id0 == pairData.normalID1 && id1 == pairData.normalID0);
		}
	}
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

	// Separating-axis search for the best touching face or edge pair between two blocks.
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

			Body* bBase = getPrimitive(baseId)->getBody();
			Body* bTest = getPrimitive(testId)->getBody();
			const G3D::CoordinateFrame& primPV0 = bBase->getPVUnsafe().position;
			const G3D::CoordinateFrame& primPV1 = bTest->getPVUnsafe().position;
			const G3D::Vector3& eBase = block(baseId)->getExtent();
			const G3D::Vector3& eTest = block(testId)->getExtent();

			G3D::Vector3 rotTransMul = primPV0.pointToObjectSpace(primPV1.translation);

			for (int j = cachedAxis; j < cachedAxis + 3; j++)
			{
				int axisId = j % 3;

				float what = Math::taxiCabMagnitude(primPV0.rotation.getColumn(axisId) * primPV1.rotation * eTest) +
				             eBase[axisId] - fabs(rotTransMul[axisId]);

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
		const G3D::Vector3& e0 = block(0)->getExtent();
		const G3D::Vector3& e1 = block(1)->getExtent();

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

				float what = Math::taxiCabMagnitude(crossAxisMulPV1rot * e1) +
				             Math::taxiCabMagnitude(crossAxisMulPV0rot * e0) - fabs(p0p1inCrossAxis);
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

	// Reuses an existing unmatched connector for the same feature pair, or creates one.
	ContactConnector* BlockBlockContact::matchContactConnector(
	    Body* b0, Body* b1, GeoPairType _pairType, int id0, int id1)
	{
		for (int i = 0; i < matched.size(); i++)
		{
			if (!matched[i])
			{
				if (connectors[i]->match(b0, b1, _pairType, id0, id1))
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

	// Sets up a connector for two crossing edges resolved along the contact face.
	void BlockBlockContact::loadGeoPairEdgeEdgePlane(int edgeBody, int planeBody, int edge0, int edge1)
	{
		NormalId edgeNormal0 = block(edgeBody)->getEdgeNormal(edge0);
		NormalId edgeNormal1 = block(planeBody)->getEdgeNormal(edge1);

		ContactConnector* matched = matchContactConnector(getPrimitive(edgeBody)->getBody(),
		    getPrimitive(planeBody)->getBody(), EDGE_EDGE_PLANE_PAIR, edgeNormal0, edgeNormal1);

		matched->setEdgeEdgePlane(block(edgeBody)->getEdgeVertex(edge0),
		    static_cast<Block*>((&prim0)[planeBody]->geometry)->getEdgeVertex(edge1), edgeNormal0, edgeNormal1, planeID,
		    block(edgeBody)->getGridSize()[edgeNormal0 % 3]);
	}

	// Clips a projected quad against a face rectangle and lists the overlap points.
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

	// Picks the reference face and builds contact points against the other block.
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

	// Updates block-block connectors and reports whether they are touching.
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

	// True if two balls overlap by more than the allowed amount.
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

	// Creates or updates the single connector between two colliding balls.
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

	// Removes a connector from the kernel and frees it.
	void Contact::deleteConnector(ContactConnector*& c)
	{
		getKernel()->removeConnector(c);
		delete c;
		c = NULL;
	}

	// Ball-block overlap test that discards the extra detail.
	bool BallBlockContact::computeIsColliding(float overlapIgnored)
	{
		int onBorder;
		G3D::Vector3int16 clip;
		G3D::Vector3 projectionInBlock;
		return computeIsColliding(onBorder, clip, projectionInBlock, overlapIgnored);
	}

	// Recomputes friction and stiffness from the two parts' material values.
	void Contact::onPrimitiveContactParametersChanged()
	{
		Primitive* prim0 = getPrimitive(0);
		Primitive* prim1 = getPrimitive(1);

		kFriction = std::min(prim0->getFriction(), prim1->getFriction());
		float elasticity = std::min(prim0->getElasticity(), prim1->getElasticity());

		jointK = std::min(prim0->getJointK(), prim1->getJointK());
		elasticJointK = Constants::getElasticMultiplier(elasticity) * jointK;
	}

	int Contact::contactPairMatches;
	int Contact::contactPairMisses;
	int Contact::contactFeatureMatches;
	int Contact::contactFeatureMisses;

	// Fraction of connector matches that reused an old connector, or -1 with no data.
	float BlockBlockContact::contactPairHitRatio()
	{
		int sum = contactPairMatches + contactPairMisses;
		if (sum == 0)
			return -1.0f;
		else
			return (float)contactPairMatches / sum;
	}

	// Fraction of feature checks that matched, or -1 with no data.
	float BlockBlockContact::contactFeatureHitRatio()
	{
		int n = contactFeatureMatches + contactFeatureMisses;
		if (n == 0)
			return -1.0f;
		return (float)contactFeatureMatches / n;
	}

	// Creates a connector between two bodies and adds it to the kernel.
	ContactConnector* Contact::createConnector(Body* b0, Body* b1)
	{
		ContactConnector* answer = new ContactConnector(jointK, elasticJointK, kFriction);
		answer->setBody(0, b0);
		answer->setBody(1, b1);
		getKernel()->insertConnector(answer);
		return answer;
	}

	// Steps the contact and reports new touches.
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

	// True if the parts are within a margin of touching but do not overlap.
	bool Contact::computeIsAdjacent(float spaceAllowed)
	{
		if (computeIsColliding(spaceAllowed))
			return false;
		else
			return computeIsColliding(-spaceAllowed);
	}

	// their own).

	// Tests a ball against a block and returns where on the block it touches.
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

	// Creates or updates the connector for a ball touching a block.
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

	// Sets up a connector for a block corner against a face.
	void BlockBlockContact::loadGeoPairPointPlane(
	    int pointBody, int planeBody, int pointID, NormalId pointFaceID, NormalId planeFaceID)
	{
		ContactConnector* matched = matchContactConnector(getPrimitive(pointBody)->getBody(),
		    getPrimitive(planeBody)->getBody(), POINT_PLANE_PAIR, pointID, planeFaceID);

		matched->getGeoPair().setPointPlane(planeFaceID, pointID,
		    static_cast<Block*>(getPrimitive(pointBody)->getGeometry())->getFaceVertex(pointFaceID, pointID),
		    static_cast<Block*>(getPrimitive(planeBody)->getGeometry())->getFaceVertex(planeFaceID, 0));
	}

	// Sets up a connector between two block edges.
	void BlockBlockContact::loadGeoPairEdgeEdge(int b0, int b1, int edge0, int edge1)
	{
		NormalId edgeNormal0 = block(b0)->getEdgeNormal(edge0);
		NormalId edgeNormal1 = block(b1)->getEdgeNormal(edge1);

		Body* body1 = getPrimitive(b1)->getBody();
		Body* body0 = getPrimitive(b0)->getBody();
		ContactConnector* matched = matchContactConnector(body0, body1, EDGE_EDGE_PAIR, edgeNormal0, edgeNormal1);

		const G3D::Vector3* offset1 = static_cast<Block*>((&prim0)[b1]->geometry)->getEdgeVertex(edge1);
		const G3D::Vector3* offset0 = static_cast<Block*>((&prim0)[b0]->geometry)->getEdgeVertex(edge0);
		matched->setEdgeEdge(offset0, offset1, edgeNormal0, edgeNormal1);
	}
}

#pragma float_control(precise, on, push)

namespace RBX
{
	// Initialises the cached separation and feature state.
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

	// From the last connector down, removes every connector whose GeoPair was not matched.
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

	// Rebuilds connectors for the current contact and deletes the unused ones.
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
#pragma float_control(pop)

