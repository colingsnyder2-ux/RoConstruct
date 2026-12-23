// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /fp:fast
#include <algorithm>
#include <cassert>
#include <bitset>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <ctime>
#include <deque>
#include <fstream>
#include <functional>
#include <hash_map>
#include <hash_set>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <cstdio>
#include <cstring>
#include <exception>
typedef unsigned long DWORD;
typedef long LONG;
typedef __int64 LONGLONG;
typedef void* HANDLE;
typedef int BOOL;
typedef unsigned int UINT;
typedef unsigned short WORD;
typedef unsigned char BYTE;

typedef union _LARGE_INTEGER {
	struct
	{
		DWORD LowPart;
		LONG HighPart;
	};

	struct
	{
		DWORD LowPart;
		LONG HighPart;
	} u;

	LONGLONG QuadPart;
} LARGE_INTEGER;

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedExchangeAdd(volatile long*, long);
extern "C" __declspec(dllimport) long __stdcall InterlockedCompareExchange(volatile long*, long, long);
extern "C" __declspec(dllimport) long __stdcall InterlockedExchange(volatile long*, long);
typedef HANDLE GLOBALHANDLE;
typedef unsigned int GLenum;
typedef unsigned char GLboolean;
typedef unsigned int GLbitfield;
typedef void GLvoid;
typedef signed char GLbyte;
typedef short GLshort;
typedef int GLint;
typedef unsigned char GLubyte;
typedef unsigned short GLushort;
typedef unsigned int GLuint;
typedef int GLsizei;
typedef float GLfloat;
typedef float GLclampf;
typedef double GLdouble;
typedef double GLclampd;
typedef char GLcharARB;
typedef unsigned long GLhandleARB;
typedef ptrdiff_t GLintptrARB;
typedef ptrdiff_t GLsizeiptrARB;
typedef unsigned short GLhalf;
typedef class GLUnurbs GLUnurbsObj;
typedef class GLUquadric GLUquadricObj;
typedef class GLUtesselator GLUtesselatorObj;
typedef class GLUtesselator GLUtriangulatorObj;

namespace Ogre
{
	class InstancedGeometry;
	class MaterialScriptCompiler;
	class MaterialSerializer;
	class Rectangle2D;
	class PlaneBoundedVolumeListSceneQuery;
	class Pose;

	enum VertexAnimationType
	{
		VAT_NONE = 0,
		VAT_MORPH = 1,
		VAT_POSE = 2
	};

	typedef std::vector<Pose*> PoseList;
	typedef unsigned int uint32;
	typedef unsigned short uint16;
	typedef unsigned char uint8;

	class __declspec(dllimport) MemoryManager
	{
	public:
		MemoryManager();
		~MemoryManager();
	};

	typedef float Real;
	typedef unsigned char uchar;
	typedef unsigned short ushort;
	typedef unsigned int uint;
	typedef unsigned long ulong;
	typedef std::string _StringBase;
	typedef _StringBase String;
	class Angle;
	class Animation;
	class AnimationState;
	class AnimationStateSet;
	class AnimationTrack;
	class Archive;
	class ArchiveFactory;
	class ArchiveManager;
	class AutoParamDataSource;
	class AxisAlignedBox;
	class AxisAlignedBoxSceneQuery;
	class Billboard;
	class BillboardChain;
	class BillboardSet;
	class Bone;
	class Camera;
	class Codec;
	class ColourValue;
	class ConfigDialog;
	template<typename T>
	class Controller;
	template<typename T>
	class ControllerFunction;
	class ControllerManager;
	template<typename T>
	class ControllerValue;
	class Degree;
	class DynLib;
	class DynLibManager;
	class EdgeData;
	class EdgeListBuilder;
	class Entity;
	class ErrorDialog;
	class ExternalTextureSourceManager;
	class Factory;
	class Font;
	class FontPtr;
	class FontManager;
	struct FrameEvent;
	class FrameListener;
	class Frustum;
	class GpuProgram;
	class GpuProgramPtr;
	class GpuProgramManager;
	class GpuProgramUsage;
	class HardwareIndexBuffer;
	class HardwareOcclusionQuery;
	class HardwareVertexBuffer;
	class HardwarePixelBuffer;
	class HardwarePixelBufferSharedPtr;
	class HighLevelGpuProgram;
	class HighLevelGpuProgramPtr;
	class HighLevelGpuProgramManager;
	class HighLevelGpuProgramFactory;
	class IndexData;
	class IntersectionSceneQuery;
	class IntersectionSceneQueryListener;
	class Image;
	class KeyFrame;
	class Light;
	class Log;
	class LogManager;
	class ManualResourceLoader;
	class ManualObject;
	class Material;
	class MaterialPtr;
	class MaterialManager;
	class MaterialScriptCompiler;
	class Math;
	class Matrix3;
	class Matrix4;
	class MemoryManager;
	class Mesh;
	class MeshPtr;
	class MeshSerializer;
	class MeshSerializerImpl;
	class MeshManager;
	class MovableObject;
	class MovablePlane;
	class Node;
	class NodeAnimationTrack;
	class NodeKeyFrame;
	class NumericAnimationTrack;
	class NumericKeyFrame;
	class Overlay;
	class OverlayContainer;
	class OverlayElement;
	class OverlayElementFactory;
	class OverlayManager;
	class Particle;
	class ParticleAffector;
	class ParticleAffectorFactory;
	class ParticleEmitter;
	class ParticleEmitterFactory;
	class ParticleSystem;
	class ParticleSystemManager;
	class ParticleSystemRenderer;
	class ParticleSystemRendererFactory;
	class ParticleVisualData;
	class Pass;
	class PatchMesh;
	class PixelBox;
	class Plane;
	class PlaneBoundedVolume;
	class Plugin;
	class Pose;
	class ProgressiveMesh;
	class Profile;
	class Profiler;
	class Quaternion;
	class Radian;
	class Ray;
	class RaySceneQuery;
	class RaySceneQueryListener;
	class Renderable;
	class RenderPriorityGroup;
	class RenderQueue;
	class RenderQueueGroup;
	class RenderQueueInvocation;
	class RenderQueueInvocationSequence;
	class RenderQueueListener;
	class RenderSystem;
	class RenderSystemCapabilities;
	class RenderTarget;
	class RenderTargetListener;
	class RenderTexture;
	class MultiRenderTarget;
	class RenderWindow;
	class RenderOperation;
	class Resource;
	class ResourceBackgroundQueue;
	class ResourceGroupManager;
	class ResourceManager;
	class RibbonTrail;
	class Root;
	class SceneManager;
	class SceneManagerEnumerator;
	class SceneNode;
	class SceneQuery;
	class SceneQueryListener;
	class ScriptLoader;
	class Serializer;
	class ShadowCaster;
	class ShadowRenderable;
	class ShadowTextureManager;
	class SimpleRenderable;
	class SimpleSpline;
	class Skeleton;
	class SkeletonPtr;
	class SkeletonInstance;
	class SkeletonManager;
	class Sphere;
	class SphereSceneQuery;
	class StaticGeometry;
	class StringConverter;
	class StringInterface;
	class SubEntity;
	class SubMesh;
	class TagPoint;
	class Technique;
	class TempBlendedBufferInfo;
	class ExternalTextureSource;
	class TextureUnitState;
	class Texture;
	class TexturePtr;
	class TextureFont;
	class TextureManager;
	class TransformKeyFrame;
	class Timer;
	class UserDefinedObject;
	class Vector2;
	class Vector3;
	class Vector4;
	class Viewport;
	class VertexAnimationTrack;
	class VertexBufferBinding;
	class VertexData;
	class VertexDeclaration;
	class VertexMorphKeyFrame;
	class WireBoundingBox;
	class Compositor;
	class CompositorManager;
	class CompositorChain;
	class CompositorInstance;
	class CompositionTechnique;
	class CompositionPass;
	class CompositionTargetPass;

	class __declspec(dllimport) StringUtil
	{
	public:
		typedef std::ostringstream StrStreamType;
		static const String BLANK;
	};

	typedef stdext::hash_compare<_StringBase, std::less<_StringBase> > _StringHash;

	template<class T>
	class VectorIterator
	{
	private:
		typename T::iterator mCurrent;
		typename T::iterator mEnd;
		VectorIterator();
		;

	public:
		typedef typename T::value_type ValueType;
		VectorIterator(typename T::iterator start, typename T::iterator end);
		explicit VectorIterator(T& c);
		void moveNext(void);
	};

	template<class T>
	class MapIterator
	{
	private:
		typename T::iterator mCurrent;
		typename T::iterator mEnd;
		MapIterator();
		;

	public:
		typedef typename T::mapped_type MappedType;
		typedef typename T::key_type KeyType;
		MapIterator(typename T::iterator start, typename T::iterator end);
		explicit MapIterator(T& c);
		MapIterator<T>& operator=(MapIterator<T>& rhs);
		void moveNext(void);
	};

	template<class T>
	class ConstVectorIterator
	{
	private:
		mutable typename T::const_iterator mCurrent;
		typename T::const_iterator mEnd;
		ConstVectorIterator();
		;

	public:
		typedef typename T::value_type ValueType;
		ConstVectorIterator(typename T::const_iterator start, typename T::const_iterator end);
		explicit ConstVectorIterator(const T& c);
		void moveNext(void) const;
	};

	template<class T>
	class ConstMapIterator
	{
	private:
		mutable typename T::const_iterator mCurrent;
		typename T::const_iterator mEnd;
		ConstMapIterator();
		;

	public:
		typedef typename T::mapped_type MappedType;
		typedef typename T::key_type KeyType;
		ConstMapIterator(typename T::const_iterator start, typename T::const_iterator end);
		explicit ConstMapIterator(const T& c);
		ConstMapIterator<T>& operator=(ConstMapIterator<T>& rhs);
		void moveNext(void) const;
	};

	class Radian
	{
		Real mRad;

	public:
		explicit Radian(Real r = 0) : mRad(r) {}

		Radian(const Degree& d);
		Radian& operator=(const Real& f);
		Radian& operator=(const Radian& r);
		Radian& operator=(const Degree& d);
		Real valueDegrees() const;

		Real valueRadians() const { return mRad; }

		const Radian& operator+() const;
		Radian operator+(const Radian& r) const;
		Radian operator+(const Degree& d) const;
		Radian& operator+=(const Radian& r);
		Radian& operator+=(const Degree& d);
		Radian operator-() const;
		Radian operator-(const Radian& r) const;
		Radian operator-(const Degree& d) const;
		Radian& operator-=(const Radian& r);
		Radian& operator-=(const Degree& d);
		Radian operator*(Real f) const;
		Radian operator*(const Radian& f) const;
		Radian& operator*=(Real f);
		Radian operator/(Real f) const;
		Radian& operator/=(Real f);
		bool operator<(const Radian& r) const;
		bool operator<=(const Radian& r) const;
		bool operator==(const Radian& r) const;
		bool operator!=(const Radian& r) const;
		bool operator>=(const Radian& r) const;
		bool operator>(const Radian& r) const;
	};

	class Degree
	{
		Real mDeg;

	public:
		explicit Degree(Real d = 0) : mDeg(d) {}

		Degree(const Radian& r) : mDeg(r.valueDegrees()) {}

		Degree& operator=(const Real& f);
		Degree& operator=(const Degree& d);
		Degree& operator=(const Radian& r);

		Real valueDegrees() const { return mDeg; }

		Real valueRadians() const;
		const Degree& operator+() const;
		Degree operator+(const Degree& d) const;
		Degree operator+(const Radian& r) const;
		Degree& operator+=(const Degree& d);
		Degree& operator+=(const Radian& r);
		Degree operator-() const;
		Degree operator-(const Degree& d) const;
		Degree operator-(const Radian& r) const;
		Degree& operator-=(const Degree& d);
		Degree& operator-=(const Radian& r);
		Degree operator*(Real f) const;
		Degree operator*(const Degree& f) const;
		Degree& operator*=(Real f);
		Degree operator/(Real f) const;
		Degree& operator/=(Real f);
		bool operator<(const Degree& d) const;
		bool operator<=(const Degree& d) const;
		bool operator==(const Degree& d) const;
		bool operator!=(const Degree& d) const;
		bool operator>=(const Degree& d) const;
		bool operator>(const Degree& d) const;
	};

	class Angle
	{
		Real mAngle;

	public:
		explicit Angle(Real angle);
		operator Radian() const;
		operator Degree() const;
	};

	inline Radian::Radian(const Degree& d) : mRad(d.valueRadians()) {}

	inline Radian& Radian::operator=(const Degree& d)
	{
		mRad = d.valueRadians();
		return *this;
	}

	inline Radian Radian::operator+(const Degree& d) const
	{
		return Radian(mRad + d.valueRadians());
	}

	inline Radian& Radian::operator+=(const Degree& d)
	{
		mRad += d.valueRadians();
		return *this;
	}

	inline Radian Radian::operator-(const Degree& d) const
	{
		return Radian(mRad - d.valueRadians());
	}

	inline Radian& Radian::operator-=(const Degree& d)
	{
		mRad -= d.valueRadians();
		return *this;
	}

	class __declspec(dllimport) Math
	{
	public:
		enum AngleUnit
		{
			AU_DEGREE,
			AU_RADIAN
		};

	protected:
		static AngleUnit msAngleUnit;
		static int mTrigTableSize;
		static Real mTrigTableFactor;
		static Real* mSinTable;
		static Real* mTanTable;

	public:
		Math(unsigned int trigTableSize = 4096);
		~Math();

		static inline Real Sqrt(Real fValue) { return Real(sqrt(fValue)); }

		static inline Radian Sqrt(const Radian& fValue) { return Radian(sqrt(fValue.valueRadians())); }

		static inline Degree Sqrt(const Degree& fValue) { return Degree(sqrt(fValue.valueDegrees())); }

		static inline Real DegreesToRadians(Real degrees) { return degrees * fDeg2Rad; }

		static inline Real RadiansToDegrees(Real radians) { return radians * fRad2Deg; }

		static Real AngleUnitsToRadians(Real units);
		static Real AngleUnitsToDegrees(Real units);
		static const Real POS_INFINITY;
		static const Real NEG_INFINITY;
		static const Real PI;
		static const Real TWO_PI;
		static const Real HALF_PI;
		static const Real fDeg2Rad;
		static const Real fRad2Deg;
	};

	inline Real Radian::valueDegrees() const
	{
		return Math::RadiansToDegrees(mRad);
	}

	inline Real Degree::valueRadians() const
	{
		return Math::DegreesToRadians(mDeg);
	}

	inline Angle::operator Radian() const
	{
		return Radian(Math::AngleUnitsToRadians(mAngle));
	}

	inline Angle::operator Degree() const
	{
		return Degree(Math::AngleUnitsToDegrees(mAngle));
	}

	inline Radian operator*(Real a, const Radian& b)
	{
		return Radian(a * b.valueRadians());
	}

	inline Radian operator/(Real a, const Radian& b)
	{
		return Radian(a / b.valueRadians());
	}

	inline Degree operator*(Real a, const Degree& b)
	{
		return Degree(a * b.valueDegrees());
	}

	inline Degree operator/(Real a, const Degree& b)
	{
		return Degree(a / b.valueDegrees());
	}

	class __declspec(dllimport) Vector2
	{
	public:
		Real x, y;

	public:
		inline Vector2();
		inline Vector2(const Real fX, const Real fY);
		inline explicit Vector2(const Real scaler);
		inline explicit Vector2(const Real afCoordinate[2]);
		inline explicit Vector2(const int afCoordinate[2]);
		inline explicit Vector2(Real* const r);
		inline Vector2(const Vector2& rkVector);
		inline Real operator[](const size_t i) const;
		inline Real& operator[](const size_t i);
		inline Vector2& operator=(const Vector2& rkVector);
		inline Vector2& operator=(const Real fScalar);
		inline bool operator==(const Vector2& rkVector) const;
		inline bool operator!=(const Vector2& rkVector) const;
		inline Vector2 operator+(const Vector2& rkVector) const;
		inline Vector2 operator-(const Vector2& rkVector) const;
		inline Vector2 operator*(const Real fScalar) const;
		inline Vector2 operator*(const Vector2& rhs) const;
		inline Vector2 operator/(const Real fScalar) const;
		inline Vector2 operator/(const Vector2& rhs) const;
		inline const Vector2& operator+() const;
		inline Vector2 operator-() const;
		inline friend Vector2 operator*(const Real fScalar, const Vector2& rkVector);
		inline friend Vector2 operator/(const Real fScalar, const Vector2& rkVector);
		inline friend Vector2 operator+(const Vector2& lhs, const Real rhs);
		inline friend Vector2 operator+(const Real lhs, const Vector2& rhs);
		inline friend Vector2 operator-(const Vector2& lhs, const Real rhs);
		inline friend Vector2 operator-(const Real lhs, const Vector2& rhs);
		inline Vector2& operator+=(const Vector2& rkVector);
		inline Vector2& operator+=(const Real fScaler);
		inline Vector2& operator-=(const Vector2& rkVector);
		inline Vector2& operator-=(const Real fScaler);
		inline Vector2& operator*=(const Real fScalar);
		inline Vector2& operator*=(const Vector2& rkVector);
		inline Vector2& operator/=(const Real fScalar);
		inline Vector2& operator/=(const Vector2& rkVector);
		inline Real length() const;
		inline Real squaredLength() const;
		inline Real dotProduct(const Vector2& vec) const;
		inline Real normalise();
		inline bool operator<(const Vector2& rhs) const;
		inline bool operator>(const Vector2& rhs) const;
		inline void makeFloor(const Vector2& cmp);
		inline void makeCeil(const Vector2& cmp);
		inline Vector2 reflect(const Vector2& normal) const;
		static const Vector2 ZERO;
		static const Vector2 UNIT_X;
		static const Vector2 UNIT_Y;
		static const Vector2 NEGATIVE_UNIT_X;
		static const Vector2 NEGATIVE_UNIT_Y;
		static const Vector2 UNIT_SCALE;
		inline __declspec(dllimport) friend std::ostream& operator<<(std::ostream& o, const Vector2& v);
	};

	class __declspec(dllimport) Quaternion
	{
	public:
		inline Quaternion(Real fW = 1.0, Real fX = 0.0, Real fY = 0.0, Real fZ = 0.0)
		{
			w = fW;
			x = fX;
			y = fY;
			z = fZ;
		}

		inline Quaternion(const Quaternion& rkQ)
		{
			w = rkQ.w;
			x = rkQ.x;
			y = rkQ.y;
			z = rkQ.z;
		}

		inline Quaternion(const Matrix3& rot) { this->FromRotationMatrix(rot); }

		inline Quaternion(const Radian& rfAngle, const Vector3& rkAxis) { this->FromAngleAxis(rfAngle, rkAxis); }

		inline Quaternion(const Vector3& xaxis, const Vector3& yaxis, const Vector3& zaxis)
		{
			this->FromAxes(xaxis, yaxis, zaxis);
		}

		inline Quaternion(const Vector3* akAxis) { this->FromAxes(akAxis); }

		inline Quaternion(Real* valptr) { memcpy(&w, valptr, sizeof(Real) * 4); }

		inline Real operator[](const size_t i) const;
		inline Real& operator[](const size_t i);
		void FromRotationMatrix(const Matrix3& kRot);
		void ToRotationMatrix(Matrix3& kRot) const;
		void FromAngleAxis(const Radian& rfAngle, const Vector3& rkAxis);
		void FromAxes(const Vector3* akAxis);
		void FromAxes(const Vector3& xAxis, const Vector3& yAxis, const Vector3& zAxis);
		inline Quaternion& operator=(const Quaternion& rkQ);
		Quaternion operator+(const Quaternion& rkQ) const;
		Quaternion operator-(const Quaternion& rkQ) const;
		Quaternion operator*(const Quaternion& rkQ) const;
		Quaternion operator*(Real fScalar) const;
		__declspec(dllimport) friend Quaternion operator*(Real fScalar, const Quaternion& rkQ);
		Quaternion operator-() const;
		inline bool operator==(const Quaternion& rhs) const;
		inline bool operator!=(const Quaternion& rhs) const;
		Real normalise(void);
		Vector3 operator*(const Vector3& rkVector) const;
		static const Real ms_fEpsilon;
		static const Quaternion ZERO;
		static const Quaternion IDENTITY;
		Real w, x, y, z;
		inline __declspec(dllimport) friend std::ostream& operator<<(std::ostream& o, const Quaternion& q);
	};

	class __declspec(dllimport) Vector3
	{
	public:
		Real x, y, z;

	public:
		inline Vector3() {}

		inline Vector3(const Real fX, const Real fY, const Real fZ) : x(fX), y(fY), z(fZ) {}

		inline explicit Vector3(const Real afCoordinate[3]) : x(afCoordinate[0]), y(afCoordinate[1]), z(afCoordinate[2])
		{
		}

		inline explicit Vector3(const int afCoordinate[3])
		{
			x = (Real)afCoordinate[0];
			y = (Real)afCoordinate[1];
			z = (Real)afCoordinate[2];
		}

		inline explicit Vector3(Real* const r) : x(r[0]), y(r[1]), z(r[2]) {}

		inline explicit Vector3(const Real scaler) : x(scaler), y(scaler), z(scaler) {}

		inline Vector3(const Vector3& rkVector) : x(rkVector.x), y(rkVector.y), z(rkVector.z) {}

		inline Real operator[](const size_t i) const
		{
			((void)0);
			return *(&x + i);
		}

		inline Real& operator[](const size_t i)
		{
			((void)0);
			return *(&x + i);
		}

		inline Vector3& operator=(const Vector3& rkVector)
		{
			x = rkVector.x;
			y = rkVector.y;
			z = rkVector.z;
			return *this;
		}

		inline Vector3& operator=(const Real fScaler)
		{
			x = fScaler;
			y = fScaler;
			z = fScaler;
			return *this;
		}

		inline bool operator==(const Vector3& rkVector) const
		{
			return (x == rkVector.x && y == rkVector.y && z == rkVector.z);
		}

		inline bool operator!=(const Vector3& rkVector) const
		{
			return (x != rkVector.x || y != rkVector.y || z != rkVector.z);
		}

		inline Vector3 operator+(const Vector3& rkVector) const
		{
			return Vector3(x + rkVector.x, y + rkVector.y, z + rkVector.z);
		}

		inline Vector3 operator-(const Vector3& rkVector) const
		{
			return Vector3(x - rkVector.x, y - rkVector.y, z - rkVector.z);
		}

		inline Vector3 operator*(const Real fScalar) const { return Vector3(x * fScalar, y * fScalar, z * fScalar); }

		inline Vector3 operator*(const Vector3& rhs) const { return Vector3(x * rhs.x, y * rhs.y, z * rhs.z); }

		inline Vector3 operator/(const Real fScalar) const
		{
			((void)0);
			Real fInv = 1.0 / fScalar;
			return Vector3(x * fInv, y * fInv, z * fInv);
		}

		inline Vector3 operator/(const Vector3& rhs) const { return Vector3(x / rhs.x, y / rhs.y, z / rhs.z); }

		inline const Vector3& operator+() const { return *this; }

		inline Vector3 operator-() const { return Vector3(-x, -y, -z); }

		inline friend Vector3 operator*(const Real fScalar, const Vector3& rkVector)
		{
			return Vector3(fScalar * rkVector.x, fScalar * rkVector.y, fScalar * rkVector.z);
		}

		inline friend Vector3 operator/(const Real fScalar, const Vector3& rkVector)
		{
			return Vector3(fScalar / rkVector.x, fScalar / rkVector.y, fScalar / rkVector.z);
		}

		inline friend Vector3 operator+(const Vector3& lhs, const Real rhs)
		{
			return Vector3(lhs.x + rhs, lhs.y + rhs, lhs.z + rhs);
		}

		inline friend Vector3 operator+(const Real lhs, const Vector3& rhs)
		{
			return Vector3(lhs + rhs.x, lhs + rhs.y, lhs + rhs.z);
		}

		inline friend Vector3 operator-(const Vector3& lhs, const Real rhs)
		{
			return Vector3(lhs.x - rhs, lhs.y - rhs, lhs.z - rhs);
		}

		inline friend Vector3 operator-(const Real lhs, const Vector3& rhs)
		{
			return Vector3(lhs - rhs.x, lhs - rhs.y, lhs - rhs.z);
		}

		inline Vector3& operator+=(const Vector3& rkVector)
		{
			x += rkVector.x;
			y += rkVector.y;
			z += rkVector.z;
			return *this;
		}

		inline Vector3& operator+=(const Real fScalar)
		{
			x += fScalar;
			y += fScalar;
			z += fScalar;
			return *this;
		}

		inline Vector3& operator-=(const Vector3& rkVector)
		{
			x -= rkVector.x;
			y -= rkVector.y;
			z -= rkVector.z;
			return *this;
		}

		inline Vector3& operator-=(const Real fScalar)
		{
			x -= fScalar;
			y -= fScalar;
			z -= fScalar;
			return *this;
		}

		inline Vector3& operator*=(const Real fScalar)
		{
			x *= fScalar;
			y *= fScalar;
			z *= fScalar;
			return *this;
		}

		inline Vector3& operator*=(const Vector3& rkVector)
		{
			x *= rkVector.x;
			y *= rkVector.y;
			z *= rkVector.z;
			return *this;
		}

		inline Vector3& operator/=(const Real fScalar)
		{
			((void)0);
			Real fInv = 1.0 / fScalar;
			x *= fInv;
			y *= fInv;
			z *= fInv;
			return *this;
		}

		inline Vector3& operator/=(const Vector3& rkVector)
		{
			x /= rkVector.x;
			y /= rkVector.y;
			z /= rkVector.z;
			return *this;
		}

		inline Real length() const { return Math::Sqrt(x * x + y * y + z * z); }

		inline Real squaredLength() const { return x * x + y * y + z * z; }

		inline Real dotProduct(const Vector3& vec) const { return x * vec.x + y * vec.y + z * vec.z; }

		inline Real normalise()
		{
			Real fLength = Math::Sqrt(x * x + y * y + z * z);
			if (fLength > 1e-08)
			{
				Real fInvLength = 1.0 / fLength;
				x *= fInvLength;
				y *= fInvLength;
				z *= fInvLength;
			}
			return fLength;
		}

		inline bool operator<(const Vector3& rhs) const
		{
			if (x < rhs.x && y < rhs.y && z < rhs.z)
				return true;
			return false;
		}

		inline bool operator>(const Vector3& rhs) const
		{
			if (x > rhs.x && y > rhs.y && z > rhs.z)
				return true;
			return false;
		}

		inline void makeFloor(const Vector3& cmp)
		{
			if (cmp.x < x)
				x = cmp.x;
			if (cmp.y < y)
				y = cmp.y;
			if (cmp.z < z)
				z = cmp.z;
		}

		inline void makeCeil(const Vector3& cmp)
		{
			if (cmp.x > x)
				x = cmp.x;
			if (cmp.y > y)
				y = cmp.y;
			if (cmp.z > z)
				z = cmp.z;
		}

		inline Vector3 reflect(const Vector3& normal) const
		{
			return Vector3(*this - (2 * this->dotProduct(normal) * normal));
		}

		static const Vector3 ZERO;
		static const Vector3 UNIT_X;
		static const Vector3 UNIT_Y;
		static const Vector3 UNIT_Z;
		static const Vector3 NEGATIVE_UNIT_X;
		static const Vector3 NEGATIVE_UNIT_Y;
		static const Vector3 NEGATIVE_UNIT_Z;
		static const Vector3 UNIT_SCALE;

		inline __declspec(dllimport) friend std::ostream& operator<<(std::ostream& o, const Vector3& v)
		{
			o << "Vector3(" << v.x << ", " << v.y << ", " << v.z << ")";
			return o;
		}
	};

	class __declspec(dllimport) Vector4
	{
	public:
		Real x, y, z, w;

	public:
		inline Vector4();
		inline Vector4(const Real fX, const Real fY, const Real fZ, const Real fW);
		inline explicit Vector4(const Real afCoordinate[4]);
		inline explicit Vector4(const int afCoordinate[4]);
		inline explicit Vector4(Real* const r);
		inline explicit Vector4(const Real scaler);
		inline explicit Vector4(const Vector3& rhs);
		inline Vector4(const Vector4& rkVector);
		inline Real operator[](const size_t i) const;
		inline Real& operator[](const size_t i);
		inline Vector4& operator=(const Vector4& rkVector);
		inline Vector4& operator=(const Real fScalar);
		inline bool operator==(const Vector4& rkVector) const;
		inline bool operator!=(const Vector4& rkVector) const;
		inline Vector4& operator=(const Vector3& rhs);
		inline Vector4 operator+(const Vector4& rkVector) const;
		inline Vector4 operator-(const Vector4& rkVector) const;
		inline Vector4 operator*(const Real fScalar) const;
		inline Vector4 operator*(const Vector4& rhs) const;
		inline Vector4 operator/(const Real fScalar) const;
		inline Vector4 operator/(const Vector4& rhs) const;
		inline const Vector4& operator+() const;
		inline Vector4 operator-() const;
		inline friend Vector4 operator*(const Real fScalar, const Vector4& rkVector);
		inline friend Vector4 operator/(const Real fScalar, const Vector4& rkVector);
		inline friend Vector4 operator+(const Vector4& lhs, const Real rhs);
		inline friend Vector4 operator+(const Real lhs, const Vector4& rhs);
		inline friend Vector4 operator-(const Vector4& lhs, Real rhs);
		inline friend Vector4 operator-(const Real lhs, const Vector4& rhs);
		inline Vector4& operator+=(const Vector4& rkVector);
		inline Vector4& operator-=(const Vector4& rkVector);
		inline Vector4& operator*=(const Real fScalar);
		inline Vector4& operator+=(const Real fScalar);
		inline Vector4& operator-=(const Real fScalar);
		inline Vector4& operator*=(const Vector4& rkVector);
		inline Vector4& operator/=(const Real fScalar);
		inline Vector4& operator/=(const Vector4& rkVector);
		inline Real dotProduct(const Vector4& vec) const;
		inline __declspec(dllimport) friend std::ostream& operator<<(std::ostream& o, const Vector4& v);
		static const Vector4 ZERO;
	};

	typedef uint32 RGBA;
	typedef uint32 ARGB;
	typedef uint32 ABGR;
	typedef uint32 BGRA;

	class __declspec(dllimport) ColourValue
	{
	public:
		static const ColourValue ZERO;
		static const ColourValue Black;
		static const ColourValue White;
		static const ColourValue Red;
		static const ColourValue Green;
		static const ColourValue Blue;

		explicit __forceinline ColourValue(float red = 1.0f, float green = 1.0f, float blue = 1.0f, float alpha = 1.0f)
		    : r(red),
		      g(green),
		      b(blue),
		      a(alpha)
		{
		}

		bool operator==(const ColourValue& rhs) const;
		bool operator!=(const ColourValue& rhs) const;
		float r, g, b, a;
		inline float operator[](const size_t i) const;
		inline float& operator[](const size_t i);
		inline ColourValue operator+(const ColourValue& rkVector) const;
		inline ColourValue operator-(const ColourValue& rkVector) const;
		inline ColourValue operator*(const float fScalar) const;
		inline ColourValue operator*(const ColourValue& rhs) const;
		inline ColourValue operator/(const ColourValue& rhs) const;
		inline ColourValue operator/(const float fScalar) const;
		inline friend ColourValue operator*(const float fScalar, const ColourValue& rkVector);
		inline ColourValue& operator+=(const ColourValue& rkVector);
		inline ColourValue& operator-=(const ColourValue& rkVector);
		inline ColourValue& operator*=(const float fScalar);
		inline ColourValue& operator/=(const float fScalar);
		inline __declspec(dllimport) friend std::ostream& operator<<(std::ostream& o, const ColourValue& c);
	};

	template<class T>
	class SharedPtr
	{
	protected:
		T* pRep;
		unsigned int* pUseCount;

	public:
		SharedPtr() : pRep(0), pUseCount(0) {}

		template<class Y>
		explicit SharedPtr(Y* rep) : pRep(rep),
		                             pUseCount(new unsigned int(1))
		{
		}

		SharedPtr(const SharedPtr& r) : pRep(0), pUseCount(0)
		{
			if (true)
			{
				pRep = r.pRep;
				pUseCount = r.pUseCount;
				if (pUseCount)
				{
					++(*pUseCount);
				}
			}
		}

		SharedPtr& operator=(const SharedPtr& r)
		{
			if (pRep == r.pRep)
				return *this;
			SharedPtr<T> tmp(r);
			swap(tmp);
			return *this;
		}

		template<class Y>
		SharedPtr(const SharedPtr<Y>& r) : pRep(0),
		                                   pUseCount(0)
		{
			if (true)
			{
				pRep = r.getPointer();
				pUseCount = r.useCountPointer();
				if (pUseCount)
				{
					++(*pUseCount);
				}
			}
		}

