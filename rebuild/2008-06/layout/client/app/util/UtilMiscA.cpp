// INFERRED: sub_005e6e90 (placeholder name for 005e6e90 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <algorithm>
#include <utility>
#include <GLG3D/PosedModel.h>
#include "util/Name.h"

typedef G3D::ReferenceCountedPointer<G3D::PosedModel2D> PosedModel2DRef_t;
typedef bool (__cdecl *PosedModel2DPred_t)(const PosedModel2DRef_t&, const PosedModel2DRef_t&);

void __cdecl sub_005e6e90(PosedModel2DRef_t* _First, PosedModel2DRef_t* _Last, int _Ideal, PosedModel2DPred_t _Pred)
{
	int _Count;
	for (; 32 < (_Count = (int)(_Last - _First)) && 0 < _Ideal; )
	{
		std::pair<PosedModel2DRef_t*, PosedModel2DRef_t*> _Mid = std::_Unguarded_partition(_First, _Last, _Pred);
		_Ideal /= 2, _Ideal += _Ideal / 2;

		if (_Mid.first - _First < _Last - _Mid.second)
		{
			sub_005e6e90(_First, _Mid.first, _Ideal, _Pred);
			_First = _Mid.second;
		}
		else
		{
			sub_005e6e90(_Mid.second, _Last, _Ideal, _Pred);
			_Last = _Mid.first;
		}
	}

	if (32 < _Count)
	{
		std::make_heap(_First, _Last, _Pred);
		std::sort_heap(_First, _Last, _Pred);
	}
	else if (1 < _Count)
	{
		std::_Insertion_sort(_First, _Last, _Pred);
	}
}

#include "util/Object.h"
#include "v8tree/Instance.h"

namespace RBX {

// INFERRED: the target is the compiler-generated thunk
// FactoryProduct<ControllerService,Instance,&sControllerService>::
// `vector deleting destructor'`adjustor{20}'.
// It does `sub ecx,14h` and jumps to the primary vector deleting destructor.
// INFERRED: the include paths and the forward declaration below are guesses,
// because the real ControllerService header was not shown.
// INFERRED: the compiler reported that the template's name parameter is a
// plain `const char*`, so the argument is passed as a char array that decays
// to a pointer, not as the address of a char* variable.

class ControllerService;
extern char sControllerService[];

// Explicit instantiation emits the vftable and the adjustor{20} thunk.
template class FactoryProduct<ControllerService, Instance, sControllerService>;

}

// 00793b20: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "reflection/Metadata.h"

template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sMember>();

// 00793b30: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)

template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sMember>();

#include "util/LDrawEntities.h"
#include <cstdlib>

namespace RBX { namespace LDraw2Lua {
bool LDrawPart::writeTransform(std::ostream& out, std::string offset) const
{
    double value = atof(offset.c_str());
    double px = values[0] * 0.05;
    double py = values[1] * -0.05 - value;
    double pz = values[2] * -0.05;
    double r00 = values[3], r01 = values[4], r02 = values[5];
    double r10 = values[6], r11 = values[7], r12 = values[8];
    double r20 = values[9], r21 = values[10], r22 = values[11];
    out << "part.CFrame = CFrame.new("
        << px << "," << py << "," << pz << ","
        << r00 << "," << r01 << "," << r02 << "," << r10 << "," << r11 << ","
        << r12 << "," << r20 << "," << r21 << "," << r22 << ")";
    out << "\n";
    return false;
}
} }
