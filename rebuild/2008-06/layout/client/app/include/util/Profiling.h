// =============================================================================
// Profiling.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/Profiling.h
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
#include <G3D/Vector3.h>
#include <G3D/System.h>
#include <boost/noncopyable.hpp>
#include <string>

namespace RBX
{
	namespace Profiling
	{
		void init(bool enabled);

		struct Bucket
		{
		public:
			double sampleTimeSpan;
			double wallTimeSpan;
			int frames;

		public:
			double getActualFPS() const;
			double getNominalFPS() const;
			double getFrameTime() const;
			double getTotalTime() const { return wallTimeSpan; }
		public:
			Bucket();
		public:
			Bucket& operator+=(const Bucket& other);
		};

		class Profiler : public boost::noncopyable
		{
		protected:
			const double bucketTimeSpan;
			int currentBucket;
			Bucket buckets[2048];
			G3D::RealTime lastSampleTime;
		public:
			const std::string name;

		public:
			Profiler(const char* name);
			virtual ~Profiler() {}
		public:
			Bucket getData(double window) const;
		};

		class CountProfiler : public Profiler
		{
		private:
			unsigned int lastCount;
		public:
			CountProfiler(const char* name);
			void sample(unsigned int count);
		};

		class CodeProfiler : public Profiler
		{
			friend class Mark;

		public:
			CodeProfiler *parent;

		public:
			CodeProfiler(const char* name);
		private:
			void log(bool frameTick, double wallTimeElapsed);
		};

		class Mark
		{
		private:
			CodeProfiler& section;
			Mark* enclosingMark;
			bool frameTick;
			double startTime;
		public:
			static DWORD markTlsIndex;

			// INFERRED: the 2008 client calls Mark::Mark 005c3f80 / ~Mark 005c42d0 out of line in some units (ProfiledRakPeer
#ifdef RBX_PROFILING_MARK_NOINLINE
			__declspec(noinline)
#endif
			Mark(CodeProfiler& sectionSet, bool frameTickSet)
				: section(sectionSet), frameTick(frameTickSet)
			{
				if (markTlsIndex)
				{
					startTime = G3D::System::getLocalTime();
					enclosingMark = (Mark*)TlsGetValue(markTlsIndex);
					TlsSetValue(markTlsIndex, this);
				}
			}

#ifdef RBX_PROFILING_MARK_NOINLINE
			__declspec(noinline)
#endif
			~Mark()
			{
				if (markTlsIndex)
				{
					TlsSetValue(markTlsIndex, enclosingMark);
					double wallTimeElapsed = G3D::System::getLocalTime() - startTime;
					section.log(frameTick, wallTimeElapsed);
					if (enclosingMark && &enclosingMark->section != &section && &enclosingMark->section != section.parent)
						enclosingMark->startTime += wallTimeElapsed;
				}
			}
		};
	}
}
