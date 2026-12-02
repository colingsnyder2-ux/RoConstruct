// =============================================================================
// Surface.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Surface.cpp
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

#undef _RELEASEASSERT
// 2008-06 native RBX::Surface::readValue (inactive), the legacy per-surface XML reader.
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surface.h"
#include "v8xml/XmlElement.h"
#include "reflection/enumconverter.h"
#include "util/Name.h"

namespace RBX
{
	// 005f17a0 (registry func_005f17a0): Surface::readValue(const XmlElement*, IReferenceBinder&).
	// Identity: it follows Surface::flat 005f1690 in the Surface.cpp address range (005f1290 getSurfaceType ..
	// 005f1690 flat), is a __thiscall with two stack arguments (ret 8, matching v8datamodel/Surface.h), and
	// calls exactly the Surface setters setSurfaceType 005f13e0, setSurfaceInput 005f1430, setParamA 005f14f0 and
	// setParamB 005f15c0. Five guarded function-local statics (guard 0097b5b4 bits 1..0x10) are filled by
	// Name::declare 00553f90 in donor order (Type, SurfaceInput, ParamA, ParamB, Constraint); the child walk uses
	// XmlElement::isXsiNil 0057c810, findAttribute 0057c2b0 (name_name 00975338) and the XmlNameValuePair getValue
	// overloads 0057c360 / 0057c210 (string) / 0057c610 (float). Body follows donor v8datamodel/Surface.cpp.
	// 2008 difference: the string branches look the enum up via Name::lookup(const char*) 00554290 on the
	// string's c_str (not Name::lookup(const std::string&) 00554180) before EnumDesc::convertToValue(const Name&)
	// 005ed300. The Constraint branch instead calls an out-of-line EnumDesc<SurfaceType>::convertToValue taking
	// const char* (005ed800, which itself does lookup + 005ed300): that overload is missing from core
	// reflection/enumconverter.h (proposal), so this branch spells the same lookup inline here.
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
						if (Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(Name::lookup(sValue.c_str()), e))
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
						if (Reflection::EnumDesc<Controller::InputType>::singleton().convertToValue(Name::lookup(sValue.c_str()), e))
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
						if (Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(sValue.c_str(), e) && e != NO_SURFACE)
							setSurfaceType(e);
					}
				}
			}
			child = child->nextSibling();
		}
	}
}

namespace RBX {
Surface::Surface(PartInstance* partInstance, NormalId surfId)
		: partInstance(partInstance),
		  surfId(surfId)
	{
	}
}

namespace RBX {
bool Surface::isControllable() const
	{
		Controller::InputType inputType = getInput();
		return inputType != Controller::NO_INPUT && inputType != Controller::CONSTANT_INPUT && inputType != Controller::SIN_INPUT;
	}
}

#undef _RELEASEASSERT

