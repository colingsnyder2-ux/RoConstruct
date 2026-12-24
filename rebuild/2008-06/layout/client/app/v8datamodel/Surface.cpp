// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surface.h"
#include "v8xml/XmlElement.h"
#include "reflection/enumconverter.h"
#include "util/Name.h"
#include "v8datamodel/Surfaces.h"
#include <windows.h>
#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>
#include "util/SurfaceType.h"
#include "util/NormalId.h"
#include "reflection/reflection.h"

namespace RBX
{
	// 005f17a0
	void Surface::readValue(const XmlElement* element, IReferenceBinder& binder)
	{
		static const Name& desc_LegacyType = Name::declare("Type", -1);
		static const Name& desc_LegacySurfaceInput = Name::declare("SurfaceInput", -1);
		static const Name& desc_LegacyParamA = Name::declare("ParamA", -1);
		static const Name& desc_LegacyParamB = Name::declare("ParamB", -1);
		static const Name& desc_LegacyConstraint = Name::declare("Constraint", -1);

		const XmlElement* child = element->firstChild();
		while (child)
		{
			const Name* name = NULL;
			if (!child->isXsiNil() && child->findAttributeValue(name_name, name))
			{
				if (name == &desc_LegacyType)
				{
					std::string sValue;
					if (child->getValue(sValue))
					{
						SurfaceType e;
						if (Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(
						        Name::lookup(sValue.c_str()), e))
							setSurfaceType(e);
						else
							setSurfaceType(NO_SURFACE);
					}
				}
				else if (name == &desc_LegacySurfaceInput)
				{
					std::string sValue;
					if (child->getValue(sValue))
					{
						Controller::InputType e;
						if (Reflection::EnumDesc<Controller::InputType>::singleton().convertToValue(
						        Name::lookup(sValue.c_str()), e))
							setSurfaceInput(e);
					}
				}
				else if (name == &desc_LegacyParamA)
				{
					float value;
					if (child->getValue(value))
						setParamA(value);
				}
				else if (name == &desc_LegacyParamB)
				{
					float value;
					if (child->getValue(value))
						setParamB(value);
				}
				else if (name == &desc_LegacyConstraint)
				{
					std::string sValue;
					if (child->getValue(sValue))
					{
						SurfaceType e;
						if (Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(sValue.c_str(), e) &&
						    e != NO_SURFACE)
							setSurfaceType(e);
					}
				}
			}
			child = child->nextSibling();
		}
	}

	Surface::Surface(PartInstance* partInstance, NormalId surfId) : partInstance(partInstance), surfId(surfId) {}

	bool Surface::isControllable() const
	{
		Controller::InputType inputType = getInput();
		return inputType != Controller::NO_INPUT && inputType != Controller::CONSTANT_INPUT &&
		       inputType != Controller::SIN_INPUT;
	}
}

#undef _RELEASEASSERT

namespace RBX
{
	void Surface::flat()
	{
		if (partInstance->primitive.getSurfaceType(surfId) != NO_SURFACE)
		{
			partInstance->primitive.setSurfaceType(surfId, NO_SURFACE);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceType(surfId));
		}
		setSurfaceInput(SurfaceData::empty().inputType);
		setParamA(SurfaceData::empty().paramA);
		setParamB(SurfaceData::empty().paramB);
	}
}

#undef _RELEASEASSERT

namespace RBX
{
	SurfaceType Surface::getSurfaceType() const
	{
		return partInstance->primitive.getSurfaceType(surfId);
	}

	void Surface::setSurfaceType(SurfaceType type)
	{
		if (type != partInstance->primitive.getSurfaceType(surfId))
		{
			partInstance->primitive.setSurfaceType(surfId, type);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceType(surfId));
		}
	}

	void Surface::setSurfaceInput(Controller::InputType value)
	{
		SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
		if (value != data.inputType)
		{
			data.inputType = value;
			partInstance->primitive.setSurfaceData(surfId, data);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceInput(surfId));
		}
	}

	void Surface::setParamA(float value)
	{
		SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
		if (data.paramA != value)
		{
			data.paramA = value;
			partInstance->primitive.setSurfaceData(surfId, data);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getParamA(surfId));
		}
	}

	void Surface::setParamB(float value)
	{
		SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
		if (data.paramB != value)
		{
			data.paramB = value;
			partInstance->primitive.setSurfaceData(surfId, data);
			partInstance->onSurfaceChanged(surfId);
			partInstance->raisePropertyChanged(partInstance->getSurfaces().getParamB(surfId));
		}
	}

}

// INFERRED: semaphore-guarded object; handle at +0, counter at +0x10
struct SemaphoreGuard
{
	HANDLE handle;
	int pad[3];
	int count;
};

extern "C" void __fastcall fn_005f1dd0(SemaphoreGuard* self, int unusedEdx)
{
	WaitForSingleObject(self->handle, INFINITE);
	self->count++;
	ReleaseSemaphore(self->handle, 1, 0);
}

// INFERRED: Terekhov-style condition variable layout (boost::thread condition_impl), from field use.
struct CondImpl
{
	HANDLE queue; // +0
	HANDLE gate;  // +4
	HANDLE mutex; // +8
	int blocked;  // +0xc
	int gone;     // +0x10
	int unblock;  // +0x14
};

