// INFERRED: this is the median-of-9 step of std::sort (_Median) over 4-byte
// elements. fn_00678720 is the three-element median (_Med3).
// The disassembly pushes exactly 3 stack args per call and the caller pops
// them, so I declare fn_00678720 as plain cdecl with 3 args instead of the
// suggested __fastcall form. ecx is only incidentally live at those calls.
extern "C" void fn_00678720(int* a, int* b, int* c);

extern "C" void fn_00678880(int* first, int* mid, int* last)
{
    int n = (int)(last - first);
    if (n > 40)
    {
        int step = (n + 1) / 8;
        fn_00678720(first, first + step, first + step * 2);
        fn_00678720(mid - step, mid, mid + step);
        fn_00678720(last - step * 2, last - step, last);
        fn_00678720(first + step, mid, last - step);
    }
    else
    {
        fn_00678720(first, mid, last);
    }
}

// INFERRED: the disassembly pushes only 4 stack args (add esp,0x10) and the caller pops them,
// so the callee is declared as a plain cdecl helper rather than the 7-arg __fastcall form.
extern "C" void __cdecl fn_00678780(float* first, int parent, int count, float value);

// INFERRED: this is a make_heap over a float range: sift down from count/2 - 1 to 0.
extern "C" void fn_00678910(float* first, float* last)
{
    int count = (int)(last - first);
    int parent = count / 2;
    while (parent > 0)
    {
        --parent;
        fn_00678780(first, parent, count, first[parent]);
    }
}

#include <algorithm>

// INFERRED: the original was built with fast floating point (fcom + test ah,5 / jp, value kept in a register).
#pragma float_control(precise, off)

// INFERRED: this is std::_Insertion_sort<float*>(first, last) from VS2008 <algorithm>,
// written out as a plain cdecl function. The memmove_s call is the inlined copy_backward.
extern "C" void fn_00678950(float* first, float* last)
{
    if (first != last) {
        for (float* next = first; ++next != last; ) {
            float* next1 = next;
            float val = *next;
            if (val < *first) {
                std::copy_backward(first, next, ++next1);
                *first = val;
            } else {
                for (float* first1 = next1; val < *--first1; next1 = first1)
                    *next1 = *first1;
                *next1 = val;
            }
        }
    }
}

// INFERRED: unknown class; a simple getter returning a byte member at offset 0xad.
struct Fn_0047edf0_Class {
    char pad[0xad];
    unsigned char value;
};

extern "C" unsigned char __fastcall fn_0047edf0(Fn_0047edf0_Class* self, int unusedEdx)
{
    return self->value;
}

// Draft file for RBX::World member functions
// Will be moved to rebuild/2008-06/native-classes/RBXWorldRecovery_005e9170.cpp after proving

#include "engine-world/v8world/World.h"

namespace RBX {

// TODO: Add function definitions here

} // namespace RBX