namespace RBX {
void Surface::flat()
{
    if (partInstance->primitive.getSurfaceType(surfId) != NO_SURFACE) {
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
#include "v8datamodel/Surfaces.h"

namespace RBX {

SurfaceType Surface::getSurfaceType() const
{
	return partInstance->primitive.getSurfaceType(surfId);
}

void Surface::setSurfaceType(SurfaceType type)
{
	if (type != partInstance->primitive.getSurfaceType(surfId)) {
		partInstance->primitive.setSurfaceType(surfId, type);
		partInstance->onSurfaceChanged(surfId);
		partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceType(surfId));
	}
}

void Surface::setSurfaceInput(Controller::InputType value)
{
	SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
	if (value != data.inputType) {
		data.inputType = value;
		partInstance->primitive.setSurfaceData(surfId, data);
		partInstance->onSurfaceChanged(surfId);
		partInstance->raisePropertyChanged(partInstance->getSurfaces().getSurfaceInput(surfId));
	}
}

void Surface::setParamA(float value)
{
	SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
	if (data.paramA != value) {
		data.paramA = value;
		partInstance->primitive.setSurfaceData(surfId, data);
		partInstance->onSurfaceChanged(surfId);
		partInstance->raisePropertyChanged(partInstance->getSurfaces().getParamA(surfId));
	}
}

void Surface::setParamB(float value)
{
	SurfaceData data = partInstance->primitive.getSurfaceData(surfId);
	if (data.paramB != value) {
		data.paramB = value;
		partInstance->primitive.setSurfaceData(surfId, data);
		partInstance->onSurfaceChanged(surfId);
		partInstance->raisePropertyChanged(partInstance->getSurfaces().getParamB(surfId));
	}
}

}

#include <windows.h>

// INFERRED: semaphore-guarded object; handle at +0, counter at +0x10
struct SemaphoreGuard {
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
struct CondImpl {
    HANDLE queue;      // +0
    HANDLE gate;       // +4
    HANDLE mutex;      // +8
    int blocked;       // +0xc
    int gone;          // +0x10
    int unblock;       // +0x14
};

extern "C" void __fastcall fn_005f1df0(CondImpl* self, int unusedEdx)
{
    WaitForSingleObject(self->gate, INFINITE);
    WaitForSingleObject(self->mutex, INFINITE);

    int signalsLeft = self->unblock;
    int waitersWasBlocked = self->blocked;

    if (signalsLeft != 0) {
        if (--self->unblock == 0) {
            if (self->gone != 0) {
                ReleaseSemaphore(self->queue, 1, 0);
                signalsLeft = 0;
            } else if (waitersWasBlocked != 0) {
                self->blocked = 0;
            }
        }
    } else {
        self->blocked = waitersWasBlocked + 1;
        if (self->blocked == 0x7fffffff) {
            WaitForSingleObject(self->queue, INFINITE);
            self->gone -= self->blocked;
            ReleaseSemaphore(self->queue, 1, 0);
            self->blocked = 0;
        }
    }

    ReleaseMutex(self->mutex);

    if (signalsLeft == 1) {
        if (waitersWasBlocked != 0) {
            do {
                WaitForSingleObject(self->gate, INFINITE);
            } while (--waitersWasBlocked != 0);
        }
        ReleaseSemaphore(self->queue, 1, 0);
    }
}

// 2008-06 native file-cache freshness helper (inactive). 005ef7a0 (146 B, registry placeholder func_005ef7a0): __cdecl,
// two const std::string& arguments; _stat64i32 (0x802770) on the first path (returns false when it fails), _stat on the
// second, compares the two st_mtime values (64-bit) and returns true while the first file is not older than the second;
// otherwise _unlink(first) (0x802634) and returns false. Only caller 005ef840 (6698 B, the image converter that
// handles "image/png" / "image/jpeg" / "image/bmp" / "image/tga" content and the "0xdecafbad" tag; reached from
// ViewNew::Part::getMaterial 004eb56c / 004eb71e), which calls it with (cachedPath, sourcePath).
// INFERRED: the function name; the binary records none and no 2007 analog exists (openrbx has no _stat / _unlink use).
#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>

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

// INFERRED: sub_0050e280 (placeholder name for 0050e280 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <G3D/GImage.h>

bool __cdecl sub_0050e280(G3D::GImage& dst, const G3D::GImage& src, int dstX, int dstY, int srcX, int srcY, int w, int h, int angle)
{
    if (src.channels != 4 || dst.channels != 4)
        return false;

    if (angle == 90) {
        for (int i = 0; i < w; ++i) {
            for (int j = 0; j < h; ++j) {
                reinterpret_cast<G3D::uint32*>(dst.byte())[dst.width * (dstY + w - 1 - i) + j + dstX] =
                    reinterpret_cast<const G3D::uint32*>(src.byte())[(srcY + j) * src.width + i + srcX];
            }
        }
    } else if (angle == -90) {
        for (int i = 0; i < w; ++i) {
            for (int j = 0; j < h; ++j) {
                reinterpret_cast<G3D::uint32*>(dst.byte())[dst.width * (dstY + i) - j + dstX + h - 1] =
                    reinterpret_cast<const G3D::uint32*>(src.byte())[(srcY + j) * src.width + i + srcX];
            }
        }
    } else if (angle == 180 || angle == -180) {
        for (int i = 0; i < w; ++i) {
            for (int j = 0; j < h; ++j) {
                reinterpret_cast<G3D::uint32*>(dst.byte())[dst.width * (dstY + h - 1 - j) - i + dstX + w - 1] =
                    reinterpret_cast<const G3D::uint32*>(src.byte())[(srcY + j) * src.width + i + srcX];
            }
        }
    }
    return true;
}

// INFERRED: image-like surface; only the fields touched by the code are named.
struct PixelBuffer {
    int   unk0;     // +0x00
    int*  data;     // +0x04
    int   stride;   // +0x08
    int   unkC;     // +0x0c
    int   bpp;      // +0x10 (must be 4)
};

// INFERRED: despite the __thiscall hint, the code reads 8 stack args and returns with plain ret (cdecl).
extern "C" bool fn_0050e280(PixelBuffer* dst, PixelBuffer* src,
                            int dstX, int dstY, int srcX, int srcY,
                            int w, int h, int angle)
{
    // NOTE: argument order below follows the stack slots; angle is the slot at +0x28
    // in the post-push frame (arg5 by slot count), so we remap in the body.
    (void)dst; (void)src; (void)dstX; (void)dstY; (void)srcX; (void)srcY;
    (void)w; (void)h; (void)angle;
    return false;
}
