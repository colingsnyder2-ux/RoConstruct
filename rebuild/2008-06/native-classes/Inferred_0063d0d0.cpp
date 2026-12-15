// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// 0063d0d0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Seat.h"
#include "util/Name.h"

#define SurfacesNeedAdorn SurfacesNeedAdorn; char exePartPad[0x230]

#undef SurfacesNeedAdorn



namespace RBX {

void Seat::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
	if (oldProvider)
	{
		seatTouched.disconnect();
	}

	if (newProvider)
	{
		seatTouched = PartInstance::event_Touched.connect(this, boost::bind(&Seat::onEvent_seatTouched, this, _1), 10);
	}
}

}
