// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8tree/Instance.h"

// INFERRED: arguments of Instance::visitDescendents(func) are the callback and its bound argument.
typedef void (__fastcall *DescendentFunc)(
    boost::shared_ptr<RBX::Instance> instance, void* argument);

extern "C" void __fastcall fn_005d8540(
    RBX::Instance* self, int unusedEdx, DescendentFunc func, void* argument)
{
    if (self->children)
    {
        boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > > c =
            self->children.read();
        std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator end = c->end();
        std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator iter = c->begin();

        for (; iter != end; iter++)
        {
            func(*iter, argument);
            fn_005d8540(iter->get(), 0, func, argument);
        }
    }
}
