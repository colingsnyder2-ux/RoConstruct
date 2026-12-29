// Kernel.cpp
// The physics kernel: owns bodies, points and connectors and integrates each world step.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8kernel/Connector.h"
#include "util/Profiling.h"
#include "v8kernel/Kernel.h"
#include <G3D/Array.h>
#include "util/IndexArray.h"
#include "v8kernel/Body.h"
#include "v8kernel/Point.h"

namespace RBX
{
	class KernelData
	{
	public:
		KernelData();                                                       // 005fb5f0
		~KernelData();                                                      // 005fa970

		// The donor IndexArray (single G3D::Array, same layout): bodyKineticEnergy 005faa50 reads the element by value
		// (IndexArray::operator[] returns tInstance*); Body::getKernelIndex is inline (removeBody 005fb110).
		IndexArray<Body, &Body::getKernelIndex> bodies;                     // +0x0
		// INFERRED: Array<Body*> (005fabc0 / 005fa770); 005faff0 / 005fb050 maintain Body +0x4 inline.
		// The leaf-body helpers 005faed0 / 005faf20 / 005faf90 / 005faff0 / 005fb050 are byte-identical only with the
		// IndexArray inline shape (fastAppend copies its by-value argument inside the branch; fastRemove's register use),
		// which needs a Body +0x4 accessor in native-headers/v8kernel/Body2008.h (not assigned to this batch; proposal:
		// `int& getLeafBodyIndex()` plus `friend class Kernel; friend class KernelData;`, then define
		// BODY_HEADER_GRANTS_KERNEL_ACCESS). Same 0xc-byte layout either way.
#ifdef BODY_HEADER_GRANTS_KERNEL_ACCESS
		IndexArray<Body, &Body::getLeafBodyIndex> leafBodies;               // +0xc  (analog name)
#else
		G3D::Array<Body*> leafBodies;                                       // +0xc  (analog name)
#endif
		// The donor IndexArray: removePoint 005fb1a0 / newPoint 005fb260 index it through the out-of-line Point::
		// getKernelIndex 005fa610 and grow / shrink it with Array<Point*>::append 005fac30 / resize 005fa870.
		IndexArray<Point, &Point::getKernelIndex> points;                   // +0x18
		IndexArray<Connector, &Connector::getKernelIndex> connectors;       // +0x24
		IndexArray<Connector, &Connector::getKernelIndex> connectors2ndPass; // +0x30

		// 005faff0 (`ret 4`): for i in 0..1, Connector::getBody(i) (slot 4); a non-NULL body gets ++[body + 0x8] and,
		// when its root (+0x10) is in the kernel (root kernelIndex +0x0 != -1), it is not the root and its +0x4 index
		// is < 0, is appended to leafBodies with +0x4 = leafBodies.size() (analog name).
		void onConnectorAdded(Connector* c);                                // 005faff0
		// 005fb050 (`ret 4`): for i in 0..1, getBody(i); --[body + 0x8]; when it drops to 0 and +0x4 >= 0 the body is
		// swap-removed from leafBodies and +0x4 = -1 (analog name).
		void onConnectorRemoved(Connector* c);                              // 005fb050
		// 005faf90 (`ret 4`; caller Kernel::insertBody 005fb0e0): a body still in leafBodies (+0x4 >= 0) is swap-removed from
		// it, then bodies fastAppend (Array<Body*>::append 005fabc0) and addLeafBodies 005faed0 (analog name).
		void insertBody(Body* b);                                           // 005faf90
		// 005faed0 (`ret 4`, recursive): appends every descendant with numConnectors (+0x8) > 0 to leafBodies, setting its
		// +0x4 index (analog name).
		void addLeafBodies(Body* b);                                        // 005faed0
		// 005faf20 (`ret 4`, recursive; caller Kernel::removeBody 005fb110): updatePV 00599360 of the body, then every
		// descendant in leafBodies is swap-removed and its +0x4 index reset to -1 (analog name).
		void removeLeafBodies(Body* b);                                     // 005faf20
};
}
#include "v8datamodel/BrickColor.h"
#include <boost/thread/recursive_mutex.hpp>

