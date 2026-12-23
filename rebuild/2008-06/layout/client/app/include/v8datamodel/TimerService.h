// =============================================================================
// TimerService.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8datamodel/TimerService.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once
#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include "util/RunStateOwner.h"
#include <boost/function.hpp>
#include <list>

struct NativeSpawnLayout;

namespace RBX
{
	extern char sTimerService[];

	class TimerService : public DescribedCreatable<TimerService, Instance, sTimerService>,
						 public Service,
						 public Listener<RunService, Heartbeat>
	{
		friend struct ::NativeSpawnLayout; // tests/NativeSpawnLayout.cpp offset asserts

		class Item
		{
		public:
			double time;                           // node +0x08 (G3D::RealTime)
			boost::function0<void> func;           // node +0x10
		};

	private:
		boost::shared_ptr<RunService> runService;  // +0x134
		std::list<Item> items;                     // +0x13c

	public:
		TimerService();                            // 005d71b0
		void delay(boost::function0<void> func, double seconds); // 005d6e10

	protected:
		virtual void onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider); // 005d73a0
		virtual void onEvent(const RunService* source, Heartbeat event); // 005d6f70
	};
}
