// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <intrin.h>
#pragma intrinsic(_InterlockedIncrement)

struct ControlBlock {
    long header[2];
    volatile long weakCount;
};

struct WeakReference {
    void* pointer;
    ControlBlock* control;

    WeakReference(const WeakReference& source, int);
};

WeakReference::WeakReference(const WeakReference& source, int) {
    pointer = source.pointer;
    control = source.control;
    if (control)
        _InterlockedIncrement(&control->weakCount);
}

