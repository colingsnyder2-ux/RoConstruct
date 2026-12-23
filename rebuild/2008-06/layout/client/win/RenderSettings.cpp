// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRenderSettings.h"
#include "Network/NetworkSettings.h"
#include <boost/thread/recursive_mutex.hpp>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <boost/shared_ptr.hpp>
#include "util/standardout.h"

namespace RBX
{
template<class C, class D, const char* N>
FactoryProduct<C,D,N>::FactoryProduct() : D() {}

template<typename Class, const char* ClassName>
Class& GlobalSettingsItem<Class, ClassName>::singleton()
{
    boost::recursive_mutex::scoped_lock lock(GlobalSettings::mutex);
    if (!sing) {
        boost::shared_ptr<Class> item = Creatable<Instance>::create<Class>();
        item->setParent(GlobalSettings::singleton().get());
    }
    return *static_cast<Class*>(sing);
}
}

namespace RBX {
template FactoryProduct<CRenderSettings, GlobalSettings::Item, sRenderSettings>::FactoryProduct();
template NetworkSettings& GlobalSettingsItem<NetworkSettings, sNetworkSettings>::singleton();
}

DEVMODEA* findDisplayMode(DEVMODEA* volatile result, const char* deviceName, int pixels)
{
    DEVMODEA* const pbest = result;
    DEVMODEA mode;
    memset(&mode, 0, sizeof(mode));
    mode.dmSize = sizeof(DEVMODEA);
    if (!EnumDisplaySettingsExA(deviceName, ((DWORD)-1), &mode, 0))
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "EnumDisplaySettings failed. GetLastError() == %d", GetLastError());
    double aspect = (double)mode.dmPelsWidth / (double)mode.dmPelsHeight;
    (*pbest) = mode;
    DWORD i = 0;
    while (EnumDisplaySettingsExA(deviceName, i, &mode, 0)) {
        ++i;
        if (fabs(aspect - (double)mode.dmPelsWidth / (double)mode.dmPelsHeight) * (1.0 / aspect) <= 0.1
            && (*pbest).dmBitsPerPel == mode.dmBitsPerPel && (*pbest).dmDisplayFrequency == mode.dmDisplayFrequency
            && abs(pixels - (int)(mode.dmPelsWidth * mode.dmPelsHeight)) < abs(pixels - (int)((*pbest).dmPelsWidth * (*pbest).dmPelsHeight)))
            (*pbest) = mode;
    }
    (*pbest).dmFields = 0x00080000L | 0x00100000L;
    return pbest;
}