		template<class Y>
		SharedPtr& operator=(const SharedPtr<Y>& r)
		{
			if (pRep == r.pRep)
				return *this;
			SharedPtr<T> tmp(r);
			swap(tmp);
			return *this;
		}

		virtual ~SharedPtr() { release(); }

		inline T& operator*() const
		{
			((void)0);
			return *pRep;
		}

		inline T* operator->() const
		{
			((void)0);
			return pRep;
		}

		inline T* get() const { return pRep; }

		void bind(T* rep);

		inline unsigned int* useCountPointer() const { return pUseCount; }

		inline T* getPointer() const { return pRep; }

		inline bool isNull(void) const { return pRep == 0; }

		inline void setNull(void)
		{
			if (pRep)
			{
				release();
				pRep = 0;
				pUseCount = 0;
			}
		}

	protected:
		inline void release(void)
		{
			bool destroyThis = false;
			if (true)
			{
				if (pUseCount)
				{
					if (--(*pUseCount) == 0)
					{
						destroyThis = true;
					}
				}
			}
			if (destroyThis)
				destroy();
		}

		virtual void destroy(void)
		{
			delete pRep;
			delete pUseCount;
		}

		virtual void swap(SharedPtr<T>& other)
		{
			std::swap(pRep, other.pRep);
			std::swap(pUseCount, other.pUseCount);
		}
	};

	template<class T, class U>
	inline bool operator==(SharedPtr<T> const& a, SharedPtr<U> const& b)
	{
		return a.get() == b.get();
	}

	template<class T, class U>
	inline bool operator!=(SharedPtr<T> const& a, SharedPtr<U> const& b)
	{
		return a.get() != b.get();
	}

	typedef std::vector<String> StringVector;
	typedef SharedPtr<StringVector> StringVectorPtr;

	class __declspec(dllimport) Exception : public std::exception
	{
	protected:
		long line;
		int number;
		String typeName;
		String description;
		String source;
		String file;
		mutable String fullDesc;

	public:
		enum ExceptionCodes
		{
			ERR_CANNOT_WRITE_TO_FILE,
			ERR_INVALID_STATE,
			ERR_INVALIDPARAMS,
			ERR_RENDERINGAPI_ERROR,
			ERR_DUPLICATE_ITEM,
			ERR_ITEM_NOT_FOUND,
			ERR_FILE_NOT_FOUND,
			ERR_INTERNAL_ERROR,
			ERR_RT_ASSERTION_FAILED,
			ERR_NOT_IMPLEMENTED
		};

		Exception(int number, const String& description, const String& source);
		Exception(
		    int number, const String& description, const String& source, const char* type, const char* file, long line);
		Exception(const Exception& rhs);
		~Exception() throw();
		void operator=(const Exception& rhs);
		virtual const String& getFullDescription(void) const;
		virtual int getNumber(void) const throw();
		virtual const String& getSource() const;
		virtual const String& getFile() const;
		virtual long getLine() const;
		virtual const String& getDescription(void) const;
		const char* what() const throw();
	};

	template<int num>
	struct ExceptionCodeType
	{
		enum
		{
			number = num
		};
	};

	class __declspec(dllimport) UnimplementedException : public Exception
	{
	public:
		UnimplementedException(
		    int number, const String& description, const String& source, const char* file, long line);
	};

	class __declspec(dllimport) FileNotFoundException : public Exception
	{
	public:
		FileNotFoundException(int number, const String& description, const String& source, const char* file, long line);
	};

	class __declspec(dllimport) IOException : public Exception
	{
	public:
		IOException(int number, const String& description, const String& source, const char* file, long line);
	};

	class __declspec(dllimport) InvalidStateException : public Exception
	{
	public:
		InvalidStateException(int number, const String& description, const String& source, const char* file, long line);
	};

	class __declspec(dllimport) InvalidParametersException : public Exception
	{
	public:
		InvalidParametersException(
		    int number, const String& description, const String& source, const char* file, long line);
	};

	class __declspec(dllimport) ItemIdentityException : public Exception
	{
	public:
		ItemIdentityException(int number, const String& description, const String& source, const char* file, long line);
	};

	class __declspec(dllimport) InternalErrorException : public Exception
	{
	public:
		InternalErrorException(
		    int number, const String& description, const String& source, const char* file, long line);
	};

	class __declspec(dllimport) RenderingAPIException : public Exception
	{
	public:
		RenderingAPIException(int number, const String& description, const String& source, const char* file, long line);
	};

	class __declspec(dllimport) RuntimeAssertionException : public Exception
	{
	public:
		RuntimeAssertionException(
		    int number, const String& description, const String& source, const char* file, long line);
	};

	class ExceptionFactory
	{
	private:
		ExceptionFactory();

	public:
		static UnimplementedException create(ExceptionCodeType<Exception::ERR_NOT_IMPLEMENTED> code, const String& desc,
		    const String& src, const char* file, long line);
		static FileNotFoundException create(ExceptionCodeType<Exception::ERR_FILE_NOT_FOUND> code, const String& desc,
		    const String& src, const char* file, long line);
		static IOException create(ExceptionCodeType<Exception::ERR_CANNOT_WRITE_TO_FILE> code, const String& desc,
		    const String& src, const char* file, long line);
		static InvalidStateException create(ExceptionCodeType<Exception::ERR_INVALID_STATE> code, const String& desc,
		    const String& src, const char* file, long line);
		static InvalidParametersException create(ExceptionCodeType<Exception::ERR_INVALIDPARAMS> code,
		    const String& desc, const String& src, const char* file, long line);
		static ItemIdentityException create(ExceptionCodeType<Exception::ERR_ITEM_NOT_FOUND> code, const String& desc,
		    const String& src, const char* file, long line);
		static ItemIdentityException create(ExceptionCodeType<Exception::ERR_DUPLICATE_ITEM> code, const String& desc,
		    const String& src, const char* file, long line);
		static InternalErrorException create(ExceptionCodeType<Exception::ERR_INTERNAL_ERROR> code, const String& desc,
		    const String& src, const char* file, long line);
		static RenderingAPIException create(ExceptionCodeType<Exception::ERR_RENDERINGAPI_ERROR> code,
		    const String& desc, const String& src, const char* file, long line);
		static RuntimeAssertionException create(ExceptionCodeType<Exception::ERR_RT_ASSERTION_FAILED> code,
		    const String& desc, const String& src, const char* file, long line);
	};

	class Any
	{
	public:
		Any();
		template<typename ValueType>
		explicit Any(const ValueType& value);
		Any(const Any& other);
		virtual ~Any();

	public:
		Any& swap(Any& rhs);
		template<typename ValueType>
		Any& operator=(const ValueType& rhs);
		Any& operator=(const Any& rhs);

	public:
		const std::type_info& getType() const;
		inline friend std::ostream& operator<<(std::ostream& o, const Any& v);

	protected:
		class placeholder
		{
		public:
			virtual ~placeholder();

		public:
			virtual const std::type_info& getType() const = 0;
			virtual placeholder* clone() const = 0;
			virtual void writeToStream(std::ostream& o) = 0;
		};

		template<typename ValueType>
		class holder : public placeholder
		{
		public:
			holder(const ValueType& value);

		public:
			virtual const std::type_info& getType() const;
			virtual placeholder* clone() const;
			virtual void writeToStream(std::ostream& o);

		public:
			ValueType held;
		};

	protected:
		placeholder* mContent;
		template<typename ValueType>
		friend ValueType* any_cast(Any*);

	public:
		template<typename ValueType>
		ValueType operator()() const;
	};

	class AnyNumeric : public Any
	{
	public:
		AnyNumeric();
		template<typename ValueType>
		AnyNumeric(const ValueType& value);
		AnyNumeric(const AnyNumeric& other);

	protected:
		class numplaceholder : public Any::placeholder
		{
		public:
			~numplaceholder();
			virtual placeholder* add(placeholder* rhs) = 0;
			virtual placeholder* subtract(placeholder* rhs) = 0;
			virtual placeholder* multiply(placeholder* rhs) = 0;
			virtual placeholder* multiply(Real factor) = 0;
			virtual placeholder* divide(placeholder* rhs) = 0;
		};

		template<typename ValueType>
		class numholder : public numplaceholder
		{
		public:
			numholder(const ValueType& value);

		public:
			virtual const std::type_info& getType() const;
			virtual placeholder* clone() const;
			virtual placeholder* add(placeholder* rhs);
			virtual placeholder* subtract(placeholder* rhs);
			virtual placeholder* multiply(placeholder* rhs);
			virtual placeholder* multiply(Real factor);
			virtual placeholder* divide(placeholder* rhs);
			virtual void writeToStream(std::ostream& o);

		public:
			ValueType held;
		};

		AnyNumeric(placeholder* pholder);

	public:
		AnyNumeric& operator=(const AnyNumeric& rhs);
		AnyNumeric operator+(const AnyNumeric& rhs) const;
		AnyNumeric operator-(const AnyNumeric& rhs) const;
		AnyNumeric operator*(const AnyNumeric& rhs) const;
		AnyNumeric operator*(Real factor) const;
		AnyNumeric operator/(const AnyNumeric& rhs) const;
		AnyNumeric& operator+=(const AnyNumeric& rhs);
		AnyNumeric& operator-=(const AnyNumeric& rhs);
		AnyNumeric& operator*=(const AnyNumeric& rhs);
		AnyNumeric& operator/=(const AnyNumeric& rhs);
	};

	class __declspec(dllimport) AnimableValue
	{
	public:
		enum ValueType
		{
			INT,
			REAL,
			VECTOR2,
			VECTOR3,
			VECTOR4,
			QUATERNION,
			COLOUR
		};

	protected:
		ValueType mType;

		union {
			int mBaseValueInt;
			Real mBaseValueReal[4];
		};

		virtual void setAsBaseValue(int val);
		virtual void setAsBaseValue(Real val);
		virtual void setAsBaseValue(const Vector2& val);
		virtual void setAsBaseValue(const Vector3& val);
		virtual void setAsBaseValue(const Vector4& val);
		virtual void setAsBaseValue(const Quaternion& val);
		virtual void setAsBaseValue(const Any& val);
		virtual void setAsBaseValue(const ColourValue& val);

	public:
		AnimableValue(ValueType t);
		virtual ~AnimableValue();
		ValueType getType(void) const;
		virtual void setCurrentStateAsBaseValue(void) = 0;
		virtual void setValue(int);
		virtual void setValue(Real);
		virtual void setValue(const Vector2&);
		virtual void setValue(const Vector3&);
		virtual void setValue(const Vector4&);
		virtual void setValue(const Quaternion&);
		virtual void setValue(const ColourValue&);
		virtual void setValue(const Any& val);
		virtual void resetToBaseValue(void);
		virtual void applyDeltaValue(int);
		virtual void applyDeltaValue(Real);
		virtual void applyDeltaValue(const Vector2&);
		virtual void applyDeltaValue(const Vector3&);
		virtual void applyDeltaValue(const Vector4&);
		virtual void applyDeltaValue(const Quaternion&);
		virtual void applyDeltaValue(const ColourValue&);
		virtual void applyDeltaValue(const Any& val);
	};

	typedef SharedPtr<AnimableValue> AnimableValuePtr;

	class __declspec(dllimport) AnimableObject
	{
	protected:
		typedef std::map<String, StringVector> AnimableDictionaryMap;
		static AnimableDictionaryMap msAnimableDictionary;
		virtual const String& getAnimableDictionaryName(void) const;
		virtual void initialiseAnimableDictionary(StringVector&) const;

	public:
		AnimableObject();
		virtual ~AnimableObject();
		virtual AnimableValuePtr createAnimableValue(const String& valueName);
	};

	class __declspec(dllimport) Matrix3
	{
	public:
		inline Matrix3();
		;
		inline explicit Matrix3(const Real arr[3][3]);
		inline Matrix3(const Matrix3& rkMatrix);
		Matrix3(Real fEntry00, Real fEntry01, Real fEntry02, Real fEntry10, Real fEntry11, Real fEntry12, Real fEntry20,
		    Real fEntry21, Real fEntry22);
		inline Real* operator[](size_t iRow) const;
		void FromAxes(const Vector3& xAxis, const Vector3& yAxis, const Vector3& zAxis);
		inline Matrix3& operator=(const Matrix3& rkMatrix);
		bool operator==(const Matrix3& rkMatrix) const;
		inline bool operator!=(const Matrix3& rkMatrix) const;
		Matrix3 operator+(const Matrix3& rkMatrix) const;
		Matrix3 operator-(const Matrix3& rkMatrix) const;
		Matrix3 operator*(const Matrix3& rkMatrix) const;
		Matrix3 operator-() const;
		Vector3 operator*(const Vector3& rkVector) const;
		__declspec(dllimport) friend Vector3 operator*(const Vector3& rkVector, const Matrix3& rkMatrix);
		Matrix3 operator*(Real fScalar) const;
		__declspec(dllimport) friend Matrix3 operator*(Real fScalar, const Matrix3& rkMatrix);
		static const Real EPSILON;
		static const Matrix3 ZERO;
		static const Matrix3 IDENTITY;

	protected:
		static const Real ms_fSvdEpsilon;
		static const unsigned int ms_iSvdMaxIterations;
		Real m[3][3];
		friend class Matrix4;
	};

	class __declspec(dllimport) Plane
	{
	public:
		Plane();
		Plane(const Plane& rhs);
		Plane(const Vector3& rkNormal, Real fConstant);
		Plane(const Vector3& rkNormal, const Vector3& rkPoint);
		Plane(const Vector3& rkPoint0, const Vector3& rkPoint1, const Vector3& rkPoint2);

		enum Side
		{
			NO_SIDE,
			POSITIVE_SIDE,
			NEGATIVE_SIDE,
			BOTH_SIDE
		};

		Real normalise(void);
		Vector3 normal;
		Real d;
		bool operator==(const Plane& rhs) const;
		bool operator!=(const Plane& rhs) const;
		__declspec(dllimport) friend std::ostream& operator<<(std::ostream& o, const Plane& p);
	};

	typedef std::vector<Plane> PlaneList;

	class __declspec(dllimport) Matrix4
	{
	protected:
		union {
			Real m[4][4];
			Real _m[16];
		};

	public:
		inline Matrix4() {}

		inline Matrix4(Real m00, Real m01, Real m02, Real m03, Real m10, Real m11, Real m12, Real m13, Real m20,
		    Real m21, Real m22, Real m23, Real m30, Real m31, Real m32, Real m33)
		{
			m[0][0] = m00;
			m[0][1] = m01;
			m[0][2] = m02;
			m[0][3] = m03;
			m[1][0] = m10;
			m[1][1] = m11;
			m[1][2] = m12;
			m[1][3] = m13;
			m[2][0] = m20;
			m[2][1] = m21;
			m[2][2] = m22;
			m[2][3] = m23;
			m[3][0] = m30;
			m[3][1] = m31;
			m[3][2] = m32;
			m[3][3] = m33;
		}

		inline Matrix4(const Matrix3& m3x3)
		{
			operator=(IDENTITY);
			operator=(m3x3);
		}

		inline Matrix4(const Quaternion& rot)
		{
			Matrix3 m3x3;
			rot.ToRotationMatrix(m3x3);
			operator=(IDENTITY);
			operator=(m3x3);
		}

		inline Real* operator[](size_t iRow)
		{
			((void)0);
			return m[iRow];
		}

		inline const Real* const operator[](size_t iRow) const
		{
			((void)0);
			return m[iRow];
		}

		inline Matrix4 concatenate(const Matrix4& m2) const
		{
			Matrix4 r;
			r.m[0][0] = m[0][0] * m2.m[0][0] + m[0][1] * m2.m[1][0] + m[0][2] * m2.m[2][0] + m[0][3] * m2.m[3][0];
			r.m[0][1] = m[0][0] * m2.m[0][1] + m[0][1] * m2.m[1][1] + m[0][2] * m2.m[2][1] + m[0][3] * m2.m[3][1];
			r.m[0][2] = m[0][0] * m2.m[0][2] + m[0][1] * m2.m[1][2] + m[0][2] * m2.m[2][2] + m[0][3] * m2.m[3][2];
			r.m[0][3] = m[0][0] * m2.m[0][3] + m[0][1] * m2.m[1][3] + m[0][2] * m2.m[2][3] + m[0][3] * m2.m[3][3];
			r.m[1][0] = m[1][0] * m2.m[0][0] + m[1][1] * m2.m[1][0] + m[1][2] * m2.m[2][0] + m[1][3] * m2.m[3][0];
			r.m[1][1] = m[1][0] * m2.m[0][1] + m[1][1] * m2.m[1][1] + m[1][2] * m2.m[2][1] + m[1][3] * m2.m[3][1];
			r.m[1][2] = m[1][0] * m2.m[0][2] + m[1][1] * m2.m[1][2] + m[1][2] * m2.m[2][2] + m[1][3] * m2.m[3][2];
			r.m[1][3] = m[1][0] * m2.m[0][3] + m[1][1] * m2.m[1][3] + m[1][2] * m2.m[2][3] + m[1][3] * m2.m[3][3];
			r.m[2][0] = m[2][0] * m2.m[0][0] + m[2][1] * m2.m[1][0] + m[2][2] * m2.m[2][0] + m[2][3] * m2.m[3][0];
			r.m[2][1] = m[2][0] * m2.m[0][1] + m[2][1] * m2.m[1][1] + m[2][2] * m2.m[2][1] + m[2][3] * m2.m[3][1];
			r.m[2][2] = m[2][0] * m2.m[0][2] + m[2][1] * m2.m[1][2] + m[2][2] * m2.m[2][2] + m[2][3] * m2.m[3][2];
			r.m[2][3] = m[2][0] * m2.m[0][3] + m[2][1] * m2.m[1][3] + m[2][2] * m2.m[2][3] + m[2][3] * m2.m[3][3];
			r.m[3][0] = m[3][0] * m2.m[0][0] + m[3][1] * m2.m[1][0] + m[3][2] * m2.m[2][0] + m[3][3] * m2.m[3][0];
			r.m[3][1] = m[3][0] * m2.m[0][1] + m[3][1] * m2.m[1][1] + m[3][2] * m2.m[2][1] + m[3][3] * m2.m[3][1];
			r.m[3][2] = m[3][0] * m2.m[0][2] + m[3][1] * m2.m[1][2] + m[3][2] * m2.m[2][2] + m[3][3] * m2.m[3][2];
			r.m[3][3] = m[3][0] * m2.m[0][3] + m[3][1] * m2.m[1][3] + m[3][2] * m2.m[2][3] + m[3][3] * m2.m[3][3];
			return r;
		}

		inline Matrix4 operator*(const Matrix4& m2) const { return concatenate(m2); }

