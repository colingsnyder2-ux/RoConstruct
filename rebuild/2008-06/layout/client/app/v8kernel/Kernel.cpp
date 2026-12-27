// Kernel.cpp
// The physics kernel: owns bodies, points and connectors and integrates each world step.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8kernel/Connector2008.h"
#include "util/Profiling.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/KernelData2008.h"
#include "v8datamodel/BrickColor.h"
#include <boost/thread/recursive_mutex.hpp>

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

#ifdef BODY_HEADER_GRANTS_KERNEL_ACCESS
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
#endif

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
		{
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
	}

	Kernel::Kernel(IStage* upstream)
	    : IStage(upstream, NULL),
	      inStepCode(false),
	      kernelData(new KernelData()),
	      profilingKernel(new Profiling::CodeProfiler("Kernel"))
	{
		++numKernels;
	}

#ifdef KERNEL_HEADER_DECLARES_SOLVERITERATIONS
	int Kernel::solverIterations() const
	{
		return (int)sqrt(sqrt((double)(6 * kernelData->bodies.size() + kernelData->connectors.size() + 4))) + 1;
	}
#endif

	// 005faa20
	int Kernel::numBodies() const
	{
		return kernelData->bodies.size();
	}

	// 005faa40
	int Kernel::numPoints() const
	{
		return kernelData->points.size();
	}

	// 005fa620
	int Kernel::numConnectors() const
	{
		return kernelData->connectors.size();
	}

	// 005faa30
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

	// 005fb650

	Kernel::~Kernel()
	{
		--numKernels;
		delete kernelData;
	}

	// through the native-flags line).
	IStage::StageType Kernel::getStageType()
	{
		return KERNEL_STAGE;
	}
}

#pragma float_control(precise, off, push)

namespace RBX
{
	// 005989d0
	void recoveredFrameMultiply(
	    const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out);
#if defined(LINK_MATRIX3_GRANTS_MUL_ACCESS)
#pragma float_control(precise, off, push)

	void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out)
	{
		G3D::Matrix3::_mul(A.rotation, B.rotation, out.rotation);
		out.translation = A.pointToWorldSpace(B.translation);
	}

#pragma float_control(pop)
#endif
}

using namespace RBX;

// 00613d60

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

		// 004f1990
		Cache::Cache() {}

		Cache* cache;
	}
}

inline void __cdecl initialize(void)
{
	PlayerNativeMaterial::cache = new PlayerNativeMaterial::Cache;
}
