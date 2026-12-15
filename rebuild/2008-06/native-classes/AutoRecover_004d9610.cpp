// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/boost_1_34_1/src
// INFERRED: object layout {void* px; void* pn; sub-object at +8}; arg is a pair of dwords.
struct Pair { int a; int b; };
struct Obj { int px; int pn; };

#include <string>
namespace G3D { class CoordinateFrame; }
namespace RBX {
template<typename T> class StringConverter;
template<>
class StringConverter<G3D::CoordinateFrame> {
public:
    static bool convertToValue(const std::string& text, G3D::CoordinateFrame& value); // 0060a2f0
};
}
extern "C" char g_00826be0_004d8700[];
// INFERRED: convertToValue-clone ctor (body AutoRecover_004d8700.cpp, adapted signature).
extern "C" int __fastcall fn_004d8700(void* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!RBX::StringConverter<G3D::CoordinateFrame>::convertToValue(*reinterpret_cast<const std::string*>(local), *reinterpret_cast<G3D::CoordinateFrame*>(local))) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826be0_004d8700);
        return (int)self;
    }
    *(int*)self = 0;
    return (int)self;
}
#include <new>
// 006a0920: ::operator new(size) (6-byte import thunk jmp [IAT]; ??2@YAPAXI@Z)
#include <boost/signals/slot.hpp>
// 0041ad40: boost::signals::detail::slot_base::data_t ctor (real header type, placement-new at call site).
#include <boost/shared_ptr.hpp>
// 0041b0f0: boost::shared_ptr<slot_base::data_t>::reset<data_t> (registry pdb mangling).
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" Obj* __fastcall fn_004d9610(Obj* self, int unusedEdx, Pair* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004d8700((char*)self + 8, 0, arg->a, arg->b, 0);
    void* d = (void*)::operator new(0x28);
    if (d)
        new (d) boost::signals::detail::slot_base::data_t(); // 0041ad40
    reinterpret_cast<boost::shared_ptr<boost::signals::detail::slot_base::data_t>*>(self)->reset((boost::signals::detail::slot_base::data_t*)d); // 0041b0f0
    fn_00595840(self, 0);
    return self;
}
