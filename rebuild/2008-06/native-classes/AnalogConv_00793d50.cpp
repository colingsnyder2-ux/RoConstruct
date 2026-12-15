// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 00793d50 ?getHumanoid@HumanoidState@HUMAN@RBX@@QBEPAVHumanoid@3@XZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "humanoid/HumanoidState.h"
RBX::Humanoid * RBX::HUMAN::HumanoidState::getHumanoid() const
{
    return humanoid;
}
