// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/Sound.h"
#include "reflection/reflection.h"

namespace RBX
{
    // Explicit template instantiations for classDescriptor() - must be in RBX::Reflection namespace
    // Matching AppUnit5B4SoundReflection.cpp lines 116-121
    template Reflection::ClassDescriptor& Reflection::Described<Soundscape::SoundService, Soundscape::sSoundService,
        FactoryProduct<Soundscape::SoundService, Instance, Soundscape::sSoundService> >::classDescriptor();
    template Reflection::ClassDescriptor& Reflection::Described<Soundscape::SoundChannel, Soundscape::sSoundChannel,
        FactoryProduct<Soundscape::SoundChannel, Instance, Soundscape::sSoundChannel> >::classDescriptor();
    template Reflection::ClassDescriptor& Reflection::Described<StockSound, sStockSound,
        FactoryProduct<StockSound, Soundscape::SoundChannel, sStockSound> >::classDescriptor();

    // Server match: 100% ?registerSound@RBX@@YAXXZ
    void registerSound()
    {
        // 005bb860: Described<SoundChannel>::classDescriptor()
        Reflection::Described<Soundscape::SoundChannel, Soundscape::sSoundChannel,
            FactoryProduct<Soundscape::SoundChannel, Instance, Soundscape::sSoundChannel> >::classDescriptor();
        // 005bb8d0: Described<StockSound>::classDescriptor()
        Reflection::Described<StockSound, sStockSound,
            FactoryProduct<StockSound, Soundscape::SoundChannel, sStockSound> >::classDescriptor();
        // 005bb7f0: Described<SoundService>::classDescriptor() (tail call)
        Reflection::Described<Soundscape::SoundService, Soundscape::sSoundService,
            FactoryProduct<Soundscape::SoundService, Instance, Soundscape::sSoundService> >::classDescriptor();
    }
}