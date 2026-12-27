// =============================================================================
// KernelInput.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8kernel/KernelInput.h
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
#include "v8kernel/Constants.h"

namespace RBX
{
	class KernelInput
	{
	private:
		float lastGoal;
		float currentGoal;
		float increment;
		bool latchToZero;
	private:
		// NOTE: this is a guess
		const int steps()
		{
			return Constants::kernelStepsPerWorldStep(); // 00645ce4 calls 006492d0 (19 steps)
		}
	public:
		KernelInput() : lastGoal(0), currentGoal(0), latchToZero(false), increment(0) {}

		// NOTE: this is a guess
		void setGoal(float goal)
		{
			if (this->latchToZero)
			{
				this->latchToZero = false;
				this->currentGoal = (this->currentGoal + goal) * 0.5f;
			}

			this->currentGoal += this->increment;
		}

		// NOTE: this is a guess
		void setDelta(float value)
		{
			this->increment = value;
			if (value == 0.0f)
				this->latchToZero = true;
		}

		// NOTE: there is no evidence of this existing, but something like this is required for RotatePJoint
		template<typename Function>
		void setGoalCalc(float value, Function calculateIncrementFunc)
		{
			if (value == this->lastGoal)
			{
				this->currentGoal = value;
				this->increment = 0.0f;
			}
			else
			{
				this->lastGoal = value;
				this->increment = calculateIncrementFunc(value, this->currentGoal, steps());
			}
		}

		void get(float _lastGoal, float& _currentGoal, float& _increment)
		{
			// is the first parameter not being a reference intentional? was it used for something else?
			_lastGoal = this->lastGoal;
			_currentGoal = this->currentGoal;
			_increment = this->increment;
		}
	};
}
