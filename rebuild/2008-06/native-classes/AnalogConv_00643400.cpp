// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00643400 ?getIntendedRotationAboutYAxis@RunningBase@HUMAN@RBX@@UBEMXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "humanoid/HumanoidStates1.h"
float RBX::HUMAN::RunningBase::getIntendedRotationAboutYAxis() const
{
    return desiredYRotation;
}