		inline Vector3 operator*(const Vector3& v) const
		{
			Vector3 r;
			Real fInvW = 1.0 / (m[3][0] * v.x + m[3][1] * v.y + m[3][2] * v.z + m[3][3]);
			r.x = (m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3]) * fInvW;
			r.y = (m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3]) * fInvW;
			r.z = (m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3]) * fInvW;
			return r;
		}

		inline Vector4 operator*(const Vector4& v) const
		{
			return Vector4(m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3] * v.w,
			    m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3] * v.w,
			    m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3] * v.w,
			    m[3][0] * v.x + m[3][1] * v.y + m[3][2] * v.z + m[3][3] * v.w);
		}

		inline Plane operator*(const Plane& p) const
		{
			Plane ret;
			Matrix4 invTrans = inverse().transpose();
			Vector4 v4(p.normal.x, p.normal.y, p.normal.z, p.d);
			v4 = invTrans * v4;
			ret.normal.x = v4.x;
			ret.normal.y = v4.y;
			ret.normal.z = v4.z;
			ret.d = v4.w / ret.normal.normalise();
			return ret;
		}

		inline Matrix4 operator+(const Matrix4& m2) const
		{
			Matrix4 r;
			r.m[0][0] = m[0][0] + m2.m[0][0];
			r.m[0][1] = m[0][1] + m2.m[0][1];
			r.m[0][2] = m[0][2] + m2.m[0][2];
			r.m[0][3] = m[0][3] + m2.m[0][3];
			r.m[1][0] = m[1][0] + m2.m[1][0];
			r.m[1][1] = m[1][1] + m2.m[1][1];
			r.m[1][2] = m[1][2] + m2.m[1][2];
			r.m[1][3] = m[1][3] + m2.m[1][3];
			r.m[2][0] = m[2][0] + m2.m[2][0];
			r.m[2][1] = m[2][1] + m2.m[2][1];
			r.m[2][2] = m[2][2] + m2.m[2][2];
			r.m[2][3] = m[2][3] + m2.m[2][3];
			r.m[3][0] = m[3][0] + m2.m[3][0];
			r.m[3][1] = m[3][1] + m2.m[3][1];
			r.m[3][2] = m[3][2] + m2.m[3][2];
			r.m[3][3] = m[3][3] + m2.m[3][3];
			return r;
		}

		inline Matrix4 operator-(const Matrix4& m2) const
		{
			Matrix4 r;
			r.m[0][0] = m[0][0] - m2.m[0][0];
			r.m[0][1] = m[0][1] - m2.m[0][1];
			r.m[0][2] = m[0][2] - m2.m[0][2];
			r.m[0][3] = m[0][3] - m2.m[0][3];
			r.m[1][0] = m[1][0] - m2.m[1][0];
			r.m[1][1] = m[1][1] - m2.m[1][1];
			r.m[1][2] = m[1][2] - m2.m[1][2];
			r.m[1][3] = m[1][3] - m2.m[1][3];
			r.m[2][0] = m[2][0] - m2.m[2][0];
			r.m[2][1] = m[2][1] - m2.m[2][1];
			r.m[2][2] = m[2][2] - m2.m[2][2];
			r.m[2][3] = m[2][3] - m2.m[2][3];
			r.m[3][0] = m[3][0] - m2.m[3][0];
			r.m[3][1] = m[3][1] - m2.m[3][1];
			r.m[3][2] = m[3][2] - m2.m[3][2];
			r.m[3][3] = m[3][3] - m2.m[3][3];
			return r;
		}

		inline bool operator==(const Matrix4& m2) const
		{
			if (m[0][0] != m2.m[0][0] || m[0][1] != m2.m[0][1] || m[0][2] != m2.m[0][2] || m[0][3] != m2.m[0][3] ||
			    m[1][0] != m2.m[1][0] || m[1][1] != m2.m[1][1] || m[1][2] != m2.m[1][2] || m[1][3] != m2.m[1][3] ||
			    m[2][0] != m2.m[2][0] || m[2][1] != m2.m[2][1] || m[2][2] != m2.m[2][2] || m[2][3] != m2.m[2][3] ||
			    m[3][0] != m2.m[3][0] || m[3][1] != m2.m[3][1] || m[3][2] != m2.m[3][2] || m[3][3] != m2.m[3][3])
				return false;
			return true;
		}

		inline bool operator!=(const Matrix4& m2) const
		{
			if (m[0][0] != m2.m[0][0] || m[0][1] != m2.m[0][1] || m[0][2] != m2.m[0][2] || m[0][3] != m2.m[0][3] ||
			    m[1][0] != m2.m[1][0] || m[1][1] != m2.m[1][1] || m[1][2] != m2.m[1][2] || m[1][3] != m2.m[1][3] ||
			    m[2][0] != m2.m[2][0] || m[2][1] != m2.m[2][1] || m[2][2] != m2.m[2][2] || m[2][3] != m2.m[2][3] ||
			    m[3][0] != m2.m[3][0] || m[3][1] != m2.m[3][1] || m[3][2] != m2.m[3][2] || m[3][3] != m2.m[3][3])
				return true;
			return false;
		}

		inline void operator=(const Matrix3& mat3)
		{
			m[0][0] = mat3.m[0][0];
			m[0][1] = mat3.m[0][1];
			m[0][2] = mat3.m[0][2];
			m[1][0] = mat3.m[1][0];
			m[1][1] = mat3.m[1][1];
			m[1][2] = mat3.m[1][2];
			m[2][0] = mat3.m[2][0];
			m[2][1] = mat3.m[2][1];
			m[2][2] = mat3.m[2][2];
		}

		inline Matrix4 transpose(void) const
		{
			return Matrix4(m[0][0], m[1][0], m[2][0], m[3][0], m[0][1], m[1][1], m[2][1], m[3][1], m[0][2], m[1][2],
			    m[2][2], m[3][2], m[0][3], m[1][3], m[2][3], m[3][3]);
		}

		inline void setScale(const Vector3& v);
		inline static Matrix4 getScale(const Vector3& v);
		inline static Matrix4 getScale(Real s_x, Real s_y, Real s_z);
		static const Matrix4 ZERO;
		static const Matrix4 IDENTITY;
		static const Matrix4 CLIPSPACE2DTOIMAGESPACE;

		inline Matrix4 operator*(Real scalar) const
		{
			return Matrix4(scalar * m[0][0], scalar * m[0][1], scalar * m[0][2], scalar * m[0][3], scalar * m[1][0],
			    scalar * m[1][1], scalar * m[1][2], scalar * m[1][3], scalar * m[2][0], scalar * m[2][1],
			    scalar * m[2][2], scalar * m[2][3], scalar * m[3][0], scalar * m[3][1], scalar * m[3][2],
			    scalar * m[3][3]);
		}

		inline __declspec(dllimport) friend std::ostream& operator<<(std::ostream& o, const Matrix4& m)
		{
			o << "Matrix4(";
			for (size_t i = 0; i < 4; ++i)
			{
				o << " row" << (unsigned)i << "{";
				for (size_t j = 0; j < 4; ++j)
				{
					o << m[i][j] << " ";
				}
				o << "}";
			}
			o << ")";
			return o;
		}

		Matrix4 inverse() const;
		void makeTransform(const Vector3& position, const Vector3& scale, const Quaternion& orientation);
	};

	inline Vector4 operator*(const Vector4& v, const Matrix4& mat)
	{
		return Vector4(v.x * mat[0][0] + v.y * mat[1][0] + v.z * mat[2][0] + v.w * mat[3][0],
		    v.x * mat[0][1] + v.y * mat[1][1] + v.z * mat[2][1] + v.w * mat[3][1],
		    v.x * mat[0][2] + v.y * mat[1][2] + v.z * mat[2][2] + v.w * mat[3][2],
		    v.x * mat[0][3] + v.y * mat[1][3] + v.z * mat[2][3] + v.w * mat[3][3]);
	}

	class __declspec(dllimport) HardwareBuffer
	{
	public:
		enum Usage
		{
			HBU_STATIC = 1,
			HBU_DYNAMIC = 2,
			HBU_WRITE_ONLY = 4,
			HBU_DISCARDABLE = 8,
			HBU_STATIC_WRITE_ONLY = 5,
			HBU_DYNAMIC_WRITE_ONLY = 6,
			HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE = 14
		};

		enum LockOptions
		{
			HBL_NORMAL,
			HBL_DISCARD,
			HBL_READ_ONLY,
			HBL_NO_OVERWRITE
		};

	protected:
		size_t mSizeInBytes;
		Usage mUsage;
		bool mIsLocked;
		size_t mLockStart;
		size_t mLockSize;
		bool mSystemMemory;
		bool mUseShadowBuffer;
		HardwareBuffer* mpShadowBuffer;
		bool mShadowUpdated;
		bool mSuppressHardwareUpdate;
		virtual void* lockImpl(size_t offset, size_t length, LockOptions options) = 0;
		virtual void unlockImpl(void) = 0;

	public:
		HardwareBuffer(Usage usage, bool systemMemory, bool useShadowBuffer);
		virtual ~HardwareBuffer();
		virtual void* lock(size_t offset, size_t length, LockOptions options);
		void* lock(LockOptions options);
		virtual void unlock(void);
		virtual void readData(size_t offset, size_t length, void* pDest) = 0;
		virtual void writeData(size_t offset, size_t length, const void* pSource, bool discardWholeBuffer = false) = 0;
		virtual void copyData(HardwareBuffer& srcBuffer, size_t srcOffset, size_t dstOffset, size_t length,
		    bool discardWholeBuffer = false);
		virtual void _updateFromShadow(void);
		Usage getUsage(void) const;
	};

	class __declspec(dllimport) HardwareVertexBuffer : public HardwareBuffer
	{
	protected:
		size_t mNumVertices;
		size_t mVertexSize;

	public:
		HardwareVertexBuffer(size_t vertexSize, size_t numVertices, HardwareBuffer::Usage usage, bool useSystemMemory,
		    bool useShadowBuffer);
		~HardwareVertexBuffer();
		size_t getVertexSize(void) const;
	};

	class __declspec(dllimport) HardwareVertexBufferSharedPtr : public SharedPtr<HardwareVertexBuffer>
	{
	public:
		HardwareVertexBufferSharedPtr();
		explicit HardwareVertexBufferSharedPtr(HardwareVertexBuffer* buf);
	};

	enum VertexElementSemantic
	{
		VES_POSITION = 1,
		VES_BLEND_WEIGHTS = 2,
		VES_BLEND_INDICES = 3,
		VES_NORMAL = 4,
		VES_DIFFUSE = 5,
		VES_SPECULAR = 6,
		VES_TEXTURE_COORDINATES = 7,
		VES_BINORMAL = 8,
		VES_TANGENT = 9
	};

	enum VertexElementType
	{
		VET_FLOAT1 = 0,
		VET_FLOAT2 = 1,
		VET_FLOAT3 = 2,
		VET_FLOAT4 = 3,
		VET_COLOUR = 4,
		VET_SHORT1 = 5,
		VET_SHORT2 = 6,
		VET_SHORT3 = 7,
		VET_SHORT4 = 8,
		VET_UBYTE4 = 9,
		VET_COLOUR_ARGB = 10,
		VET_COLOUR_ABGR = 11
	};

	class __declspec(dllimport) VertexElement
	{
	protected:
		unsigned short mSource;
		size_t mOffset;
		VertexElementType mType;
		VertexElementSemantic mSemantic;
		unsigned short mIndex;

	public:
		VertexElement(unsigned short source, size_t offset, VertexElementType theType, VertexElementSemantic semantic,
		    unsigned short index = 0);
		unsigned short getSource(void) const;
		VertexElementType getType(void) const;
		static void convertColourValue(VertexElementType srcType, VertexElementType dstType, uint32* ptr);
		static uint32 convertColourValue(const ColourValue& src, VertexElementType dst);
		inline bool operator==(const VertexElement& rhs) const;
	};

	class __declspec(dllimport) VertexDeclaration
	{
	public:
		typedef std::list<VertexElement> VertexElementList;

	protected:
		VertexElementList mElementList;

	public:
		VertexDeclaration();
		virtual ~VertexDeclaration();
		virtual const VertexElement& addElement(unsigned short source, size_t offset, VertexElementType theType,
		    VertexElementSemantic semantic, unsigned short index = 0);
		virtual const VertexElement& insertElement(unsigned short atPosition, unsigned short source, size_t offset,
		    VertexElementType theType, VertexElementSemantic semantic, unsigned short index = 0);
		virtual void removeElement(unsigned short elem_index);
		virtual void removeElement(VertexElementSemantic semantic, unsigned short index = 0);
		virtual void removeAllElements(void);
		virtual void modifyElement(unsigned short elem_index, unsigned short source, size_t offset,
		    VertexElementType theType, VertexElementSemantic semantic, unsigned short index = 0);
		virtual const VertexElement* findElementBySemantic(VertexElementSemantic sem, unsigned short index = 0);
		virtual VertexElementList findElementsBySource(unsigned short source);
		virtual size_t getVertexSize(unsigned short source);
		virtual VertexDeclaration* clone(void);
		inline bool operator==(const VertexDeclaration& rhs) const;
		inline bool operator!=(const VertexDeclaration& rhs) const;
	};

	class __declspec(dllimport) VertexBufferBinding
	{
	public:
		typedef std::map<unsigned short, HardwareVertexBufferSharedPtr> VertexBufferBindingMap;

	protected:
		VertexBufferBindingMap mBindingMap;
		mutable unsigned short mHighIndex;

	public:
		VertexBufferBinding();
		virtual ~VertexBufferBinding();
		virtual void setBinding(unsigned short index, const HardwareVertexBufferSharedPtr& buffer);
		virtual void unsetBinding(unsigned short index);
		virtual void unsetAllBindings(void);
		virtual const VertexBufferBindingMap& getBindings(void) const;
		virtual const HardwareVertexBufferSharedPtr& getBuffer(unsigned short index) const;
		virtual bool isBufferBound(unsigned short index) const;
		virtual size_t getBufferCount(void) const;
		virtual unsigned short getNextIndex(void) const;
		virtual unsigned short getLastBoundIndex(void) const;
		typedef std::map<ushort, ushort> BindingIndexMap;
		virtual bool hasGaps(void) const;
		virtual void closeGaps(BindingIndexMap& bindingIndexMap);
	};

	class __declspec(dllimport) DataStream
	{
	protected:
		String mName;
		size_t mSize;

	public:
		DataStream();
		DataStream(const String& name);
		const String& getName(void);
		virtual ~DataStream();
		template<typename T>
		DataStream& operator>>(T& val);
		virtual size_t read(void* buf, size_t count) = 0;
		virtual size_t readLine(char* buf, size_t maxCount, const String& delim = "\n");
		virtual String getLine(bool trimAfter = true);
		virtual String getAsString(void);
		virtual size_t skipLine(const String& delim = "\n");
		virtual void skip(long count) = 0;
		virtual void seek(size_t pos) = 0;
		virtual size_t tell(void) const = 0;
		virtual bool eof(void) const = 0;
		size_t size(void) const;
		virtual void close(void) = 0;
	};

	typedef SharedPtr<DataStream> DataStreamPtr;
	typedef std::list<DataStreamPtr> DataStreamList;
	typedef SharedPtr<DataStreamList> DataStreamListPtr;

	class __declspec(dllimport) MemoryDataStream : public DataStream
	{
	protected:
		uchar* mData;
		uchar* mPos;
		uchar* mEnd;
		bool mFreeOnClose;

	public:
		MemoryDataStream(void* pMem, size_t size, bool freeOnClose = false);
		MemoryDataStream(const String& name, void* pMem, size_t size, bool freeOnClose = false);
		MemoryDataStream(DataStream& sourceStream, bool freeOnClose = true);
		MemoryDataStream(DataStreamPtr& sourceStream, bool freeOnClose = true);
		MemoryDataStream(const String& name, DataStream& sourceStream, bool freeOnClose = true);
		MemoryDataStream(const String& name, const DataStreamPtr& sourceStream, bool freeOnClose = true);
		MemoryDataStream(size_t size, bool freeOnClose = true);
		MemoryDataStream(const String& name, size_t size, bool freeOnClose = true);
		~MemoryDataStream();
		size_t read(void* buf, size_t count);
		size_t readLine(char* buf, size_t maxCount, const String& delim = "\n");
		size_t skipLine(const String& delim = "\n");
		void skip(long count);
		void seek(size_t pos);
		size_t tell(void) const;
		bool eof(void) const;
		void close(void);
	};

	typedef SharedPtr<MemoryDataStream> MemoryDataStreamPtr;

	class __declspec(dllimport) FileStreamDataStream : public DataStream
	{
	protected:
		std::ifstream* mpStream;
		bool mFreeOnClose;

	public:
		FileStreamDataStream(std::ifstream* s, bool freeOnClose = true);
		FileStreamDataStream(const String& name, std::ifstream* s, bool freeOnClose = true);
		FileStreamDataStream(const String& name, std::ifstream* s, size_t size, bool freeOnClose = true);
		~FileStreamDataStream();
		size_t read(void* buf, size_t count);
		size_t readLine(char* buf, size_t maxCount, const String& delim = "\n");
		void skip(long count);
		void seek(size_t pos);
		size_t tell(void) const;
		bool eof(void) const;
		void close(void);
	};

	class __declspec(dllimport) FileHandleDataStream : public DataStream
	{
	protected:
		FILE* mFileHandle;

	public:
		FileHandleDataStream(FILE* handle);
		FileHandleDataStream(const String& name, FILE* handle);
		~FileHandleDataStream();
		size_t read(void* buf, size_t count);
		void skip(long count);
		void seek(size_t pos);
		size_t tell(void) const;
		bool eof(void) const;
		void close(void);
	};

	enum CompareFunction
	{
		CMPF_ALWAYS_FAIL,
		CMPF_ALWAYS_PASS,
		CMPF_LESS,
		CMPF_LESS_EQUAL,
		CMPF_EQUAL,
		CMPF_NOT_EQUAL,
		CMPF_GREATER_EQUAL,
		CMPF_GREATER
	};

	enum TextureFilterOptions
	{
		TFO_NONE,
		TFO_BILINEAR,
		TFO_TRILINEAR,
		TFO_ANISOTROPIC
	};

	enum FilterType
	{
		FT_MIN,
		FT_MAG,
		FT_MIP
	};

	enum FilterOptions
	{
		FO_NONE,
		FO_POINT,
		FO_LINEAR,
		FO_ANISOTROPIC
	};

	enum ShadeOptions
	{
		SO_FLAT,
		SO_GOURAUD,
		SO_PHONG
	};

	enum FogMode
	{
		FOG_NONE,
		FOG_EXP,
		FOG_EXP2,
		FOG_LINEAR
	};

	enum CullingMode
	{
		CULL_NONE = 1,
		CULL_CLOCKWISE = 2,
		CULL_ANTICLOCKWISE = 3
	};

	enum ManualCullingMode
	{
		MANUAL_CULL_NONE = 1,
		MANUAL_CULL_BACK = 2,
		MANUAL_CULL_FRONT = 3
	};

	enum WaveformType
	{
		WFT_SINE,
		WFT_TRIANGLE,
		WFT_SQUARE,
		WFT_SAWTOOTH,
		WFT_INVERSE_SAWTOOTH,
		WFT_PWM
	};

	enum PolygonMode
	{
		PM_POINTS = 1,
		PM_WIREFRAME = 2,
		PM_SOLID = 3
	};

	enum ShadowTechnique
	{
		SHADOWTYPE_NONE = 0x00,
		SHADOWDETAILTYPE_ADDITIVE = 0x01,
		SHADOWDETAILTYPE_MODULATIVE = 0x02,
		SHADOWDETAILTYPE_INTEGRATED = 0x04,
		SHADOWDETAILTYPE_STENCIL = 0x10,
		SHADOWDETAILTYPE_TEXTURE = 0x20,
		SHADOWTYPE_STENCIL_MODULATIVE = 0x12,
		SHADOWTYPE_STENCIL_ADDITIVE = 0x11,
		SHADOWTYPE_TEXTURE_MODULATIVE = 0x22,
		SHADOWTYPE_TEXTURE_ADDITIVE = 0x21,
		SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED = 0x25,
		SHADOWTYPE_TEXTURE_MODULATIVE_INTEGRATED = 0x26
	};

	typedef int TrackVertexColourType;

	enum TrackVertexColourEnum
	{
		TVC_NONE = 0x0,
		TVC_AMBIENT = 0x1,
		TVC_DIFFUSE = 0x2,
		TVC_SPECULAR = 0x4,
		TVC_EMISSIVE = 0x8
	};

	enum SortMode
	{
		SM_DIRECTION,
		SM_DISTANCE
	};

	enum FrameBufferType
	{
		FBT_COLOUR = 0x1,
		FBT_DEPTH = 0x2,
		FBT_STENCIL = 0x4
	};
	class Light;
	typedef std::vector<Light*> LightList;
	typedef std::map<String, bool> UnaryOptionList;
	typedef std::map<String, String> BinaryOptionList;
	typedef std::map<String, String> NameValuePairList;
	typedef std::map<String, String> AliasTextureNamePairList;

	template<typename T>
	struct TRect
	{
		T left, top, right, bottom;
		TRect();
		TRect(T const& l, T const& t, T const& r, T const& b);
		TRect(TRect const& o);
		TRect& operator=(TRect const& o);
	};

	typedef TRect<float> FloatRect;
	typedef TRect<long> Rect;

	struct Box
	{
		size_t left, top, right, bottom, front, back;
		Box();
		Box(size_t l, size_t t, size_t r, size_t b);
		Box(size_t l, size_t t, size_t ff, size_t r, size_t b, size_t bb);
		bool contains(const Box& def) const;
		size_t getWidth() const;
		size_t getHeight() const;
		size_t getDepth() const;
	};

	int __declspec(dllimport) findCommandLineOpts(
	    int numargs, char** argv, UnaryOptionList& unaryOptList, BinaryOptionList& binOptList);

	enum ParameterType
	{
		PT_BOOL,
		PT_REAL,
		PT_INT,
		PT_UNSIGNED_INT,
		PT_SHORT,
		PT_UNSIGNED_SHORT,
		PT_LONG,
		PT_UNSIGNED_LONG,
		PT_STRING,
		PT_VECTOR3,
		PT_MATRIX3,
		PT_MATRIX4,
		PT_QUATERNION,
		PT_COLOURVALUE
	};

	class __declspec(dllimport) ParameterDef
	{
	public:
		String name;
		String description;
		ParameterType paramType;
		ParameterDef(const String& newName, const String& newDescription, ParameterType newType);
	};

	typedef std::vector<ParameterDef> ParameterList;

	class __declspec(dllimport) ParamCommand
	{
	public:
		virtual String doGet(const void* target) const = 0;
		virtual void doSet(void* target, const String& val) = 0;
		virtual ~ParamCommand();
	};

	typedef std::map<String, ParamCommand*> ParamCommandMap;

	class __declspec(dllimport) ParamDictionary
	{
		friend class StringInterface;

	protected:
		ParameterList mParamDefs;
		ParamCommandMap mParamCommands;

	public:
		ParamDictionary();
	};

	typedef std::map<String, ParamDictionary> ParamDictionaryMap;

	class __declspec(dllimport) StringInterface
	{
	protected:
		static ParamDictionaryMap msDictionary;
		String mParamDictName;

	public:
		virtual ~StringInterface();
		virtual bool setParameter(const String& name, const String& value);
		virtual void setParameterList(const NameValuePairList& paramList);
		virtual String getParameter(const String& name) const;
		virtual void copyParametersTo(StringInterface* dest) const;
	};

	typedef unsigned long ResourceHandle;
	class ManualResourceLoader;

	class __declspec(dllimport) Resource : public StringInterface
	{
	public:
		class Listener
		{
		public:
			Listener();
			virtual ~Listener();
			virtual void backgroundLoadingComplete(Resource*);
		};

		enum LoadingState
		{
			LOADSTATE_UNLOADED,
			LOADSTATE_LOADING,
			LOADSTATE_LOADED,
			LOADSTATE_UNLOADING
		};

	protected:
		ResourceManager* mCreator;
		String mName;
		String mGroup;
		ResourceHandle mHandle;
		volatile LoadingState mLoadingState;
		volatile bool mIsBackgroundLoaded;
		size_t mSize;
		bool mIsManual;
		String mOrigin;
		ManualResourceLoader* mLoader;
		typedef std::list<Listener*> ListenerList;
		ListenerList mListenerList;
		Resource();
		virtual void preLoadImpl(void);
		virtual void postLoadImpl(void);
		virtual void preUnloadImpl(void);
		virtual void postUnloadImpl(void);
		virtual void loadImpl(void) = 0;
		virtual void unloadImpl(void) = 0;
		virtual size_t calculateSize(void) const = 0;
		virtual void queueFireBackgroundLoadingComplete(void);

	public:
		Resource(ResourceManager* creator, const String& name, ResourceHandle handle, const String& group,
		    bool isManual = false, ManualResourceLoader* loader = 0);
		virtual ~Resource();
		virtual void load(bool backgroundThread = false);
		virtual void reload(void);
		virtual void unload(void);
		virtual void touch(void);

		const String& getName(void) const { return mName; }

		void addListener(Listener* lis);
		void removeListener(Listener* lis);
		const String& getOrigin(void) const;
	};

	typedef SharedPtr<Resource> ResourcePtr;

	class __declspec(dllimport) ManualResourceLoader
	{
	public:
		ManualResourceLoader();
		virtual ~ManualResourceLoader();
		virtual void loadResource(Resource* resource) = 0;
	};

	template<typename T>
	class Singleton
	{
	protected:
		static T* ms_Singleton;

	public:
		Singleton(void);
		~Singleton(void);
		static T& getSingleton(void);
	};

	class __declspec(dllimport) ResourceGroupManager
	{
	public:
		static String DEFAULT_RESOURCE_GROUP_NAME;
	};

	class __declspec(dllimport) ScriptLoader
	{
	public:
		virtual ~ScriptLoader();
		virtual const StringVector& getScriptPatterns(void) const = 0;
		virtual void parseScript(DataStreamPtr& stream, const String& groupName) = 0;
		virtual Real getLoadingOrder(void) const = 0;
	};

	class __declspec(dllimport) ResourceManager : public ScriptLoader
	{
	public:
		ResourceManager();
		virtual ~ResourceManager();
		virtual ResourcePtr create(const String& name, const String& group, bool isManual = false,
		    ManualResourceLoader* loader = 0, const NameValuePairList* createParams = 0);
		typedef std::pair<ResourcePtr, bool> ResourceCreateOrRetrieveResult;
		virtual ResourceCreateOrRetrieveResult createOrRetrieve(const String& name, const String& group,
		    bool isManual = false, ManualResourceLoader* loader = 0, const NameValuePairList* createParams = 0);
		virtual void setMemoryBudget(size_t bytes);
		virtual size_t getMemoryBudget(void) const;
		virtual size_t getMemoryUsage(void) const;
		virtual void unload(const String& name);
		virtual void unload(ResourceHandle handle);
		virtual void unloadAll(bool reloadableOnly = true);
		virtual void reloadAll(bool reloadableOnly = true);
		virtual void unloadUnreferencedResources(bool reloadableOnly = true);
		virtual void reloadUnreferencedResources(bool reloadableOnly = true);
		virtual void remove(ResourcePtr& r);
		virtual void remove(const String& name);
		virtual void remove(ResourceHandle handle);
		virtual void removeAll(void);
		virtual ResourcePtr getByName(const String& name);
		virtual ResourcePtr getByHandle(ResourceHandle handle);
		virtual bool resourceExists(const String& name);
		virtual bool resourceExists(ResourceHandle handle);
		virtual void _notifyResourceTouched(Resource* res);
		virtual void _notifyResourceLoaded(Resource* res);
		virtual void _notifyResourceUnloaded(Resource* res);
		virtual ResourcePtr load(const String& name, const String& group, bool isManual = false,
		    ManualResourceLoader* loader = 0, const NameValuePairList* loadParams = 0);
		virtual const StringVector& getScriptPatterns(void) const;
		virtual void parseScript(DataStreamPtr& stream, const String& groupName);
		virtual Real getLoadingOrder(void) const;

	protected:
		virtual Resource* createImpl(const String& name, ResourceHandle handle, const String& group, bool isManual,
		    ManualResourceLoader* loader, const NameValuePairList* createParams) = 0;
		virtual void addImpl(ResourcePtr& res);
		virtual void removeImpl(ResourcePtr& res);
		virtual void checkUsage(void);

	public:
		typedef ::stdext::hash_map<String, ResourcePtr> ResourceMap;
		typedef std::map<ResourceHandle, ResourcePtr> ResourceHandleMap;

	protected:
	public:
		typedef MapIterator<ResourceHandleMap> ResourceMapIterator;
	};

	class __declspec(dllimport) AxisAlignedBox
	{
	protected:
		enum Extent
		{
			EXTENT_NULL,
			EXTENT_FINITE,
			EXTENT_INFINITE
		};

		Vector3 mMinimum;
		Vector3 mMaximum;
		Extent mExtent;
		mutable Vector3* mpCorners;

	public:
		typedef enum
		{
			FAR_LEFT_BOTTOM = 0,
			FAR_LEFT_TOP = 1,
			FAR_RIGHT_TOP = 2,
			FAR_RIGHT_BOTTOM = 3,
			NEAR_RIGHT_BOTTOM = 7,
			NEAR_LEFT_BOTTOM = 6,
			NEAR_LEFT_TOP = 5,
			NEAR_RIGHT_TOP = 4
		} CornerEnum;

		inline AxisAlignedBox() : mpCorners(0)
		{
			setMinimum(-0.5, -0.5, -0.5);
			setMaximum(0.5, 0.5, 0.5);
			mExtent = EXTENT_NULL;
		}

		inline AxisAlignedBox(const AxisAlignedBox& rkBox) : mpCorners(0)
		{
			if (rkBox.mExtent == EXTENT_NULL)
				mExtent = EXTENT_NULL;
			else if (rkBox.mExtent == EXTENT_INFINITE)
				mExtent = EXTENT_INFINITE;
			else
				setExtents(rkBox.mMinimum, rkBox.mMaximum);
		}

		AxisAlignedBox(const Vector3&, const Vector3&);

		inline AxisAlignedBox(Real mx, Real my, Real mz, Real Mx, Real My, Real Mz) : mpCorners(0)
		{
			setExtents(mx, my, mz, Mx, My, Mz);
		}

		AxisAlignedBox& operator=(const AxisAlignedBox& rhs);

		~AxisAlignedBox()
		{
			if (mpCorners)
				delete[] mpCorners;
		}

		inline void setMinimum(const Vector3& vec)
		{
			mExtent = EXTENT_FINITE;
			mMinimum = vec;
		}

		inline void setMinimum(Real x, Real y, Real z)
		{
			mExtent = EXTENT_FINITE;
			mMinimum.x = x;
			mMinimum.y = y;
			mMinimum.z = z;
		}

		inline void setMaximum(const Vector3& vec)
		{
			mExtent = EXTENT_FINITE;
			mMaximum = vec;
		}

		inline void setMaximum(Real x, Real y, Real z)
		{
			mExtent = EXTENT_FINITE;
			mMaximum.x = x;
			mMaximum.y = y;
			mMaximum.z = z;
		}

		inline void setExtents(const Vector3& min, const Vector3& max)
		{
			((void)0);
			mExtent = EXTENT_FINITE;
			mMinimum = min;
			mMaximum = max;
		}

		inline void setExtents(Real mx, Real my, Real mz, Real Mx, Real My, Real Mz)
		{
			((void)0);
			mExtent = EXTENT_FINITE;
			mMinimum.x = mx;
			mMinimum.y = my;
			mMinimum.z = mz;
			mMaximum.x = Mx;
			mMaximum.y = My;
			mMaximum.z = Mz;
		}

		__declspec(dllimport) friend std::ostream& operator<<(std::ostream& o, const AxisAlignedBox aab);

		void merge(const AxisAlignedBox& rhs)
		{
			if ((rhs.mExtent == EXTENT_NULL) || (mExtent == EXTENT_INFINITE))
			{
				return;
			}
			else if (rhs.mExtent == EXTENT_INFINITE)
			{
				mExtent = EXTENT_INFINITE;
			}
			else if (mExtent == EXTENT_NULL)
			{
				setExtents(rhs.mMinimum, rhs.mMaximum);
			}
			else
			{
				Vector3 min = mMinimum;
				Vector3 max = mMaximum;
				max.makeCeil(rhs.mMaximum);
				min.makeFloor(rhs.mMinimum);
				setExtents(min, max);
			}
		}

		inline void merge(const Vector3& point)
		{
			switch (mExtent)
			{
			case EXTENT_NULL:
				setExtents(point, point);
				return;
			case EXTENT_FINITE:
				mMaximum.makeCeil(point);
				mMinimum.makeFloor(point);
				return;
			case EXTENT_INFINITE:
				return;
			}
			((void)0);
		}

		inline void setNull() { mExtent = EXTENT_NULL; }

		inline bool isNull(void) const { return (mExtent == EXTENT_NULL); }

		inline void scale(const Vector3& s);

		Vector3 getCenter(void) const
		{
			((void)0);
			return Vector3(
			    (mMaximum.x + mMinimum.x) * 0.5, (mMaximum.y + mMinimum.y) * 0.5, (mMaximum.z + mMinimum.z) * 0.5);
		}

		Vector3 getHalfSize(void) const
		{
			switch (mExtent)
			{
			case EXTENT_NULL:
				return Vector3::ZERO;
			case EXTENT_FINITE:
				return (mMaximum - mMinimum) * 0.5;
			case EXTENT_INFINITE:
				return Vector3(Math::POS_INFINITY, Math::POS_INFINITY, Math::POS_INFINITY);
			default:
				((void)0);
				return Vector3::ZERO;
			}
		}

		bool contains(const Vector3& v) const;
		bool contains(const AxisAlignedBox& other) const;
		bool operator==(const AxisAlignedBox& rhs) const;
		bool operator!=(const AxisAlignedBox& rhs) const;
	};

	enum RenderQueueGroupID
	{
		RENDER_QUEUE_BACKGROUND = 0,
		RENDER_QUEUE_SKIES_EARLY = 5,
		RENDER_QUEUE_1 = 10,
		RENDER_QUEUE_2 = 20,
		RENDER_QUEUE_WORLD_GEOMETRY_1 = 25,
		RENDER_QUEUE_3 = 30,
		RENDER_QUEUE_4 = 40,
		RENDER_QUEUE_MAIN = 50,
		RENDER_QUEUE_6 = 60,
		RENDER_QUEUE_7 = 70,
		RENDER_QUEUE_WORLD_GEOMETRY_2 = 75,
		RENDER_QUEUE_8 = 80,
		RENDER_QUEUE_9 = 90,
		RENDER_QUEUE_SKIES_LATE = 95,
		RENDER_QUEUE_OVERLAY = 100,
		RENDER_QUEUE_MAX = 105
	};

	class __declspec(dllimport) RenderQueue
	{
	public:
		typedef std::map<uint8, RenderQueueGroup*> RenderQueueGroupMap;
		typedef MapIterator<RenderQueueGroupMap> QueueGroupIterator;

		class __declspec(dllimport) RenderableListener
		{
		public:
			RenderableListener();
			virtual ~RenderableListener();
			virtual bool renderableQueued(Renderable* rend, uint8 groupID, ushort priority, Technique** ppTech) = 0;
		};

	protected:
		RenderQueueGroupMap mGroups;
		uint8 mDefaultQueueGroup;
		ushort mDefaultRenderablePriority;
		bool mSplitPassesByLightingType;
		bool mSplitNoShadowPasses;
		bool mShadowCastersCannotBeReceivers;
		RenderableListener* mRenderableListener;

	public:
		RenderQueue();
		virtual ~RenderQueue();
		void clear(bool destroyPassMaps = false);
	};

	class __declspec(dllimport) Sphere
	{
	protected:
		Real mRadius;
		Vector3 mCenter;

	public:
		Sphere() : mRadius(1.0), mCenter(Vector3::ZERO) {}

		Sphere(const Vector3& center, Real radius) : mRadius(radius), mCenter(center) {}

		Real getRadius(void) const { return mRadius; }

		const Vector3& getCenter(void) const { return mCenter; }
	};

	class __declspec(dllimport) HardwareIndexBuffer : public HardwareBuffer
	{
	public:
		enum IndexType
		{
			IT_16BIT,
			IT_32BIT
		};

	protected:
		IndexType mIndexType;
		size_t mNumIndexes;
		size_t mIndexSize;

	public:
		HardwareIndexBuffer(IndexType idxType, size_t numIndexes, HardwareBuffer::Usage usage, bool useSystemMemory,
		    bool useShadowBuffer);
		~HardwareIndexBuffer();
		IndexType getType(void) const;
	};

	class __declspec(dllimport) HardwareIndexBufferSharedPtr : public SharedPtr<HardwareIndexBuffer>
	{
	public:
		HardwareIndexBufferSharedPtr();
		explicit HardwareIndexBufferSharedPtr(HardwareIndexBuffer* buf);
	};

	typedef std::vector<HardwareBuffer::Usage> BufferUsageList;

	class __declspec(dllimport) VertexData
	{
	private:
		VertexData(const VertexData& rhs);
		VertexData& operator=(const VertexData& rhs);

	public:
		VertexData();
		~VertexData();
		VertexDeclaration* vertexDeclaration;
		VertexBufferBinding* vertexBufferBinding;
		size_t vertexStart;
		size_t vertexCount;

		struct HardwareAnimationData
		{
			const VertexElement* targetVertexElement;
			Real parametric;
		};

		typedef std::vector<HardwareAnimationData> HardwareAnimationDataList;
		HardwareAnimationDataList hwAnimationDataList;
		size_t hwAnimDataItemsUsed;
		VertexData* clone(bool copyData = true) const;
		HardwareVertexBufferSharedPtr hardwareShadowVolWBuffer;
	};

	class __declspec(dllimport) IndexData
	{
	protected:
		IndexData(const IndexData& rhs);
		IndexData& operator=(const IndexData& rhs);

	public:
		IndexData();
		~IndexData();
		HardwareIndexBufferSharedPtr indexBuffer;
		size_t indexStart;
		size_t indexCount;
		IndexData* clone(bool copyData = true) const;
	};

	class __declspec(dllimport) VertexCacheProfiler
	{
	public:
		enum CacheType
		{
			FIFO,
			LRU
		};

		VertexCacheProfiler(unsigned int cachesize = 16, CacheType cachetype = FIFO);
		;
		~VertexCacheProfiler();
		void reset();
		;
		;
		;
		;
		;

	private:
		unsigned int size;
		uint32* cache;
		CacheType type;
		unsigned int tail, buffersize;
		unsigned int hit, miss;
	};

	class RenderOperation
	{
	public:
		enum OperationType
		{
			OT_POINT_LIST = 1,
			OT_LINE_LIST = 2,
			OT_LINE_STRIP = 3,
			OT_TRIANGLE_LIST = 4,
			OT_TRIANGLE_STRIP = 5,
			OT_TRIANGLE_FAN = 6
		};

		VertexData* vertexData;
		OperationType operationType;
		bool useIndexes;
		IndexData* indexData;
		const Renderable* srcRenderable;
		RenderOperation();
	};

	enum LayerBlendType
	{
		LBT_COLOUR,
		LBT_ALPHA
	};

	enum LayerBlendOperation
	{
		LBO_REPLACE,
		LBO_ADD,
		LBO_MODULATE,
		LBO_ALPHA_BLEND
	};

	enum LayerBlendOperationEx
	{
		LBX_SOURCE1,
		LBX_SOURCE2,
		LBX_MODULATE,
		LBX_MODULATE_X2,
		LBX_MODULATE_X4,
		LBX_ADD,
		LBX_ADD_SIGNED,
		LBX_ADD_SMOOTH,
		LBX_SUBTRACT,
		LBX_BLEND_DIFFUSE_ALPHA,
		LBX_BLEND_TEXTURE_ALPHA,
		LBX_BLEND_CURRENT_ALPHA,
		LBX_BLEND_MANUAL,
		LBX_DOTPRODUCT,
		LBX_BLEND_DIFFUSE_COLOUR
	};

	enum LayerBlendSource
	{
		LBS_CURRENT,
		LBS_TEXTURE,
		LBS_DIFFUSE,
		LBS_SPECULAR,
		LBS_MANUAL
	};

	class __declspec(dllimport) LayerBlendModeEx
	{
	public:
		LayerBlendType blendType;
		LayerBlendOperationEx operation;
		LayerBlendSource source1;
		LayerBlendSource source2;
		ColourValue colourArg1;
		ColourValue colourArg2;
		Real alphaArg1;
		Real alphaArg2;
		Real factor;
		bool operator==(const LayerBlendModeEx& rhs) const;
		bool operator!=(const LayerBlendModeEx& rhs) const;
	};

	enum SceneBlendType
	{
		SBT_TRANSPARENT_ALPHA,
		SBT_TRANSPARENT_COLOUR,
		SBT_ADD,
		SBT_MODULATE,
		SBT_REPLACE
	};

	enum SceneBlendFactor
	{
		SBF_ONE,
		SBF_ZERO,
		SBF_DEST_COLOUR,
		SBF_SOURCE_COLOUR,
		SBF_ONE_MINUS_DEST_COLOUR,
		SBF_ONE_MINUS_SOURCE_COLOUR,
		SBF_DEST_ALPHA,
		SBF_SOURCE_ALPHA,
		SBF_ONE_MINUS_DEST_ALPHA,
		SBF_ONE_MINUS_SOURCE_ALPHA
	};
	class MaterialPtr;

	class __declspec(dllimport) Material : public Resource
	{
		friend class SceneManager;
		friend class MaterialManager;

	public:
		typedef std::vector<Real> LodDistanceList;
		typedef ConstVectorIterator<LodDistanceList> LodDistanceIterator;

	protected:
		typedef std::vector<Technique*> Techniques;
		typedef std::map<unsigned short, Technique*> LodTechniques;
		typedef std::map<unsigned short, LodTechniques*> BestTechniquesBySchemeList;

	public:
		Material(ResourceManager* creator, const String& name, ResourceHandle handle, const String& group,
		    bool isManual = false, ManualResourceLoader* loader = 0);
		~Material();
		Technique* getTechnique(unsigned short index);
		Technique* getTechnique(const String& name);
		typedef VectorIterator<Techniques> TechniqueIterator;
	};

	class __declspec(dllimport) MaterialPtr : public SharedPtr<Material>
	{
	public:
		MaterialPtr() : SharedPtr<Material>() {}

		explicit MaterialPtr(Material* rep) : SharedPtr<Material>(rep) {}

		MaterialPtr(const MaterialPtr& r) : SharedPtr<Material>(r) {}

		MaterialPtr(const ResourcePtr& r) : SharedPtr<Material>()
		{
			if (true)
			{
				pRep = static_cast<Material*>(r.getPointer());
				pUseCount = r.useCountPointer();
				if (pUseCount)
				{
					++(*pUseCount);
				}
			}
		}

		MaterialPtr& operator=(const ResourcePtr& r)
		{
			if (pRep == static_cast<Material*>(r.getPointer()))
				return *this;
			release();
			if (true)
			{
				pRep = static_cast<Material*>(r.getPointer());
				pUseCount = r.useCountPointer();
				if (pUseCount)
				{
					++(*pUseCount);
				}
			}
			else
			{
				((void)0);
				setNull();
			}
			return *this;
		}
	};

	class __declspec(dllimport) GpuProgramParameters
	{
	public:
		struct AutoConstantEntry;
		~GpuProgramParameters();
	};

	class __declspec(dllimport) Renderable
	{
	public:
		Renderable();
		virtual ~Renderable();
		virtual const MaterialPtr& getMaterial(void) const = 0;
		virtual Technique* getTechnique(void) const;
		virtual void getRenderOperation(RenderOperation& op) = 0;
		virtual void getWorldTransforms(Matrix4* xform) const = 0;
		virtual const Quaternion& getWorldOrientation(void) const = 0;
		virtual const Vector3& getWorldPosition(void) const = 0;
		virtual unsigned short getNumWorldTransforms(void) const;
		virtual Real getSquaredViewDepth(const Camera* cam) const = 0;
		virtual bool getNormaliseNormals(void) const;
		virtual const LightList& getLights(void) const = 0;
		virtual const PlaneList& getClipPlanes() const;
		;
		virtual bool getCastsShadows(void) const;
		virtual void _updateCustomGpuParameter(
		    const GpuProgramParameters::AutoConstantEntry& constantEntry, GpuProgramParameters* params) const;
		virtual void setPolygonModeOverrideable(bool override);
		virtual bool getPolygonModeOverrideable(void) const;

	protected:
		static const PlaneList msDummyPlaneList;
		typedef std::map<size_t, Vector4> CustomParameterMap;
		CustomParameterMap mCustomParameters;
		bool mPolygonModeOverrideable;
		bool mUseIdentityProjection;
		bool mUseIdentityView;
	};

	class __declspec(dllimport) ShadowRenderable : public Renderable
	{
	protected:
		MaterialPtr mMaterial;
		RenderOperation mRenderOp;
		ShadowRenderable* mLightCap;

	public:
		ShadowRenderable();
		virtual ~ShadowRenderable();
		const MaterialPtr& getMaterial(void) const;
		void getRenderOperation(RenderOperation& op);
		void getWorldTransforms(Matrix4* xform) const = 0;
		const Quaternion& getWorldOrientation(void) const = 0;
		const Vector3& getWorldPosition(void) const = 0;
		Real getSquaredViewDepth(const Camera*) const;
		const LightList& getLights(void) const;
		virtual bool isVisible(void) const;
	};

	enum ShadowRenderableFlags
	{
		SRF_INCLUDE_LIGHT_CAP = 0x00000001,
		SRF_INCLUDE_DARK_CAP = 0x00000002,
		SRF_EXTRUDE_TO_INFINITY = 0x00000004
	};

	class __declspec(dllimport) ShadowCaster
	{
	public:
		virtual ~ShadowCaster();
		virtual bool getCastShadows(void) const = 0;
		virtual EdgeData* getEdgeList(void) = 0;
		virtual bool hasEdgeList(void) = 0;
		virtual const AxisAlignedBox& getWorldBoundingBox(bool derive = false) const = 0;
		virtual const AxisAlignedBox& getLightCapBounds(void) const = 0;
		virtual const AxisAlignedBox& getDarkCapBounds(const Light& light, Real dirLightExtrusionDist) const = 0;
		typedef std::vector<ShadowRenderable*> ShadowRenderableList;
		typedef VectorIterator<ShadowRenderableList> ShadowRenderableListIterator;
		virtual ShadowRenderableListIterator getShadowVolumeRenderableIterator(ShadowTechnique shadowTechnique,
		    const Light* light, HardwareIndexBufferSharedPtr* indexBuffer, bool extrudeVertices, Real extrusionDistance,
		    unsigned long flags = 0) = 0;
		virtual Real getPointExtrusionDistance(const Light* l) const = 0;

	protected:
		virtual void updateEdgeListLightFacing(EdgeData* edgeData, const Vector4& lightPos);
		virtual void generateShadowVolume(EdgeData* edgeData, const HardwareIndexBufferSharedPtr& indexBuffer,
		    const Light* light, ShadowRenderableList& shadowRenderables, unsigned long flags);
		virtual void extrudeBounds(AxisAlignedBox& box, const Vector4& lightPos, Real extrudeDist) const;
	};

	template<typename T>
	class FactoryObj
	{
	public:
		virtual ~FactoryObj();
		;
		virtual const String& getType() const = 0;
		virtual T* createInstance(const String& name) = 0;
		virtual void destroyInstance(T*) = 0;
	};

	class __declspec(dllimport) UserDefinedObject
	{
	public:
		UserDefinedObject();
		virtual ~UserDefinedObject();
		virtual long getTypeID(void) const;
		virtual const String& getTypeName(void) const;
	};
	class MovableObjectFactory;

	class __declspec(dllimport) MovableObject : public ShadowCaster, public AnimableObject
	{
	public:
		class __declspec(dllimport) Listener
		{
		public:
			Listener(void);
			virtual ~Listener();
			virtual void objectDestroyed(MovableObject*);
			virtual void objectAttached(MovableObject*);
			virtual void objectDetached(MovableObject*);
			virtual void objectMoved(MovableObject*);
			virtual bool objectRendering(const MovableObject*, const Camera*);
			virtual const LightList* objectQueryLights(const MovableObject*);
		};

	protected:
		String mName;
		MovableObjectFactory* mCreator;
		SceneManager* mManager;
		Node* mParentNode;
		bool mParentIsTagPoint;
		bool mVisible;
		Real mUpperDistance;
		Real mSquaredUpperDistance;
		bool mBeyondFarDistance;
		Any mUserAny;
		uint8 mRenderQueueID;
		bool mRenderQueueIDSet;
		uint32 mQueryFlags;
		uint32 mVisibilityFlags;
		mutable AxisAlignedBox mWorldAABB;
		mutable Sphere mWorldBoundingSphere;
		mutable AxisAlignedBox mWorldDarkCapBounds;
		bool mCastShadows;
		bool mRenderingDisabled;
		Listener* mListener;
		mutable LightList mLightList;
		mutable ulong mLightListUpdated;
		static uint32 msDefaultQueryFlags;
		static uint32 msDefaultVisibilityFlags;

	public:
		MovableObject();
		MovableObject(const String& name);
		virtual ~MovableObject();
		virtual void _notifyCreator(MovableObjectFactory* fact);
		virtual MovableObjectFactory* _getCreator(void) const;
		virtual void _notifyManager(SceneManager* man);
		virtual SceneManager* _getManager(void) const;
		virtual const String& getName(void) const;
		virtual const String& getMovableType(void) const = 0;
		virtual Node* getParentNode(void) const;
		virtual SceneNode* getParentSceneNode(void) const;
		virtual void _notifyAttached(Node* parent, bool isTagPoint = false);
		virtual bool isAttached(void) const;
		virtual bool isInScene(void) const;
		virtual void _notifyMoved(void);
		virtual void _notifyCurrentCamera(Camera* cam);
		virtual const AxisAlignedBox& getBoundingBox(void) const = 0;
		virtual Real getBoundingRadius(void) const = 0;
		virtual const AxisAlignedBox& getWorldBoundingBox(bool derive = false) const;
		virtual const Sphere& getWorldBoundingSphere(bool derive = false) const;
		virtual void _updateRenderQueue(RenderQueue* queue) = 0;
		virtual void setVisible(bool visible);
		virtual bool getVisible(void) const;
		virtual bool isVisible(void) const;
		virtual void setRenderingDistance(Real dist);
		virtual Real getRenderingDistance(void) const;
		virtual void setUserObject(UserDefinedObject* obj);
		virtual UserDefinedObject* getUserObject(void);
		virtual void setUserAny(const Any& anything);
		virtual const Any& getUserAny(void) const;
		virtual void setRenderQueueGroup(uint8 queueID);
		virtual uint8 getRenderQueueGroup(void) const;
		virtual const Matrix4& _getParentNodeFullTransform(void) const;
		virtual void setQueryFlags(uint32 flags);
		virtual void addQueryFlags(uint32 flags);
		virtual void removeQueryFlags(unsigned long flags);
		virtual uint32 getQueryFlags(void) const;
		static void setDefaultQueryFlags(uint32 flags);
		static uint32 getDefaultQueryFlags();
		virtual void setVisibilityFlags(uint32 flags);
		virtual void addVisibilityFlags(uint32 flags);
		virtual void removeVisibilityFlags(uint32 flags);
		virtual uint32 getVisibilityFlags(void) const;
		static void setDefaultVisibilityFlags(uint32 flags);
		static uint32 getDefaultVisibilityFlags();
		virtual void setListener(Listener* listener);
		virtual Listener* getListener(void) const;
		virtual const LightList& queryLights(void) const;
		EdgeData* getEdgeList(void);
		bool hasEdgeList(void);
		ShadowRenderableListIterator getShadowVolumeRenderableIterator(ShadowTechnique shadowTechnique,
		    const Light* light, HardwareIndexBufferSharedPtr* indexBuffer, bool extrudeVertices, Real extrusionDist,
		    unsigned long flags = 0);
		const AxisAlignedBox& getLightCapBounds(void) const;
		const AxisAlignedBox& getDarkCapBounds(const Light& light, Real dirLightExtrusionDist) const;
		void setCastShadows(bool enabled);
		bool getCastShadows(void) const;
		Real getPointExtrusionDistance(const Light* l) const;
		virtual uint32 getTypeFlags(void) const;
	};

	class __declspec(dllimport) MovableObjectFactory
	{
	protected:
		unsigned long mTypeFlag;
		virtual MovableObject* createInstanceImpl(const String& name, const NameValuePairList* params = 0) = 0;

	public:
		MovableObjectFactory();
		virtual ~MovableObjectFactory();
		virtual const String& getType(void) const = 0;
		virtual MovableObject* createInstance(
		    const String& name, SceneManager* manager, const NameValuePairList* params = 0);
		virtual void destroyInstance(MovableObject* obj) = 0;
		virtual bool requestTypeFlags(void) const;
		unsigned long getTypeFlags(void) const;
	};

	template<class TContainer, class TContainerValueType, typename TCompValueType>
	class RadixSort
	{
	public:
		typedef typename TContainer::iterator ContainerIter;

	protected:
		int mCounters[4][256];
		int mOffsets[256];
		int mSortSize;
		int mNumPasses;

		struct SortEntry
		{
			TCompValueType key;
			ContainerIter iter;
			SortEntry();
			SortEntry(TCompValueType k, ContainerIter it);
		};

		std::vector<SortEntry> mSortArea1;
		std::vector<SortEntry> mSortArea2;
		std::vector<SortEntry>* mSrc;
		std::vector<SortEntry>* mDest;
		TContainer mTmpContainer;

	public:
		RadixSort();
		~RadixSort();
		template<class TFunction>
		void sort(TContainer& container, TFunction func);
	};

	class __declspec(dllimport) Node : public Renderable
	{
	public:
		enum TransformSpace
		{
			TS_LOCAL,
			TS_PARENT,
			TS_WORLD
		};

		typedef ::stdext::hash_map<String, Node*> ChildNodeMap;
		typedef MapIterator<ChildNodeMap> ChildNodeIterator;
		typedef ConstMapIterator<ChildNodeMap> ConstChildNodeIterator;

		class __declspec(dllimport) Listener
		{
		public:
			Listener();
			virtual ~Listener();
			virtual void nodeUpdated(const Node*);
			virtual void nodeDestroyed(const Node*);
			;
			virtual void nodeAttached(const Node*);
			;
			virtual void nodeDetached(const Node*);
			;
		};

	protected:
		Node* mParent;
		ChildNodeMap mChildren;
		typedef std::set<Node*> ChildUpdateSet;
		mutable ChildUpdateSet mChildrenToUpdate;
		mutable bool mNeedParentUpdate;
		mutable bool mNeedChildUpdate;
		mutable bool mParentNotified;
		mutable bool mQueuedForUpdate;
		String mName;
		static unsigned long msNextGeneratedNameExt;
		Quaternion mOrientation;
		Vector3 mPosition;
		Vector3 mScale;
		bool mInheritOrientation;
		bool mInheritScale;
		mutable MaterialPtr mpMaterial;
		virtual void setParent(Node* parent);
		mutable Quaternion mDerivedOrientation;
		mutable Vector3 mDerivedPosition;
		mutable Vector3 mDerivedScale;
		virtual void _updateFromParent(void) const;
		virtual void updateFromParentImpl(void) const;
		virtual Node* createChildImpl(void) = 0;
		virtual Node* createChildImpl(const String& name) = 0;
		Vector3 mInitialPosition;
		Quaternion mInitialOrientation;
		Vector3 mInitialScale;
		mutable Matrix4 mCachedTransform;
		mutable bool mCachedTransformOutOfDate;
		Listener* mListener;
		typedef std::vector<Node*> QueuedUpdates;
		static QueuedUpdates msQueuedUpdates;

	public:
		Node();
		Node(const String& name);
		virtual ~Node();
		const String& getName(void) const;
		virtual Node* getParent(void) const;
		virtual const Quaternion& getOrientation() const;
		virtual void setOrientation(const Quaternion& q);
		virtual void setOrientation(Real w, Real x, Real y, Real z);
		virtual void resetOrientation(void);
		virtual void setPosition(const Vector3& pos);
		virtual void setPosition(Real x, Real y, Real z);
		virtual const Vector3& getPosition(void) const;
		virtual void setScale(const Vector3& scale);
		virtual void setScale(Real x, Real y, Real z);
		virtual const Vector3& getScale(void) const;
		virtual void setInheritOrientation(bool inherit);
		virtual bool getInheritOrientation(void) const;
		virtual void setInheritScale(bool inherit);
		virtual bool getInheritScale(void) const;
		virtual void scale(const Vector3& scale);
		virtual void scale(Real x, Real y, Real z);
		virtual void translate(const Vector3& d, TransformSpace relativeTo = TS_PARENT);
		virtual void translate(Real x, Real y, Real z, TransformSpace relativeTo = TS_PARENT);
		virtual void translate(const Matrix3& axes, const Vector3& move, TransformSpace relativeTo = TS_PARENT);
		virtual void translate(const Matrix3& axes, Real x, Real y, Real z, TransformSpace relativeTo = TS_PARENT);
		virtual void roll(const Radian& angle, TransformSpace relativeTo = TS_LOCAL);
		virtual void pitch(const Radian& angle, TransformSpace relativeTo = TS_LOCAL);
		virtual void yaw(const Radian& angle, TransformSpace relativeTo = TS_LOCAL);
		virtual void rotate(const Vector3& axis, const Radian& angle, TransformSpace relativeTo = TS_LOCAL);
		virtual void rotate(const Quaternion& q, TransformSpace relativeTo = TS_LOCAL);
		virtual Matrix3 getLocalAxes(void) const;
		virtual Node* createChild(
		    const Vector3& translate = Vector3::ZERO, const Quaternion& rotate = Quaternion::IDENTITY);
		virtual Node* createChild(const String& name, const Vector3& translate = Vector3::ZERO,
		    const Quaternion& rotate = Quaternion::IDENTITY);
		virtual void addChild(Node* child);
		virtual unsigned short numChildren(void) const;
		virtual Node* getChild(unsigned short index) const;
		virtual Node* getChild(const String& name) const;
		virtual ChildNodeIterator getChildIterator(void);
		virtual ConstChildNodeIterator getChildIterator(void) const;
		virtual Node* removeChild(unsigned short index);
		virtual Node* removeChild(Node* child);
		virtual Node* removeChild(const String& name);
		virtual void removeAllChildren(void);
		virtual const Quaternion& _getDerivedOrientation(void) const;
		virtual const Vector3& _getDerivedPosition(void) const;
		virtual const Vector3& _getDerivedScale(void) const;
		virtual const Matrix4& _getFullTransform(void) const;
		virtual void _update(bool updateChildren, bool parentHasChanged);
		virtual void setListener(Listener* listener);
		virtual Listener* getListener(void) const;
		const MaterialPtr& getMaterial(void) const;
		void getRenderOperation(RenderOperation& op);
		void getWorldTransforms(Matrix4* xform) const;
		const Quaternion& getWorldOrientation(void) const;
		const Vector3& getWorldPosition(void) const;
		virtual void setInitialState(void);
		virtual void resetToInitialState(void);
		virtual const Vector3& getInitialPosition(void) const;
		virtual const Quaternion& getInitialOrientation(void) const;
		virtual const Vector3& getInitialScale(void) const;
		Real getSquaredViewDepth(const Camera* cam) const;
		virtual void needUpdate(bool forceParentUpdate = false);
		virtual void requestUpdate(Node* child, bool forceParentUpdate = false);
		virtual void cancelUpdate(Node* child);
		const LightList& getLights(void) const;
	};

	enum ProjectionType
	{
		PT_ORTHOGRAPHIC,
		PT_PERSPECTIVE
	};

	enum FrustumPlane
	{
		FRUSTUM_PLANE_NEAR = 0,
		FRUSTUM_PLANE_FAR = 1,
		FRUSTUM_PLANE_LEFT = 2,
		FRUSTUM_PLANE_RIGHT = 3,
		FRUSTUM_PLANE_TOP = 4,
		FRUSTUM_PLANE_BOTTOM = 5
	};

	class __declspec(dllimport) Frustum : public MovableObject, public Renderable
	{
	protected:
		ProjectionType mProjType;
		Radian mFOVy;
		Real mFarDist;
		Real mNearDist;
		Real mAspect;
		Vector2 mFrustumOffset;
		Real mFocalLength;
		mutable Plane mFrustumPlanes[6];
		mutable Quaternion mLastParentOrientation;
		mutable Vector3 mLastParentPosition;
		mutable Matrix4 mProjMatrixRS;
		mutable Matrix4 mProjMatrixRSDepth;
		mutable Matrix4 mProjMatrix;
		mutable Matrix4 mViewMatrix;
		mutable bool mRecalcFrustum;
		mutable bool mRecalcView;
		mutable bool mRecalcFrustumPlanes;
		mutable bool mRecalcWorldSpaceCorners;
		mutable bool mRecalcVertexData;
		bool mCustomViewMatrix;
		bool mCustomProjMatrix;
		virtual void calcProjectionParameters(Real& left, Real& right, Real& bottom, Real& top) const;
		virtual void updateFrustum(void) const;
		virtual void updateView(void) const;
		virtual void updateFrustumImpl(void) const;
		virtual void updateViewImpl(void) const;
		virtual void updateFrustumPlanes(void) const;
		virtual void updateFrustumPlanesImpl(void) const;
		virtual void updateWorldSpaceCorners(void) const;
		virtual void updateWorldSpaceCornersImpl(void) const;
		virtual void updateVertexData(void) const;
		virtual bool isViewOutOfDate(void) const;
		virtual bool isFrustumOutOfDate(void) const;
		virtual void invalidateFrustum(void) const;
		virtual void invalidateView(void) const;
		static String msMovableType;
		mutable AxisAlignedBox mBoundingBox;
		mutable VertexData mVertexData;
		MaterialPtr mMaterial;
		mutable Vector3 mWorldSpaceCorners[8];
		bool mReflect;
		mutable Matrix4 mReflectMatrix;
		mutable Plane mReflectPlane;
		const MovablePlane* mLinkedReflectPlane;
		mutable Plane mLastLinkedReflectionPlane;
		bool mObliqueDepthProjection;
		mutable Plane mObliqueProjPlane;
		const MovablePlane* mLinkedObliqueProjPlane;
		mutable Plane mLastLinkedObliqueProjPlane;
		virtual const Vector3& getPositionForViewUpdate(void) const;
		virtual const Quaternion& getOrientationForViewUpdate(void) const;

	public:
		Frustum();
		virtual ~Frustum();
		virtual void setFOVy(const Radian& fovy);
		virtual const Radian& getFOVy(void) const;
		virtual void setNearClipDistance(Real nearDist);
		virtual Real getNearClipDistance(void) const;
		virtual void setFarClipDistance(Real farDist);
		virtual Real getFarClipDistance(void) const;
		virtual void setAspectRatio(Real ratio);
		virtual Real getAspectRatio(void) const;
		virtual void setFrustumOffset(const Vector2& offset);
		virtual void setFrustumOffset(Real horizontal = 0.0, Real vertical = 0.0);
		virtual const Vector2& getFrustumOffset() const;
		virtual void setFocalLength(Real focalLength = 1.0);
		virtual Real getFocalLength() const;
		virtual const Matrix4& getProjectionMatrixRS(void) const;
		virtual const Matrix4& getProjectionMatrixWithRSDepth(void) const;
		virtual const Matrix4& getProjectionMatrix(void) const;
		virtual const Matrix4& getViewMatrix(void) const;
		virtual void setCustomViewMatrix(bool enable, const Matrix4& viewMatrix = Matrix4::IDENTITY);
		virtual bool isCustomViewMatrixEnabled(void) const;
		virtual void setCustomProjectionMatrix(bool enable, const Matrix4& projectionMatrix = Matrix4::IDENTITY);
		virtual bool isCustomProjectionMatrixEnabled(void) const;
		virtual const Plane* getFrustumPlanes(void) const;
		virtual const Plane& getFrustumPlane(unsigned short plane) const;
		virtual bool isVisible(const AxisAlignedBox& bound, FrustumPlane* culledBy = 0) const;
		virtual bool isVisible(const Sphere& bound, FrustumPlane* culledBy = 0) const;
		virtual bool isVisible(const Vector3& vert, FrustumPlane* culledBy = 0) const;
		const AxisAlignedBox& getBoundingBox(void) const;
		Real getBoundingRadius(void) const;
		void _updateRenderQueue(RenderQueue* queue);
		const String& getMovableType(void) const;
		void _notifyCurrentCamera(Camera* cam);
		const MaterialPtr& getMaterial(void) const;
		void getRenderOperation(RenderOperation& op);
		void getWorldTransforms(Matrix4* xform) const;
		const Quaternion& getWorldOrientation(void) const;
		const Vector3& getWorldPosition(void) const;
		Real getSquaredViewDepth(const Camera* cam) const;
		const LightList& getLights(void) const;
		virtual const Vector3* getWorldSpaceCorners(void) const;
		virtual void setProjectionType(ProjectionType pt);
		virtual ProjectionType getProjectionType(void) const;
		virtual void enableReflection(const Plane& p);
		virtual void enableReflection(const MovablePlane* p);
		virtual void disableReflection(void);
		virtual bool isReflected(void) const;
		virtual const Matrix4& getReflectionMatrix(void) const;
		virtual const Plane& getReflectionPlane(void) const;
		virtual bool projectSphere(const Sphere& sphere, Real* left, Real* top, Real* right, Real* bottom) const;
		virtual void enableCustomNearClipPlane(const MovablePlane* plane);
		virtual void enableCustomNearClipPlane(const Plane& plane);
		virtual void disableCustomNearClipPlane(void);
		virtual bool isCustomNearClipPlaneEnabled(void) const;
		static const Real INFINITE_FAR_PLANE_ADJUST;
	};

	class __declspec(dllimport) PlaneBoundedVolume
	{
	public:
		typedef std::vector<Plane> PlaneList;
		PlaneList planes;
		Plane::Side outside;
		PlaneBoundedVolume();
		PlaneBoundedVolume(Plane::Side theOutside);
	};

	typedef std::vector<PlaneBoundedVolume> PlaneBoundedVolumeList;

	class __declspec(dllimport) Ray
	{
	protected:
		Vector3 mOrigin;
		Vector3 mDirection;

	public:
		Ray();
		Ray(const Vector3& origin, const Vector3& direction);
		void setOrigin(const Vector3& origin);
		const Vector3& getOrigin(void) const;
		void setDirection(const Vector3& dir);
		const Vector3& getDirection(void) const;
		Vector3 operator*(Real t) const;
		;
	};

	class __declspec(dllimport) Camera : public Frustum
	{
	protected:
		String mName;
		SceneManager* mSceneMgr;
		Quaternion mOrientation;
		Vector3 mPosition;
		mutable Quaternion mDerivedOrientation;
		mutable Vector3 mDerivedPosition;
		mutable Quaternion mRealOrientation;
		mutable Vector3 mRealPosition;
		bool mYawFixed;
		Vector3 mYawFixedAxis;
		PolygonMode mSceneDetail;
		unsigned int mVisFacesLastRender;
		unsigned int mVisBatchesLastRender;
		static String msMovableType;
		SceneNode* mAutoTrackTarget;
		Vector3 mAutoTrackOffset;
		Real mSceneLodFactor;
		Real mSceneLodFactorInv;
		Real mWLeft, mWTop, mWRight, mWBottom;
		bool mWindowSet;
		mutable std::vector<Plane> mWindowClipPlanes;
		mutable bool mRecalcWindow;
		Viewport* mLastViewport;
		bool mAutoAspectRatio;
		Frustum* mCullFrustum;
		bool mUseRenderingDistance;
		bool isViewOutOfDate(void) const;
		void invalidateFrustum(void) const;
		void invalidateView(void) const;
		virtual void setWindowImpl(void) const;
		const Vector3& getPositionForViewUpdate(void) const;
		const Quaternion& getOrientationForViewUpdate(void) const;
		virtual std::vector<Vector4> getRayForwardIntersect(
		    const Vector3& anchor, const Vector3* dir, Real planeOffset) const;

	public:
		Camera(const String& name, SceneManager* sm);
		virtual ~Camera();
		virtual const String& getName(void) const;
		void setPosition(Real x, Real y, Real z);
		void setPosition(const Vector3& vec);
		const Vector3& getPosition(void) const;
		void setDirection(Real x, Real y, Real z);
		void setDirection(const Vector3& vec);
		Vector3 getDirection(void) const;
		void lookAt(const Vector3& targetPoint);
		void lookAt(Real x, Real y, Real z);
		void roll(const Radian& angle);
		void yaw(const Radian& angle);
		void pitch(const Radian& angle);
		void rotate(const Vector3& axis, const Radian& angle);
		void rotate(const Quaternion& q);
		void setFixedYawAxis(bool useFixed, const Vector3& fixedAxis = Vector3::UNIT_Y);
		const Quaternion& getOrientation(void) const;
		void setOrientation(const Quaternion& q);
		void _renderScene(Viewport* vp, bool includeOverlays);
		__declspec(dllimport) friend std::ostream& operator<<(std::ostream& o, const Camera& c);
		const Vector3& getDerivedPosition(void) const;
		const String& getMovableType(void) const;
		void setAutoTracking(bool enabled, SceneNode* target = 0, const Vector3& offset = Vector3::ZERO);
		virtual void setWindow(Real Left, Real Top, Real Right, Real Bottom);
		virtual void resetWindow(void);
		virtual bool isWindowSet(void) const;
		Real getBoundingRadius(void) const;
		SceneNode* getAutoTrackTarget(void) const;
		const Vector3& getAutoTrackOffset(void) const;
		Viewport* getViewport(void) const;
		void _notifyViewport(Viewport* viewport);
		virtual void forwardIntersect(const Plane& worldPlane, std::vector<Vector4>* intersect3d) const;
		bool isVisible(const AxisAlignedBox& bound, FrustumPlane* culledBy = 0) const;
		bool isVisible(const Sphere& bound, FrustumPlane* culledBy = 0) const;
		bool isVisible(const Vector3& vert, FrustumPlane* culledBy = 0) const;
		const Vector3* getWorldSpaceCorners(void) const;
		const Plane& getFrustumPlane(unsigned short plane) const;
		bool projectSphere(const Sphere& sphere, Real* left, Real* top, Real* right, Real* bottom) const;
		Real getNearClipDistance(void) const;
		Real getFarClipDistance(void) const;
		const Matrix4& getViewMatrix(void) const;
		const Matrix4& getViewMatrix(bool ownFrustumOnly) const;
		virtual void setUseRenderingDistance(bool use);
		virtual bool getUseRenderingDistance(void) const;
	};

	struct FrameEvent
	{
		Real timeSinceLastEvent;
		Real timeSinceLastFrame;
	};

	class __declspec(dllimport) FrameListener
	{
	public:
		virtual bool frameStarted(const FrameEvent& evt);
		virtual bool frameEnded(const FrameEvent& evt);
		virtual ~FrameListener();
	};

	enum PixelFormat
	{
		PF_UNKNOWN = 0,
		PF_L8 = 1,
		PF_BYTE_L = PF_L8,
		PF_L16 = 2,
		PF_SHORT_L = PF_L16,
		PF_A8 = 3,
		PF_BYTE_A = PF_A8,
		PF_A4L4 = 4,
		PF_BYTE_LA = 5,
		PF_R5G6B5 = 6,
		PF_B5G6R5 = 7,
		PF_R3G3B2 = 31,
		PF_A4R4G4B4 = 8,
		PF_A1R5G5B5 = 9,
		PF_R8G8B8 = 10,
		PF_B8G8R8 = 11,
		PF_A8R8G8B8 = 12,
		PF_A8B8G8R8 = 13,
		PF_B8G8R8A8 = 14,
		PF_R8G8B8A8 = 28,
		PF_X8R8G8B8 = 26,
		PF_X8B8G8R8 = 27,
		PF_BYTE_RGB = PF_B8G8R8,
		PF_BYTE_BGR = PF_R8G8B8,
		PF_BYTE_BGRA = PF_A8R8G8B8,
		PF_BYTE_RGBA = PF_A8B8G8R8,
		PF_A2R10G10B10 = 15,
		PF_A2B10G10R10 = 16,
		PF_DXT1 = 17,
		PF_DXT2 = 18,
		PF_DXT3 = 19,
		PF_DXT4 = 20,
		PF_DXT5 = 21,
		PF_FLOAT16_R = 32,
		PF_FLOAT16_RGB = 22,
		PF_FLOAT16_RGBA = 23,
		PF_FLOAT32_R = 33,
		PF_FLOAT32_RGB = 24,
		PF_FLOAT32_RGBA = 25,
		PF_FLOAT16_GR = 35,
		PF_FLOAT32_GR = 36,
		PF_DEPTH = 29,
		PF_SHORT_RGBA = 30,
		PF_SHORT_GR = 34,
		PF_SHORT_RGB = 37,
		PF_COUNT = 38
	};

	enum PixelFormatFlags
	{
		PFF_HASALPHA = 0x00000001,
		PFF_COMPRESSED = 0x00000002,
		PFF_FLOAT = 0x00000004,
		PFF_DEPTH = 0x00000008,
		PFF_NATIVEENDIAN = 0x00000010,
		PFF_LUMINANCE = 0x00000020
	};

	enum PixelComponentType
	{
		PCT_BYTE = 0,
		PCT_SHORT = 1,
		PCT_FLOAT16 = 2,
		PCT_FLOAT32 = 3,
		PCT_COUNT = 4
	};

	class __declspec(dllimport) PixelBox : public Box
	{
	public:
		PixelBox();
		PixelBox(const Box& extents, PixelFormat pixelFormat, void* pixelData = 0);
		PixelBox(size_t width, size_t height, size_t depth, PixelFormat pixelFormat, void* pixelData = 0);
		void* data;
		PixelFormat format;
		size_t rowPitch;
		size_t slicePitch;
	};

	class __declspec(dllimport) PixelUtil
	{
	public:
		static bool hasAlpha(PixelFormat format);
	};

	enum ImageFlags
	{
		IF_COMPRESSED = 0x00000001,
		IF_CUBEMAP = 0x00000002,
		IF_3D_TEXTURE = 0x00000004
	};

	class __declspec(dllimport) Image
	{
	public:
		typedef Ogre::Box Box;
		typedef Ogre::Rect Rect;

	public:
		Image();
		Image(const Image& img);
		virtual ~Image();
		Image& operator=(const Image& img);
		Image& loadRawData(DataStreamPtr& stream, size_t uWidth, size_t uHeight, size_t uDepth, PixelFormat eFormat,
		    size_t numFaces = 1, size_t numMipMaps = 0);
		Image& loadRawData(DataStreamPtr& stream, size_t uWidth, size_t uHeight, PixelFormat eFormat);
		Image& load(const String& strFileName, const String& groupName);
		Image& load(DataStreamPtr& stream, const String& type);
		size_t getNumMipmaps() const;
		size_t getWidth(void) const;
		size_t getHeight(void) const;
		size_t getDepth(void) const;
		size_t getNumFaces(void) const;
		PixelFormat getFormat() const;

		enum Filter
		{
			FILTER_NEAREST,
			FILTER_LINEAR,
			FILTER_BILINEAR,
			FILTER_BOX,
			FILTER_TRIANGLE,
			FILTER_BICUBIC
		};

		static void scale(const PixelBox& src, const PixelBox& dst, Filter filter = FILTER_BILINEAR);
		void resize(ushort width, ushort height, Filter filter = FILTER_BILINEAR);
		static size_t calculateSize(
		    size_t mipmaps, size_t faces, size_t width, size_t height, size_t depth, PixelFormat format);

	private:
		size_t m_uWidth;
		size_t m_uHeight;
		size_t m_uDepth;
		size_t m_uSize;
		size_t m_uNumMipmaps;
		int m_uFlags;
		PixelFormat m_eFormat;
		uchar m_ucPixelSize;
		uchar* m_pBuffer;
		bool m_bAutoDelete;
	};

	typedef std::vector<Image*> ImagePtrList;
	typedef std::vector<const Image*> ConstImagePtrList;

	enum TextureUsage
	{
		TU_STATIC = HardwareBuffer::HBU_STATIC,
		TU_DYNAMIC = HardwareBuffer::HBU_DYNAMIC,
		TU_WRITE_ONLY = HardwareBuffer::HBU_WRITE_ONLY,
		TU_STATIC_WRITE_ONLY = HardwareBuffer::HBU_STATIC_WRITE_ONLY,
		TU_DYNAMIC_WRITE_ONLY = HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY,
		TU_DYNAMIC_WRITE_ONLY_DISCARDABLE = HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE,
		TU_AUTOMIPMAP = 0x100,
		TU_RENDERTARGET = 0x200,
		TU_DEFAULT = TU_AUTOMIPMAP | TU_STATIC_WRITE_ONLY
	};

	enum TextureType
	{
		TEX_TYPE_1D = 1,
		TEX_TYPE_2D = 2,
		TEX_TYPE_3D = 3,
		TEX_TYPE_CUBE_MAP = 4
	};

	enum TextureMipmap
	{
		MIP_UNLIMITED = 0x7FFFFFFF,
		MIP_DEFAULT = -1
	};
	class TexturePtr;

	class __declspec(dllimport) Texture : public Resource
	{
	public:
		Texture(ResourceManager* creator, const String& name, ResourceHandle handle, const String& group,
		    bool isManual = false, ManualResourceLoader* loader = 0);
		virtual void setTextureType(TextureType ttype);
		virtual TextureType getTextureType(void) const;
		virtual size_t getNumMipmaps(void) const;
		virtual void setNumMipmaps(size_t num);
		virtual bool getMipmapsHardwareGenerated(void) const;
		virtual float getGamma(void) const;
		virtual void setGamma(float g);
		virtual size_t getHeight(void) const;
		virtual size_t getWidth(void) const;
		virtual size_t getDepth(void) const;
		virtual size_t getSrcHeight(void) const;
		virtual size_t getSrcWidth(void) const;
		virtual size_t getSrcDepth(void) const;
		virtual void setHeight(size_t h);
		virtual void setWidth(size_t w);
		virtual void setDepth(size_t d);
		virtual int getUsage() const;
		virtual void setUsage(int u);
		virtual void createInternalResources(void);
		virtual void freeInternalResources(void);
		virtual void copyToTexture(TexturePtr& target);
		virtual void loadImage(const Image& img);
		virtual void loadRawData(DataStreamPtr& stream, ushort uWidth, ushort uHeight, PixelFormat eFormat);
		virtual void _loadImages(const ConstImagePtrList& images);
		virtual PixelFormat getFormat() const;
		virtual PixelFormat getDesiredFormat(void) const;
		virtual PixelFormat getSrcFormat(void) const;
		virtual void setFormat(PixelFormat pf);
		virtual bool hasAlpha(void) const;
		virtual void setDesiredIntegerBitDepth(ushort bits);
		virtual ushort getDesiredIntegerBitDepth(void) const;
		virtual void setDesiredFloatBitDepth(ushort bits);
		virtual ushort getDesiredFloatBitDepth(void) const;
		virtual void setDesiredBitDepths(ushort integerBits, ushort floatBits);
		virtual void setTreatLuminanceAsAlpha(bool asAlpha);
		virtual bool getTreatLuminanceAsAlpha(void) const;
		virtual size_t getNumFaces() const;
		virtual HardwarePixelBufferSharedPtr getBuffer(size_t face = 0, size_t mipmap = 0) = 0;

	protected:
		virtual void createInternalResourcesImpl(void) = 0;
		virtual void freeInternalResourcesImpl(void) = 0;
	};

	class __declspec(dllimport) TexturePtr : public SharedPtr<Texture>
	{
	public:
		TexturePtr() : SharedPtr<Texture>() {}

		explicit TexturePtr(Texture* rep) : SharedPtr<Texture>(rep) {}

		TexturePtr(const TexturePtr& r) : SharedPtr<Texture>(r) {}

		TexturePtr(const ResourcePtr& r) : SharedPtr<Texture>()
		{
			if (true)
			{
				pRep = static_cast<Texture*>(r.getPointer());
				pUseCount = r.useCountPointer();
				if (pUseCount)
				{
					++(*pUseCount);
				}
			}
		}

		TexturePtr& operator=(const ResourcePtr& r)
		{
			if (pRep == static_cast<Texture*>(r.getPointer()))
				return *this;
			release();
			if (true)
			{
				pRep = static_cast<Texture*>(r.getPointer());
				pUseCount = r.useCountPointer();
				if (pUseCount)
				{
					++(*pUseCount);
				}
			}
			else
			{
				((void)0);
				setNull();
			}
			return *this;
		}
	};

	class __declspec(dllimport) TextureUnitState
	{
		friend class RenderSystem;

	public:
		enum TextureEffectType
		{
			ET_ENVIRONMENT_MAP,
			ET_PROJECTIVE_TEXTURE,
			ET_UVSCROLL,
			ET_USCROLL,
			ET_VSCROLL,
			ET_ROTATE,
			ET_TRANSFORM
		};

		enum EnvMapType
		{
			ENV_PLANAR,
			ENV_CURVED,
			ENV_REFLECTION,
			ENV_NORMAL
		};

		enum TextureTransformType
		{
			TT_TRANSLATE_U,
			TT_TRANSLATE_V,
			TT_SCALE_U,
			TT_SCALE_V,
			TT_ROTATE
		};

		enum TextureAddressingMode
		{
			TAM_WRAP,
			TAM_MIRROR,
			TAM_CLAMP,
			TAM_BORDER
		};

		struct UVWAddressingMode
		{
			TextureAddressingMode u, v, w;
		};

		enum TextureCubeFace
		{
			CUBE_FRONT = 0,
			CUBE_BACK = 1,
			CUBE_LEFT = 2,
			CUBE_RIGHT = 3,
			CUBE_UP = 4,
			CUBE_DOWN = 5
		};

		struct TextureEffect
		{
			TextureEffectType type;
			int subtype;
			Real arg1, arg2;
			WaveformType waveType;
			Real base;
			Real frequency;
			Real phase;
			Real amplitude;
			Controller<Real>* controller;
			const Frustum* frustum;
		};

		typedef std::multimap<TextureEffectType, TextureEffect> EffectMap;
		TextureUnitState(Pass* parent);
		TextureUnitState(Pass* parent, const TextureUnitState& oth);
		TextureUnitState& operator=(const TextureUnitState& oth);
		~TextureUnitState();
		TextureUnitState(Pass* parent, const String& texName, unsigned int texCoordSet = 0);
		void setTextureName(const String& name, TextureType ttype = TEX_TYPE_2D);

		enum BindingType
		{
			BT_FRAGMENT = 0,
			BT_VERTEX = 1
		};

		enum ContentType
		{
			CONTENT_NAMED = 0,
			CONTENT_SHADOW = 1
		};

		TextureType getTextureType(void) const;
		PixelFormat getDesiredFormat(void) const;
		void setNumMipmaps(int numMipmaps);
		int getNumMipmaps(void) const;
		void setTextureAddressingMode(TextureAddressingMode tam);
		void setTextureAddressingMode(TextureAddressingMode u, TextureAddressingMode v, TextureAddressingMode w);
		void setTextureAddressingMode(const UVWAddressingMode& uvw);
		void setTextureBorderColour(const ColourValue& colour);
		void setColourOperation(const LayerBlendOperation op);
		void setEnvironmentMap(bool enable, EnvMapType envMapType = ENV_CURVED);
		void setTextureFiltering(TextureFilterOptions filterType);
		void setTextureFiltering(FilterType ftype, FilterOptions opts);
		void setTextureFiltering(FilterOptions minFilter, FilterOptions magFilter, FilterOptions mipFilter);
		Pass* getParent(void) const;
		void setName(const String& name);
		const String& getName(void) const;
		void _notifyParent(Pass* parent);

	protected:
		unsigned int mCurrentFrame;
		Real mAnimDuration;
		bool mCubic;
		TextureType mTextureType;
		PixelFormat mDesiredFormat;
		int mTextureSrcMipmaps;
		unsigned int mTextureCoordSetIndex;
		UVWAddressingMode mAddressMode;
		ColourValue mBorderColour;
		LayerBlendModeEx mColourBlendMode;
		SceneBlendFactor mColourBlendFallbackSrc;
		SceneBlendFactor mColourBlendFallbackDest;
		LayerBlendModeEx mAlphaBlendMode;
		mutable bool mTextureLoadFailed;
		bool mIsAlpha;
		mutable bool mRecalcTexMatrix;
		Real mUMod, mVMod;
		Real mUScale, mVScale;
		Radian mRotate;
		mutable Matrix4 mTexModMatrix;
		FilterOptions mMinFilter;
		FilterOptions mMagFilter;
		FilterOptions mMipFilter;
		unsigned int mMaxAniso;
		float mMipmapBias;
		bool mIsDefaultAniso;
		bool mIsDefaultFiltering;
		BindingType mBindingType;
		ContentType mContentType;
		std::vector<String> mFrames;
		mutable std::vector<TexturePtr> mFramePtrs;
		String mName;
		String mTextureNameAlias;
		EffectMap mEffects;
		Pass* mParent;
		Controller<Real>* mAnimController;
	};

	class __declspec(dllimport) HardwareBufferLicensee
	{
	public:
		virtual ~HardwareBufferLicensee();
		virtual void licenseExpired(HardwareBuffer* buffer) = 0;
	};

	class __declspec(dllimport) TempBlendedBufferInfo : public HardwareBufferLicensee
	{
	private:
		HardwareVertexBufferSharedPtr srcPositionBuffer;
		HardwareVertexBufferSharedPtr srcNormalBuffer;
		HardwareVertexBufferSharedPtr destPositionBuffer;
		HardwareVertexBufferSharedPtr destNormalBuffer;
		bool posNormalShareBuffer;
		unsigned short posBindIndex;
		unsigned short normBindIndex;
		bool bindPositions;
		bool bindNormals;

	public:
		~TempBlendedBufferInfo(void);
		void licenseExpired(HardwareBuffer* buffer);
	};

	class __declspec(dllimport) HardwareBufferManager : public Singleton<HardwareBufferManager>
	{
		friend class HardwareVertexBufferSharedPtr;
		friend class HardwareIndexBufferSharedPtr;

	protected:
		typedef std::set<HardwareVertexBuffer*> VertexBufferList;
		typedef std::set<HardwareIndexBuffer*> IndexBufferList;
		VertexBufferList mVertexBuffers;
		IndexBufferList mIndexBuffers;
		typedef std::set<VertexDeclaration*> VertexDeclarationList;
		typedef std::set<VertexBufferBinding*> VertexBufferBindingList;
		VertexDeclarationList mVertexDeclarations;
		VertexBufferBindingList mVertexBufferBindings;
		virtual void destroyAllDeclarations(void);
		virtual void destroyAllBindings(void);
		virtual VertexDeclaration* createVertexDeclarationImpl(void);
		virtual void destroyVertexDeclarationImpl(VertexDeclaration* decl);
		virtual VertexBufferBinding* createVertexBufferBindingImpl(void);
		virtual void destroyVertexBufferBindingImpl(VertexBufferBinding* binding);

	public:
		enum BufferLicenseType
		{
			BLT_MANUAL_RELEASE,
			BLT_AUTOMATIC_RELEASE
		};

	protected:
		class VertexBufferLicense
		{
		public:
			HardwareVertexBuffer* originalBufferPtr;
			BufferLicenseType licenseType;
			size_t expiredDelay;
			HardwareVertexBufferSharedPtr buffer;
			HardwareBufferLicensee* licensee;
			VertexBufferLicense(HardwareVertexBuffer* orig, BufferLicenseType ltype, size_t delay,
			    HardwareVertexBufferSharedPtr buf, HardwareBufferLicensee* lic);
		};

		typedef std::multimap<HardwareVertexBuffer*, HardwareVertexBufferSharedPtr> FreeTemporaryVertexBufferMap;
		FreeTemporaryVertexBufferMap mFreeTempVertexBufferMap;
		typedef std::map<HardwareVertexBuffer*, VertexBufferLicense> TemporaryVertexBufferLicenseMap;
		TemporaryVertexBufferLicenseMap mTempVertexBufferLicenses;
		size_t mUnderUsedFrameCount;
		static const size_t UNDER_USED_FRAME_THRESHOLD;
		static const size_t EXPIRED_DELAY_FRAME_THRESHOLD;
		HardwareVertexBufferSharedPtr makeBufferCopy(
		    const HardwareVertexBufferSharedPtr& source, HardwareBuffer::Usage usage, bool useShadowBuffer);

	public:
		HardwareBufferManager();
		virtual ~HardwareBufferManager();
		virtual HardwareVertexBufferSharedPtr createVertexBuffer(
		    size_t vertexSize, size_t numVerts, HardwareBuffer::Usage usage, bool useShadowBuffer = false) = 0;
		virtual HardwareIndexBufferSharedPtr createIndexBuffer(HardwareIndexBuffer::IndexType itype, size_t numIndexes,
		    HardwareBuffer::Usage usage, bool useShadowBuffer = false) = 0;
		virtual VertexDeclaration* createVertexDeclaration(void);
		virtual void destroyVertexDeclaration(VertexDeclaration* decl);
		virtual VertexBufferBinding* createVertexBufferBinding(void);
		virtual void destroyVertexBufferBinding(VertexBufferBinding* binding);
		virtual void registerVertexBufferSourceAndCopy(
		    const HardwareVertexBufferSharedPtr& sourceBuffer, const HardwareVertexBufferSharedPtr& copy);
		virtual HardwareVertexBufferSharedPtr allocateVertexBufferCopy(
		    const HardwareVertexBufferSharedPtr& sourceBuffer, BufferLicenseType licenseType,
		    HardwareBufferLicensee* licensee, bool copyData = false);
		virtual void releaseVertexBufferCopy(const HardwareVertexBufferSharedPtr& bufferCopy);
		virtual void touchVertexBufferCopy(const HardwareVertexBufferSharedPtr& bufferCopy);
		virtual void _freeUnusedBufferCopies(void);
		virtual void _releaseBufferCopies(bool forceFreeUnused = false);
		virtual void _forceReleaseBufferCopies(const HardwareVertexBufferSharedPtr& sourceBuffer);
		virtual void _forceReleaseBufferCopies(HardwareVertexBuffer* sourceBuffer);
		void _notifyVertexBufferDestroyed(HardwareVertexBuffer* buf);
		void _notifyIndexBufferDestroyed(HardwareIndexBuffer* buf);
		static HardwareBufferManager& getSingleton(void);
		static HardwareBufferManager* getSingletonPtr(void);
	};

	typedef struct VertexBoneAssignment_s
	{
		unsigned int vertexIndex;
		unsigned short boneIndex;
		Real weight;
	} VertexBoneAssignment;
	struct MeshLodUsage;

	class __declspec(dllimport) Mesh : public Resource
	{
		friend class SubMesh;
		friend class MeshSerializerImpl;
		friend class MeshSerializerImpl_v1_2;
		friend class MeshSerializerImpl_v1_1;

	public:
		typedef std::vector<Real> LodDistanceList;
		typedef std::multimap<size_t, VertexBoneAssignment> VertexBoneAssignmentList;
		typedef MapIterator<VertexBoneAssignmentList> BoneAssignmentIterator;
		typedef std::vector<SubMesh*> SubMeshList;
		typedef std::vector<unsigned short> IndexMap;

	protected:
	public:
		typedef ::stdext::hash_map<String, ushort> SubMeshNameMap;

	protected:
		typedef std::vector<MeshLodUsage> MeshLodUsageList;
		typedef std::map<String, Animation*> AnimationList;

	public:
		Mesh(ResourceManager* creator, const String& name, ResourceHandle handle, const String& group,
		    bool isManual = false, ManualResourceLoader* loader = 0);
		~Mesh();
		SubMesh* getSubMesh(unsigned short index) const;
		SubMesh* getSubMesh(const String& name) const;
		typedef VectorIterator<SubMeshList> SubMeshIterator;
		const AxisAlignedBox& getBounds(void) const;
		virtual VertexAnimationType getSharedVertexDataAnimationType(void) const;
		virtual Animation* createAnimation(const String& name, Real length);
		virtual Animation* getAnimation(const String& name) const;
		virtual Animation* _getAnimationImpl(const String& name) const;
		virtual bool hasAnimation(const String& name);
		virtual void removeAnimation(const String& name);
		virtual unsigned short getNumAnimations(void) const;
		virtual Animation* getAnimation(unsigned short index) const;
		virtual void removeAllAnimations(void);
		typedef VectorIterator<PoseList> PoseIterator;
		typedef ConstVectorIterator<PoseList> ConstPoseIterator;
	};

	class __declspec(dllimport) MeshPtr : public SharedPtr<Mesh>
	{
	public:
		MeshPtr() : SharedPtr<Mesh>() {}

		explicit MeshPtr(Mesh* rep) : SharedPtr<Mesh>(rep) {}

		MeshPtr(const MeshPtr& r) : SharedPtr<Mesh>(r) {}

		MeshPtr(const ResourcePtr& r);
		MeshPtr& operator=(const ResourcePtr& r);

	protected:
		void destroy(void);
	};

	struct MeshLodUsage
	{
		Real fromDepthSquared;
		String manualName;
		mutable MeshPtr manualMesh;
		mutable EdgeData* edgeData;
	};

	class __declspec(dllimport) Entity : public MovableObject, public Resource::Listener
	{
		friend class EntityFactory;
		friend class SubEntity;

	public:
		typedef std::set<Entity*> EntitySet;

	protected:
		Entity();
		Entity(const String& name, MeshPtr& mesh);
		MeshPtr mMesh;
		typedef std::vector<SubEntity*> SubEntityList;
		SubEntityList mSubEntityList;
		AnimationStateSet* mAnimationState;
		TempBlendedBufferInfo mTempSkelAnimInfo;
		VertexData* mSkelAnimVertexData;
		TempBlendedBufferInfo mTempVertexAnimInfo;
		VertexData* mSoftwareVertexAnimVertexData;
		VertexData* mHardwareVertexAnimVertexData;
		bool mVertexAnimationAppliedThisFrame;
		bool mPreparedForShadowVolumes;
		const VertexData* findBlendedVertexData(const VertexData* orig);
		SubEntity* findSubEntityForVertexData(const VertexData* orig);
		void extractTempBufferInfo(VertexData* sourceData, TempBlendedBufferInfo* info);
		VertexData* cloneVertexDataRemoveBlendInfo(const VertexData* source);
		void prepareTempBlendBuffers(void);
		void markBuffersUnusedForAnimation(void);
		void restoreBuffersForUnusedAnimation(bool hardwareAnimation);
		void bindMissingHardwarePoseBuffers(const VertexData* srcData, VertexData* destData);
		Matrix4* mBoneWorldMatrices;
		Matrix4* mBoneMatrices;
		unsigned short mNumBoneMatrices;
		unsigned long mFrameAnimationLastUpdated;
		void updateAnimation(void);
		unsigned long* mFrameBonesLastUpdated;
		EntitySet* mSharedSkeletonEntities;
		void cacheBoneMatrices(void);
		bool mDisplaySkeleton;
		bool mHardwareAnimation;
		ushort mHardwarePoseCount;
		bool mVertexProgramInUse;
		int mSoftwareAnimationRequests;
		int mSoftwareAnimationNormalsRequests;
		ushort mMeshLodIndex;
		Real mMeshLodFactorInv;
		ushort mMinMeshLodIndex;
		ushort mMaxMeshLodIndex;
		Real mMaterialLodFactorInv;
		ushort mMinMaterialLodIndex;
		ushort mMaxMaterialLodIndex;
		typedef std::vector<Entity*> LODEntityList;
		LODEntityList mLodEntityList;
		SkeletonInstance* mSkeletonInstance;
		bool mInitialised;
		Matrix4 mLastParentXform;
		void buildSubEntityList(MeshPtr& mesh, SubEntityList* sublist);
		void attachObjectImpl(MovableObject* pMovable, TagPoint* pAttachingPoint);
		void detachObjectImpl(MovableObject* pObject);
		void detachAllObjectsImpl(void);
		void reevaluateVertexProcessing(void);
		void applyVertexAnimation(bool hardwareAnimation, bool stencilShadows);
		void initHardwareAnimationElements(VertexData* vdata, ushort numberOfElements);
		bool tempVertexAnimBuffersBound(void) const;
		bool tempSkelAnimBuffersBound(bool requestNormals) const;

	public:
		typedef std::map<String, MovableObject*> ChildObjectList;

	protected:
		ChildObjectList mChildObjectList;
		mutable AxisAlignedBox mFullBoundingBox;
		bool mNormaliseNormals;
		ShadowRenderableList mShadowRenderables;

		class __declspec(dllimport) EntityShadowRenderable : public ShadowRenderable
		{
		protected:
			Entity* mParent;
			HardwareVertexBufferSharedPtr mPositionBuffer;
			HardwareVertexBufferSharedPtr mWBuffer;
			const VertexData* mCurrentVertexData;
			unsigned short mOriginalPosBufferBinding;
			SubEntity* mSubEntity;

		public:
			EntityShadowRenderable(Entity* parent, HardwareIndexBufferSharedPtr* indexBuffer,
			    const VertexData* vertexData, bool createSeparateLightCap, SubEntity* subent, bool isLightCap = false);
			~EntityShadowRenderable();
			void getWorldTransforms(Matrix4* xform) const;
			const Quaternion& getWorldOrientation(void) const;
			const Vector3& getWorldPosition(void) const;
			bool isVisible(void) const;
		};

	public:
		~Entity();
		const MeshPtr& getMesh(void) const;
		SubEntity* getSubEntity(unsigned int index) const;
		SubEntity* getSubEntity(const String& name) const;
		unsigned int getNumSubEntities(void) const;
		Entity* clone(const String& newName) const;
		void setMaterialName(const String& name);
		void _notifyCurrentCamera(Camera* cam);
		void setRenderQueueGroup(uint8 queueID);
		const AxisAlignedBox& getBoundingBox(void) const;
		AxisAlignedBox getChildObjectsBoundingBox(void) const;
		void _updateRenderQueue(RenderQueue* queue);
		const String& getMovableType(void) const;
		AnimationState* getAnimationState(const String& name) const;
		AnimationStateSet* getAllAnimationStates(void) const;
		void setDisplaySkeleton(bool display);
		bool getDisplaySkeleton(void) const;
		Entity* getManualLodLevel(size_t index) const;
		size_t getNumManualLodLevels(void) const;
		void setMeshLodBias(Real factor, ushort maxDetailIndex = 0, ushort minDetailIndex = 99);
		void setMaterialLodBias(Real factor, ushort maxDetailIndex = 0, ushort minDetailIndex = 99);
		void setPolygonModeOverrideable(bool PolygonModeOverrideable);
		TagPoint* attachObjectToBone(const String& boneName, MovableObject* pMovable,
		    const Quaternion& offsetOrientation = Quaternion::IDENTITY, const Vector3& offsetPosition = Vector3::ZERO);
		MovableObject* detachObjectFromBone(const String& movableName);
		void detachObjectFromBone(MovableObject* obj);
		void detachAllObjectsFromBone(void);
		typedef MapIterator<ChildObjectList> ChildObjectListIterator;
		ChildObjectListIterator getAttachedObjectIterator(void);
		Real getBoundingRadius(void) const;
		const AxisAlignedBox& getWorldBoundingBox(bool derive = false) const;
		const Sphere& getWorldBoundingSphere(bool derive = false) const;
		void setNormaliseNormals(bool normalise);
		bool getNormaliseNormals(void) const;
		EdgeData* getEdgeList(void);
		bool hasEdgeList(void);
		ShadowRenderableListIterator getShadowVolumeRenderableIterator(ShadowTechnique shadowTechnique,
		    const Light* light, HardwareIndexBufferSharedPtr* indexBuffer, bool extrudeVertices, Real extrusionDistance,
		    unsigned long flags = 0);
		const Matrix4* _getBoneMatrices(void) const;
		unsigned short _getNumBoneMatrices(void) const;
		bool hasSkeleton(void) const;
		SkeletonInstance* getSkeleton(void) const;
		bool isHardwareAnimationEnabled(void) const;
		void _notifyAttached(Node* parent, bool isTagPoint = false);
		int getSoftwareAnimationRequests(void) const;
		int getSoftwareAnimationNormalsRequests(void) const;
		void addSoftwareAnimationRequest(bool normalsAlso);
		void removeSoftwareAnimationRequest(bool normalsAlso);
		void shareSkeletonInstanceWith(Entity* entity);
		bool hasVertexAnimation(void) const;
		void stopSharingSkeletonInstance();
		inline bool sharesSkeletonInstance() const;
		inline const EntitySet* getSkeletonInstanceSharingSet() const;
		void refreshAvailableAnimationState(void);
		void _updateAnimation(void);
		bool _isAnimated(void) const;
		bool _isSkeletonAnimated(void) const;
		VertexData* _getSkelAnimVertexData(void) const;
		VertexData* _getSoftwareVertexAnimVertexData(void) const;
		VertexData* _getHardwareVertexAnimVertexData(void) const;
		TempBlendedBufferInfo* _getSkelAnimTempBufferInfo(void);
		TempBlendedBufferInfo* _getVertexAnimTempBufferInfo(void);
		uint32 getTypeFlags(void) const;
		VertexData* getVertexDataForBinding(void);

		enum VertexDataBindChoice
		{
			BIND_ORIGINAL,
			BIND_SOFTWARE_SKELETAL,
			BIND_SOFTWARE_MORPH,
			BIND_HARDWARE_MORPH
		};

		VertexDataBindChoice chooseVertexDataForBinding(bool hasVertexAnim) const;
		bool _getBuffersMarkedForAnimation(void) const;
		void _markBuffersUsedForAnimation(void);
		bool isInitialised(void) const;
		void _initialise(bool forceReinitialise = false);
		void _deinitialise(void);
		void backgroundLoadingComplete(Resource* res);
	};

	class __declspec(dllimport) EntityFactory : public MovableObjectFactory
	{
	protected:
		MovableObject* createInstanceImpl(const String& name, const NameValuePairList* params);

	public:
		EntityFactory();
		~EntityFactory();
		static String FACTORY_TYPE_NAME;
		const String& getType(void) const;
		void destroyInstance(MovableObject* obj);
	};

	class __declspec(dllimport) HardwarePixelBuffer : public HardwareBuffer
	{
	protected:
		size_t mWidth, mHeight, mDepth;
		size_t mRowPitch, mSlicePitch;
		PixelFormat mFormat;
		PixelBox mCurrentLock;
		virtual PixelBox lockImpl(const Image::Box lockBox, LockOptions options) = 0;
		virtual void* lockImpl(size_t offset, size_t length, LockOptions options);
		virtual void _clearSliceRTT(size_t zoffset);
		friend class RenderTexture;

	public:
		HardwarePixelBuffer(size_t mWidth, size_t mHeight, size_t mDepth, PixelFormat mFormat,
		    HardwareBuffer::Usage usage, bool useSystemMemory, bool useShadowBuffer);
		~HardwarePixelBuffer();
		using HardwareBuffer::lock;
		virtual const PixelBox& lock(const Image::Box& lockBox, LockOptions options);
		virtual void* lock(size_t offset, size_t length, LockOptions options);
		virtual void readData(size_t offset, size_t length, void* pDest);
		virtual void writeData(size_t offset, size_t length, const void* pSource, bool discardWholeBuffer = false);
		virtual void blit(const HardwarePixelBufferSharedPtr& src, const Image::Box& srcBox, const Image::Box& dstBox);
		void blit(const HardwarePixelBufferSharedPtr& src);
		virtual void blitFromMemory(const PixelBox& src, const Image::Box& dstBox) = 0;
		void blitFromMemory(const PixelBox& src);
		virtual void blitToMemory(const Image::Box& srcBox, const PixelBox& dst) = 0;
		void blitToMemory(const PixelBox& dst);
		virtual RenderTexture* getRenderTarget(size_t slice = 0);
		size_t getWidth() const;
		size_t getHeight() const;
		size_t getDepth() const;
		PixelFormat getFormat() const;
	};

	class __declspec(dllimport) HardwarePixelBufferSharedPtr : public SharedPtr<HardwarePixelBuffer>
	{
	public:
		HardwarePixelBufferSharedPtr();
		explicit HardwarePixelBufferSharedPtr(HardwarePixelBuffer* buf);
	};

	class Light
	{
	public:
		enum LightTypes
		{
			LT_POINT,
			LT_DIRECTIONAL,
			LT_SPOTLIGHT
		};
	};

	class __declspec(dllimport) MaterialManager : public ResourceManager, public Singleton<MaterialManager>
	{
	protected:
		typedef std::map<String, unsigned short> SchemeMap;

	public:
		static String DEFAULT_SCHEME_NAME;
		MaterialManager();
		virtual ~MaterialManager();
		virtual void setDefaultTextureFiltering(TextureFilterOptions fo);
		virtual void setDefaultTextureFiltering(FilterType ftype, FilterOptions opts);
		virtual void setDefaultTextureFiltering(
		    FilterOptions minFilter, FilterOptions magFilter, FilterOptions mipFilter);
		virtual FilterOptions getDefaultTextureFiltering(FilterType ftype) const;
		virtual MaterialPtr getDefaultSettings(void) const;
		virtual unsigned short _getSchemeIndex(const String& name);
		virtual const String& _getSchemeName(unsigned short index);
		virtual unsigned short _getActiveSchemeIndex(void) const;
		virtual const String& getActiveScheme(void) const;
		virtual void setActiveScheme(const String& schemeName);
		static MaterialManager& getSingleton(void);
		static MaterialManager* getSingletonPtr(void);
	};

	class __declspec(dllimport) MeshManager : public ResourceManager,
	                                          public Singleton<MeshManager>,
	                                          public ManualResourceLoader
	{
	public:
		MeshManager();
		~MeshManager();
		static MeshManager& getSingleton(void);
		static MeshManager* getSingletonPtr(void);

	protected:
		enum MeshBuildType
		{
			MBT_PLANE,
			MBT_CURVED_ILLUSION_PLANE,
			MBT_CURVED_PLANE
		};

		struct MeshBuildParams
		{
			MeshBuildType type;
			Plane plane;
			Real width;
			Real height;
			Real curvature;
			int xsegments;
			int ysegments;
			bool normals;
			int numTexCoordSets;
			Real xTile;
			Real yTile;
			Vector3 upVector;
			Quaternion orientation;
			HardwareBuffer::Usage vertexBufferUsage;
			HardwareBuffer::Usage indexBufferUsage;
			bool vertexShadowBuffer;
			bool indexShadowBuffer;
			int ySegmentsToKeep;
		};

		typedef std::map<Resource*, MeshBuildParams> MeshBuildParamsMap;
	};

	class __declspec(dllimport) AlignedMemory
	{
	public:
	};

	template<typename T, unsigned Alignment = 0>
	class AlignedAllocator
	{
		typedef int IsValidAlignment[Alignment <= 128 && ((Alignment & (Alignment - 1)) == 0) ? +1 : -1];

	public:
		typedef T value_type;
		typedef value_type* pointer;
		typedef const value_type* const_pointer;
		typedef value_type& reference;
		typedef const value_type& const_reference;
		typedef std::size_t size_type;
		typedef std::ptrdiff_t difference_type;

		template<typename U>
		struct rebind
		{
			typedef AlignedAllocator<U, Alignment> other;
		};

	public:
		AlignedAllocator();
		template<typename U, unsigned A>
		AlignedAllocator(const AlignedAllocator<U, A>&);
		static void destroy(const pointer ptr);
		bool operator==(const AlignedAllocator&) const;
		bool operator!=(const AlignedAllocator&) const;
	};
	struct VisibleObjectsBoundsInfo;

	class __declspec(dllimport) SceneNode : public Node
	{
	public:
		typedef ::stdext::hash_map<String, MovableObject*> ObjectMap;
		typedef MapIterator<ObjectMap> ObjectIterator;
		typedef ConstMapIterator<ObjectMap> ConstObjectIterator;

	protected:
		ObjectMap mObjectsByName;
		WireBoundingBox* mWireBoundingBox;
		bool mShowBoundingBox;
		SceneManager* mCreator;
		AxisAlignedBox mWorldAABB;
		void updateFromParentImpl(void) const;
		Node* createChildImpl(void);
		Node* createChildImpl(const String& name);
		void setParent(Node* parent);
		virtual void setInSceneGraph(bool inGraph);
		bool mYawFixed;
		Vector3 mYawFixedAxis;
		SceneNode* mAutoTrackTarget;
		Vector3 mAutoTrackOffset;
		Vector3 mAutoTrackLocalDirection;
		bool mIsInSceneGraph;

	public:
		SceneNode(SceneManager* creator);
		SceneNode(SceneManager* creator, const String& name);
		~SceneNode();
		virtual void attachObject(MovableObject* obj);
		virtual unsigned short numAttachedObjects(void) const;
		virtual MovableObject* getAttachedObject(unsigned short index);
		virtual MovableObject* getAttachedObject(const String& name);
		virtual MovableObject* detachObject(unsigned short index);
		virtual void detachObject(MovableObject* obj);
		virtual MovableObject* detachObject(const String& name);
		virtual void detachAllObjects(void);
		virtual bool isInSceneGraph(void) const;
		virtual void _notifyRootNode(void);
		virtual void _update(bool updateChildren, bool parentHasChanged);
		virtual void _updateBounds(void);
		virtual void _findVisibleObjects(Camera* cam, RenderQueue* queue, VisibleObjectsBoundsInfo* visibleBounds,
		    bool includeChildren = true, bool displayNodes = false, bool onlyShadowCasters = false);
		virtual const AxisAlignedBox& _getWorldAABB(void) const;
		virtual ObjectIterator getAttachedObjectIterator(void);
		virtual ConstObjectIterator getAttachedObjectIterator(void) const;
		virtual void removeAndDestroyChild(const String& name);
		virtual void removeAndDestroyChild(unsigned short index);
		virtual void removeAndDestroyAllChildren(void);
		virtual void showBoundingBox(bool bShow);
		virtual void _addBoundingBoxToQueue(RenderQueue* queue);
		virtual bool getShowBoundingBox() const;
		virtual SceneNode* createChildSceneNode(
		    const Vector3& translate = Vector3::ZERO, const Quaternion& rotate = Quaternion::IDENTITY);
		virtual SceneNode* createChildSceneNode(const String& name, const Vector3& translate = Vector3::ZERO,
		    const Quaternion& rotate = Quaternion::IDENTITY);
		virtual void findLights(LightList& destList, Real radius) const;
		virtual void setFixedYawAxis(bool useFixed, const Vector3& fixedAxis = Vector3::UNIT_Y);
		virtual void yaw(const Radian& angle, TransformSpace relativeTo = TS_LOCAL);
		virtual void setDirection(Real x, Real y, Real z, TransformSpace relativeTo = TS_LOCAL,
		    const Vector3& localDirectionVector = Vector3::NEGATIVE_UNIT_Z);
		virtual void setDirection(const Vector3& vec, TransformSpace relativeTo = TS_LOCAL,
		    const Vector3& localDirectionVector = Vector3::NEGATIVE_UNIT_Z);
		virtual void lookAt(const Vector3& targetPoint, TransformSpace relativeTo,
		    const Vector3& localDirectionVector = Vector3::NEGATIVE_UNIT_Z);
		virtual void setAutoTracking(bool enabled, SceneNode* target = 0,
		    const Vector3& localDirectionVector = Vector3::NEGATIVE_UNIT_Z, const Vector3& offset = Vector3::ZERO);
		virtual SceneNode* getAutoTrackTarget(void);
		virtual const Vector3& getAutoTrackOffset(void);
		virtual const Vector3& getAutoTrackLocalDirection(void);
		SceneNode* getParentSceneNode(void) const;
		virtual void setVisible(bool visible, bool cascade = true);
		virtual void flipVisibility(bool cascade = true);
	};

	class __declspec(dllimport) Pass
	{
	public:
		struct HashFunc
		{
			virtual uint32 operator()(const Pass* p) const = 0;
			virtual ~HashFunc();
		};

	protected:
		Technique* mParent;
		unsigned short mIndex;
		String mName;
		uint32 mHash;
		ColourValue mAmbient;
		ColourValue mDiffuse;
		ColourValue mSpecular;
		ColourValue mEmissive;
		Real mShininess;
		TrackVertexColourType mTracking;
		SceneBlendFactor mSourceBlendFactor;
		SceneBlendFactor mDestBlendFactor;
		bool mDepthCheck;
		bool mDepthWrite;
		CompareFunction mDepthFunc;
		float mDepthBiasConstant;
		float mDepthBiasSlopeScale;
		bool mColourWrite;
		CompareFunction mAlphaRejectFunc;
		unsigned char mAlphaRejectVal;
		CullingMode mCullMode;
		ManualCullingMode mManualCullMode;
		bool mLightingEnabled;
		unsigned short mMaxSimultaneousLights;
		unsigned short mStartLight;
		bool mIteratePerLight;
		unsigned short mLightsPerIteration;
		bool mRunOnlyForOneLightType;
		Light::LightTypes mOnlyLightType;
		ShadeOptions mShadeOptions;
		PolygonMode mPolygonMode;
		bool mFogOverride;
		FogMode mFogMode;
		ColourValue mFogColour;
		Real mFogStart;
		Real mFogEnd;
		Real mFogDensity;
		typedef std::vector<TextureUnitState*> TextureUnitStates;
		TextureUnitStates mTextureUnitStates;
		GpuProgramUsage* mVertexProgramUsage;
		GpuProgramUsage* mShadowCasterVertexProgramUsage;
		GpuProgramUsage* mShadowReceiverVertexProgramUsage;
		GpuProgramUsage* mFragmentProgramUsage;
		GpuProgramUsage* mShadowReceiverFragmentProgramUsage;
		bool mQueuedForDeletion;
		size_t mPassIterationCount;
		Real mPointSize;
		Real mPointMinSize;
		Real mPointMaxSize;
		bool mPointSpritesEnabled;
		bool mPointAttenuationEnabled;
		Real mPointAttenuationCoeffs[3];
		typedef std::vector<unsigned short> ContentTypeLookup;
		mutable ContentTypeLookup mShadowContentTypeLookup;
		mutable bool mContentTypeLookupBuilt;

	public:
		typedef std::set<Pass*> PassSet;

	protected:
		static PassSet msDirtyHashList;
		static PassSet msPassGraveyard;
		static HashFunc* msHashFunc;

	public:
		;
		;
		Pass(Technique* parent, unsigned short index);
		Pass(Technique* parent, unsigned short index, const Pass& oth);
		Pass& operator=(const Pass& oth);
		~Pass();
		void setName(const String& name);

		const String& getName(void) const { return mName; }

		void setAmbient(Real red, Real green, Real blue);
		void setAmbient(const ColourValue& ambient);
		void setDiffuse(Real red, Real green, Real blue, Real alpha);
		void setDiffuse(const ColourValue& diffuse);
		void setSpecular(Real red, Real green, Real blue, Real alpha);
		void setSpecular(const ColourValue& specular);
		void setShininess(Real val);
		TextureUnitState* createTextureUnitState(void);
		TextureUnitState* createTextureUnitState(const String& textureName, unsigned short texCoordSet = 0);
		typedef VectorIterator<TextureUnitStates> TextureUnitStateIterator;
		typedef ConstVectorIterator<TextureUnitStates> ConstTextureUnitStateIterator;
		void setSceneBlending(const SceneBlendType sbt);
		void setSceneBlending(const SceneBlendFactor sourceFactor, const SceneBlendFactor destFactor);
		void setDepthWriteEnabled(bool enabled);
		void setLightingEnabled(bool enabled);
		FogMode getFogMode(void) const;
		const ColourValue& getFogColour(void) const;
		Real getFogStart(void) const;
		Real getFogEnd(void) const;
		Real getFogDensity(void) const;
		void setDepthBias(float constantBias, float slopeScaleBias = 0.0f);
		void setAlphaRejectSettings(CompareFunction func, unsigned char value);
		Technique* getParent(void) const;
		void setTextureFiltering(TextureFilterOptions filterType);

		enum BuiltinHashFunction
		{
			MIN_TEXTURE_CHANGE,
			MIN_GPU_PROGRAM_CHANGE
		};
	};

	enum IlluminationStage
	{
		IS_AMBIENT,
		IS_PER_LIGHT,
		IS_DECAL
	};

	struct IlluminationPass
	{
		IlluminationStage stage;
		Pass* pass;
		bool destroyOnShutdown;
		Pass* originalPass;
	};

	typedef std::vector<IlluminationPass*> IlluminationPassList;

	class __declspec(dllimport) Technique
	{
	protected:
		enum IlluminationPassesState
		{
			IPS_COMPILE_DISABLED = -1,
			IPS_NOT_COMPILED = 0,
			IPS_COMPILED = 1
		};

		typedef std::vector<Pass*> Passes;
		Passes mPasses;
		IlluminationPassList mIlluminationPasses;
		Material* mParent;
		bool mIsSupported;
		IlluminationPassesState mIlluminationPassesCompilationPhase;
		unsigned short mLodIndex;
		unsigned short mSchemeIndex;
		String mName;

	public:
		Technique(Material* parent);
		Technique(Material* parent, const Technique& oth);
		~Technique();
		bool isSupported(void) const;
		Pass* createPass(void);
		Pass* getPass(unsigned short index);
		Pass* getPass(const String& name);
		typedef VectorIterator<Passes> PassIterator;
		typedef VectorIterator<IlluminationPassList> IlluminationPassIterator;
		Material* getParent(void) const;
		Technique& operator=(const Technique& rhs);
		void setAmbient(Real red, Real green, Real blue);
		void setAmbient(const ColourValue& ambient);
		void setDiffuse(Real red, Real green, Real blue, Real alpha);
		void setDiffuse(const ColourValue& diffuse);
		void setSpecular(Real red, Real green, Real blue, Real alpha);
		void setSpecular(const ColourValue& specular);
		void setShininess(Real val);
		void setDepthWriteEnabled(bool enabled);
		void setLightingEnabled(bool enabled);
		void setDepthBias(float constantBias, float slopeScaleBias);
		void setTextureFiltering(TextureFilterOptions filterType);
		void setSceneBlending(const SceneBlendType sbt);
		void setSceneBlending(const SceneBlendFactor sourceFactor, const SceneBlendFactor destFactor);
		unsigned short _getSchemeIndex(void) const;
		void setName(const String& name);

		const String& getName(void) const { return mName; }
	};

	class QueuedRenderableCollection
	{
	public:
		enum OrganisationMode
		{
			OM_PASS_GROUP = 1,
			OM_SORT_DESCENDING = 2,
			OM_SORT_ASCENDING = 6
		};
	};

	class __declspec(dllimport) TextureManager : public ResourceManager, public Singleton<TextureManager>
	{
	public:
		TextureManager(void);
		virtual ~TextureManager();
		virtual TexturePtr load(const String& name, const String& group, TextureType texType = TEX_TYPE_2D,
		    int numMipmaps = MIP_DEFAULT, Real gamma = 1.0f, bool isAlpha = false,
		    PixelFormat desiredFormat = PF_UNKNOWN);
		virtual TexturePtr loadImage(const String& name, const String& group, const Image& img,
		    TextureType texType = TEX_TYPE_2D, int iNumMipmaps = MIP_DEFAULT, Real gamma = 1.0f, bool isAlpha = false,
		    PixelFormat desiredFormat = PF_UNKNOWN);
		virtual TexturePtr loadRawData(const String& name, const String& group, DataStreamPtr& stream, ushort uWidth,
		    ushort uHeight, PixelFormat format, TextureType texType = TEX_TYPE_2D, int iNumMipmaps = MIP_DEFAULT,
		    Real gamma = 1.0f);
		virtual TexturePtr createManual(const String& name, const String& group, TextureType texType, uint width,
		    uint height, uint depth, int num_mips, PixelFormat format, int usage = TU_DEFAULT,
		    ManualResourceLoader* loader = 0);
		virtual void setPreferredIntegerBitDepth(ushort bits, bool reloadTextures = true);
		virtual ushort getPreferredIntegerBitDepth(void) const;
		virtual void setPreferredFloatBitDepth(ushort bits, bool reloadTextures = true);
		virtual ushort getPreferredFloatBitDepth(void) const;
		virtual void setPreferredBitDepths(ushort integerBits, ushort floatBits, bool reloadTextures = true);
		virtual bool isFormatSupported(TextureType ttype, PixelFormat format, int usage);
		virtual bool isEquivalentFormatSupported(TextureType ttype, PixelFormat format, int usage);
		virtual PixelFormat getNativeFormat(TextureType ttype, PixelFormat format, int usage) = 0;
		virtual bool isHardwareFilteringSupported(
		    TextureType ttype, PixelFormat format, int usage, bool preciseFormatOnly = false) = 0;
		virtual void setDefaultNumMipmaps(size_t num);
		virtual size_t getDefaultNumMipmaps();
		static TextureManager& getSingleton(void);
		static TextureManager* getSingletonPtr(void);

	protected:
	};

	class __declspec(dllimport) Timer
	{
	private:
		clock_t zeroClock;
		DWORD mStartTick;
		LONGLONG mLastTime;
		LARGE_INTEGER mStartTime;
		LARGE_INTEGER mFrequency;
		DWORD mProcMask;
		DWORD mSysMask;
		HANDLE mThread;
		DWORD mQueryCount;

	public:
		Timer();
		~Timer();
		void reset();
		unsigned long getMicroseconds();
	};

	class __declspec(dllimport) RenderTarget
	{
	public:
		enum StatFlags
		{
			SF_NONE = 0,
			SF_FPS = 1,
			SF_AVG_FPS = 2,
			SF_BEST_FPS = 4,
			SF_WORST_FPS = 8,
			SF_TRIANGLE_COUNT = 16,
			SF_ALL = 0xFFFF
		};

		struct FrameStats
		{
			float lastFPS;
			float avgFPS;
			float bestFPS;
			float worstFPS;
			unsigned long bestFrameTime;
			unsigned long worstFrameTime;
			size_t triangleCount;
			size_t batchCount;
		};

		RenderTarget();
		virtual ~RenderTarget();
		virtual const String& getName(void) const;
		virtual void getMetrics(unsigned int& width, unsigned int& height, unsigned int& colourDepth);
		virtual unsigned int getWidth(void) const;
		virtual unsigned int getHeight(void) const;
		virtual unsigned int getColourDepth(void) const;
		virtual void update(void);
		virtual Viewport* addViewport(
		    Camera* cam, int ZOrder = 0, float left = 0.0f, float top = 0.0f, float width = 1.0f, float height = 1.0f);
		virtual unsigned short getNumViewports(void) const;
		virtual Viewport* getViewport(unsigned short index);
		virtual void removeViewport(int ZOrder);
		virtual void removeAllViewports(void);
		virtual void getStatistics(float& lastFPS, float& avgFPS, float& bestFPS, float& worstFPS) const;
		virtual const FrameStats& getStatistics(void) const;
		virtual float getLastFPS() const;
		virtual float getAverageFPS() const;
		virtual float getBestFPS() const;
		virtual float getWorstFPS() const;
		virtual float getBestFrameTime() const;
		virtual float getWorstFrameTime() const;
		virtual void resetStatistics(void);
		virtual void getCustomAttribute(const String& name, void* pData);
		virtual void addListener(RenderTargetListener* listener);
		virtual void removeListener(RenderTargetListener* listener);
		virtual void removeAllListeners(void);
		virtual void setPriority(uchar priority);
		virtual uchar getPriority() const;
		virtual bool isActive() const;
		virtual void setActive(bool state);
		virtual void setAutoUpdated(bool autoupdate);
		virtual bool isAutoUpdated(void) const;
		virtual void writeContentsToFile(const String& filename) = 0;
		virtual String writeContentsToTimestampedFile(const String& filenamePrefix, const String& filenameSuffix);
		virtual bool requiresTextureFlipping() const = 0;
		virtual size_t getTriangleCount(void) const;
		virtual size_t getBatchCount(void) const;
		virtual void _notifyCameraRemoved(const Camera* cam);
		virtual bool isPrimary(void) const;

		class Impl
		{
		protected:
			~Impl();
			;
		};

		virtual Impl* _getImpl();

	protected:
		String mName;
		uchar mPriority;
		unsigned int mWidth;
		unsigned int mHeight;
		unsigned int mColourDepth;
		bool mIsDepthBuffered;
		FrameStats mStats;
		Timer* mTimer;
		unsigned long mLastSecond;
		unsigned long mLastTime;
		size_t mFrameCount;
		bool mActive;
		bool mAutoUpdate;
		typedef std::map<int, Viewport*, std::less<int> > ViewportList;
		ViewportList mViewportList;
		typedef std::vector<RenderTargetListener*> RenderTargetListenerList;
		RenderTargetListenerList mListeners;
		virtual void firePreUpdate(void);
		virtual void firePostUpdate(void);
		virtual void fireViewportPreUpdate(Viewport* vp);
		virtual void fireViewportPostUpdate(Viewport* vp);
		virtual void fireViewportAdded(Viewport* vp);
		virtual void fireViewportRemoved(Viewport* vp);
	};

	struct ViewPoint
	{
		Vector3 position;
		Quaternion orientation;
	};
	class DefaultIntersectionSceneQuery;
	class DefaultRaySceneQuery;
	class DefaultSphereSceneQuery;
	class DefaultAxisAlignedBoxSceneQuery;

	struct VisibleObjectsBoundsInfo
	{
		AxisAlignedBox aabb;
		Real minDistance;
		Real maxDistance;
		VisibleObjectsBoundsInfo();
		void reset();
		void merge(const AxisAlignedBox& boxBounds, const Sphere& sphereBounds, const Camera* cam);
	};

	class __declspec(dllimport) ShadowListener
	{
	public:
		ShadowListener();
		virtual ~ShadowListener();
		virtual void shadowTexturesUpdated(size_t numberOfShadowTextures) = 0;
		virtual void shadowTextureCasterPreViewProj(Light* light, Camera* camera) = 0;
		virtual void shadowTextureReceiverPreViewProj(Light* light, Frustum* frustum) = 0;
		virtual bool sortLightsAffectingFrustum(LightList& lightList);
	};

	class __declspec(dllimport) SceneManager
	{
	public:
		static uint32 WORLD_GEOMETRY_TYPE_MASK;
		static uint32 ENTITY_TYPE_MASK;
		static uint32 FX_TYPE_MASK;
		static uint32 STATICGEOMETRY_TYPE_MASK;
		static uint32 LIGHT_TYPE_MASK;
		static uint32 USER_TYPE_MASK_LIMIT;
		class materialLess;
		class lightLess;

		enum IlluminationRenderStage
		{
			IRS_NONE,
			IRS_RENDER_TO_TEXTURE,
			IRS_RENDER_RECEIVER_PASS
		};

		enum SpecialCaseRenderQueueMode
		{
			SCRQM_INCLUDE,
			SCRQM_EXCLUDE
		};
		class SkyDomeGenParameters;
		class SkyPlaneGenParameters;
		class SkyBoxGenParameters;

	protected:
		typedef std::map<String, Camera*> CameraList;
		typedef std::map<String, StaticGeometry*> StaticGeometryList;
		typedef std::map<String, InstancedGeometry*> InstancedGeometryList;
		typedef std::map<String, SceneNode*> SceneNodeList;
		typedef std::set<SceneNode*> AutoTrackingSceneNodes;
		typedef std::set<uint8> SpecialCaseRenderQueueList;

	protected:
		typedef std::map<const Camera*, VisibleObjectsBoundsInfo> CamVisibleObjectsMap;
		typedef std::map<const Camera*, const Light*> ShadowCamLightMapping;
		class LightInfo;
		typedef std::vector<LightInfo> LightInfoList;
		typedef std::map<String, MovableObject*> MovableObjectMap;
		class MovableObjectCollection;
		typedef std::map<String, MovableObjectCollection*> MovableObjectCollectionMap;
		virtual void initRenderQueue(void);

		enum BoxPlane
		{
			BP_FRONT = 0,
			BP_BACK = 1,
			BP_LEFT = 2,
			BP_RIGHT = 3,
			BP_UP = 4,
			BP_DOWN = 5
		};

		typedef std::map<String, Animation*> AnimationList;
		typedef std::vector<RenderQueueListener*> RenderQueueListenerList;
		typedef std::vector<ShadowListener*> ShadowListenerList;
		virtual void setViewport(Viewport* vp);
		virtual void renderVisibleObjectsDefaultSequence(void);
		virtual void renderVisibleObjectsCustomSequence(RenderQueueInvocationSequence* s);
		virtual void prepareRenderQueue(void);
		virtual void renderSingleObject(
		    const Renderable* rend, const Pass* pass, bool doLightIteration, const LightList* manualLightList = 0);
		typedef std::vector<Camera*> ShadowTextureCameraList;
		class lightsForShadowTextureLess;
		virtual void findLightsAffectingFrustum(const Camera* camera);
		virtual void initShadowVolumeMaterials(void);
		virtual void ensureShadowTexturesCreated();
		virtual void destroyShadowTextures(void);
		virtual void prepareShadowTextures(Camera* cam, Viewport* vp);
		virtual void renderShadowVolumesToStencil(const Light* light, const Camera* cam);
		virtual void setShadowVolumeStencilState(bool secondpass, bool zfail, bool twosided);
		typedef std::vector<ShadowCaster*> ShadowCasterList;
		class ShadowCasterSceneQueryListener;
		virtual const ShadowCasterList& findShadowCastersForLight(const Light* light, const Camera* camera);
		virtual void renderBasicQueueGroupObjects(
		    RenderQueueGroup* pGroup, QueuedRenderableCollection::OrganisationMode om);
		virtual void renderAdditiveStencilShadowedQueueGroupObjects(
		    RenderQueueGroup* group, QueuedRenderableCollection::OrganisationMode om);
		virtual void renderModulativeStencilShadowedQueueGroupObjects(
		    RenderQueueGroup* group, QueuedRenderableCollection::OrganisationMode om);
		virtual void renderTextureShadowCasterQueueGroupObjects(
		    RenderQueueGroup* group, QueuedRenderableCollection::OrganisationMode om);
		virtual void renderTextureShadowReceiverQueueGroupObjects(
		    RenderQueueGroup* group, QueuedRenderableCollection::OrganisationMode om);
		virtual void renderModulativeTextureShadowedQueueGroupObjects(
		    RenderQueueGroup* group, QueuedRenderableCollection::OrganisationMode om);
		virtual void renderAdditiveTextureShadowedQueueGroupObjects(
		    RenderQueueGroup* group, QueuedRenderableCollection::OrganisationMode om);
		virtual void renderObjects(const QueuedRenderableCollection& objs,
		    QueuedRenderableCollection::OrganisationMode om, bool doLightIteration,
		    const LightList* manualLightList = 0);
		virtual void renderTransparentShadowCasterObjects(const QueuedRenderableCollection& objs,
		    QueuedRenderableCollection::OrganisationMode om, bool doLightIteration,
		    const LightList* manualLightList = 0);
		virtual void updateRenderQueueSplitOptions(void);
		virtual void updateRenderQueueGroupSplitOptions(
		    RenderQueueGroup* group, bool suppressShadows, bool suppressRenderState);
		class SceneMgrQueuedRenderableVisitor;
		friend class SceneMgrQueuedRenderableVisitor;

	public:
		virtual ~SceneManager();
		virtual const String& getTypeName(void) const = 0;
		virtual Camera* createCamera(const String& name);
		virtual Camera* getCamera(const String& name) const;
		virtual bool hasCamera(const String& name) const;
		virtual void destroyCamera(Camera* cam);
		virtual void destroyCamera(const String& name);
		virtual void destroyAllCameras(void);
		virtual Light* createLight(const String& name);
		virtual Light* getLight(const String& name) const;
		virtual bool hasLight(const String& name) const;
		virtual void destroyLight(const String& name);
		virtual void destroyLight(Light* light);
		virtual void destroyAllLights(void);
		virtual void _notifyLightsDirty(void);
		virtual const LightList& _getLightsAffectingFrustum(void) const;
		virtual void _populateLightList(const Vector3& position, Real radius, LightList& destList);
		virtual SceneNode* createSceneNode(void);
		virtual SceneNode* createSceneNode(const String& name);
		virtual void destroySceneNode(const String& name);
		virtual SceneNode* getRootSceneNode(void) const;
		virtual SceneNode* getSceneNode(const String& name) const;
		virtual bool hasSceneNode(const String& name) const;
		virtual Entity* createEntity(const String& entityName, const String& meshName);

		enum PrefabType
		{
			PT_PLANE,
			PT_CUBE,
			PT_SPHERE
		};

		virtual Entity* createEntity(const String& entityName, PrefabType ptype);
		virtual Entity* getEntity(const String& name) const;
		virtual bool hasEntity(const String& name) const;
		virtual void destroyEntity(Entity* ent);
		virtual void destroyEntity(const String& name);
		virtual void destroyAllEntities(void);
		virtual ManualObject* createManualObject(const String& name);
		virtual ManualObject* getManualObject(const String& name) const;
		virtual bool hasManualObject(const String& name) const;
		virtual void destroyManualObject(ManualObject* obj);
		virtual void destroyManualObject(const String& name);
		virtual void destroyAllManualObjects(void);
		virtual BillboardChain* createBillboardChain(const String& name);
		virtual BillboardChain* getBillboardChain(const String& name) const;
		virtual bool hasBillboardChain(const String& name) const;
		virtual void destroyBillboardChain(BillboardChain* obj);
		virtual void destroyBillboardChain(const String& name);
		virtual void destroyAllBillboardChains(void);
		virtual RibbonTrail* createRibbonTrail(const String& name);
		virtual RibbonTrail* getRibbonTrail(const String& name) const;
		virtual bool hasRibbonTrail(const String& name) const;
		virtual void destroyRibbonTrail(RibbonTrail* obj);
		virtual void destroyRibbonTrail(const String& name);
		virtual void destroyAllRibbonTrails(void);
		virtual ParticleSystem* createParticleSystem(const String& name, const String& templateName);
		virtual ParticleSystem* createParticleSystem(const String& name, size_t quota = 500,
		    const String& resourceGroup = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		virtual ParticleSystem* getParticleSystem(const String& name) const;
		virtual bool hasParticleSystem(const String& name) const;
		virtual void destroyParticleSystem(ParticleSystem* obj);
		virtual void destroyParticleSystem(const String& name);
		virtual void destroyAllParticleSystems(void);
		virtual void clearScene(void);
		virtual void setWorldGeometry(const String& filename);
		virtual void setWorldGeometry(DataStreamPtr& stream, const String& typeName = StringUtil::BLANK);
		virtual size_t estimateWorldGeometry(const String& filename);
		virtual size_t estimateWorldGeometry(DataStreamPtr& stream, const String& typeName = StringUtil::BLANK);
		virtual ViewPoint getSuggestedViewpoint(bool random = false);
		virtual bool setOption(const String& strKey, const void* pValue);
		virtual bool getOption(const String& strKey, void* pDestValue);
		virtual bool hasOption(const String& strKey) const;
		virtual bool getOptionValues(const String& strKey, StringVector& refValueList);
		virtual bool getOptionKeys(StringVector& refKeys);
		virtual void _updateSceneGraph(Camera* cam);
		virtual void _findVisibleObjects(Camera* cam, VisibleObjectsBoundsInfo* visibleBounds, bool onlyShadowCasters);
		virtual void _applySceneAnimations(void);
		virtual void _renderVisibleObjects(void);
		virtual void _renderScene(Camera* camera, Viewport* vp, bool includeOverlays);
		virtual void _queueSkiesForRendering(Camera* cam);
		virtual void _setDestinationRenderSystem(RenderSystem* sys);
		virtual void setSkyPlane(bool enable, const Plane& plane, const String& materialName, Real scale = 1000,
		    Real tiling = 10, bool drawFirst = true, Real bow = 0, int xsegments = 1, int ysegments = 1,
		    const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		virtual bool isSkyPlaneEnabled(void) const;
		virtual SceneNode* getSkyPlaneNode(void) const;
		virtual const SkyPlaneGenParameters& getSkyPlaneGenParameters(void) const;
		virtual void setSkyBox(bool enable, const String& materialName, Real distance = 5000, bool drawFirst = true,
		    const Quaternion& orientation = Quaternion::IDENTITY,
		    const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		virtual bool isSkyBoxEnabled(void) const;
		virtual SceneNode* getSkyBoxNode(void) const;
		virtual const SkyBoxGenParameters& getSkyBoxGenParameters(void) const;
		virtual void setSkyDome(bool enable, const String& materialName, Real curvature = 10, Real tiling = 8,
		    Real distance = 4000, bool drawFirst = true, const Quaternion& orientation = Quaternion::IDENTITY,
		    int xsegments = 16, int ysegments = 16, int ysegments_keep = -1,
		    const String& groupName = ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		virtual bool isSkyDomeEnabled(void) const;
		virtual SceneNode* getSkyDomeNode(void) const;
		virtual const SkyDomeGenParameters& getSkyDomeGenParameters(void) const;
		virtual FogMode getFogMode(void) const;
		virtual const ColourValue& getFogColour(void) const;
		virtual Real getFogStart(void) const;
		virtual Real getFogEnd(void) const;
		virtual Real getFogDensity(void) const;
		virtual BillboardSet* createBillboardSet(const String& name, unsigned int poolSize = 20);
		virtual BillboardSet* getBillboardSet(const String& name) const;
		virtual bool hasBillboardSet(const String& name) const;
		virtual void destroyBillboardSet(BillboardSet* set);
		virtual void destroyBillboardSet(const String& name);
		virtual void destroyAllBillboardSets(void);
		virtual void setDisplaySceneNodes(bool display);
		virtual bool getDisplaySceneNodes(void) const;
		virtual Animation* createAnimation(const String& name, Real length);
		virtual Animation* getAnimation(const String& name) const;
		virtual bool hasAnimation(const String& name) const;
		virtual void destroyAnimation(const String& name);
		virtual void destroyAllAnimations(void);
		virtual AnimationState* createAnimationState(const String& animName);
		virtual AnimationState* getAnimationState(const String& animName) const;
		virtual bool hasAnimationState(const String& name) const;
		virtual void destroyAnimationState(const String& name);
		virtual void destroyAllAnimationStates(void);
		virtual void manualRender(RenderOperation* rend, Pass* pass, Viewport* vp, const Matrix4& worldMatrix,
		    const Matrix4& viewMatrix, const Matrix4& projMatrix, bool doBeginEndFrame = false);
		virtual RenderQueue* getRenderQueue(void);
		virtual void addRenderQueueListener(RenderQueueListener* newListener);
		virtual void removeRenderQueueListener(RenderQueueListener* delListener);
		virtual void addSpecialCaseRenderQueue(uint8 qid);
		virtual void removeSpecialCaseRenderQueue(uint8 qid);
		virtual void clearSpecialCaseRenderQueues(void);
		virtual void setSpecialCaseRenderQueueMode(SpecialCaseRenderQueueMode mode);
		virtual SpecialCaseRenderQueueMode getSpecialCaseRenderQueueMode(void);
		virtual bool isRenderQueueToBeProcessed(uint8 qid);
		virtual void setWorldGeometryRenderQueue(uint8 qid);
		virtual uint8 getWorldGeometryRenderQueue(void);
		virtual void showBoundingBoxes(bool bShow);
		virtual bool getShowBoundingBoxes() const;
		virtual void _notifyAutotrackingSceneNode(SceneNode* node, bool autoTrack);
		virtual AxisAlignedBoxSceneQuery* createAABBQuery(const AxisAlignedBox& box, unsigned long mask = 0xFFFFFFFF);
		virtual SphereSceneQuery* createSphereQuery(const Sphere& sphere, unsigned long mask = 0xFFFFFFFF);
		virtual PlaneBoundedVolumeListSceneQuery* createPlaneBoundedVolumeQuery(
		    const PlaneBoundedVolumeList& volumes, unsigned long mask = 0xFFFFFFFF);
		virtual RaySceneQuery* createRayQuery(const Ray& ray, unsigned long mask = 0xFFFFFFFF);
		virtual IntersectionSceneQuery* createIntersectionQuery(unsigned long mask = 0xFFFFFFFF);
		virtual void destroyQuery(SceneQuery* query);
		typedef MapIterator<CameraList> CameraIterator;
		typedef MapIterator<AnimationList> AnimationIterator;
		virtual void setShadowTechnique(ShadowTechnique technique);
		virtual ShadowTechnique getShadowTechnique(void) const;
		virtual void setShowDebugShadows(bool debug);
		virtual bool getShowDebugShadows(void) const;
		virtual void setShadowColour(const ColourValue& colour);
		typedef MapIterator<MovableObjectMap> MovableObjectIterator;
	};

	typedef std::vector<RenderSystem*> RenderSystemList;

	class __declspec(dllimport) Root : public Singleton<Root>
	{
		friend class RenderSystem;

	private:
	public:
		typedef std::vector<DynLib*> PluginLibList;
		typedef std::vector<Plugin*> PluginInstanceList;

	protected:
		typedef std::map<String, MovableObjectFactory*> MovableObjectFactoryMap;
		typedef std::map<String, RenderQueueInvocationSequence*> RenderQueueInvocationSequenceMap;

		enum FrameEventTimeType
		{
			FETT_ANY,
			FETT_STARTED,
			FETT_ENDED
		};

	public:
		Root(const String& pluginFileName = "plugins.cfg", const String& configFileName = "ogre.cfg",
		    const String& logFileName = "Ogre.log");
		~Root();
		bool _fireFrameStarted(FrameEvent& evt);
		bool _fireFrameEnded(FrameEvent& evt);
		bool _fireFrameStarted();
		bool _fireFrameEnded();
		static Root& getSingleton(void);
		static Root* getSingletonPtr(void);
		typedef ConstMapIterator<MovableObjectFactoryMap> MovableObjectFactoryIterator;
	};

	class __declspec(dllimport) SubEntity : public Renderable
	{
		friend class Entity;
		friend class SceneManager;

	protected:
		SubEntity(Entity* parent, SubMesh* subMeshBasis);
		virtual ~SubEntity();
		Entity* mParentEntity;
		String mMaterialName;
		MaterialPtr mpMaterial;
		SubMesh* mSubMesh;
		bool mVisible;
		unsigned short mMaterialLodIndex;
		VertexData* mSkelAnimVertexData;
		TempBlendedBufferInfo mTempSkelAnimInfo;
		TempBlendedBufferInfo mTempVertexAnimInfo;
		VertexData* mSoftwareVertexAnimVertexData;
		VertexData* mHardwareVertexAnimVertexData;
		bool mVertexAnimationAppliedThisFrame;
		ushort mHardwarePoseCount;
		mutable Real mCachedCameraDist;
		mutable const Camera* mCachedCamera;

	public:
		const String& getMaterialName() const;
		void setMaterialName(const String& name);
		virtual void setVisible(bool visible);
		virtual bool isVisible(void) const;
		SubMesh* getSubMesh(void);
		Entity* getParent(void) const;
		const MaterialPtr& getMaterial(void) const;
		Technique* getTechnique(void) const;
		void getRenderOperation(RenderOperation& op);
		void getWorldTransforms(Matrix4* xform) const;
		const Quaternion& getWorldOrientation(void) const;
		const Vector3& getWorldPosition(void) const;
		bool getNormaliseNormals(void) const;
		unsigned short getNumWorldTransforms(void) const;
		Real getSquaredViewDepth(const Camera* cam) const;
		const LightList& getLights(void) const;
		bool getCastsShadows(void) const;
		void _updateCustomGpuParameter(
		    const GpuProgramParameters::AutoConstantEntry& constantEntry, GpuProgramParameters* params) const;
	};
}

namespace G3D
{
	std::string __cdecl format(const char* fmt...);
	std::string vformat(const char* fmt, va_list argPtr);
	;
	typedef bool (*AssertionHook)(const char* _expression, const std::string& message, const char* filename,
	    int lineNumber, bool& ignoreAlways, bool useGuiPrompt);
	void setAssertionHook(AssertionHook hook);
	AssertionHook assertionHook();
	void setFailureHook(AssertionHook hook);
	AssertionHook failureHook();

	namespace _internal
	{
		extern AssertionHook _debugHook;
		extern AssertionHook _failureHook;
		bool _handleDebugAssert_(const char* expression, const std::string& message, const char* filename,
		    int lineNumber, bool& ignoreAlways, bool useGuiPrompt);
		bool _handleErrorCheck_(const char* expression, const std::string& message, const char* filename,
		    int lineNumber, bool& ignoreAlways, bool useGuiPrompt);
		void _releaseInputGrab_();
		void _restoreInputGrab_();
	};

	__inline long int lrint(double flt);
	__inline long int lrintf(float flt);
	const double fuzzyEpsilon = 0.00001;
	typedef signed char int8;
	typedef unsigned char uint8;
	typedef short int16;
	typedef unsigned short uint16;
	typedef int int32;
	typedef unsigned int uint32;
	typedef __int64 int64;
	typedef unsigned __int64 uint64;
	typedef unsigned int uint;
	typedef float float32;
	typedef double float64;
	int iAbs(int iValue);
	int iCeil(double fValue);
	int iClamp(int val, int low, int hi);
	double clamp(double val, double low, double hi);
	float clamp(float val, float low, float hi);
	int iWrap(int val, int hi);
	int iFloor(double fValue);
	int iSign(int iValue);
	int iSign(double fValue);
	int iRandom(int low, int hi);
	double abs(double fValue);
	double aCos(double fValue);
	double aSin(double fValue);
	double aTan(double fValue);
	double aTan2(double fY, double fX);
	double sign(double fValue);
	double square(double fValue);
	bool isFinite(double x);
	bool isNaN(double x);
	int iMod3(int x);
	double unitRandom();
	double random(double low, double hi);
	double symmetricRandom();
	float uniformRandom(float low = 0.0f, float hi = 1.0f);
	float gaussRandom(float mean = 0.0f, float stdev = 1.0f);
	int iMin(int x, int y);
	int iMax(int x, int y);
	double square(double x);
	double sumSquares(double x, double y);
	double sumSquares(double x, double y, double z);
	double distance(double x, double y);
	double distance(double x, double y, double z);
	int highestBit(uint32 x);
	bool fuzzyEq(double a, double b);
	bool fuzzyNe(double a, double b);
	bool fuzzyGt(double a, double b);
	bool fuzzyGe(double a, double b);
	bool fuzzyLt(double a, double b);
	bool fuzzyLe(double a, double b);
	inline float SSErsq(float x);
	int ceilPow2(unsigned int in);
	bool isPow2(int num);
	bool isOdd(int num);
	bool isEven(int num);
	double toRadians(double deg);
	double toDegrees(double rad);

	inline int iMin(int x, int y)
	{
		return (x >= y) ? y : x;
	}

	inline int iMax(int x, int y)
	{
		return (x >= y) ? x : y;
	}
	class Vector2;
	class Vector3;
	class Vector4;

	class Vector3
	{
	private:
		Vector3 reflectAbout(const Vector3& normal) const;
		bool operator<(const Vector3&) const;
		bool operator>(const Vector3&) const;
		bool operator<=(const Vector3&) const;
		bool operator>=(const Vector3&) const;

	public:
		Vector3();
		Vector3(class BinaryInput& b);
		Vector3(float _x, float _y, float _z);
		Vector3(const class Vector2& v, float _z);
		Vector3(float coordinate[3]);
		Vector3(double coordinate[3]);
		Vector3(const Vector3& rkVector);
		Vector3(const class Vector3int16& v);
		Vector3(class TextInput& t);
		void serialize(class BinaryOutput& b) const;
		void deserialize(class BinaryInput& b);
		void serialize(class TextOutput& t) const;
		void deserialize(class TextInput& t);
		float x, y, z;
		const float& operator[](int i) const;
		float& operator[](int i);

		inline operator float*() { return (float*)this; }

		operator const float*() const { return (float*)this; }

		enum Axis
		{
			X_AXIS = 0,
			Y_AXIS = 1,
			Z_AXIS = 2,
			DETECT_AXIS = -1
		};

		Axis primaryAxis() const;
		Vector3& operator=(const Vector3& rkVector);
		bool operator==(const Vector3& rkVector) const;
		bool operator!=(const Vector3& rkVector) const;
		unsigned int hashCode() const;
		bool fuzzyEq(const Vector3& other) const;
		bool fuzzyNe(const Vector3& other) const;
		bool isFinite() const;
		bool isZero() const;
		bool isUnit() const;
		Vector3 operator+(const Vector3& v) const;
		Vector3 operator-(const Vector3& v) const;
		Vector3 operator*(float s) const;
		Vector3 operator/(float s) const;
		Vector3 operator*(const Vector3& v) const;
		Vector3 operator/(const Vector3& v) const;
		Vector3 operator-() const;
		Vector3& operator+=(const Vector3& v);
		Vector3& operator-=(const Vector3& v);
		Vector3& operator*=(float s);
		Vector3& operator/=(float s);
		Vector3& operator*=(const Vector3& v);
		Vector3& operator/=(const Vector3& v);
		float __declspec(deprecated) length() const;
		float magnitude() const;
		Vector3 direction() const;
		Vector3 fastDirection() const;
		Vector3 reflectionDirection(const Vector3& normal) const;
		inline Vector3 directionOrZero() const;
		Vector3 refractionDirection(const Vector3& normal, float iInside, float iOutside) const;
		inline Vector3 unit() const;
		inline Vector3 fastUnit() const;
		float __declspec(deprecated) squaredLength() const;
		float squaredMagnitude() const;
		inline float __declspec(deprecated) norm() const;
		float dot(const Vector3& rkVector) const;
		float __declspec(deprecated) unitize(float fTolerance = 1e-06);
		Vector3 cross(const Vector3& rkVector) const;
		Vector3 unitCross(const Vector3& rkVector) const;
		class Matrix3 cross() const;
		Vector3 min(const Vector3& v) const;
		Vector3 max(const Vector3& v) const;
		std::string toString() const;
		inline Vector3 clamp(const Vector3& low, const Vector3& high) const;
		inline Vector3 clamp(float low, float high) const;
		inline Vector3 lerp(const Vector3& v, float alpha) const;
		static void orthonormalize(Vector3 akVector[3]);
		static Vector3 random();
		static Vector3 cosRandom(const Vector3& normal);
		static Vector3 hemiRandom(const Vector3& normal);
		static void generateOrthonormalBasis(Vector3& rkU, Vector3& rkV, Vector3& rkW, bool bUnitLengthW = true);
		inline float sum() const;
		inline float average() const;

		inline static const Vector3& zero()
		{
			static Vector3 v(0, 0, 0);
			return v;
		}

		inline static const Vector3& one();
		inline static const Vector3& unitX();

		inline static const Vector3& unitY()
		{
			static Vector3 v(0, 1, 0);
			return v;
		}

		inline static const Vector3& unitZ();
		inline static const Vector3& inf();
		inline static const Vector3& nan();
		inline static const Vector3& minFinite();
		inline static const Vector3& maxFinite();
		static const Vector3 ZERO;
		static const Vector3 ZERO3;
		static const Vector3 UNIT_X;
		static const Vector3 UNIT_Y;
		static const Vector3 UNIT_Z;
		static const Vector3 INF3;
		static const Vector3 NAN3;
		Vector2 xx() const;
		Vector2 yx() const;
		Vector2 zx() const;
		Vector2 xy() const;
		Vector2 yy() const;
		Vector2 zy() const;
		Vector2 xz() const;
		Vector2 yz() const;
		Vector2 zz() const;
		Vector3 xxx() const;
		Vector3 yxx() const;
		Vector3 zxx() const;
		Vector3 xyx() const;
		Vector3 yyx() const;
		Vector3 zyx() const;
		Vector3 xzx() const;
		Vector3 yzx() const;
		Vector3 zzx() const;
		Vector3 xxy() const;
		Vector3 yxy() const;
		Vector3 zxy() const;
		Vector3 xyy() const;
		Vector3 yyy() const;
		Vector3 zyy() const;
		Vector3 xzy() const;
		Vector3 yzy() const;
		Vector3 zzy() const;
		Vector3 xxz() const;
		Vector3 yxz() const;
		Vector3 zxz() const;
		Vector3 xyz() const;
		Vector3 yyz() const;
		Vector3 zyz() const;
		Vector3 xzz() const;
		Vector3 yzz() const;
		Vector3 zzz() const;
		Vector4 xxxx() const;
		Vector4 yxxx() const;
		Vector4 zxxx() const;
		Vector4 xyxx() const;
		Vector4 yyxx() const;
		Vector4 zyxx() const;
		Vector4 xzxx() const;
		Vector4 yzxx() const;
		Vector4 zzxx() const;
		Vector4 xxyx() const;
		Vector4 yxyx() const;
		Vector4 zxyx() const;
		Vector4 xyyx() const;
		Vector4 yyyx() const;
		Vector4 zyyx() const;
		Vector4 xzyx() const;
		Vector4 yzyx() const;
		Vector4 zzyx() const;
		Vector4 xxzx() const;
		Vector4 yxzx() const;
		Vector4 zxzx() const;
		Vector4 xyzx() const;
		Vector4 yyzx() const;
		Vector4 zyzx() const;
		Vector4 xzzx() const;
		Vector4 yzzx() const;
		Vector4 zzzx() const;
		Vector4 xxxy() const;
		Vector4 yxxy() const;
		Vector4 zxxy() const;
		Vector4 xyxy() const;
		Vector4 yyxy() const;
		Vector4 zyxy() const;
		Vector4 xzxy() const;
		Vector4 yzxy() const;
		Vector4 zzxy() const;
		Vector4 xxyy() const;
		Vector4 yxyy() const;
		Vector4 zxyy() const;
		Vector4 xyyy() const;
		Vector4 yyyy() const;
		Vector4 zyyy() const;
		Vector4 xzyy() const;
		Vector4 yzyy() const;
		Vector4 zzyy() const;
		Vector4 xxzy() const;
		Vector4 yxzy() const;
		Vector4 zxzy() const;
		Vector4 xyzy() const;
		Vector4 yyzy() const;
		Vector4 zyzy() const;
		Vector4 xzzy() const;
		Vector4 yzzy() const;
		Vector4 zzzy() const;
		Vector4 xxxz() const;
		Vector4 yxxz() const;
		Vector4 zxxz() const;
		Vector4 xyxz() const;
		Vector4 yyxz() const;
		Vector4 zyxz() const;
		Vector4 xzxz() const;
		Vector4 yzxz() const;
		Vector4 zzxz() const;
		Vector4 xxyz() const;
		Vector4 yxyz() const;
		Vector4 zxyz() const;
		Vector4 xyyz() const;
		Vector4 yyyz() const;
		Vector4 zyyz() const;
		Vector4 xzyz() const;
		Vector4 yzyz() const;
		Vector4 zzyz() const;
		Vector4 xxzz() const;
		Vector4 yxzz() const;
		Vector4 zxzz() const;
		Vector4 xyzz() const;
		Vector4 yyzz() const;
		Vector4 zyzz() const;
		Vector4 xzzz() const;
		Vector4 yzzz() const;
		Vector4 zzzz() const;
		static Vector3 dummy;
	};

	inline G3D::Vector3 operator*(float s, const G3D::Vector3& v)
	{
		return v * s;
	}

	inline G3D::Vector3 operator*(double s, const G3D::Vector3& v)
	{
		return v * (float)s;
	}

	inline G3D::Vector3 operator*(int s, const G3D::Vector3& v)
	{
		return v * (float)s;
	}

	std::ostream& operator<<(std::ostream& os, const Vector3&);
	void serialize(const Vector3::Axis& a, class BinaryOutput& bo);
	void deserialize(Vector3::Axis& a, class BinaryInput& bo);

	inline Vector3::Vector3() : x(0.0f), y(0.0f), z(0.0f) {}

	inline Vector3::Vector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

	inline Vector3::Vector3(float V[3]) : x(V[0]), y(V[1]), z(V[2]) {}

	inline Vector3::Vector3(double V[3]) : x((float)V[0]), y((float)V[1]), z((float)V[2]) {}

	inline Vector3::Vector3(const Vector3& V) : x(V.x), y(V.y), z(V.z) {}

	inline const float& Vector3::operator[](int i) const
	{
		return ((float*)this)[i];
	}

	inline float& Vector3::operator[](int i)
	{
		return ((float*)this)[i];
	}

	inline Vector3& Vector3::operator=(const Vector3& rkVector)
	{
		x = rkVector.x;
		y = rkVector.y;
		z = rkVector.z;
		return *this;
	}

	inline bool Vector3::operator==(const Vector3& rkVector) const
	{
		return (x == rkVector.x && y == rkVector.y && z == rkVector.z);
	}

	inline bool Vector3::operator!=(const Vector3& rkVector) const
	{
		return (x != rkVector.x || y != rkVector.y || z != rkVector.z);
	}

	inline Vector3 Vector3::operator+(const Vector3& rkVector) const
	{
		return Vector3(x + rkVector.x, y + rkVector.y, z + rkVector.z);
	}

	inline Vector3 Vector3::operator-(const Vector3& rkVector) const
	{
		return Vector3(x - rkVector.x, y - rkVector.y, z - rkVector.z);
	}

	inline Vector3 Vector3::operator*(const Vector3& rkVector) const
	{
		return Vector3(x * rkVector.x, y * rkVector.y, z * rkVector.z);
	}

	inline Vector3 Vector3::operator*(float f) const
	{
		return Vector3(x * f, y * f, z * f);
	}

	inline Vector3 Vector3::operator/(const Vector3& rkVector) const
	{
		return Vector3(x / rkVector.x, y / rkVector.y, z / rkVector.z);
	}

	inline Vector3 Vector3::operator-() const
	{
		return Vector3(-x, -y, -z);
	}

	inline Vector3& Vector3::operator+=(const Vector3& rkVector)
	{
		x += rkVector.x;
		y += rkVector.y;
		z += rkVector.z;
		return *this;
	}

	inline Vector3& Vector3::operator-=(const Vector3& rkVector)
	{
		x -= rkVector.x;
		y -= rkVector.y;
		z -= rkVector.z;
		return *this;
	}

	inline Vector3& Vector3::operator*=(float fScalar)
	{
		x *= fScalar;
		y *= fScalar;
		z *= fScalar;
		return *this;
	}

	inline Vector3& Vector3::operator*=(const Vector3& rkVector)
	{
		x *= rkVector.x;
		y *= rkVector.y;
		z *= rkVector.z;
		return *this;
	}

	inline Vector3& Vector3::operator/=(const Vector3& rkVector)
	{
		x /= rkVector.x;
		y /= rkVector.y;
		z /= rkVector.z;
		return *this;
	}

	inline float Vector3::squaredMagnitude() const
	{
		return x * x + y * y + z * z;
	}

	inline float Vector3::squaredLength() const
	{
		return squaredMagnitude();
	}

	inline float Vector3::magnitude() const
	{
		return sqrtf(x * x + y * y + z * z);
	}

	inline float Vector3::length() const
	{
		return magnitude();
	}

	class Matrix3
	{
	private:
		float elt[3][3];
		bool operator<(const Matrix3&) const;
		bool operator>(const Matrix3&) const;
		bool operator<=(const Matrix3&) const;
		bool operator>=(const Matrix3&) const;

	public:
		inline Matrix3();
		Matrix3(class BinaryInput& b);
		Matrix3(const float aafEntry[3][3]);
		Matrix3(const Matrix3& rkMatrix);
		Matrix3(float fEntry00, float fEntry01, float fEntry02, float fEntry10, float fEntry11, float fEntry12,
		    float fEntry20, float fEntry21, float fEntry22);
		Matrix3(const class Quat& q);
		void serialize(class BinaryOutput& b) const;
		void deserialize(class BinaryInput& b);

		inline float* operator[](int iRow)
		{
			do
			{
			} while (0);
			do
			{
			} while (0);
			return (float*)&elt[iRow][0];
		}

		inline const float* operator[](int iRow) const
		{
			do
			{
			} while (0);
			do
			{
			} while (0);
			return (const float*)&elt[iRow][0];
		}

		inline operator float*() { return (float*)&elt[0][0]; }

		inline operator const float*() const { return (const float*)&elt[0][0]; }

		inline Matrix3& operator=(const Matrix3& rkMatrix)
		{
			memcpy(elt, rkMatrix.elt, 9 * sizeof(float));
			return *this;
		}

		bool operator==(const Matrix3& rkMatrix) const;
		bool operator!=(const Matrix3& rkMatrix) const;
		Matrix3 operator+(const Matrix3& rkMatrix) const;
		Matrix3 operator-(const Matrix3& rkMatrix) const;
		Matrix3 operator*(const Matrix3& rkMatrix) const;
		Matrix3 operator-() const;
		Matrix3& operator+=(const Matrix3& rkMatrix);
		Matrix3& operator-=(const Matrix3& rkMatrix);
		Matrix3& operator*=(const Matrix3& rkMatrix);

		inline Vector3 operator*(const Vector3& v) const
		{
			Vector3 kProd;
			for (int r = 0; r < 3; ++r)
			{
				kProd[r] = elt[r][0] * v[0] + elt[r][1] * v[1] + elt[r][2] * v[2];
			}
			return kProd;
		}

		friend Vector3 operator*(const Vector3& rkVector, const Matrix3& rkMatrix);
		Matrix3 operator*(float fScalar) const;
		friend Matrix3 operator*(double fScalar, const Matrix3& rkMatrix);
		friend Matrix3 operator*(float fScalar, const Matrix3& rkMatrix);
		friend Matrix3 operator*(int fScalar, const Matrix3& rkMatrix);

	private:
	public:
	private:
		static void _transpose(const Matrix3& A, Matrix3& out);

	public:
		inline static void transpose(const Matrix3& A, Matrix3& out)
		{
			if (&A == &out)
			{
				out = A.transpose();
			}
			else
			{
				_transpose(A, out);
			}
		}

		Matrix3 transpose() const;
		bool inverse(Matrix3& rkInverse, float fTolerance = 1e-06) const;
		Matrix3 inverse(float fTolerance = 1e-06) const;
		static const float EPSILON;
		static const Matrix3& zero();
		static const Matrix3& identity();
		static const Matrix3 ZERO;
		static const Matrix3 IDENTITY;

	protected:
		static const float ms_fSvdEpsilon;
		static const int ms_iSvdMaxIterations;
	};

	inline Vector3 operator*(const Vector3& rkPoint, const Matrix3& rkMatrix)
	{
		Vector3 kProd;
		for (int r = 0; r < 3; ++r)
		{
			kProd[r] =
			    rkPoint[0] * rkMatrix.elt[0][r] + rkPoint[1] * rkMatrix.elt[1][r] + rkPoint[2] * rkMatrix.elt[2][r];
		}
		return kProd;
	}

	typedef double GameTime;
	typedef double SimTime;
	typedef double RealTime;

	enum AMPM
	{
		AM,
		PM
	};

	enum
	{
		SECOND = 1,
		MINUTE = 60,
		HOUR = 60 * 60,
		DAY = 24 * 60 * 60,
		SUNRISE = 24 * 60 * 60 / 4,
		SUNSET = 24 * 60 * 60 * 3 / 4,
		MIDNIGHT = 0,
		METER = 1,
		KILOMETER = 1000
	};

	SimTime toSeconds(int hour, int minute, double seconds, AMPM ap);
	SimTime toSeconds(int hour, int minute, AMPM ap);
	class Vector2;
	class Vector2int16;
	class Vector3;
	class Vector3int16;
	class Vector4;
	class Vector4int16;
	class Color3;
	class Color3uint8;
	class Color4;
	class Color4uint8;

	enum BinaryFormat
	{
		FIRST_BINFMT = 1000,
		BOOL8_BINFMT,
		UINT8_BINFMT,
		INT8_BINFMT,
		UINT16_BINFMT,
		INT16_BINFMT,
		UINT32_BINFMT,
		INT32_BINFMT,
		UINT64_BINFMT,
		INT64_BINFMT,
		UINT128_BINFMT,
		INT128_BINFMT,
		FLOAT16_BINFMT,
		FLOAT32_BINFMT,
		FLOAT64_BINFMT,
		VECTOR2_BINFMT,
		VECTOR2INT16_BINFMT,
		VECTOR3_BINFMT,
		VECTOR3INT16_BINFMT,
		VECTOR4_BINFMT,
		VECTOR4INT16_BINFMT,
		COLOR3_BINFMT,
		COLOR3UINT8_BINFMT,
		COLOR3INT16_BINFMT,
		COLOR4_BINFMT,
		COLOR4UINT8_BINFMT,
		COLOR4INT16_BINFMT,
		STRING_BINFMT,
		STRINGEVEN_BINFMT,
		STRING8_BINFMT,
		STRING16_BINFMT,
		STRING32_BINFMT,
		CHUNK_BINFMT,
		CUSTOM_BINFMT,
		LAST_BINFMT
	};

	enum G3DEndian
	{
		G3D_BIG_ENDIAN = 0,
		G3D_LITTLE_ENDIAN = 1
	};

	std::string demoFindData(bool errorIfNotFound = true);
	std::string license();
	uint32 __declspec(deprecated) crc32(const void* bytes, size_t numBytes);

	class System
	{
	public:
		static void* alignedMalloc(size_t bytes, size_t alignment);
		typedef bool (*OutOfMemoryCallback)(size_t size, bool recoverable);
		static OutOfMemoryCallback outOfMemoryCallback;
		static void* realloc(void* block, size_t bytes);
		static void alignedFree(void* ptr);
		static void memcpy(void* dst, const void* src, size_t numBytes);
		static const std::string& build();
		static void describeSystem(class TextOutput& t);

	private:
	};

	const bool DONT_SHRINK_UNDERLYING_ARRAY = false;
	const int SORT_INCREASING = 1;
	const int SORT_DECREASING = -1;

	template<class T>
	class Array
	{
	private:
		T* data;
		int num;
		int numAllocated;

		inline bool inArray(const T* address) { return (address >= data) && (address < data + num); }

		void realloc(int oldNum)
		{
			T* oldData = data;
			data = (T*)System::alignedMalloc(sizeof(T) * numAllocated, 16);
			{
				const int N = iMin(oldNum, numAllocated);
				const T* end = data + N;
				T* oldPtr = oldData;
				for (T* ptr = data; ptr < end; ++ptr, ++oldPtr)
				{
					const T* constructed = new (ptr) T(*oldPtr);
					(void)constructed;
					do
					{
					} while (0);
				}
			}
			{
				const T* end = oldData + oldNum;
				for (T* ptr = oldData; ptr < end; ++ptr)
				{
					ptr->~T();
				}
			}
			System::alignedFree(oldData);
		}

	public:
		typedef T* Iterator;
		typedef const T* ConstIterator;

		Iterator begin() { return data; }

		ConstIterator begin() const { return data; }

		ConstIterator end() const { return data + num; }

		Iterator end() { return data + num; }

		Array();
		Array(int size);
		Array(const Array& other);
		~Array();

		void clear() { resize(0); }

		Array& operator=(const Array& other);
		Array& operator=(const std::vector<T>& other);

		inline int size() const { return num; }

		inline int length() const { return size(); }

		void resize(int n) { resize(n, true); }

		void resize(int n, bool shrinkIfNecessary)
		{
			int oldNum = num;
			num = n;
			for (int i = num; i < oldNum; ++i)
			{
				(data + i)->~T();
			}
			static const int minSize = iMax(10, 32 / sizeof(T));
			if (num > numAllocated)
			{
				if (numAllocated == 0)
				{
					numAllocated = n;
					do
					{
					} while (0);
					realloc(oldNum);
				}
				else
				{
					if (num < minSize)
					{
						numAllocated = minSize;
					}
					else
					{
						float growFactor = 3.0;
						size_t oldSizeBytes = numAllocated * sizeof(T);
						if (oldSizeBytes > 400000)
						{
							growFactor = 1.5;
						}
						else if (oldSizeBytes > 64000)
						{
							growFactor = 2.0;
						}
						numAllocated = (num - numAllocated) + (int)(numAllocated * growFactor);
						if (numAllocated < minSize)
						{
							numAllocated = minSize;
						}
					}
					realloc(oldNum);
				}
			}
			else if ((num <= numAllocated / 3) && shrinkIfNecessary && (num > minSize))
			{
				realloc(iMin(num, oldNum));
			}
			for (int i = oldNum; i < num; ++i)
			{
				new (data + i) T;
			}
		}

		inline void append(const T& value)
		{
			if (num < numAllocated)
			{
				new (data + num) T(value);
				++num;
			}
			else if (inArray(&value))
			{
				T tmp = value;
				append(tmp);
			}
			else
			{
				resize(num + 1, DONT_SHRINK_UNDERLYING_ARRAY);
				data[num - 1] = value;
			}
		}

		inline void append(const T& v1, const T& v2)
		{
			if (inArray(&v1) || inArray(&v2))
			{
				T t1 = v1;
				T t2 = v2;
				append(t1, t2);
			}
			else if (num + 1 < numAllocated)
			{
				new (data + num) T(v1);
				new (data + num + 1) T(v2);
				num += 2;
			}
			else
			{
				resize(num + 2, DONT_SHRINK_UNDERLYING_ARRAY);
				data[num - 2] = v1;
				data[num - 1] = v2;
			}
		}

		inline void append(const T& v1, const T& v2, const T& v3)
		{
			if (inArray(&v1) || inArray(&v2) || inArray(&v3))
			{
				T t1 = v1;
				T t2 = v2;
				T t3 = v3;
				append(t1, t2, t3);
			}
			else if (num + 2 < numAllocated)
			{
				new (data + num) T(v1);
				new (data + num + 1) T(v2);
				new (data + num + 2) T(v3);
				num += 3;
			}
			else
			{
				resize(num + 3, DONT_SHRINK_UNDERLYING_ARRAY);
				data[num - 3] = v1;
				data[num - 2] = v2;
				data[num - 1] = v3;
			}
		}

		inline void append(const T& v1, const T& v2, const T& v3, const T& v4)
		{
			if (inArray(&v1) || inArray(&v2) || inArray(&v3) || inArray(&v4))
			{
				T t1 = v1;
				T t2 = v2;
				T t3 = v3;
				T t4 = v4;
				append(t1, t2, t3, t4);
			}
			else if (num + 3 < numAllocated)
			{
				new (data + num) T(v1);
				new (data + num + 1) T(v2);
				new (data + num + 2) T(v3);
				new (data + num + 3) T(v4);
				num += 4;
			}
			else
			{
				resize(num + 4, DONT_SHRINK_UNDERLYING_ARRAY);
				data[num - 4] = v1;
				data[num - 3] = v2;
				data[num - 2] = v3;
				data[num - 1] = v4;
			}
		}

		bool contains(const T& e) const;

		void append(const Array<T>& array)
		{
			do
			{
			} while (0);
			int oldNum = num;
			int arrayLength = array.length();
			resize(num + arrayLength, false);
			for (int i = 0; i < arrayLength; i++)
			{
				data[oldNum + i] = array.data[i];
			}
		}

		inline T& next()
		{
			resize(num + 1, false);
			return last();
		}

		inline void push(const T& value) { append(value); }

		inline void push(const Array<T>& array) { append(array); }

		inline void push_back(const T& v) { push(v); }

		void swap(Array<T>& str)
		{
			Array<T> temp = str;
			str = *this;
			*this = temp;
		}

		inline T& operator[](int n);
		inline T& operator[](unsigned int n);
		inline const T& operator[](int n) const;
		inline const T& operator[](unsigned int n) const;

		inline const T& last() const
		{
			do
			{
			} while (0);
			do
			{
			} while (0);
			return data[num - 1];
		}

		inline T& last()
		{
			do
			{
			} while (0);
			do
			{
			} while (0);
			return data[num - 1];
		}

		Iterator find(const T& value);
		ConstIterator find(const T& value) const;
		void remove(Iterator element, int count = 1);
		void remove(int index, int count = 1);
	};

	class CoordinateFrame
	{
	public:
		Matrix3 rotation;
		Vector3 translation;
		static const float zLookDirection;

		inline bool operator==(const CoordinateFrame& other) const
		{
			return (translation == other.translation) && (rotation == other.rotation);
		}

		inline bool operator!=(const CoordinateFrame& other) const { return !(*this == other); }

		inline CoordinateFrame() : rotation(Matrix3::identity()), translation(Vector3::zero()) {}

		CoordinateFrame(const Vector3& _translation) : rotation(Matrix3::identity()), translation(_translation) {}

		CoordinateFrame(const Matrix3& rotation, const Vector3& translation)
		    : rotation(rotation),
		      translation(translation)
		{
		}

		CoordinateFrame(const Matrix3& rotation) : rotation(rotation), translation(Vector3::zero()) {}

		CoordinateFrame(class BinaryInput& b);
		void deserialize(class BinaryInput& b);
		void serialize(class BinaryOutput& b) const;

		CoordinateFrame(const CoordinateFrame& other) : rotation(other.rotation), translation(other.translation) {}

		inline CoordinateFrame inverse() const
		{
			CoordinateFrame out;
			out.rotation = rotation.transpose();
			out.translation = -out.rotation * translation;
			return out;
		}

		inline ~CoordinateFrame() {}

		inline Vector3 pointToObjectSpace(const Vector3& v) const
		{
			float p[3];
			p[0] = v[0] - translation[0];
			p[1] = v[1] - translation[1];
			p[2] = v[2] - translation[2];
			return Vector3(rotation[0][0] * p[0] + rotation[1][0] * p[1] + rotation[2][0] * p[2],
			    rotation[0][1] * p[0] + rotation[1][1] * p[1] + rotation[2][1] * p[2],
			    rotation[0][2] * p[0] + rotation[1][2] * p[1] + rotation[2][2] * p[2]);
		}
		class Matrix4 toMatrix4() const;

		inline Vector3 pointToWorldSpace(const Vector3& v) const
		{
			return Vector3(rotation[0][0] * v[0] + rotation[0][1] * v[1] + rotation[0][2] * v[2] + translation[0],
			    rotation[1][0] * v[0] + rotation[1][1] * v[1] + rotation[1][2] * v[2] + translation[1],
			    rotation[2][0] * v[0] + rotation[2][1] * v[1] + rotation[2][2] * v[2] + translation[2]);
		}
		class Ray toObjectSpace(const Ray& r) const;
		void pointToWorldSpace(const Array<Vector3>& v, Array<Vector3>& vout) const;
		class Box toWorldSpace(const class AABox& b) const;
		class Box toWorldSpace(const class Box& b) const;
		class Cylinder toWorldSpace(const class Cylinder& b) const;
		class Capsule toWorldSpace(const class Capsule& b) const;
		class Plane toWorldSpace(const class Plane& p) const;
		class Sphere toWorldSpace(const class Sphere& b) const;
		class Triangle toWorldSpace(const class Triangle& t) const;
		class Box toObjectSpace(const AABox& b) const;
		class Box toObjectSpace(const Box& b) const;
		class Plane toObjectSpace(const Plane& p) const;
		class Sphere toObjectSpace(const Sphere& b) const;

		CoordinateFrame operator*(const CoordinateFrame& other) const
		{
			return CoordinateFrame(rotation * other.rotation, pointToWorldSpace(other.translation));
		}

		CoordinateFrame operator+(const Vector3& v) const { return CoordinateFrame(rotation, translation + v); }

		CoordinateFrame operator-(const Vector3& v) const { return CoordinateFrame(rotation, translation - v); }

		void lookAt(const Vector3& target);
		void lookAt(const Vector3& target, Vector3 up);
		class Ray lookRay() const;
	};

	class Plane
	{
	private:
		Vector3 _normal;
		float _distance;
		Plane(const Vector3& n, float d);

	public:
		Plane();
		Plane(const Vector3& point0, const Vector3& point1, const Vector3& point2);
		Plane(Vector4 point0, Vector4 point1, Vector4 point2);
		Plane(const Vector3& __normal, const Vector3& point);
		Plane(class BinaryInput& b);
		void serialize(class BinaryOutput& b) const;
		void deserialize(class BinaryInput& b);
		virtual ~Plane();

		inline const Vector3& normal() const { return _normal; }
	};

	class GCamera
	{
	private:
		float fieldOfView;
		float imagePlaneDepth;
		float nearPlane;
		float farPlane;
		CoordinateFrame cframe;

	public:
		class Frustum
		{
		public:
			class Face
			{
			public:
				int vertexIndex[4];
				Plane plane;
			};

			Array<Vector4> vertexPos;
			Array<Face> faceArray;
		};

		GCamera();
		virtual ~GCamera();
		CoordinateFrame getCoordinateFrame() const;
		void getCoordinateFrame(CoordinateFrame& c) const;
		void setImagePlaneDepth(float depth, const class Rect2D& viewport);

		inline double getFieldOfView() const { return fieldOfView; }

		G3D::Vector3 project(const G3D::Vector3& point, const class Rect2D& viewport) const;
		float worldToScreenSpaceArea(float area, float z, const class Rect2D& viewport) const;
		void get3DViewportCorners(
		    const class Rect2D& viewport, Vector3& outUR, Vector3& outUL, Vector3& outLL, Vector3& outLR) const;
		float getImagePlaneDepth(const class Rect2D& viewport) const;
		Ray worldRay(float x, float y, const class Rect2D& viewport) const;

		inline float getNearPlaneZ() const { return -nearPlane; }

		inline float getFarPlaneZ() const { return -farPlane; }

		float getViewportWidth(const class Rect2D& viewport) const;
		float getViewportHeight(const class Rect2D& viewport) const;
		void setPosition(const Vector3& t);
		void lookAt(const Vector3& position, const Vector3& up = Vector3::unitY());
		void getClipPlanes(const Rect2D& viewport, Array<Plane>& outClip) const;
		void serialize(class BinaryOutput& bo) const;
		void deserialize(class BinaryInput& bi);
	};

	class AtomicInt32
	{
	private:
		volatile long _value;

	public:
		inline AtomicInt32() {}

		explicit inline AtomicInt32(const int32 x) { _value = x; }

		inline AtomicInt32(const AtomicInt32& x) { _value = x._value; }

		inline const AtomicInt32& operator=(const int32 x)
		{
			_value = x;
			return *this;
		}

		inline const void operator=(const AtomicInt32& x) { _value = x._value; }

		inline int32 add(const int32 x);

		inline void increment() { InterlockedIncrement(&_value); }

		inline uint32 decrement() { return InterlockedDecrement(&_value) != 0; }
	};

	class _WeakPtr
	{
	public:
		inline virtual ~_WeakPtr() {}

	protected:
		friend class ReferenceCountedObject;
		virtual void objectCollected() = 0;
	};

	class _WeakPtrLinkedList
	{
	public:
		_WeakPtr* weakPtr;
		_WeakPtrLinkedList* next;

		inline _WeakPtrLinkedList() : weakPtr(0), next(0) {}

		inline _WeakPtrLinkedList(_WeakPtr* p, _WeakPtrLinkedList* n) : weakPtr(p), next(n) {}
	};

	class ReferenceCountedObject
	{
	public:
		AtomicInt32 ReferenceCountedObject_refCount;
		_WeakPtrLinkedList* ReferenceCountedObject_weakPointer;

	protected:
		ReferenceCountedObject() : ReferenceCountedObject_refCount(0), ReferenceCountedObject_weakPointer(0)
		{
			do
			{
			} while (0);
		}

	public:
		void ReferenceCountedObject_zeroWeakPointers()
		{
			_WeakPtrLinkedList* node = ReferenceCountedObject_weakPointer;
			while (node != 0)
			{
				node->weakPtr->objectCollected();
				_WeakPtrLinkedList* tmp = node;
				node = node->next;
				delete tmp;
			}
		}

		virtual ~ReferenceCountedObject() {}

		ReferenceCountedObject(const ReferenceCountedObject& notUsed)
		    : ReferenceCountedObject_refCount(0),
		      ReferenceCountedObject_weakPointer(0)
		{
			(void)notUsed;
			do
			{
			} while (0);
		}

		ReferenceCountedObject& operator=(const ReferenceCountedObject& other);
	};

	template<class T>
	class ReferenceCountedPointer
	{
	private:
		T* m_pointer;

	public:
		typedef T element_type;

		inline T* pointer() const { return m_pointer; }

		inline T* getPointer() const { return m_pointer; }

	private:
		void zeroPointer()
		{
			if (m_pointer != 0)
			{
				do
				{
				} while (0);
				do
				{
				} while (0);
				if (m_pointer->ReferenceCountedObject_refCount.decrement() == 0)
				{
					m_pointer->ReferenceCountedObject_zeroWeakPointers();
					delete m_pointer;
				}
				m_pointer = 0;
			}
		}

		void setPointer(T* x)
		{
			if (x != m_pointer)
			{
				zeroPointer();
				if (x != 0)
				{
					do
					{
					} while (0);
					m_pointer = x;
					do
					{
					} while (0);
					m_pointer->ReferenceCountedObject_refCount.increment();
				}
			}
		}

	public:
		inline ReferenceCountedPointer() : m_pointer(0) {}

		template<class S>
		inline ReferenceCountedPointer(const ReferenceCountedPointer<S>& p) : m_pointer(0)
		{
			setPointer(p.getPointer());
		}
		template<class S>
		ReferenceCountedPointer<S> downcast();

		inline ReferenceCountedPointer(const ReferenceCountedPointer<T>& p) : m_pointer(0) { setPointer(p.m_pointer); }

		inline ReferenceCountedPointer(T* p) : m_pointer(0) { setPointer(p); }

		inline ~ReferenceCountedPointer() { zeroPointer(); }

		inline const ReferenceCountedPointer<T>& operator=(const ReferenceCountedPointer<T>& p)
		{
			setPointer(p.m_pointer);
			return *this;
		}

		inline ReferenceCountedPointer<T>& operator=(T* p)
		{
			setPointer(p);
			return *this;
		}

		inline bool operator==(const ReferenceCountedPointer<T>& y) const { return (m_pointer == y.m_pointer); }

		inline bool operator!=(const ReferenceCountedPointer<T>& y) const { return (m_pointer != y.m_pointer); }

		bool operator<(const ReferenceCountedPointer<T>& y) const { return (m_pointer < y.m_pointer); }

		bool operator>(const ReferenceCountedPointer<T>& y) const { return (m_pointer > y.m_pointer); }

		bool operator<=(const ReferenceCountedPointer<T>& y) const { return (m_pointer <= y.m_pointer); }

		bool operator>=(const ReferenceCountedPointer<T>& y) const { return (m_pointer >= y.m_pointer); }

		inline T& operator*() const
		{
			do
			{
			} while (0);
			return (*m_pointer);
		}

		inline T* operator->() const { return m_pointer; }

		inline bool isNull() const { return (m_pointer == 0); }

		inline bool notNull() const { return (m_pointer != 0); }
	};

	template<class T>
	class WeakReferenceCountedPointer : public _WeakPtr
	{
	private:
		T* pointer;

	public:
		ReferenceCountedPointer<T> createStrongPtr() const { return ReferenceCountedPointer<T>(pointer); }

	private:
		void setPointer(T* p)
		{
			zeroPointer();
			pointer = p;
			if (pointer != 0)
			{
				_WeakPtrLinkedList* head = new _WeakPtrLinkedList(this, pointer->ReferenceCountedObject_weakPointer);
				pointer->ReferenceCountedObject_weakPointer = head;
			}
			else
			{
			}
		}

		void zeroPointer()
		{
			ReferenceCountedPointer<T> strong = createStrongPtr();
			if (strong.notNull())
			{
				do
				{
				} while (0);
				_WeakPtrLinkedList** node = &pointer->ReferenceCountedObject_weakPointer;
				while ((*node)->weakPtr != this)
				{
					node = &((*node)->next);
					do
					{
					} while (0);
				}
				_WeakPtrLinkedList* temp = *node;
				*node = temp->next;
				delete temp;
			}
			pointer = 0;
		}

	public:
		WeakReferenceCountedPointer();
		template<class S>
		inline WeakReferenceCountedPointer(const WeakReferenceCountedPointer<S>& p);
		template<class S>
		inline WeakReferenceCountedPointer(const ReferenceCountedPointer<S>& p);
		WeakReferenceCountedPointer(const WeakReferenceCountedPointer<T>& weakPtr);
		WeakReferenceCountedPointer(const ReferenceCountedPointer<T>& strongPtr);
		~WeakReferenceCountedPointer();
		WeakReferenceCountedPointer<T>& operator=(const WeakReferenceCountedPointer<T>& other);
		WeakReferenceCountedPointer<T>& operator=(const ReferenceCountedPointer<T>& other);
		bool operator==(const WeakReferenceCountedPointer<T>& other) const;
		bool operator!=(const WeakReferenceCountedPointer<T>& other) const;
		bool operator<(const WeakReferenceCountedPointer<T>& y) const;
		bool operator>(const WeakReferenceCountedPointer<T>& y) const;
		bool operator<=(const WeakReferenceCountedPointer<T>& y) const;
		bool operator>=(const ReferenceCountedPointer<T>& y) const;

	protected:
		virtual void objectCollected()
		{
			do
			{
			} while (0);
			pointer = 0;
		}
	};

	class Color3
	{
	private:
		bool operator<(const Color3&) const;
		bool operator>(const Color3&) const;
		bool operator<=(const Color3&) const;
		bool operator>=(const Color3&) const;

	public:
		Color3();
		Color3(class BinaryInput& bi);
		Color3(float r, float g, float b);
		Color3(const class Vector3& v);
		Color3(const float value[3]);
		Color3(const Color3& other);
		Color3(const class Color3uint8& other);
		float r, g, b;
		void serialize(class BinaryOutput& bo) const;
		void deserialize(class BinaryInput& bi);
		const float& operator[](int i) const;
		float& operator[](int i);
		Color3& operator=(const Color3& rkVector);
		bool operator==(const Color3& rkVector) const;
		bool operator!=(const Color3& rkVector) const;
		Color3 operator+(const Color3& rkVector) const;
		Color3 operator-(const Color3& rkVector) const;
		Color3 operator*(float fScalar) const;
		Color3 operator*(const Color3& rkVector) const;
		Color3 operator/(float fScalar) const;
		Color3 operator-() const;
		Color3& operator+=(const Color3& rkVector);
		Color3& operator-=(const Color3& rkVector);
		Color3& operator*=(const Color3& rkVector);
		Color3& operator*=(float fScalar);
		Color3& operator/=(float fScalar);
		inline operator float*();
		operator const float*() const;
		float length() const;
		float squaredLength() const;
		static const Color3 RED;
		static const Color3 GREEN;
		static const Color3 BLUE;
		static const Color3 PURPLE;
		static const Color3 CYAN;
		static const Color3 YELLOW;
		static const Color3 BROWN;
		static const Color3 ORANGE;
		static const Color3 BLACK;
		static const Color3 GRAY;
		static const Color3 WHITE;
	};

	inline G3D::Color3 operator*(float s, const G3D::Color3& c)
	{
		return c * s;
	}

	class Texture : public ReferenceCountedObject
	{
	public:
		virtual ~Texture();
	};
	class RenderDevice;
	class GLight;
}

#define NF(T, p, off) (*reinterpret_cast<T*>(reinterpret_cast<char*>(p) + (off)))

template<class T>
inline T& nativeField(void* p, unsigned offset)
{
	return *reinterpret_cast<T*>(static_cast<char*>(p) + offset);
}

namespace Ogre
{
	class VisualEngine
	{
	public:
		SceneManager* sceneManager() { return *reinterpret_cast<SceneManager**>(reinterpret_cast<char*>(this) + 4); }
	};

	class RbxSubEntity : public SubEntity, public ShadowCaster
	{
	public:
		virtual ~RbxSubEntity();
		virtual void setFloat138(float);
		virtual float getFloat138() const;
		void setLodMesh(unsigned int, SubMesh*);
		SubMesh* getLodMesh(unsigned int);
		void setLod(unsigned int);

		void setMatrix(const Ogre::Matrix4& m)
		{
			*reinterpret_cast<Ogre::Matrix4*>(reinterpret_cast<char*>(this) + 0xf0) = m;
		}

		void set140(int v) { *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x140) = v; }
	};

	class RbxSceneNode : public SceneNode
	{
		typedef std::map<unsigned long, Matrix4*> TransformMap;
		mutable TransformMap transforms;

	public:
		RbxSceneNode(SceneManager*, const String&);
		virtual ~RbxSceneNode();
		virtual void setTransform(unsigned long, const Matrix4&);
		virtual const Matrix4& getTransform(unsigned long) const;
		virtual bool hasTransform(unsigned long) const;
		virtual void setSphere(unsigned long, const Sphere&);
		virtual const Sphere& getSphere(unsigned long) const;
	};

	class RbxEntity : public Entity
	{
		void* field274;
		bool field278, field279, field27a;
		AxisAlignedBox field27c;
		float field29c;
		int field2a0;
		std::vector<unsigned char> field2a4;

	public:
		RbxEntity();
		virtual ~RbxEntity();
		virtual void method67daf0(Camera*);
		virtual void setSubEntitiesVisible(bool);
		void setMesh(MeshPtr);
		void setContext18(void*);
		RbxSubEntity* addSubEntity(SubMesh*, unsigned int);
		void mergeBounds(AxisAlignedBox);

		void set279(bool v) { field279 = v; }

		void set29c(float v) { field29c = v; }

		void set2a0(int v) { field2a0 = v; }
	};
}

namespace RBX
{
	class TextureProxyBase : public G3D::ReferenceCountedObject
	{
	public:
		virtual ~TextureProxyBase();
	};

	typedef G3D::ReferenceCountedPointer<TextureProxyBase> TextureProxyBaseRef;

	namespace RenderBase
	{
		class MaterialBase : public G3D::ReferenceCountedObject
		{
		public:
			class Level
			{
			public:
				virtual bool isEmptyLevel() const;
				virtual ~Level();
				virtual TextureProxyBaseRef baseTexture() const;
				virtual G3D::ReferenceCountedPointer<G3D::Texture> baseTexture(Ogre::VisualEngine*) const;
				virtual void setBaseTexture(TextureProxyBaseRef);
				virtual G3D::ReferenceCountedPointer<G3D::Texture> matte(Ogre::VisualEngine*) const;
				virtual const G3D::Color3& color() const;
				virtual float specular() const;
				virtual float shiny() const;
				virtual float reflect() const;
				virtual float transparent() const;
			};

			virtual ~MaterialBase();
			virtual const Level& appendEmptyLevel();
			virtual const Level& appendLevel(G3D::Color3, float, float, float, float);
			virtual const Level& appendLevel(TextureProxyBaseRef, G3D::Color3, float, float, float, float);
			virtual int levelCount() const;
			virtual Level& getLevel(int);
			virtual const Level* detailLevel(float) const;
			virtual bool veryTransparent() const;
		};

		class Mesh : public G3D::ReferenceCountedObject
		{
		public:
			class Level : public G3D::ReferenceCountedObject
			{
			public:
				unsigned* indices;
				int indexCount;
				int field14;
				int primitive;
				bool special;
				int subIndex;
				Ogre::SubMesh* subMesh;
				void updateSpecialGeometry(Ogre::VisualEngine*, Ogre::AxisAlignedBox*);
				void updateGeometry(Ogre::VisualEngine*, Ogre::AxisAlignedBox*);
			};

			const G3D::ReferenceCountedPointer<Level> detailLevel(float) const;
			void updateShadowGeometry(Ogre::VisualEngine*);
			G3D::Vector3& position(unsigned int);
			G3D::Vector3& normal(unsigned int);
		};

		class Chunk : public G3D::ReferenceCountedObject
		{
		public:
			virtual ~Chunk();
			virtual bool cachesShadows() const;
			virtual void renderShadows(G3D::RenderDevice*, const G3D::GLight&, bool, float);
			virtual bool castsShadows() const;
			virtual bool cullable() const;
			virtual G3D::ReferenceCountedPointer<MaterialBase> getMaterial();
			virtual G3D::ReferenceCountedPointer<Mesh> getMesh();
			virtual const G3D::CoordinateFrame& cframe();
			virtual void setFloat14(float);
			virtual float getFloat14() const;
			Ogre::RbxEntity* entity;
			Ogre::RbxSubEntity* subEntity;
			int field14;
			float depthBias;
		};
	}

	namespace RenderNew
	{
		class TextureProxy : public TextureProxyBase
		{
		};

		class Material
		{
		public:
			class Level : public RenderBase::MaterialBase::Level
			{
			};
		};

		class RenderScene
		{
		public:
			void render(Ogre::VisualEngine*, const G3D::GCamera*);

			struct Flag
			{
				bool v;
			};

			void updateLights(Ogre::VisualEngine*, Flag);
		};
	}
}

typedef char CheckSceneNode[(sizeof(Ogre::RbxSceneNode) == 0x248) ? 1 : -1];
typedef char CheckEntity[(sizeof(Ogre::RbxEntity) == 0x2bc) ? 1 : -1];
extern bool nativeDebugRender;
unsigned nativeMaterialId; // material name counter; defined here so the link needs no alias
extern Ogre::MeshPtr nativeBaseMesh;
extern Ogre::Root* nativeRoot;
extern void nativeFlushGeometry(Ogre::VisualEngine*);
extern std::string nativeAssetPath();
using namespace Ogre;
using namespace G3D;
using RBX::RenderBase::Chunk;
typedef RBX::RenderBase::Mesh NativeMesh;
typedef RBX::RenderBase::MaterialBase NativeMaterial;
typedef RBX::RenderNew::Material::Level NativeLevel;

static __forceinline SubMesh* nativeSubMesh(NativeMesh::Level* level)
{
	if (!level->special && level->subIndex >= 0)
		return nativeBaseMesh->getSubMesh((unsigned short)level->subIndex);
	return 0;
}

static __forceinline ColourValue nativeColour(const Color3& a, const Color3& b, const Color3& c)
{
	return ColourValue(a.r, b.g, c.b);
}

static __forceinline void nativeReflectionPass(NativeLevel* level)
{
	TexturePtr texture = TextureManager::getSingleton().getByName("skysphmap");
	if (texture.isNull())
	{
		texture = TextureManager::getSingleton().create("skysphmap", "General");
		Image image;
		std::string filename = nativeAssetPath() + "Sky\\" + "skyspheremap.jpg";
		image.load(filename, "General");
		texture->loadImage(image);
	}
	Pass* pass = nativeField<MaterialPtr>(level, 0x2c)->getTechnique(0)->createPass();
	float reflect = level->reflect();
	pass->setDiffuse(reflect, reflect, reflect, reflect * 0.8f);
	pass->setAmbient(reflect, reflect, reflect);
	pass->setSceneBlending((SceneBlendFactor)0, (SceneBlendFactor)9);
	TextureUnitState* unit = pass->createTextureUnitState();
	unit->setTextureName(texture->getName(), (TextureType)2);
	unit->setEnvironmentMap(true, (TextureUnitState::EnvMapType)1);
}

static inline G3D::Vector3 nativeObjectPoint(const CoordinateFrame& c, const CoordinateFrame& o)
{
	float p[3];
	p[0] = o.translation.x - c.translation[0];
	p[1] = o.translation.y - c.translation[1];
	p[2] = o.translation.z - c.translation[2];
	return G3D::Vector3(c.rotation[0][0] * p[0] + c.rotation[1][0] * p[1] + c.rotation[2][0] * p[2],
	    c.rotation[0][1] * p[0] + c.rotation[1][1] * p[1] + c.rotation[2][1] * p[2],
	    c.rotation[0][2] * p[0] + c.rotation[1][2] * p[1] + c.rotation[2][2] * p[2]);
}

void RBX::RenderNew::RenderScene::render(VisualEngine* ctx, const GCamera* pose)
{
	Camera* camera = nativeField<Camera*>(ctx, 8);
	CoordinateFrame frame = pose->getCoordinateFrame();
	bool shadows = nativeField<bool>(this, 0x2f4);
	if (shadows)
	{
		nativeField<SceneManager*>(ctx, 4)->setShadowTechnique(SHADOWTYPE_STENCIL_MODULATIVE);
		nativeField<SceneManager*>(ctx, 4)->setShadowColour(ColourValue(
		    nativeField<float>(this, 0x328), nativeField<float>(this, 0x32c), nativeField<float>(this, 0x330)));
	}
	else
		nativeField<SceneManager*>(ctx, 4)->setShadowTechnique(SHADOWTYPE_NONE);
	Ogre::Quaternion orientation;
	orientation.FromRotationMatrix(*reinterpret_cast<const Ogre::Matrix3*>(&frame.rotation));
	camera->setOrientation(orientation);
	camera->setPosition(frame.translation.x, frame.translation.y, frame.translation.z);
	nativeField<Camera*>(ctx, 8)->setNearClipDistance(-pose->getNearPlaneZ());
	nativeField<Camera*>(ctx, 8)->setFarClipDistance(-pose->getFarPlaneZ());
	nativeField<Camera*>(ctx, 8)->setFOVy(Radian((float)pose->getFieldOfView()));
	Timer timer;
	timer.reset();
	if (!NF(RbxSceneNode*, this, 0x268))
	{
		NF(RbxSceneNode*, this, 0x268) = new RbxSceneNode(ctx->sceneManager(), "rbxroot");
		nativeField<SceneManager*>(ctx, 4)->getRootSceneNode()->addChild(NF(RbxSceneNode*, this, 0x268));
	}
	{
		Flag f;
		f.v = nativeField<bool>(this, 0x2f6);
		updateLights(ctx, f);
	}
	bool special = nativeField<bool>(ctx, 0x7f5);
	if (nativeField<MaterialPtr>(this, 0x270).isNull())
		nativeField<MaterialPtr>(this, 0x270) = MaterialManager::getSingleton().getByName("BaseWhite");
	if (nativeField<MeshPtr>(this, 0x27c).isNull())
		nativeField<MeshPtr>(this, 0x27c) =
		    MeshManager::getSingleton().createOrRetrieve("rbxdummymesh", "General").first;
	if (!nativeField<RbxEntity*>(this, 0x26c) && nativeField<int>(this, 0xc) != 0)
	{
		nativeField<RbxEntity*>(this, 0x26c) = new RbxEntity;
		NF(RbxSceneNode*, this, 0x268)->attachObject(nativeField<RbxEntity*>(this, 0x26c));
		nativeField<RbxEntity*>(this, 0x26c)->setMesh(nativeField<MeshPtr>(this, 0x27c));
	}
	for (int i = 0; i < nativeField<int>(this, 0xc); ++i)
	{
		Chunk* c = nativeField<Chunk**>(this, 8)[i];
		if (c)
			c->getMesh();
	}
	if (nativeDebugRender && nativeField<int>(this, 0xc) != 0 && special)
	{
		nativeFlushGeometry(ctx);
		nativeField<RbxEntity*>(this, 0x26c)->setMesh(nativeBaseMesh);
		if (nativeField<AxisAlignedBox>(nativeField<RbxEntity*>(this, 0x26c), 0x27c).isNull())
			nativeField<RbxEntity*>(this, 0x26c)->mergeBounds(nativeBaseMesh->getBounds());
	}
	CoordinateFrame cameraFrame;
	pose->getCoordinateFrame(cameraFrame);
	for (int i = 0; i < nativeField<int>(this, 0xc); ++i)
	{
		Chunk* chunk = nativeField<Chunk**>(this, 8)[i];
		if (!chunk)
			continue;
		bool hasMesh = chunk->getMesh().notNull();
		bool hasMaterial = chunk->getMaterial().notNull();
		if (!hasMesh || !hasMaterial)
			continue;
		bool rejected = chunk->getMaterial()->detailLevel(0.0f) == 0;
		if (rejected)
			continue;
		G3D::ReferenceCountedPointer<NativeMesh> mesh = chunk->getMesh();
		if (nativeField<bool>(this, 0x2f4) && nativeField<int>(mesh.pointer(), 0x80) == 0)
			mesh->updateShadowGeometry(ctx);
		int lod = 0;
		if (nativeField<int>(mesh.pointer(), 0x10) == 2)
		{
			float depth = -nativeObjectPoint(cameraFrame, chunk->cframe()).z;
			lod = depth < 80.0f ? 0 : 1;
		}
		G3D::ReferenceCountedPointer<NativeMesh::Level> geometry = mesh->detailLevel((float)lod);
		bool boundsChanged = false;
		if (nativeField<int>(mesh.pointer(), 0x84) == 4 && !nativeField<bool>(ctx, 0x806) && geometry->special)
		{
			G3D::ReferenceCountedPointer<NativeMesh::Level> base = mesh->detailLevel(0.0f);
			if (base->primitive == 5 && base->indexCount == 4)
			{
				unsigned* indices = base->indices;
				const G3D::Vector3& normal = mesh->normal(indices[0]);
				for (int j = 0; j < 4; ++j)
				{
					unsigned* idx = &base->indices[j];
					G3D::Vector3& p = mesh->position(*idx);
					p += normal * 0.06f;
				}
			}
		}
		if (!special)
		{
			if (geometry->special)
			{
				AxisAlignedBox box;
				geometry->updateGeometry(ctx, &box);
				float radius = box.getHalfSize().length();
				NF(RbxSceneNode*, this, 0x268)
				    ->setSphere((unsigned long)geometry->subMesh, Ogre::Sphere(box.getCenter(), radius));
				boundsChanged = true;
			}
		}
		else if (geometry->special)
		{
			AxisAlignedBox box;
			geometry->updateSpecialGeometry(ctx, &box);
			float radius = box.getHalfSize().length();
			NF(RbxSceneNode*, this, 0x268)
			    ->setSphere((unsigned long)nativeSubMesh(geometry.pointer()), Ogre::Sphere(box.getCenter(), radius));
			boundsChanged = true;
		}
		bool materialCreated = false;
		NativeLevel* material = dynamic_cast<NativeLevel*>(&chunk->getMaterial()->getLevel(0));
		{
			if (material && nativeField<MaterialPtr>(material, 0x2c).isNull())
			{
				char name[8];
				_snprintf(name, 8, "m%d", nativeMaterialId++);
				nativeField<MaterialPtr>(material, 0x2c) = MaterialManager::getSingleton().create(name, "General");
				for (int i = 0; i < chunk->getMaterial()->levelCount(); ++i)
				{
					NativeLevel* level = dynamic_cast<NativeLevel*>(&chunk->getMaterial()->getLevel(i));
					if (level)
					{
						level->baseTexture(ctx);
						Pass* pass = i == 0 ? nativeField<MaterialPtr>(material, 0x2c)->getTechnique(0)->getPass(0)
						                    : nativeField<MaterialPtr>(material, 0x2c)->getTechnique(0)->createPass();
						const Color3& color = level->color();
						pass->setDiffuse(color.r, color.g, color.b, 1.0f - level->transparent());
						pass->setAmbient(color.r, color.g, color.b);
						if (nativeField<int>(mesh.pointer(), 0x84) == 1 ||
						    nativeField<int>(mesh.pointer(), 0x84) == 2 || nativeField<int>(mesh.pointer(), 0x84) == 3)
						{
							pass->setSpecular(level->specular(), level->specular(), level->specular(), 1.0f);
							pass->setShininess(nativeField<int>(mesh.pointer(), 0x84) == 2 ? 40.0f : 18.0f);
						}
						else
						{
							pass->setSpecular(0.75f, 0.75f, 0.75f, 1.0f);
							pass->setShininess(10.0f);
						}
						pass->setDepthBias(chunk->depthBias * -16.0f, 0.0f);
						if (level->transparent() > 0.0f || nativeField<int>(mesh.pointer(), 0x84) == 4)
						{
							pass->setSceneBlending((SceneBlendFactor)7, (SceneBlendFactor)9);
							pass->setDepthWriteEnabled(false);
						}
						if (level->baseTexture().notNull())
						{
							TexturePtr texture = nativeField<TexturePtr>(
							    dynamic_cast<RBX::RenderNew::TextureProxy*>(level->baseTexture().pointer()), 0x54);
							if (!texture.isNull())
							{
								TextureUnitState* unit = pass->createTextureUnitState();
								unit->setColourOperation((LayerBlendOperation)2);
								unit->setTextureFiltering((FilterOptions)2, (FilterOptions)2, (FilterOptions)2);
								unit->setTextureAddressingMode((TextureUnitState::TextureAddressingMode)0,
								    (TextureUnitState::TextureAddressingMode)0,
								    (TextureUnitState::TextureAddressingMode)0);
								unit->setTextureBorderColour(
								    nativeColour(level->color(), level->color(), level->color()));
								unit->setTextureName(texture->getName(), (TextureType)2);
							}
							bool loaded = !texture.isNull() && texture->hasAlpha();
							if (level->transparent() <= 0.0f && loaded && geometry->primitive == 2)
							{
								pass->setSceneBlending((SceneBlendType)4);
								pass->setDepthWriteEnabled(true);
								pass->setAlphaRejectSettings((CompareFunction)6, 1);
							}
						}
					}
				}
				if (material->reflect() > 0.0f)
					nativeReflectionPass(material);
				materialCreated = true;
			}
		}
		if (!chunk->subEntity)
		{
			SubMesh* selected;
			RbxSubEntity* sub;
			if (special)
			{
				if (!nativeSubMesh(geometry.pointer()))
					goto fail;
				selected = nativeSubMesh(geometry.pointer());
				sub = nativeField<RbxEntity*>(this, 0x26c)->addSubEntity(selected, lod);
				nativeField<bool>(sub, 0x13c) = false;
			}
			else
			{
				if (!geometry->subMesh)
				{
				fail:
					throw std::exception("Please restart ROBLOX, if you changed your settings but have not restarted");
				}
				selected = geometry->subMesh;
				sub = nativeField<RbxEntity*>(this, 0x26c)->addSubEntity(selected, lod);
			}
			sub->setFloat138(chunk->getFloat14());
			sub->set140(nativeField<int>(mesh.pointer(), 0x80));
			if (nativeField<int>(mesh.pointer(), 0x80) == 0 && nativeField<int>(mesh.pointer(), 0x84) == 1)
				nativeField<bool>(sub, 0x13c) = false;
			if (nativeField<int>(mesh.pointer(), 0x84) == 4)
				nativeField<bool>(sub, 0x13c) = false;
			chunk->subEntity = sub;
			chunk->entity = nativeField<RbxEntity*>(this, 0x26c);
			{
				const G3D::Vector3& pos = chunk->cframe().translation;
				AxisAlignedBox bounds = nativeField<AxisAlignedBox>(nativeField<RbxEntity*>(this, 0x26c), 0x27c);
				if (std::fabs(pos.x) < 10000.0f && std::fabs(pos.y) < 10000.0f && std::fabs(pos.z) < 10000.0f)
				{
					if (selected != geometry->subMesh)
					{
						const Ogre::Sphere& sphere = NF(RbxSceneNode*, this, 0x268)->getSphere((unsigned long)selected);
						float radius = sphere.getRadius();
						const G3D::Vector3& position = chunk->cframe().translation;
						AxisAlignedBox merged =
						    nativeField<AxisAlignedBox>(nativeField<RbxEntity*>(this, 0x26c), 0x27c);
						const Ogre::Vector3& p = *reinterpret_cast<const Ogre::Vector3*>(&position);
						Ogre::Vector3 lo = sphere.getCenter() + p - radius;
						Ogre::Vector3 hi = Ogre::Vector3(p.x + sphere.getCenter().x, sphere.getCenter().y + p.y,
						                       sphere.getCenter().z + p.z) +
						                   radius;
						AxisAlignedBox box(lo, hi);
						merged.merge(box);
						nativeField<RbxEntity*>(this, 0x26c)->mergeBounds(merged);
					}
					else
					{
						SubMesh* sub = geometry->subMesh;
						AxisAlignedBox box(
						    Ogre::Vector3(pos.x + nativeField<float>(sub, 0xcc), pos.y + nativeField<float>(sub, 0xd0),
						        pos.z + nativeField<float>(sub, 0xd4)),
						    Ogre::Vector3(pos.x + nativeField<float>(sub, 0xd8), pos.y + nativeField<float>(sub, 0xdc),
						        pos.z + nativeField<float>(sub, 0xe0)));
						bounds.merge(box);
						nativeField<RbxEntity*>(this, 0x26c)->mergeBounds(bounds);
					}
				}
			}
		}
		else if (boundsChanged || !chunk->subEntity->getLodMesh(lod))
		{
			if (special)
			{
				if (nativeSubMesh(geometry.pointer()))
					chunk->subEntity->setLodMesh(lod, nativeSubMesh(geometry.pointer()));
			}
			else
			{
				SubMesh* lodMesh = geometry->subMesh;
				if (lodMesh)
					chunk->subEntity->setLodMesh(lod, lodMesh);
			}
		}
		chunk->subEntity->setLod(lod);
		chunk->subEntity->setFloat138(chunk->getFloat14());
		RbxSubEntity* sub = chunk->subEntity;
		if (material &&
		    (materialCreated || sub->getMaterial().getPointer() == nativeField<MaterialPtr>(this, 0x270).getPointer()))
		{
			Ogre::Material* mat = nativeField<MaterialPtr>(material, 0x2c).getPointer();
			if (mat)
				sub->setMaterialName(mat->getName());
		}
		const G3D::Matrix3& rot = chunk->cframe().rotation;
		Ogre::Quaternion q;
		q.FromRotationMatrix(*reinterpret_cast<const Ogre::Matrix3*>(&rot));
		const G3D::Vector3& p = chunk->cframe().translation;
		Ogre::Matrix4 transform;
		transform.makeTransform(Ogre::Vector3(p.x, p.y, p.z), Ogre::Vector3(1, 1, 1), q);
		chunk->subEntity->setMatrix(transform);
	}
	if (special && nativeDebugRender)
	{
		nativeFlushGeometry(ctx);
		if (nativeField<RbxEntity*>(this, 0x26c))
			nativeField<RbxEntity*>(this, 0x26c)->setMesh(nativeBaseMesh);
	}
	timer.getMicroseconds();
	timer.reset();
	if (nativeField<RbxEntity*>(this, 0x26c))
	{
		nativeField<RbxEntity*>(this, 0x26c)->setContext18(&nativeField<char>(ctx, 0x18));
		nativeField<RbxEntity*>(this, 0x26c)->set279(false);
		nativeField<RbxEntity*>(this, 0x26c)->setSubEntitiesVisible(true);
		if (nativeField<bool>(this, 0x2f4))
		{
			nativeField<RbxEntity*>(this, 0x26c)->set29c(15.0f);
			nativeField<RbxEntity*>(this, 0x26c)->set2a0(0x258);
		}
		else
		{
			nativeField<RbxEntity*>(this, 0x26c)->set29c(20.0f);
			nativeField<RbxEntity*>(this, 0x26c)->set2a0(0x28a);
		}
	}
	if (nativeRoot->_fireFrameStarted())
	{
		nativeField<RenderTarget*>(ctx, 0xc)->update();
		nativeRoot->_fireFrameEnded();
		timer.getMicroseconds();
	}
}
