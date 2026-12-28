// EventDataBase.h
// Declares EventDataBase.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once

namespace RBX
{
class EventDataBase {
public:
    virtual void execute() = 0;
    virtual ~EventDataBase() throw() {}
};
}
