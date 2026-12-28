// LoginRenewer.h
// Declares LoginRenewer.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "util/boost.hpp"
// Background thread that keeps the web login alive.
class LoginRenewer : public RBX::worker_thread {
public:
    LoginRenewer();
    ~LoginRenewer();   // 004273a0
};
