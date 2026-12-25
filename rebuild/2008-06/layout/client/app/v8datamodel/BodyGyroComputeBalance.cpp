// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include <math.h>
#include <intrin.h>
#include "util/HitTestFilter.h"
namespace G3D
{
	double eps(double,double);
	inline bool fuzzyEq(double a,double b){return(a==b)||(fabs(a-b)<=eps(a,b));}
	class Vector3 { public:
		float x,y,z;
		Vector3():x(0),y(0),z(0){}
		Vector3(float a,float b,float c):x(a),y(b),z(c){}
		Vector3(const Vector3&v):x(v.x),y(v.y),z(v.z){}
		Vector3&operator=(const Vector3&v){x=v.x;y=v.y;z=v.z;return *this;}
		float&operator[](int i){return ((float*)this)[i];}
		const float&operator[](int i)const{return ((const float*)this)[i];}
		Vector3 operator-(const Vector3&v)const{return Vector3(x-v.x,y-v.y,z-v.z);}
		Vector3&operator+=(const Vector3&v){float oldX=x;_ReadWriteBarrier();x=oldX+v.x;float oldY=y;_ReadWriteBarrier();y=oldY+v.y;float oldZ=z;_ReadWriteBarrier();z=oldZ+v.z;return *this;}
		static const Vector3&zero(){static Vector3 v(0,0,0);return v;}
	};
	struct Matrix3 {
		float elt[3][3];
		Matrix3(){}Matrix3(const Matrix3&);
		Matrix3 transpose()const;Vector3 getColumn(int)const;
		Vector3 operator*(const Vector3&v)const{
			Vector3 kProd;
			for(int r=0;r<3;++r)kProd[r]=elt[r][0]*v[0]+elt[r][1]*v[1]+elt[r][2]*v[2];
			return kProd;
		}
	};
	struct CoordinateFrame {
		Matrix3 rotation;Vector3 translation;
		Vector3 upVector()const{return rotation.getColumn(1);}
		Vector3 vectorToObjectSpace(const Vector3&v)const{return rotation.transpose()*v;}
		Vector3 vectorToWorldSpace(const Vector3&v)const{return rotation*v;}
	};
}
namespace RBX
{
	struct Velocity {G3D::Vector3 linear,rotational;};
	struct PV {G3D::CoordinateFrame position;Velocity velocity;};
	struct Math {static G3D::Vector3 toDiagonal(const G3D::Matrix3&);};
	struct Cofm {const G3D::Matrix3&getMoment()const;};
	class Body;
	struct SimBody {
		Body*body;float dt;bool dirty;char unused[0x90-9];G3D::Vector3 torque;
		void update();
		void accumulateTorque(const G3D::Vector3&v){if(dirty)update();torque+=v;}
	};
	class Body {public:
		char prefix[0x10];Body*root;
		char unused[0x28-0x14];Cofm*cofm;SimBody*simBody;
		char unused2[0x68-0x30];G3D::Matrix3 moment;float mass;int stateIndex;PV pv;
		void updatePV()const;
		Body*getRoot(){return root;}
		const G3D::CoordinateFrame&getCoordinateFrame()const{updatePV();return pv.position;}
		const Velocity&getVelocity()const{updatePV();return pv.velocity;}
		const G3D::Vector3&getBranchTorque()const{return root->simBody?root->simBody->torque:G3D::Vector3::zero();}
		G3D::Matrix3 getBranchIBody()const{return cofm?cofm->getMoment():moment;}
		G3D::Vector3 getBranchIBodyV3()const{return Math::toDiagonal(getBranchIBody());}
		void accumulateTorque(const G3D::Vector3&v){if(root->simBody)root->simBody->accumulateTorque(v);}
	};
	struct BodyGyro {
		char unused[0x148];float kP,kD;G3D::Vector3 maxTorque;G3D::CoordinateFrame cframe;
	private:void computeBalance(Body*);
	};
	void BodyGyro::computeBalance(Body* body)
	{
		if (G3D::fuzzyEq(maxTorque.x, 0.0f) && G3D::fuzzyEq(maxTorque.z, 0.0f))
			return;

		Body* root = body->getRoot();
		G3D::Vector3 oldTorqueWorld = root->getBranchTorque();
		G3D::Vector3 localYAxis = body->getCoordinateFrame().vectorToObjectSpace(cframe.upVector());
		float desiredTorqueX = localYAxis.z * root->getBranchIBodyV3().x;
		desiredTorqueX*=kP;
		float desiredTorqueZ = localYAxis.x * root->getBranchIBodyV3().z;
		desiredTorqueZ=-(desiredTorqueZ*kP);

		G3D::Vector3 torqueBody = body->getCoordinateFrame().vectorToObjectSpace(oldTorqueWorld);

		if (fabs(desiredTorqueX - torqueBody.x) < root->getBranchIBodyV3().x * maxTorque.x)
			torqueBody.x = desiredTorqueX;
		else
			torqueBody.x += desiredTorqueX;

		if (fabs(desiredTorqueZ - torqueBody.z) < root->getBranchIBodyV3().z * maxTorque.z)
			torqueBody.z = desiredTorqueZ;
		else
			torqueBody.z += desiredTorqueZ;

		G3D::Vector3 angVelBody = body->getCoordinateFrame().vectorToObjectSpace(body->getVelocity().rotational);
		float unusedY = angVelBody.y;
		torqueBody.x -= kD * root->getBranchIBodyV3().x * angVelBody.x;
		torqueBody.z -= kD * root->getBranchIBodyV3().z * angVelBody.z;

		G3D::Vector3 addedTorque = body->getCoordinateFrame().vectorToWorldSpace(torqueBody) - oldTorqueWorld;

		root->accumulateTorque(addedTorque);
	}

}
typedef char body_pv_offset[offsetof(RBX::Body,pv)==0x94?1:-1];
typedef char simbody_torque_offset[offsetof(RBX::SimBody,torque)==0x90?1:-1];
typedef char gyro_gain_offset[offsetof(RBX::BodyGyro,kP)==0x148?1:-1];
typedef char gyro_frame_offset[offsetof(RBX::BodyGyro,cframe)==0x15c?1:-1];
#pragma comment(linker, "/alternatename:?toDiagonal@Math@RBX@@SA?AVVector3@G3D@@ABUMatrix3@4@@Z=?toDiagonal@Math@RBX@@SA?AVVector3@G3D@@ABVMatrix3@4@@Z")

