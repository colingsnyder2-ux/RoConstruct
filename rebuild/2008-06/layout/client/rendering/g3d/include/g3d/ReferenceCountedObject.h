// ReferenceCountedObject.h
// Declares ReferenceCountedObject.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once

#include "G3D/AtomicInt32.h"

namespace G3D
{
    class _WeakPtr;
    class _WeakPtrLinkedList;

    class ReferenceCountedObject
    {
    public:
        AtomicInt32 ReferenceCountedObject_refCount;

    protected:
        _WeakPtrLinkedList* ReferenceCountedObject_weakPointer;

    protected:
        ReferenceCountedObject();
        ReferenceCountedObject(const ReferenceCountedObject&);

    public:
        virtual ~ReferenceCountedObject();

        void ReferenceCountedObject_zeroWeakPointers();

        ReferenceCountedObject& operator=(const ReferenceCountedObject&);
    };
}
