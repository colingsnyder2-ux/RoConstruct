// =============================================================================
// Surfaces.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Surfaces.cpp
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

// 2008-06 v8datamodel/Surfaces.cpp (application range 005ec000..005f0000): Surfaces members plus the 24 per-face
// property descriptor statics they return. Inactive native unit against the read-only native v8datamodel/Surfaces.h.
// Layout (constructor 005ecbb0): six 8-byte Surface members, Top +0x0 (NORM_Y), Bottom +0x8 (NORM_Y_NEG),
// Left +0x10 (NORM_X_NEG), Right +0x18 (NORM_X), Front +0x20 (NORM_Z_NEG), Back +0x28 (NORM_Z), each built by
// Surface(PartInstance*, NormalId) 005f1270.
#undef _RELEASEASSERT
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surfaces.h"
#include "reflection/reflection.h"

namespace RBX
{
	// Per-face property descriptor templates. Names, template arguments (face NormalId, value type), the constructor
	// signature (name, category, Surface getter, Surface setter, Functionality) and the nested GetSetImpl come from the
	// decorated names in the target: ctor 005edd40 ??$?0...?$SurfacePropDescriptor@$00M@RBX@@QAE@PBD0P8Surface@1@BEMXZ
	// P821@AEXM@ZW4Functionality@PropertyDescriptor@Reflection@1@@Z, vtables 0083fe94..00840340, GetSetImpl
	// getValue/setValue 005ecd60..005ed0e0. Only the declarations the Surfaces lookups need are recovered here.
	// INFERRED: base classes Reflection::EnumPropertyDescriptor / TypedPropertyDescriptor<T>, by analogy with
	// Reflection::EnumPropDescriptor / PropDescriptor (same GetSetImpl nesting and constructor shape).
	// The descriptor GetSetImpl bodies add the face offset to the Surfaces* from getSurfaces 00598de0 with no
	// switch (Top +0x00 Bottom +0x08 Left +0x10 Right +0x18 Front +0x20 Back +0x28), so the lookup is inline in
	// this unit; the out-of-line copy at 005ecc00 stays what other units call.
	inline Surface& Surfaces::operator[](NormalId face)
	{
		switch (face)
		{
		case NORM_Y: return Top;
		case NORM_Y_NEG: return Bottom;
		case NORM_X_NEG: return Left;
		case NORM_X: return Right;
		case NORM_Z_NEG: return Front;
		default: return Back;
		}
	}

	// INFERRED: nested GetSetImpl modelled on Reflection::PropDescriptor::GetSetImpl; the object is the PartInstance
	// (DescribedBase +0x14, null-checked cast) and the member pointers (+4 getter, +8 setter) are Surface members.
	template<NormalId face, typename Enum>
	class SurfaceEnumPropDescriptor : public Reflection::EnumPropertyDescriptor
	{
	private:
		template<typename GetFunction, typename SetFunction>
		class GetSetImpl : public Reflection::TypedPropertyDescriptor<Enum>::GetSet
		{
		private:
			GetFunction get;
			SetFunction set;
		public:
			GetSetImpl(GetFunction get, SetFunction set) : get(get), set(set) {}
			virtual bool isReadOnly() const { return false; }
			virtual bool isWriteOnly() const { return false; }
			virtual Enum getValue(const Reflection::DescribedBase* object) const
			{
				PartInstance* o = (PartInstance*)object;
				return (o->getSurfaces()[face].*get)();
			}
			virtual void setValue(Reflection::DescribedBase* object, const Enum& value) const
			{
				PartInstance* o = (PartInstance*)object;
				(o->getSurfaces()[face].*set)(value);
			}
		};
		std::auto_ptr<typename Reflection::TypedPropertyDescriptor<Enum>::GetSet> getset;
	public:
		template<typename GetFunction, typename SetFunction>
		SurfaceEnumPropDescriptor(char const* name, char const* category, GetFunction get, SetFunction set,
			Reflection::PropertyDescriptor::Functionality flags)
			: Reflection::EnumPropertyDescriptor(PartInstance::classDescriptor(), Reflection::EnumDesc<Enum>::singleton(), name, category, flags),
			  getset(new GetSetImpl<GetFunction, SetFunction>(get, set))
		{
		}
		virtual bool isReadOnly() const;
		virtual int getEnumValue(const Reflection::DescribedBase*) const;
		virtual bool setEnumValue(Reflection::DescribedBase*, int) const;
		// Remaining overrides (vtables 0083fe94 / 0083fee4): bodies not recovered in this unit.
		virtual bool equalValues(const Reflection::DescribedBase*, const Reflection::DescribedBase*) const;
		virtual bool hasStringValue() const;
		virtual std::string getStringValue(const Reflection::DescribedBase*) const;
		virtual bool setStringValue(Reflection::DescribedBase*, const std::string&) const;
		virtual void writeValue(const Reflection::DescribedBase*, XmlElement*) const;
		virtual void readValue(Reflection::DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		virtual unsigned getIndexValue(const Reflection::DescribedBase*) const;
		virtual bool setIndexValue(Reflection::DescribedBase*, unsigned) const;
	};

