#ifndef ROBLOX_MSV_STACK_ALLOC_BROWSER_COMPAT_H
#define ROBLOX_MSV_STACK_ALLOC_BROWSER_COMPAT_H

#ifndef _malloca
#define _malloca(size) __builtin_alloca(size)
#endif

#endif
