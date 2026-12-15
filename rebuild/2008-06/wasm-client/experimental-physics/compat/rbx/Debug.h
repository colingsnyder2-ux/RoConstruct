#pragma once
// BROWSER DEVIATION: minimal assertion interface for the standalone 2016 SIMD
// experiment. Production engine code must use its own assertion implementation.
#include <cassert>
#define RBXASSERT_VERY_FAST(condition) assert(condition)
#define RBXASSERT(condition) assert(condition)
#ifndef BOOST_STATIC_ASSERT_MSG
#define BOOST_STATIC_ASSERT_MSG(condition, message) static_assert(condition, message)
#endif
