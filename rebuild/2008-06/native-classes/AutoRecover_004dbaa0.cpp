// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: boost::signals slot-like object: shared_ptr<data_t> at +0, sub-object at +8.
#include <new>
#include <boost/signals/slot.hpp>
struct SlotObj {
    void* px;
    void* pn;
};

extern "C" int __fastcall fn_004db9e0(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" SlotObj* __fastcall fn_004dbaa0(SlotObj* self, int unusedEdx, int* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004db9e0((char*)self + 8, 0, arg[0], arg[1], 0);
    void* d = (void*)::operator new(0x28);
    if (d)
        ::new (d) boost::signals::detail::slot_base::data_t;
    ((boost::shared_ptr<boost::signals::detail::slot_base::data_t>*)self)->reset((boost::signals::detail::slot_base::data_t*)(d));
    fn_00595840(self, 0);
    return self;
}