	template<NormalId face, typename T>
	class SurfacePropDescriptor : public Reflection::TypedPropertyDescriptor<T>
	{
	private:
		template<typename GetFunction, typename SetFunction>
		class GetSetImpl : public Reflection::TypedPropertyDescriptor<T>::GetSet
		{
		private:
			GetFunction get;
			SetFunction set;
		public:
			GetSetImpl(GetFunction get, SetFunction set) : get(get), set(set) {}
			virtual bool isReadOnly() const { return false; }
			virtual bool isWriteOnly() const { return false; }
			virtual T getValue(const Reflection::DescribedBase* object) const
			{
				PartInstance* o = (PartInstance*)object;
				return (o->getSurfaces()[face].*get)();
			}
			virtual void setValue(Reflection::DescribedBase* object, const T& value) const
			{
				PartInstance* o = (PartInstance*)object;
				(o->getSurfaces()[face].*set)(value);
			}
		};
	public:
		template<typename GetFunction, typename SetFunction>
		SurfacePropDescriptor(char const* name, char const* category, GetFunction get, SetFunction set,
			Reflection::PropertyDescriptor::Functionality flags)
			: Reflection::TypedPropertyDescriptor<T>(PartInstance::classDescriptor(), name, category,
				std::auto_ptr<typename Reflection::TypedPropertyDescriptor<T>::GetSet>(new GetSetImpl<GetFunction, SetFunction>(get, set)), flags)
		{
		}
	};

