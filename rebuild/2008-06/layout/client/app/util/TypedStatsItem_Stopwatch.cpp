// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: object layout unknown; vtable stores done through byte offsets.
// INFERRED: 8-byte local is {static data ptr 0x5ec170, ctor arg}, copied to self+0x160 on convert failure.

struct Pair8 {
    const void* a;
    int b;
};

extern "C" char vt_0081a154[], vt_0081a144[], vt_0081a13c[], vt_0081a134[], vt_0081a124[];
extern "C" char vt_0081a114[], vt_0081a104[], vt_0081a0f4[], vt_0081a0e4[], vt_0081a0d4[];
extern "C" char vt_00819ce4[];
extern "C" char data_005ec170[];

extern "C" void* __fastcall fn_0045ebe0(void* self, int unusedEdx);
extern "C" bool fn_0060a2f0(Pair8* out);

#define AT(off) (*(const void**)((char*)self + (off)))

extern "C" void* __fastcall fn_0045eef0(void* self, int unusedEdx, int arg)
{
    fn_0045ebe0(self, 0);

    Pair8 v;
    v.a = data_005ec170;
    AT(0x00) = vt_0081a154;
    AT(0x10) = vt_0081a144;
    AT(0x14) = vt_0081a13c;
    AT(0x20) = vt_0081a134;
    AT(0x24) = vt_0081a124;
    AT(0x44) = vt_0081a114;
    AT(0x64) = vt_0081a104;
    AT(0x84) = vt_0081a0f4;
    AT(0xa4) = vt_0081a0e4;
    AT(0xc4) = vt_0081a0d4;
    v.b = arg;
    AT(0x158) = 0;

    if (!fn_0060a2f0(&v)) {
        Pair8* dst = (Pair8*)((char*)self + 0x160);
        if (dst)
            *dst = v;
        AT(0x158) = vt_00819ce4;
        return self;
    }
    AT(0x158) = 0;
    return self;
}

#include <G3D/Stopwatch.h>
#include "stats/Stats.h"

template class RBX::Stats::TypedStatsItem<class G3D::Stopwatch>;

// 0045eef0: explicit instantiation of the class the body at 0045eef0 stores the vftable of (RTTI identity)
template class RBX::Stats::TypedStatsItem<int>;

template class RBX::Stats::TypedStatsItem<double>;

template class RBX::Stats::TypedStatsItem<float>;
template boost::shared_ptr<RBX::Stats::TypedStatsItem<float>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<float>, boost::function0<float, std::allocator<boost::function_base> >>(boost::function0<float, std::allocator<boost::function_base> >);

// 005a4cb0: explicit instantiation of the class the body at 005a4cb0 stores the vftable of (RTTI identity)
template boost::shared_ptr<RBX::Stats::TypedStatsItem<int>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<int>, boost::function0<int, std::allocator<boost::function_base> >>(boost::function0<int, std::allocator<boost::function_base> >);

template boost::shared_ptr<RBX::Stats::TypedStatsItem<double>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<double>, boost::function0<double, std::allocator<boost::function_base> >>(boost::function0<double, std::allocator<boost::function_base> >);