#include "v8kernel/Constants.h"
#include "util/Units.h"
namespace RBX
{
	// Sums the kinetic energy of all bodies.
	float Kernel::bodyKineticEnergy() const
	{
		float totalEnergy = 0.0;

		for (int i = 0; i < kernelData->bodies.size(); i++)
			totalEnergy += kernelData->bodies[i]->kineticEnergy();

		return totalEnergy;
	}

	// Sums the spring potential energy of all connectors.
	float Kernel::connectorSpringEnergy() const
	{
		float springPotential = 0.0f;

		for (int i = 0; i < kernelData->connectors.size(); ++i)
			springPotential += kernelData->connectors[i]->potentialEnergy();

		return springPotential;
	}

	// Math::orthonormalizeIfNecessary 005df0a0 of the rotation, Body::setCoordinateFrame 00614400. INFERRED name.
	void Kernel::moveBodiesTest(const G3D::Vector3& delta)
	{
		KernelData* data = kernelData;

		for (int i = 0; i < data->bodies.size(); i++)
		{
			Body* body = data->bodies[i];
			G3D::CoordinateFrame cframe = body->getCoordinateFrame();
			cframe.translation += delta;
			Math::rotateAboutYGlobal(cframe, 0.01f);
			Math::orthonormalizeIfNecessary(cframe.rotation);
			body->setCoordinateFrame(cframe);
		}
	}

	// Test mode that drives bodies back and forth in a fixed cycle.
	void Kernel::stepMoveBodiesTest(int worldStepId)
	{
		if (worldStepId % Constants::worldStepsPerUiStep() == 0)
		{
			int uiStepId = worldStepId / Constants::worldStepsPerUiStep();
			G3D::Vector3 direction(0.0f, 0.0f, 0.0f);

			switch ((uiStepId / Constants::uiStepsPerSec()) % 4)
			{
			case 0:
				direction.x = 1.0f;
				break;
			case 1:
				direction.y = 1.0f;
				break;
			case 2:
				direction.x = -1.0f;
				break;
			case 3:
				direction.y = -1.0f;
				break;
			}

			direction *= 0.4f;
			moveBodiesTest(direction);
		}
	}

	void Kernel::insertConnector(Connector* c)
	{
		kernelData->connectors.fastAppend(c);
		kernelData->onConnectorAdded(c);
	}

	// Removes a connector and resets the real time connector list.
	void Kernel::removeConnector(Connector* c)
	{
		kernelData->onConnectorRemoved(c);
		realTimeConnectors.resize(0, false);
		kernelData->connectors.fastRemove(c);
	}

	void Kernel::removePoint(Point* point)
	{
		kernelData->points.fastRemove(point);
	}

	// Returns a shared point at that position on the body, creating one if needed.
	Point* Kernel::newPoint(Body* _body, const G3D::Vector3& worldPos)
	{
		Point* nPoint = new Point(_body);

		nPoint->setWorldPos(worldPos);

		for (int i = 0; i < kernelData->points.size(); i++)
		{
			if (Point::sameBodyAndOffset(*nPoint, *kernelData->points[i]))
			{
				kernelData->points[i]->numOwners++;
				delete nPoint;
				return kernelData->points[i];
			}
		}
		kernelData->points.fastAppend(nPoint);
		return nPoint;
	}

	// Releases a point and deletes it when it has no owners.
	void Kernel::deletePoint(Point* point)
	{
		if (point)
		{
			point->numOwners--;
			if (point->numOwners == 0)
			{
				removePoint(point);
				delete point;
			}
		}
	}

	// (Array<Body*>::append 005fabc0); then the child's own children. INFERRED name.
	void KernelData::addLeafBodies(Body* b)
	{
		for (int i = 0; i < b->numChildren(); i++)
		{
			Body* child = b->getChild(i);
			if (child->numConnectors > 0)
			{
				leafBodies.fastAppend(child);
			}
			addLeafBodies(child);
		}
	}