	// Dynamic initializers 007f7180..007f75d0 (in this order); data 0097b128..0097b468.
	static SurfaceEnumPropDescriptor<NORM_Y, SurfaceType> desc_TopType("TopSurface", "Surface", &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y, Controller::InputType> desc_TopSurfaceInput("TopSurfaceInput", "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y, float> desc_TopParamA("TopParamA", "Surface Inputs", &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y, float> desc_TopParamB("TopParamB", "Surface Inputs", &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y_NEG, SurfaceType> desc_BottomType("BottomSurface", "Surface", &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y_NEG, Controller::InputType> desc_BottomSurfaceInput("BottomSurfaceInput", "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y_NEG, float> desc_BottomParamA("BottomParamA", "Surface Inputs", &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y_NEG, float> desc_BottomParamB("BottomParamB", "Surface Inputs", &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X_NEG, SurfaceType> desc_LeftType("LeftSurface", "Surface", &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X_NEG, Controller::InputType> desc_LeftSurfaceInput("LeftSurfaceInput", "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X_NEG, float> desc_LeftParamA("LeftParamA", "Surface Inputs", &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X_NEG, float> desc_LeftParamB("LeftParamB", "Surface Inputs", &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X, SurfaceType> desc_RightType("RightSurface", "Surface", &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X, Controller::InputType> desc_RightSurfaceInput("RightSurfaceInput", "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X, float> desc_RightParamA("RightParamA", "Surface Inputs", &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X, float> desc_RightParamB("RightParamB", "Surface Inputs", &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z_NEG, SurfaceType> desc_FrontType("FrontSurface", "Surface", &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z_NEG, Controller::InputType> desc_FrontSurfaceInput("FrontSurfaceInput", "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z_NEG, float> desc_FrontParamA("FrontParamA", "Surface Inputs", &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z_NEG, float> desc_FrontParamB("FrontParamB", "Surface Inputs", &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z, SurfaceType> desc_BackType("BackSurface", "Surface", &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z, Controller::InputType> desc_BackSurfaceInput("BackSurfaceInput", "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z, float> desc_BackParamA("BackParamA", "Surface Inputs", &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z, float> desc_BackParamB("BackParamB", "Surface Inputs", &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);

	// 005ec9f0 (target decorated name returns const bool: ?isSurfaceDescriptor@Surfaces@RBX@@SA?B_N...; the read-only
	// header declares plain bool). The if chain gives the target's mov al,1 / final sete al; an || chain and an if chain
	// ending in "return &descriptor == &desc_BackType" do not.
	bool Surfaces::isSurfaceDescriptor(const Reflection::PropertyDescriptor& descriptor)
	{
		if (&descriptor == &desc_TopType) return true;
		if (&descriptor == &desc_BottomType) return true;
		if (&descriptor == &desc_LeftType) return true;
		if (&descriptor == &desc_RightType) return true;
		if (&descriptor == &desc_FrontType) return true;
		if (&descriptor == &desc_BackType) return true;
		return false;
	}

	// 005eca30, 005eca90, 005ecaf0, 005ecb50: the four lookups compile byte-identical to the target with relocations
	// masked (jump table NORM_X..NORM_Z_NEG -> Right/Top/Back/Left/Bottom/Front; default shares the Top block). Their
	// return targets are the descriptors constructed by the initializers 007f7180..007f75d0 (e.g. 005eca90 returns
	// 0097b164 = desc_TopSurfaceInput for NORM_Y), which fixes which accessor each address is.
	// 005eca30
	const Reflection::PropertyDescriptor& Surfaces::getSurfaceType(NormalId face) const
	{
		switch (face)
		{
		case NORM_X:
			return desc_RightType;
		case NORM_Z:
			return desc_BackType;
		case NORM_X_NEG:
			return desc_LeftType;
		case NORM_Y_NEG:
			return desc_BottomType;
		case NORM_Z_NEG:
			return desc_FrontType;
		default:
		case NORM_Y:
			return desc_TopType;
		}
	}

	// 005eca90
	const Reflection::PropertyDescriptor& Surfaces::getSurfaceInput(NormalId face) const
	{
		switch (face)
		{
		case NORM_X:
			return desc_RightSurfaceInput;
		case NORM_Z:
			return desc_BackSurfaceInput;
		case NORM_X_NEG:
			return desc_LeftSurfaceInput;
		case NORM_Y_NEG:
			return desc_BottomSurfaceInput;
		case NORM_Z_NEG:
			return desc_FrontSurfaceInput;
		default:
		case NORM_Y:
			return desc_TopSurfaceInput;
		}
	}

	// 005ecaf0
	const Reflection::PropertyDescriptor& Surfaces::getParamA(NormalId face) const
	{
		switch (face)
		{
		case NORM_X:
			return desc_RightParamA;
		case NORM_Z:
			return desc_BackParamA;
		case NORM_X_NEG:
			return desc_LeftParamA;
		case NORM_Y_NEG:
			return desc_BottomParamA;
		case NORM_Z_NEG:
			return desc_FrontParamA;
		default:
		case NORM_Y:
			return desc_TopParamA;
		}
	}

	// 005ecb50
	const Reflection::PropertyDescriptor& Surfaces::getParamB(NormalId face) const
	{
		switch (face)
		{
		case NORM_X:
			return desc_RightParamB;
		case NORM_Z:
			return desc_BackParamB;
		case NORM_X_NEG:
			return desc_LeftParamB;
		case NORM_Y_NEG:
			return desc_BottomParamB;
		case NORM_Z_NEG:
			return desc_FrontParamB;
		default:
		case NORM_Y:
			return desc_TopParamB;
		}
	}

	// 005ecbb0
	Surfaces::Surfaces(PartInstance* partInstance)
		: Top(partInstance, NORM_Y), Bottom(partInstance, NORM_Y_NEG), Left(partInstance, NORM_X_NEG),
		  Right(partInstance, NORM_X), Front(partInstance, NORM_Z_NEG), Back(partInstance, NORM_Z)
	{
	}

	// 005ecc50: Bottom INLET (4), then Front / Back / Left / Right NO_SURFACE (Surface::getSurfaceType 005f1290)
	const bool Surfaces::isStandardPart() const
	{
		return Bottom.getSurfaceType() == INLET && Front.getSurfaceType() == NO_SURFACE
			&& Back.getSurfaceType() == NO_SURFACE && Left.getSurfaceType() == NO_SURFACE
			&& Right.getSurfaceType() == NO_SURFACE;
	}
}

// 2008-06 native (inactive): Type::singleton<T> instances the donor-free boot reaches.
//  - Surface 005eccf0 (exact): function-local static Type("Surface", typeid(Surface), "Complex"), atexit 006a17af.
//  - Tuple and PartInstance::FormFactor have NO Type::singleton in the 2008 exe: the exe registers FormFactor through
//    EnumPropDescriptor and ChangeHistoryService::GetCanUndo through a different result signature, while the native headers
//    still instantiate TypedPropertyDescriptor<FormFactor> / BoundFuncDesc<..., Tuple()> (queued header fix,
//    work/donorfree-route/QUEUED_FIXES.md). Stand-ins below only let the donor-free link run; delete them with that fix.
#include "v8datamodel/Surface.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		const Type& Type::singleton<Surface>()
		{
			static Type type("Surface", typeid(Surface), "Complex");
			return type;
		}

		// INFERRED: stand-in, no exe counterpart.
		template<>
		const Type& Type::singleton<Tuple>()
		{
			static Type type("Tuple", typeid(Tuple), "Complex");
			return type;
		}

		// INFERRED: stand-in, no exe counterpart.
		template<>
		const Type& Type::singleton<PartInstance::FormFactor>()
		{
			static Type type("FormFactor", typeid(PartInstance::FormFactor), "Enum");
			return type;
		}
	}
}

extern "C" char g_005ed620[];   // INFERRED: unnamed global at 0x005ed620 in the original
extern "C" char g_0097b11c[];   // INFERRED: unnamed global at 0x0097b11c in the original
struct Local_005ee210_Getter {
    virtual void slot0();
    virtual void slot1();
    virtual int get(int value);
};

struct Local_005ee210_EnumDesc {
    void convert(void* result, const int* value);
};

// INFERRED: callee types; real symbols are boost::call_once and a static enum descriptor accessor.
extern "C" void __cdecl fn_00557330(void (__cdecl* initializer)(), int* flag);
extern "C" Local_005ee210_EnumDesc* __cdecl fn_005ed5c0();
extern "C" void __cdecl fn_005ed620();

struct Local_005ee210_Self {
    char padding[28];
    Local_005ee210_Getter* getter;
};

extern "C" void* __fastcall fn_005ee210(Local_005ee210_Self* self, int unusedEdx, void* result, int value)
{
    volatile int state = 0;
    value = self->getter->get(value);
    fn_00557330(
        reinterpret_cast<void (__cdecl*)()>(((int)&g_005ed620)),
        reinterpret_cast<int*>(((int)&g_0097b11c)));
    Local_005ee210_EnumDesc* descriptor = fn_005ed5c0();
    descriptor->convert(result, &value);
    return result;
}

// INFERRED: EnumPropDescriptor::getIndexValue analog; ecx=self (+0x1c getset ptr), 1 stack arg (object).

typedef unsigned int (__thiscall* Local_005ee310_GetFn)(void*, void*);
extern "C" void __cdecl fn_005ed690();
extern "C" int g_0097b120;
extern "C" void __cdecl fn_00557330(void (__cdecl*)(), int*);
extern "C" char* __cdecl fn_005ed630();
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo();

extern "C" int __fastcall fn_005ee310(void* self, int unusedEdx, void* object)
{
    void* source = *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 0x1c);
    unsigned int index = (*reinterpret_cast<Local_005ee310_GetFn**>(source))[2](source, object);
    fn_00557330(fn_005ed690, &g_0097b120);
    char* table = fn_005ed630();

    if (index < static_cast<unsigned int>(*reinterpret_cast<int* volatile*>(table + 0xe0) - *reinterpret_cast<int**>(table + 0xdc))) {
        if (index >= static_cast<unsigned int>(*reinterpret_cast<int* volatile*>(table + 0xe0) - *reinterpret_cast<int**>(table + 0xdc)))
            _invalid_parameter_noinfo();
        return (*reinterpret_cast<int**>(table + 0xdc))[index];
    }

    return -1;
}

// INFERRED: sub_005eecc0 (placeholder name for 005eecc0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"

namespace RBX {

void __stdcall sub_005eecc0(Reflection::DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder)
{
	Surfaces& s = static_cast<PartInstance*>(instance)->getSurfaces();
	s.readProperties(element, binder);
}

}
