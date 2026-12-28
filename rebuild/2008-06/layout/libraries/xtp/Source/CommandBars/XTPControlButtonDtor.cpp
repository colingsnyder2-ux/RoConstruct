// XTPControlButtonDtor.cpp
// Part of the Codejock Xtreme Toolkit.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#include <new>

// INFERRED: Only the destructor declaration is needed here.
class CXTPControlButton
{
public:
    virtual ~CXTPControlButton();
};

extern "C" CXTPControlButton* __fastcall fn_007457e0(
    CXTPControlButton* self, int unusedEdx, int flags)
{
    self->CXTPControlButton::~CXTPControlButton();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