	// Removes all descendant bodies from the kernel's leaf body list.
	// children. INFERRED name.
	void KernelData::removeLeafBodies(Body* b)
	{
		b->updatePV();

		for (int i = 0; i < b->numChildren(); i++)
		{
			Body* child = b->getChild(i);
			if (child->leafBodyIndex >= 0)
				leafBodies.fastRemove(child);
			removeLeafBodies(child);
		}
	}

	// Array<Body*>::append 005fabc0), then addLeafBodies 005faed0. INFERRED name.
	void KernelData::insertBody(Body* b)
	{
		if (b->leafBodyIndex >= 0)
			leafBodies.fastRemove(b);
		bodies.fastAppend(b);
		addLeafBodies(b);
	}

	// Adds a body and gives it the kernel time step.
	void Kernel::insertBody(Body* b)
	{
		kernelData->insertBody(b);

		float dt = Constants::kernelDt();
		if (b->simBody)
			b->simBody->dt = dt;
	}

	// Removes a body and its leaf descendants from the simulation.
	// result discarded (INFERRED: an unused local), bodies +0x0 fastRemove inline (kernelIndex +0x0, Array<Body*>::resize
	void Kernel::removeBody(Body* b)
	{
		float dt = Constants::kernelDt();
		KernelData* data = kernelData;
		data->bodies.fastRemove(b);
		data->removeLeafBodies(b);

		if (b->simBody)
			b->simBody->dt = 0.0f;
	}

	// Counts the connector on its bodies and tracks leaf bodies.
	void KernelData::onConnectorAdded(Connector* c)
	{
		for (int i = 0; i < 2; i++)
		{
			Body* b = c->getBody(i);
			if (b)
			{
				b->numConnectors++;
				Body* root = b->getRoot();
				if (root->getKernelIndex() != -1 && b != root && b->leafBodyIndex < 0)
				{
					leafBodies.fastAppend(b);
				}
			}
		}
	}

	// Uncounts the connector and drops leaf bodies with none left.
	void KernelData::onConnectorRemoved(Connector* c)
	{
		for (int i = 0; i < 2; i++)
		{
			Body* b = c->getBody(i);
			if (b)
			{
				b->numConnectors--;
				if (b->leafBodyIndex >= 0 && b->numConnectors == 0)
					leafBodies.fastRemove(b);
			}
		}
	}

	int Kernel::matrixSize() const
	{
		return kernelData->connectors.size() + 6 * kernelData->bodies.size();
	}

	void Kernel::insertConnector2ndPass(Connector* c)
	{
		kernelData->connectors2ndPass.fastAppend(c);
	}

	void Kernel::removeConnector2ndPass(Connector* c)
	{
		kernelData->connectors2ndPass.fastRemove(c);
	}

	// Advances the simulation by one world step.
	void Kernel::stepWorld(int worldStepId, int uiStepId, bool throttling, bool moveBodiesTest)
	{
		if (moveBodiesTest)
		{
			stepMoveBodiesTest(worldStepId);
			return;
		}

		KernelData* data = kernelData;
		inStepCode = true;
		Profiling::Mark mark(*profilingKernel.get(), false);

		if (throttling)
		{
			realTimeConnectors.resize(0, false);

			for (int i = 0; i < data->connectors.size(); i++)
			{
				if (!data->connectors[i]->canThrottle())
				{
					realTimeConnectors.append(data->connectors[i]);
				}
			}
		}

		float kernelDt = Constants::kernelDt();
		int kernelSteps = Constants::kernelStepsPerWorldStep();

		for (int i = 0; i < kernelSteps; i++)
		{
			for (int j = 0; j < data->points.size(); j++)
			{
				data->points[j]->step();
			}

			if (throttling)
			{
				for (int j = 0; j < realTimeConnectors.size(); j++)
				{
					realTimeConnectors[j]->computeForce(kernelDt, throttling);
				}
			}
			else
			{
				for (int j = 0; j < data->connectors.size(); j++)
				{
					data->connectors[j]->computeForce(kernelDt, throttling);
				}
			}

			for (int j = 0; j < data->points.size(); j++)
			{
				data->points[j]->forceToBody();
			}

			for (int j = 0; j < data->connectors2ndPass.size(); j++)
			{
				data->connectors2ndPass[j]->computeForce(kernelDt, throttling);
			}

			for (int j = 0; j < data->bodies.size(); j++)
			{
				data->bodies[j]->step(throttling);
			}

			for (int j = 0; j < data->leafBodies.size(); j++)
			{
				data->leafBodies[j]->getPV();
			}
		}
		inStepCode = false;
	}

