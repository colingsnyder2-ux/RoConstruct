#pragma once
// BROWSER DEVIATION: lightweight precompiled-header replacement solely for the
// standalone 2016 solver-kernel experiment. This is not a game-engine header.
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <new>
#include <utility>
#include <vector>
#ifndef BOOST_NOEXCEPT
#define BOOST_NOEXCEPT noexcept
#endif
#define SIMD_FORCE_INLINE inline __attribute__((always_inline))
#define FASTINTVARIABLE(name, value) namespace FInt { int name = value; }
#include <boost/type_traits.hpp>
namespace boost { template<class T> struct has_trivial_copy_constructor : has_trivial_copy<T> {}; }
#include "util/G3DCore.h"