// ---- merged from PartByLocalCharacterFilterResult.cpp ----
namespace RBX
{
	class Instance
	{
	public:
		char padding[0x104];
		Instance* parent;
		bool isDescendentOf(const Instance* node) const;
	};

	class Primitive;

	class PartInstance : public Instance
	{
	public:
		char padding2[0x1e8 - 0x108];
		float transparency;
		char padding3[0x1f0 - 0x1ec];
		bool locked;
		char padding4[0x328 - 0x1f1];
		float alphaModifier;
		static PartInstance* fromPrimitive(Primitive* p);
		bool getIsTransparent() const;
	};

	class PartByLocalCharacter : public HitTestFilter
	{
	public:
		Instance* character;
		unsigned char padding8[4];
		PartInstance* head;
		virtual Result filterResult(const Primitive* testMe) const;
	};

	class UnlockedPartByLocalCharacter : public PartByLocalCharacter
	{
	public:
		virtual Result filterResult(const Primitive* testMe) const;
	};

	HitTestFilter::Result PartByLocalCharacter::filterResult(const Primitive* testMe) const
	{
		if (character != 0 && head != 0)
		{
			Instance* node = PartInstance::fromPrimitive(const_cast<Primitive*>(testMe));
			if (node->isDescendentOf(character))
				return static_cast<HitTestFilter::Result>(static_cast<unsigned char>(head->getIsTransparent()) != 0);
		}
		return INCLUDE_PRIM;
	}

	HitTestFilter::Result UnlockedPartByLocalCharacter::filterResult(const Primitive* testMe) const
	{
		int result = INCLUDE_PRIM;
		if (character && head)
		{
			PartInstance* instance = PartInstance::fromPrimitive(const_cast<Primitive*>(testMe));
			if (instance->isDescendentOf(character))
				result = (unsigned char)head->getIsTransparent() != 0;
		}

		if (result == INCLUDE_PRIM)
			result = PartInstance::fromPrimitive(const_cast<Primitive*>(testMe))->locked ? STOP_TEST : INCLUDE_PRIM;

		return static_cast<HitTestFilter::Result>(result);
	}

	bool PartInstance::getIsTransparent() const
	{
		return (1.0f - (1.0f - transparency) * alphaModifier) > 0.1f;
	}
}
