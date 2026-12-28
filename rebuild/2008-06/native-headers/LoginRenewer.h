#pragma once
#include "util/boost.hpp"
// Background thread that keeps the web login alive.
class LoginRenewer : public RBX::worker_thread {
public:
    LoginRenewer();
    ~LoginRenewer();   // 004273a0
};
