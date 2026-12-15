// KernelGetPVViewStub: provides symbols referenced only from debug data / dead
// stand-in COMDATs of extract objs (?getPV@NativeBodyPVView@...,
// ?updatePV@NativeBodyPVView@..., ?getCoordinateFrame@RocketPart@...).
// The original view/stand-in classes are not modeled by the rebuild; these
// bodies are never executed.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD

#include "v8kernel/Body2008.h"

namespace RBX {

class PV;

class NativeBodyPVView
{
public:
    void updatePV() const;
    const PV& getPV() const;
};

void NativeBodyPVView::updatePV() const
{
}

// dd: NativeBodyPVView::getPV is defined by KernelMimic.obj (n55 extract); the stub copy was a diff duplicate.




// Stand-in shape from the recovered source: Body* at +0x2c8.
class RocketPart
{
    char prefix[0x2c8];
    Body* body;
public:
    const G3D::CoordinateFrame& getCoordinateFrame() const;
};

const G3D::CoordinateFrame& RocketPart::getCoordinateFrame() const
{
    return body->getCoordinateFrame();
}

}
