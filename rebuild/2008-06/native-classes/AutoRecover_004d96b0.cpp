// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: this is a boost::signals slot-style constructor. Layout is a
// shared_ptr<slot_base::data_t> at +0/+4, followed by a function-like member at +8.
#include <new>
#include <boost/signals/slot.hpp>
struct SlotLike {
    void* px;   // +0
    void* pn;   // +4
    int   fn[4]; // +8 ... (INFERRED: boost::function-like member, size unknown)
};

extern "C" int __fastcall fn_004d8760(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);
// data_t::data_t()
// shared_ptr<data_t>::reset(data_t*)

extern "C" SlotLike* __fastcall fn_004d96b0(SlotLike* self, int unusedEdx, const int* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004d8760(&self->fn[0], 0, arg[0], arg[1], 0);

    void* mem = (void*)::operator new(0x28);
    void* data = 0;
    if (mem) {
        ::new (mem) boost::signals::detail::slot_base::data_t;
        data = mem;
    }
    ((boost::shared_ptr<boost::signals::detail::slot_base::data_t>*)self)->reset((boost::signals::detail::slot_base::data_t*)(data));
    fn_00595840(self, 0);
    return self;
}