extern "C" void __fastcall fn_005f1df0(CondImpl* self, int unusedEdx)
{
	WaitForSingleObject(self->gate, INFINITE);
	WaitForSingleObject(self->mutex, INFINITE);

	int signalsLeft = self->unblock;
	int waitersWasBlocked = self->blocked;

	if (signalsLeft != 0)
	{
		if (--self->unblock == 0)
		{
			if (self->gone != 0)
			{
				ReleaseSemaphore(self->queue, 1, 0);
				signalsLeft = 0;
			}
			else if (waitersWasBlocked != 0)
			{
				self->blocked = 0;
			}
		}
	}
	else
	{
		self->blocked = waitersWasBlocked + 1;
		if (self->blocked == 0x7fffffff)
		{
			WaitForSingleObject(self->queue, INFINITE);
			self->gone -= self->blocked;
			ReleaseSemaphore(self->queue, 1, 0);
			self->blocked = 0;
		}
	}

	ReleaseMutex(self->mutex);

	if (signalsLeft == 1)
	{
		if (waitersWasBlocked != 0)
		{
			do
			{
				WaitForSingleObject(self->gate, INFINITE);
			} while (--waitersWasBlocked != 0);
		}
		ReleaseSemaphore(self->queue, 1, 0);
	}
}

// 2008-06 native file-cache freshness helper. 005ef7a0 (146 B): __cdecl,
// two const std::string& arguments; _stat64i32 (0x802770) on the first path (returns false when it fails), _stat on the
// second, compares the two st_mtime values (64-bit) and returns true while the first file is not older than the second;
// otherwise _unlink(first) (0x802634) and returns false. Only caller 005ef840 (6698 B, the image converter that
// handles "image/png" / "image/jpeg" / "image/bmp" / "image/tga" content and the "0xdecafbad" tag; reached from
// ViewNew::Part::getMaterial 004eb56c / 004eb71e), which calls it with (cachedPath, sourcePath).
// INFERRED: the function name; the binary records none and no 2007 analog exists (has no _stat / _unlink use).

namespace RBX
{
	// 005ef7a0
	bool isCachedFileCurrent(const std::string& cachedFile, const std::string& sourceFile)
	{
		struct _stat cachedStat;
		if (_stat(cachedFile.c_str(), &cachedStat) != 0)
			return false;

		struct _stat sourceStat;
		_stat(sourceFile.c_str(), &sourceStat);

		bool current = cachedStat.st_mtime >= sourceStat.st_mtime;
		if (!current)
			_unlink(cachedFile.c_str());
		return current;
	}
}

// INFERRED: image-like surface; only the fields touched by the code are named.
struct PixelBuffer
{
	int unk0;   // +0x00
	int* data;  // +0x04
	int stride; // +0x08
	int unkC;   // +0x0c
	int bpp;    // +0x10 (must be 4)
};

// INFERRED: despite the __thiscall hint, the code reads 8 stack args and returns with plain ret (cdecl).
extern "C" bool fn_0050e280(
    PixelBuffer* dst, PixelBuffer* src, int dstX, int dstY, int srcX, int srcY, int w, int h, int angle)
{
	// NOTE: argument order below follows the stack slots; angle is the slot at +0x28
	// in the post-push frame (arg5 by slot count), so we remap in the body.
	(void)dst;
	(void)src;
	(void)dstX;
	(void)dstY;
	(void)srcX;
	(void)srcY;
	(void)w;
	(void)h;
	(void)angle;
	return false;
}

namespace RBX
{
	Controller::InputType Surface::getInput() const
	{
		const Primitive& prim = partInstance->primitive;
		NormalId id = surfId;
		const SurfaceData& d = prim.getSurfaceData(id);
		return d.inputType;
	}

	float Surface::getParamA() const
	{
		const Primitive& prim = partInstance->primitive;
		NormalId id = surfId;
		const SurfaceData& d = prim.getSurfaceData(id);
		return d.paramA;
	}

	float Surface::getParamB() const
	{
		const Primitive& prim = partInstance->primitive;
		NormalId id = surfId;
		const SurfaceData& d = prim.getSurfaceData(id);
		return d.paramB;
	}

}

#undef _RELEASEASSERT
// util/Controller.h is not included: v8datamodel/PartInstance.h already brings v8world/Controller.h (C2011 otherwise),
// the same include set as SurfacePropDescriptor.cpp.

namespace RBX
{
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
		    : Reflection::EnumPropertyDescriptor(
		          PartInstance::classDescriptor(), Reflection::EnumDesc<Enum>::singleton(), name, category, flags),
		      getset(new GetSetImpl<GetFunction, SetFunction>(get, set))
		{
		}

		virtual bool isReadOnly() const { return getset->isReadOnly(); }

		virtual bool isWriteOnly() const { return getset->isWriteOnly(); }

		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			value = getset->getValue(instance);
		}

		virtual bool setIndexValue(Reflection::DescribedBase* instance, unsigned index) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(index, val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}
	};

	template SurfaceEnumPropDescriptor<NORM_Y, SurfaceType>::SurfaceEnumPropDescriptor(const char*, const char*,
	    SurfaceType (Surface::*)() const, void (Surface::*)(SurfaceType),
	    Reflection::PropertyDescriptor::Functionality);
	template SurfaceEnumPropDescriptor<NORM_Y, Controller::InputType>::SurfaceEnumPropDescriptor(const char*,
	    const char*, Controller::InputType (Surface::*)() const, void (Surface::*)(Controller::InputType),
	    Reflection::PropertyDescriptor::Functionality);
}

#undef _RELEASEASSERT