	Kernel::Kernel(IStage* upstream)
	    : IStage(upstream, NULL),
	      inStepCode(false),
	      kernelData(new KernelData()),
	      profilingKernel(new Profiling::CodeProfiler("Kernel"))
	{
		++numKernels;
	}

	int Kernel::solverIterations() const
	{
		return (int)sqrt(sqrt((double)(6 * kernelData->bodies.size() + kernelData->connectors.size() + 4))) + 1;
	}

	int Kernel::numBodies() const
	{
		return kernelData->bodies.size();
	}

	int Kernel::numPoints() const
	{
		return kernelData->points.size();
	}

	int Kernel::numConnectors() const
	{
		return kernelData->connectors.size();
	}

	int Kernel::numLeafBodies() const
	{
		return kernelData->leafBodies.size();
	}

	float Kernel::totalKineticEnergy() const
	{
		return connectorSpringEnergy() + bodyKineticEnergy();
	}

	KernelData::KernelData() {}

	inline KernelData::~KernelData() {}

	int Kernel::numKernels;

	Kernel::~Kernel()
	{
		--numKernels;
		delete kernelData;
	}

	IStage::StageType Kernel::getStageType()
	{
		return KERNEL_STAGE;
	}
}

#pragma float_control(precise, off, push)

namespace RBX
{
	void recoveredFrameMultiply(
	    const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out);
}

#pragma float_control(pop)

// INFERRED: cache member and function names.

namespace PlayerNativeMaterial
{
	namespace
	{
		struct Cache
		{
			std::map<RBX::BrickColor::Number, G3D::Color4> colors;
			std::map<RBX::BrickColor::Number, G3D::Color4> specular;
			boost::recursive_mutex mutex;
			Cache();
		};

		Cache::Cache() {}

		Cache* cache;
	}
}

inline void __cdecl initialize(void)
{
	PlayerNativeMaterial::cache = new PlayerNativeMaterial::Cache;
}

namespace RBX
{
	// Multiplies a matrix by the transpose of another.
	void mulMatrixMatrixTranspose(const G3D::Matrix3& _mat0, const G3D::Matrix3& _mat1, G3D::Matrix3& _answer)
	{
		const float* matrix0 = &_mat0[0][0];
		const float* matrix1 = &_mat1[0][0];
		float* answer = &_answer[0][0];

		for (int iRow = 0; iRow < 3; iRow++)
		{
			for (int iCol = 0; iCol < 3; iCol++)
			{
				answer[iRow * 3 + iCol] = matrix0[iRow * 3 + 0] * matrix1[iCol * 3 + 0] +
				                          matrix0[iRow * 3 + 1] * matrix1[iCol * 3 + 1] +
				                          matrix0[iRow * 3 + 2] * matrix1[iCol * 3 + 2];
			}
		}
	}

