// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_0826fec[];
extern "C" char g_0826e94[];
extern "C" void __fastcall fn_004f0840(void* self);

namespace RBX { namespace RenderBase { class Chunk; } }

namespace G3D {

struct Local_004f0b60_Base {
    virtual ~Local_004f0b60_Base() { *(void**)this = g_0826e94; }
};

template <class T>
struct WeakReferenceCountedPointer : Local_004f0b60_Base {
    WeakReferenceCountedPointer();
    virtual ~WeakReferenceCountedPointer()
    {
        *(void**)this = g_0826fec;
        fn_004f0840(this);
    }
    virtual void key();
};

template <class T>
WeakReferenceCountedPointer<T>::WeakReferenceCountedPointer() {}
template <class T>
void WeakReferenceCountedPointer<T>::key() {}

template class WeakReferenceCountedPointer<RBX::RenderBase::Chunk>;

void force_use() { WeakReferenceCountedPointer<RBX::RenderBase::Chunk> obj; obj.key(); }

}