	// Computes angular velocity from angular momentum using the rotated inverse inertia.
	G3D::Vector3 computeRotVel(
	    const G3D::Matrix3& rot, const G3D::Vector3& momentRecip, const G3D::Vector3& angMomentum)
	{
		G3D::Matrix3 temp;
		G3D::Matrix3 iWorldInv;
		const float* matrix = &rot[0][0];
		float* answer = &temp[0][0];
		answer[0] = matrix[0] * momentRecip.x;
		answer[1] = matrix[1] * momentRecip.y;
		answer[2] = matrix[2] * momentRecip.z;
		answer[3] = matrix[3] * momentRecip.x;
		answer[4] = matrix[4] * momentRecip.y;
		answer[5] = matrix[5] * momentRecip.z;
		answer[6] = matrix[6] * momentRecip.x;
		answer[7] = matrix[7] * momentRecip.y;
		answer[8] = matrix[8] * momentRecip.z;
		mulMatrixMatrixTranspose(temp, rot, iWorldInv);
		return iWorldInv * angMomentum;
	}

	SimBody::SimBody(Body* _body)
	    : body(_body),
	      dt(0.0f),
	      dirty(true),
	      constantForceY(0.0f),
	      force(G3D::Vector3::zero()),
	      torque(G3D::Vector3::zero()),
	      impulse(G3D::Vector3::zero()),
	      rotImpulse(G3D::Vector3::zero())
	{
	}

	PV SimBody::getOwnerPV()
	{
		G3D::Vector3 cofmOffset = body->getCofmOffset();
		return pv.pvAtLocalOffset(G3D::Vector3(-cofmOffset.x, -cofmOffset.y, -cofmOffset.z));
	}

	// Adds a force at a world point, with the matching torque.
	inline void SimBody::accumulateForce(const G3D::Vector3& _force, const G3D::Vector3& worldPos)
	{
		updateIfDirty();
		force += _force;
		torque += (worldPos - pv.position.translation).cross(_force);
	}

	// Adds an impulse at a world point, with the matching rotational impulse.
	void SimBody::accumulateImpulse(const G3D::Vector3& _impulse, const G3D::Vector3& worldPos)
	{
		updateIfDirty();
		impulse += _impulse;
		rotImpulse += (worldPos - pv.position.translation).cross(_impulse);
	}

	inline void Quaternion::normalize()
	{
		*this *= 1.0f / magnitude();
	}

	// Reloads the simulation state from the body when it is dirty.
	void SimBody::update()
	{
		const G3D::Vector3 cofmOffset = body->getCofmOffset();
		pv = body->getPV().pvAtLocalOffset(cofmOffset);
		qOrientation = Quaternion(pv.position.rotation);
		qOrientation.normalize();
		angMomentum = pv.velocity.rotational * body->getBranchIWorld();
		massRecip = 1.0f / body->getBranchMass();
		momentRecip = G3D::Vector3(1.0f, 1.0f, 1.0f) / Math::toDiagonal(body->getBranchIBody());
		constantForceY = body->getBranchMass() * Units::kmsAccelerationToRbx(Constants::getKmsGravity()).y;
		dirty = false;
	}

	// Integrates one time step of momentum, velocity, position and orientation.
	void SimBody::step()
	{
		float dd1 = 0;
		float dd2 = 0;
		static G3D::Vector3 denormFix(9.9999997e-21f, 9.9999997e-21f, 9.9999997e-21f);
		updateIfDirty();
		angMomentum *= 0.99980003f;
		angMomentum += rotImpulse + torque * dt;
		pv.velocity.rotational = computeRotVel(pv.position.rotation, momentRecip, angMomentum) + denormFix;
		Quaternion qDot(Quaternion(pv.velocity.rotational, 0) * qOrientation * 0.5f);
		qOrientation += qDot * dt;
		qOrientation.normalize();
		qOrientation.toRotationMatrix(pv.position.rotation);
		const float& dt = this->dt;
		pv.velocity.linear += massRecip * (impulse + force * dt);
		pv.position.translation += pv.velocity.linear * dt;
		force = G3D::Vector3(0, constantForceY, 0);
		torque = G3D::Vector3(0, 0, 0);
		impulse = G3D::Vector3(0, 0, 0);
		rotImpulse = G3D::Vector3(0, 0, 0);
		angMomentum += denormFix;
		G3D::Vector3& lin = pv.velocity.linear;
		lin += denormFix;
	}
}
