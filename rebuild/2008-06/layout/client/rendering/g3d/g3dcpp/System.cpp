// =============================================================================
// System.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/System.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#line 1 ".\\G3Dcpp\\System.cpp"
/**
  @file System.cpp

  @maintainer Morgan McGuire, matrix@graphics3d.com

  Note: every routine must call init() first.

  There are two kinds of detection used in this file.  At compile
  time, the _MSC_VER #define is used to determine whether x86 assembly
  can be used at all.  At runtime, processor detection is used to
  determine if we can safely call the routines that use that assembly.

  @cite Rob Wyatt http://www.gamasutra.com/features/wyatts_world/19990709/processor_detection_01.htm
  @cite Benjamin Jurke http://www.flipcode.com/cgi-bin/msg.cgi?showThread=COTD-ProcessorDetectionClass&forum=cotd&id=-1
  @cite Michael Herf http://www.stereopsis.com/memcpy.html

  @created 2003-01-25
  @edited  2006-05-17
 */

#include "G3D/platform.h"
#include "G3D/System.h"
#include "G3D/debug.h"
#include "G3D/g3derror.h"
#include "G3D/fileutils.h"
#include "G3D/TextOutput.h"
#include "G3D/G3DGameUnits.h"
#include "G3D/Crypto.h"

#ifdef G3D_WIN32

	#include <conio.h>
	#include <sys/timeb.h>
#   include "G3D/RegistryUtil.h"

#elif defined(G3D_LINUX)

	#include <stdlib.h>
	#include <stdio.h>
	#include <errno.h>
	#include <sys/types.h>
	#include <sys/select.h>
	#include <termios.h>
	#include <stropts.h>
	#include <unistd.h>
	#include <sys/ioctl.h>
	#include <sys/time.h>
	#include <pthread.h>

#elif defined(G3D_OSX)

	#include <stdlib.h>
	#include <stdio.h>
	#include <errno.h>
	#include <sys/types.h>
	#include <sys/select.h>
	#include <termios.h>
	#include <unistd.h>
	#include <sys/time.h>
	#include <pthread.h>

	#include <sstream>
	#include <CoreServices/CoreServices.h>
#endif

#if defined(SSE)
	#include <xmmintrin.h>
#include <G3D/System.h>
#include <string>
#include <intrin.h>
#include <boost/bind.hpp>
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "ViewG3D2008/ViewG3D2008.h"
#include <windows.h>
#include <string.h>
#include <math.h>
#include <time.h>
#endif

namespace G3D
{

uint32 crc32(const void* byte, size_t numBytes) {
	return Crypto::crc32(byte, numBytes);
}

std::string demoFindData(bool errorIfNotFound) {

	// Directories that might contain the data
	Array<std::string> potential;

	// Look back up the directory tree
	std::string x = "../";
	std::string f = "";
	for (int i = 0; i < 6; ++i) {
		potential.append(f);
		f = f + x;
	}

	// Hard-code in likely install directories
	int ver = G3D_VER;
	std::string lname = format("g3d-%d_%02d", ver / 10000, (ver / 100) % 100);

	if (G3D_VER % 10 != 0) {
		lname = lname + format("-b%02d/", ver % 100);
	} else {
		lname = lname + "/";
	}

	std::string lpath = "libraries/" + lname;
	#ifdef G3D_WIN32
		potential.append(std::string("c:/") + lpath);
		potential.append(std::string("d:/") + lpath);
		potential.append(std::string("e:/") + lpath);
		potential.append(std::string("f:/") + lpath);
		potential.append(std::string("g:/") + lpath);
		potential.append(std::string("x:/") + lpath);
		potential.append(std::string("c:/users/morgan/data/"));
	#else
		potential.append(std::string("/course/cs224/") + lpath);
		potential.append(std::string("/map/gfx0/common/games/") + lpath);
	#endif

	// Scan all potentials for the font directory
	for (int p = 0; p < potential.size();  ++p) {
		std::string path = potential[p];
		if (fileExists(path + "data") && fileExists(path + "data/font")) {
			return path + "data/";
		}
	}

	if (errorIfNotFound) {
		const char* choice[] = {"Exit"};

		prompt("Demo Error", "The demo could not locate the data directory.  "
			"The data is required to run this demo.  If you have not downloaded "
			"the data zipfile, get it from http://g3d-cpp.sf.net.  If you have "
			"downloaded it, it needs to be no more than 4 directories above the "
			"demo directory.", choice, 1, true);
	}

	return "";
}

static int                                      _CPUSpeed           = 0;
static bool                                     _rdtsc              = false;
static bool                                     _mmx                = false;
static bool                                     _sse                = false;
static bool                                     _sse2               = false;
static bool                                     _3dnow              = false;
static char                                     _cpuVendorCstr[1024] = {'U', 'n', 'k', 'n', 'o', 'w', 'n', '\0'};
static bool                                     _cpuID              = false;
static G3DEndian                                _machineEndian      = G3D_LITTLE_ENDIAN;
static char                                     _cpuArchCstr[1024];
static char                                     _operatingSystemCstr[1024];

#ifdef G3D_WIN32
/** Used by getTick() for timing */
static LARGE_INTEGER                            _start;
static LARGE_INTEGER                            _counterFrequency;
#else
static struct timeval                           _start;
#endif

static char                                     versionCstr[1024];
System::OutOfMemoryCallback                     System::outOfMemoryCallback = NULL;

#ifdef G3D_OSX
	long System::m_OSXCPUSpeed;
	double System::m_secondsPerNS;
#endif

/** The Real-World time of System::getTick() time 0.  Set by initTime */
static RealTime             realWorldGetTickTime0;

static int               maxSupportedCPUIDLevel = 0;
static int            maxSupportedExtendedLevel = 0;

#define checkBit(var, bit)   ((var & (1 << bit)) ? true : false)

/** Checks if the CPUID command is available on the processor (called from init) */
static void checkForCPUID();

/** ReadRead the standard processor extensions.  Called from init(). */
static void getStandardProcessorExtensions();

/** Called from init */
static void initTime();

bool System::hasCPUID() {
	init();
	return _cpuID;
}

bool System::hasRDTSC() {
	init();
	return _rdtsc;
}

bool System::hasSSE() {
	init();
	return _sse;
}

bool System::hasSSE2() {
	init();
	return _sse2;
}

bool System::hasMMX() {
	init();
	return _mmx;
}

bool System::has3DNow() {
	init();
	return _3dnow;
}

const std::string& System::cpuVendor() {
	init();
	static const std::string _cpuVendor = _cpuVendorCstr;
	return _cpuVendor;
}

G3DEndian System::machineEndian() {
	init();
	return _machineEndian;
}

const std::string& System::operatingSystem() {
	init();
	static const std::string _operatingSystem =_operatingSystemCstr;
	return _operatingSystem;
}

const std::string& System::cpuArchitecture() {
	init();
	static const std::string _cpuArch = _cpuArchCstr;
	return _cpuArch;
}

const std::string& System::build() {
	const static std::string b =
#   ifdef _DEBUG
		"Debug";
#   else
		"Release";
#   endif

	return b;
}

const std::string& System::version() {
	init();

	static const std::string _version = versionCstr;
	return _version;
}

void System::init() {
	// Cannot use most G3D data structures or utility functions in here because
	// they are not initialized.

	static bool initialized = false;

	if (initialized) {
		return;
	}

	initialized = true;

	if ((G3D_VER % 100) != 0) {
		sprintf(versionCstr, "G3D %d.%02d beta %d",
			G3D_VER / 10000,
			(G3D_VER / 100) % 100,
			G3D_VER % 100);
	} else {
		sprintf(versionCstr, "G3D %d.%02d",
			G3D_VER / 10000,
			(G3D_VER / 100) % 100);
	}

	unsigned long eaxreg, ebxreg, ecxreg, edxreg;
	eaxreg = ebxreg = ecxreg = edxreg = 0;

	// First of all we check if the CPUID command is available
	checkForCPUID();

	// Figure out if this machine is little or big endian.
	{
		int32 a = 1;
		if (*(uint8*)&a == 1) {
			_machineEndian = G3D_LITTLE_ENDIAN;
		} else {
			_machineEndian = G3D_BIG_ENDIAN;
		}
	}

	if (_cpuID) {
		// Process the CPUID information

		// We read the standard CPUID level 0x00000000 which should
		// be available on every x86 processor.  This fills out
		// a string with the processor vendor tag.
		#ifdef _MSC_VER
			__asm {
				push eax
				push ebx
				push ecx
				push edx
				mov eax, 0
				cpuid
				mov eaxreg, eax
				mov ebxreg, ebx
				mov edxreg, edx
				mov ecxreg, ecx
				pop edx
				pop ecx
				pop ebx
				pop eax
			}
		#elif defined(__GNUC__) && defined(i386)
			asm (
				"movl $0, %%eax \n"
				"cpuid          \n"
				"movl %%eax, %0 \n"
				"movl %%ebx, %1 \n"
				"movl %%ecx, %2 \n"
				"movl %%edx, %3 \n"
				:
				"=m" (eaxreg),
				"=m" (ebxreg),
				"=m" (ecxreg),
				"=m" (edxreg)
				:
				// No inputs
				:
				"%eax","%ebx","%ecx","%edx" );
		#else
			ebxreg = 0;
			edxreg = 0;
			ecxreg = 0;
		#endif

		// Then we connect the single register values to the vendor string
		*((unsigned long *) _cpuVendorCstr)       = ebxreg;
		*((unsigned long *) (_cpuVendorCstr + 4)) = edxreg;
		*((unsigned long *) (_cpuVendorCstr + 8)) = ecxreg;
		_cpuVendorCstr[12] = '\0';

		// We can also read the max. supported standard CPUID level
		maxSupportedCPUIDLevel = eaxreg & 0xFFFF;

		// Then we read the ext. CPUID level 0x80000000
		#ifdef _MSC_VER
			__asm {
				push eax
				push ebx
				push ecx
				push edx
				mov eax, 0x80000000
				cpuid
				mov eaxreg, eax
				pop edx
				pop ecx
				pop ebx
				pop eax
			}
		#elif defined(__GNUC__) && defined(i386)
			asm (
				"movl $0x80000000, %%eax \n"
				"cpuid                   \n"
				"movl %%eax, %0          \n"
				:
				"=m" (eaxreg)
				:
				// No inputs
				:
				"%eax", "%ebx", "%ecx", "%edx" );
		#else
			eaxreg = 0;
		#endif

		// ...to check the max. supported extended CPUID level
		maxSupportedExtendedLevel = eaxreg;

		// Then we switch to the specific processor vendors.
		// Fill out _cpuArch based on this information.  It will
		// be overwritten by the next block of code on Windows,
		// but on Linux will stand.
		switch (ebxreg) {
		case 0x756E6547:        // GenuineIntel
			strcpy(_cpuArchCstr, "Intel Processor");
			break;

		case 0x68747541:        // AuthenticAMD
			strcpy(_cpuArchCstr, "AMD Processor");
			break;

		case 0x69727943:        // CyrixInstead
			strcpy(_cpuArchCstr, "Cyrix Processor");
			break;

		default:
			strcpy(_cpuArchCstr, "Unknown Processor Vendor");
			break;
		}
	}

	#ifdef G3D_WIN32
		SYSTEM_INFO systemInfo;
		GetSystemInfo(&systemInfo);
		char* arch;
		switch (systemInfo.wProcessorArchitecture) {
		case PROCESSOR_ARCHITECTURE_INTEL:
			arch = "Intel";
			break;

		case PROCESSOR_ARCHITECTURE_MIPS:
			arch = "MIPS";
			break;

		case PROCESSOR_ARCHITECTURE_ALPHA:
			arch = "Alpha";
			break;

		case PROCESSOR_ARCHITECTURE_PPC:
			arch = "Power PC";
			break;

		default:
			arch = "Unknown";
		}

		uint32 maxAddr = (uint32)systemInfo.lpMaximumApplicationAddress;
		sprintf(_cpuArchCstr, "%d x %d-bit %s processor",
					systemInfo.dwNumberOfProcessors,
					(int)(::log((double)maxAddr) / ::log(2.0) + 2.0),
					arch);

		OSVERSIONINFO osVersionInfo;
		osVersionInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
		bool success = GetVersionEx(&osVersionInfo) != 0;

		if (success) {
			sprintf(_operatingSystemCstr, "Windows %d.%d build %d Platform %d %s",
				osVersionInfo.dwMajorVersion,
				osVersionInfo.dwMinorVersion,
				osVersionInfo.dwBuildNumber,
				osVersionInfo.dwPlatformId,
				osVersionInfo.szCSDVersion);
		} else {
			strcpy(_operatingSystemCstr, "Windows");
		}

	#elif defined(G3D_LINUX)

		{
			// Shell out to the 'uname' command

			FILE* f = popen("uname -a", "r");

			int len = 100;
			char* r = (char*)::malloc(len * sizeof(char));
			fgets(r, len, f);
			// Remove trailing newline
			if (r[strlen(r) - 1] == '\n') {
				r[strlen(r) - 1] = '\0';
			}
			fclose(f);

			strcpy(_operatingSystemCstr, r);
			::free(r);
		}

	#elif defined(G3D_OSX)

		//Operating System:
		SInt32 macVersion;
		Gestalt(gestaltSystemVersion, &macVersion);

		int major = (macVersion >> 8) & 0xFF;
		int minor = (macVersion >> 4) & 0xF;
		int revision = macVersion & 0xF;

		sprintf(_operatingSystemCstr, "OS X %x.%x.%x", major, minor, revision);

		//Clock Cycle Timing Information:
		Gestalt('pclk', &System::m_OSXCPUSpeed);
		_CPUSpeed = iRound((double)m_OSXCPUSpeed / (1024 * 1024));
		m_secondsPerNS = 1.0 / 1.0e9;

		//System Architecture:
		SInt32 CPUtype;
		Gestalt('cpuf', &CPUtype);
		switch (CPUtype){
		case 0x0108:
			strcpy(_cpuArchCstr, "PPC G3");
			strcpy(_cpuVendorCstr, "Motorola");
			break;
		case 0x010C:
			strcpy(_cpuArchCstr, "PPC G4");
			strcpy(_cpuVendorCstr, "Motorola");
			break;
		case 0x0139:
			strcpy(_cpuArchCstr, "PPC G5");
			strcpy(_cpuVendorCstr, "IBM");
			break;
		}

	#endif

	initTime();

	getStandardProcessorExtensions();
}

void checkForCPUID() {
	unsigned long bitChanged = 0;

	// We've to check if we can toggle the flag register bit 21.
	// If we can't the processor does not support the CPUID command.

#   ifdef _MSC_VER
		__asm {
				push eax
				push ebx
				pushfd
				pushfd
				pop   eax
				mov   ebx, eax
				xor   eax, 0x00200000
				push  eax
				popfd
				pushfd
				pop   eax
				popfd
				xor   eax, ebx
				mov   bitChanged, eax
				pop ebx
				pop eax
		}

#    elif defined(__GNUC__) && defined(i386)
		// Linux
		__asm__ (
"        pushfl                      # Get original EFLAGS             \n"
"        pushfl                                                        \n"
"        popl    %%eax                                                 \n"
"        movl    %%eax, %%ecx                                          \n"
"        xorl    $0x200000, %%eax    # Flip ID bit in EFLAGS           \n"
"        pushl   %%eax               # Save new EFLAGS value on stack  \n"
"        popfl                       # Replace current EFLAGS value    \n"
"        pushfl                      # Get new EFLAGS                  \n"
"        popl    %%eax               # Store new EFLAGS in EAX         \n"
"        popfl                                                         \n"
"        xorl    %%ecx, %%eax        # Can not toggle ID bit,          \n"
"        movl    %%eax, %0           # We have CPUID support           \n"
		: "=m" (bitChanged)
		: // No inputs
		: "%eax", "%ecx"
		);

#    else
       // Unknown architecture
		_cpuID = false;
#    endif

	_cpuID = ((bitChanged) ? true : false);
}

void getStandardProcessorExtensions() {
	if (! _cpuID) {
		return;
	}

	unsigned long features;

	// Invoking CPUID with '1' in EAX fills out edx with a bit string.
	// The bits of this value indicate the presence or absence of
	// useful processor features.
	#ifdef _MSC_VER
		// Windows

			__asm {
			push eax
			push ebx
			push ecx
			push edx
					mov eax, 1
					cpuid
					mov features, edx
			pop edx
			pop ecx
			pop ebx
			pop eax
			}

	#elif defined(__GNUC__) && defined(i386)
		// Linux
		__asm__ (
				"movl    $1, %%eax                                                 \n"
				"cpuid                       # Get family/model/stepping/features  \n"
				"movl    %%edx, %0                                                 \n"
				:
				"=m" (features)
				:
				// No inputs
				:
				"%eax", "%ebx", "%ecx", "%edx" );

	#else
		// Other
		features = 0;
	#endif

		// FPU_FloatingPointUnit                                                        = checkBit(features, 0);
		// VME_Virtual8086ModeEnhancements                                      = checkBit(features, 1);
		// DE_DebuggingExtensions                                                       = checkBit(features, 2);
		// PSE_PageSizeExtensions                                                       = checkBit(features, 3);
		// TSC_TimeStampCounter                                                         = checkBit(features, 4);
		// MSR_ModelSpecificRegisters                                           = checkBit(features, 5);
		// PAE_PhysicalAddressExtension                                         = checkBit(features, 6);
		// MCE_MachineCheckException                                            = checkBit(features, 7);
		// CX8_COMPXCHG8B_Instruction                                           = checkBit(features, 8);
		// APIC_AdvancedProgrammableInterruptController         = checkBit(features, 9);
		// APIC_ID                                                                                      = (ebxreg >> 24) & 0xFF;
		// SEP_FastSystemCall                                                           = checkBit(features, 11);
		// MTRR_MemoryTypeRangeRegisters                                        = checkBit(features, 12);
		// PGE_PTE_GlobalFlag                                                           = checkBit(features, 13);
		// MCA_MachineCheckArchitecture                                         = checkBit(features, 14);
		// CMOV_ConditionalMoveAndCompareInstructions           = checkBit(features, 15);

	// (According to SDL)
		_rdtsc                                                                  = checkBit(features, 16);

		// PSE36_36bitPageSizeExtension                                         = checkBit(features, 17);
		// PN_ProcessorSerialNumber                                                     = checkBit(features, 18);
		// CLFSH_CFLUSH_Instruction                                                     = checkBit(features, 19);
		// CLFLUSH_InstructionCacheLineSize                                     = (ebxreg >> 8) & 0xFF;
		// DS_DebugStore                                                                        = checkBit(features, 21);
		// ACPI_ThermalMonitorAndClockControl                           = checkBit(features, 22);
		_mmx                                                                                            = checkBit(features, 23);
		// FXSR_FastStreamingSIMD_ExtensionsSaveRestore         = checkBit(features, 24);
		_sse                                                                                            = checkBit(features, 25);
		_sse2                                                                                           = checkBit(features, 26);
		// SS_SelfSnoop                                                                         = checkBit(features, 27);
		// HT_HyperThreading                                                            = checkBit(features, 28);
		// HT_HyterThreadingSiblings = (ebxreg >> 16) & 0xFF;
		// TM_ThermalMonitor                                                            = checkBit(features, 29);
		// IA64_Intel64BitArchitecture                                          = checkBit(features, 30);
		_3dnow                                              = checkBit(features, 31);
}

#undef checkBit

#if defined(SSE)

// Copy in 128 bytes chunks, where each chunk contains 8*float32x4 = 8 * 4 * 4 bytes = 128 bytes
//
//
void memcpySSE2(void* dst, const void* src, int nbytes) {
	int remainingBytes = nbytes;

	if (nbytes > 128) {

		// Number of chunks
		int N = nbytes / 128;

		float* restrict d = (float*)dst;
		const float* restrict s = (const float*)src;

		// Finish when the destination pointer has moved 8N elements
		float* stop = d + (N * 8 * 4);

		while (d < stop) {
			// Inner loop unrolled 8 times
			const __m128 r0 = _mm_loadu_ps(s);
			const __m128 r1 = _mm_loadu_ps(s + 4);
			const __m128 r2 = _mm_loadu_ps(s + 8);
			const __m128 r3 = _mm_loadu_ps(s + 12);
			const __m128 r4 = _mm_loadu_ps(s + 16);
			const __m128 r5 = _mm_loadu_ps(s + 20);
			const __m128 r6 = _mm_loadu_ps(s + 24);
			const __m128 r7 = _mm_loadu_ps(s + 28);

			_mm_storeu_ps(d, r0);
			_mm_storeu_ps(d + 4, r1);
			_mm_storeu_ps(d + 8, r2);
			_mm_storeu_ps(d + 12, r3);
			_mm_storeu_ps(d + 16, r4);
			_mm_storeu_ps(d + 20, r5);
			_mm_storeu_ps(d + 24, r6);
			_mm_storeu_ps(d + 28, r7);

			s += 32;
			d += 32;
		}

		remainingBytes -= N * 8 * 4 * 4;
	}

	if (remainingBytes > 0) {
		// Memcpy the rest
		memcpy((uint8*)dst + (nbytes - remainingBytes), (const uint8*)src + (nbytes - remainingBytes), remainingBytes);
	}
}
#else

	// Fall back to memcpy
	void memcpySSE2(void *dst, const void *src, int nbytes) {
		memcpy(dst, src, nbytes);
	}

#endif

#if defined(G3D_WIN32) && defined(SSE)
/** Michael Herf's fast memcpy */
void memcpyMMX(void* dst, const void* src, int nbytes) {
	int remainingBytes = nbytes;

	if (nbytes > 64) {
			_asm {
					mov esi, src
					mov edi, dst
					mov ecx, nbytes
					shr ecx, 6 // 64 bytes per iteration

	loop1:
					movq mm1,  0[ESI] // Read in source data
					movq mm2,  8[ESI]
					movq mm3, 16[ESI]
					movq mm4, 24[ESI]
					movq mm5, 32[ESI]
					movq mm6, 40[ESI]
					movq mm7, 48[ESI]
					movq mm0, 56[ESI]

					movntq  0[EDI], mm1 // Non-temporal stores
					movntq  8[EDI], mm2
					movntq 16[EDI], mm3
					movntq 24[EDI], mm4
					movntq 32[EDI], mm5
					movntq 40[EDI], mm6
					movntq 48[EDI], mm7
					movntq 56[EDI], mm0

					add esi, 64
					add edi, 64
					dec ecx
					jnz loop1

					emms
			}
			remainingBytes -= ((nbytes >> 6) << 6);
	}

	if (remainingBytes > 0) {
		// Memcpy the rest
		memcpy((uint8*)dst + (nbytes - remainingBytes), (const uint8*)src + (nbytes - remainingBytes), remainingBytes);
	}
}

#else
	// Fall back to memcpy
	void memcpyMMX(void *dst, const void *src, int nbytes) {
		memcpy(dst, src, nbytes);
	}

#endif

void System::memcpy(void* dst, const void* src, size_t numBytes) {
	if (System::hasSSE2() && System::hasMMX()) {
		G3D::memcpyMMX(dst, src, numBytes);
	} else if (System::hasSSE() && System::hasMMX()) {
		G3D::memcpyMMX(dst, src, numBytes);
	} else {
		::memcpy(dst, src, numBytes);
	}
}

/** Michael Herf's fastest memset. n32 must be filled with the same
    character repeated. */
#if defined(G3D_WIN32) && defined(SSE)

// On x86 processors, use MMX
void memfill(void *dst, int n32, unsigned long i) {

	int originalSize = i;
	int bytesRemaining = i;

	if (i > 16) {

		bytesRemaining = i % 16;
		i -= bytesRemaining;
				__asm {
						movq mm0, n32
						punpckldq mm0, mm0
						mov edi, dst

				loopwrite:

						movntq 0[edi], mm0
						movntq 8[edi], mm0

						add edi, 16
						sub i, 16
						jg loopwrite

						emms
				}
	}

	if (bytesRemaining > 0) {
		::memset((uint8*)dst + (originalSize - bytesRemaining), n32, bytesRemaining);
	}
}

#else

// For non x86 processors, we fall back to the standard memset
void memfill(void *dst, int n32, unsigned long i) {
	::memset(dst, n32, i);
}

#endif

void System::memset(void* dst, uint8 value, size_t numBytes) {
	if (System::hasSSE() && System::hasMMX()) {
		uint32 v = value;
		v = v + (v << 8) + (v << 16) + (v << 24);
		G3D::memfill(dst, v, numBytes);
	} else {
		::memset(dst, value, numBytes);
	}
}

std::string System::currentProgramFilename() {
	char filename[2048];

	#ifdef G3D_WIN32
	{
		GetModuleFileName(NULL, filename, sizeof(filename));
	}
	#else
	{
			int ret = readlink("/proc/self/exe", filename, sizeof(filename));

			// In case of an error, leave the handling up to the caller
		if (ret == -1) {
					return "";
		}

		debugAssert((int)sizeof(filename) > ret);

			// Ensure proper NULL termination
			filename[ret] = 0;
	}
	#endif

	return filename;
}

void System::sleep(RealTime t) {

	// Overhead of calling this function.
	static const RealTime OVERHEAD = .000006;

	RealTime now = getTick();
	RealTime wakeupTime = now + t - OVERHEAD;

	RealTime remainingTime = wakeupTime - now;
	RealTime sleepTime = 0;

	while (remainingTime > 0) {

		if (remainingTime > 0.001) {
			// Safe to use Sleep with a time... sleep for half the remaining time
			sleepTime = max(remainingTime * .5, 0.0005);
		} else if (remainingTime > 0.0001) {
			// Safe to use Sleep with a zero time;
			// causes the program to yield only
			// the current time slice, and then return.
			sleepTime = 0;
		} else {
			// Not safe to use Sleep; busy wait
			sleepTime = -1;
		}

		if (sleepTime >= 0) {
			#ifdef G3D_WIN32
				// Translate to milliseconds
				Sleep((int)(sleepTime * 1e3));
			#else
				// Translate to microseconds
				usleep((int)(sleepTime * 1e6));
			#endif
		}

		now = getTick();
		remainingTime = wakeupTime - now;
	}
}

void System::consoleClearScreen() {
	#ifdef G3D_WIN32
		system("cls");
	#else
		system("clear");
	#endif
}

bool System::consoleKeyPressed() {
	#ifdef G3D_WIN32

		return _kbhit() != 0;

	#else

		static const int STDIN = 0;
		static bool initialized = false;

		if (! initialized) {
			// Use termios to turn off line buffering
			termios term;
			tcgetattr(STDIN, &term);
			term.c_lflag &= ~ICANON;
			tcsetattr(STDIN, TCSANOW, &term);
			setbuf(stdin, NULL);
			initialized = true;
		}

		#ifdef G3D_LINUX

			int bytesWaiting;
			ioctl(STDIN, FIONREAD, &bytesWaiting);
			return bytesWaiting;

		#else

			timeval timeout;
			fd_set rdset;

			FD_ZERO(&rdset);
			FD_SET(STDIN, &rdset);
			timeout.tv_sec  = 0;
			timeout.tv_usec = 0;

			return select(STDIN + 1, &rdset, NULL, NULL, &timeout);
		#endif
	#endif
}

int System::consoleReadKey() {
	#ifdef G3D_WIN32
		return _getch();
	#else
		char c;
		read(0, &c, 1);
		return c;
	#endif
}

void initTime() {
	#ifdef G3D_WIN32
		if (QueryPerformanceFrequency(&_counterFrequency)) {
			QueryPerformanceCounter(&_start);
		}

		struct _timeb t;
		_ftime(&t);

		realWorldGetTickTime0 = (RealTime)t.time - t.timezone * G3D::MINUTE + (t.dstflag ? G3D::HOUR : 0);

	#else
		gettimeofday(&_start, NULL);
		// "sse" = "seconds since epoch".  The time
		// function returns the seconds since the epoch
		// GMT (perhaps more correctly called UTC).
		time_t gmt = time(NULL);

		// No call to free or delete is needed, but subsequent
		// calls to asctime, ctime, mktime, etc. might overwrite
		// local_time_vals.
		tm* localTimeVals = localtime(&gmt);

		time_t local = gmt;

		if (localTimeVals) {
			// tm_gmtoff is already corrected for daylight savings.
			local = local + localTimeVals->tm_gmtoff;
		}

		realWorldGetTickTime0 = local;
	#endif
}

RealTime System::getTick() {
	init();
	#ifdef G3D_WIN32
		LARGE_INTEGER now;
		QueryPerformanceCounter(&now);

		return (RealTime)(now.QuadPart - _start.QuadPart) /
				_counterFrequency.QuadPart;
	#else
		// Linux resolution defaults to 100Hz.
		// There is no need to do a separate RDTSC call as gettimeofday
		// actually uses RDTSC when on systems that support it, otherwise
		// it uses the system clock.
		struct timeval now;
		gettimeofday(&now, NULL);

		return (now.tv_sec  - _start.tv_sec) +
               (now.tv_usec - _start.tv_usec) / 1e6;
	#endif
}

RealTime System::getLocalTime() {
	return getTick() + realWorldGetTickTime0;
}

////////////////////////////////////////////////////////////////
class BufferPool {
public:

	/** Only store buffers up to these sizes (in bytes) in each pool->
        Different pools have different management strategies.

        A large block is preallocated for tiny buffers; they are used with
        tremendous frequency.  Other buffers are allocated as demanded.
      */
	enum {tinyBufferSize = 128, smallBufferSize = 1024, medBufferSize = 4096};

	/**
       Most buffers we're allowed to store.
       64000 * 128  = 8 MB (preallocated)
        1024 * 1024 = 1 MB (allocated on demand)
        1024 * 4096 = 4 MB (allocated on demand)
     */
	enum {maxTinyBuffers = 64000, maxSmallBuffers = 1024, maxMedBuffers = 1024};

private:

	class MemBlock {
	public:
		void*           ptr;
		size_t          bytes;

		inline MemBlock() : ptr(NULL), bytes(0) {}
		inline MemBlock(void* p, size_t b) : ptr(p), bytes(b) {}
	};

	MemBlock smallPool[maxSmallBuffers];
	int smallPoolSize;

	MemBlock medPool[maxMedBuffers];
	int medPoolSize;

	/** The tiny pool is a single block of storage into which all tiny
        objects are allocated.  This provides better locality for
        small objects and avoids the search time, since all tiny
        blocks are exactly the same size. */
	void* tinyPool[maxTinyBuffers];
	int tinyPoolSize;

	/** Pointer to the data in the tiny pool */
	void* tinyHeap;

#   ifdef G3D_WIN32
	CRITICAL_SECTION    mutex;
#   else
	pthread_mutex_t     mutex;
#   endif

	/** Provide synchronization between threads */
	void lock() {
#       ifdef G3D_WIN32
			EnterCriticalSection(&mutex);
#       else
			pthread_mutex_lock(&mutex);
#       endif
	}

	void unlock() {
#       ifdef G3D_WIN32
			LeaveCriticalSection(&mutex);
#       else
			pthread_mutex_unlock(&mutex);
#       endif
	}

	/**
     Malloc out of the tiny heap.
     */
	inline void* tinyMalloc(size_t bytes) {
		// Note that we ignore the actual byte size
		// and create a constant size block.
		(void)bytes;
		debugAssert(tinyBufferSize >= bytes);

		void* ptr = NULL;

		if (tinyPoolSize > 0) {
			--tinyPoolSize;
			// Return the last one
			ptr = tinyPool[tinyPoolSize];
		}

		return ptr;
	}

	/** Returns true if this is a pointer into the tiny heap. */
	bool inTinyHeap(void* ptr) {
		return (ptr >= tinyHeap) &&
               (ptr < (uint8*)tinyHeap + maxTinyBuffers * tinyBufferSize);
	}

	void tinyFree(void* ptr) {
		debugAssert(tinyPoolSize < maxTinyBuffers);

		// Put the pointer back into the free list
		tinyPool[tinyPoolSize] = ptr;
		++tinyPoolSize;

	}

	void flushPool(MemBlock* pool, int& poolSize) {
		for (int i = 0; i < poolSize; ++i) {
			::free(pool->ptr);
			pool->ptr = NULL;
			pool->bytes = 0;
		}
		poolSize = 0;
	}

	/**  Allocate out of a specific pool->  Return NULL if no suitable
         memory was found.

         */
	void* malloc(MemBlock* pool, int& poolSize, size_t bytes) {

		// OPT: find the smallest block that satisfies the request.

		// See if there's something we can use in the buffer pool->
		// Search backwards since usually we'll re-use the last one.
		for (int i = (int)poolSize - 1; i >= 0; --i) {
			if (pool[i].bytes >= bytes) {
				// We found a suitable entry in the pool->

				// No need to offset the pointer; it is already offset
				void* ptr = pool[i].ptr;

				// Remove this element from the pool
				--poolSize;
				pool[i] = pool[poolSize];

				return ptr;
			}
		}

		return NULL;
	}

public:

	/** Count of memory allocations that have occurred. */
	int totalMallocs;
	int mallocsFromTinyPool;
	int mallocsFromSmallPool;
	int mallocsFromMedPool;

	/** Amount of memory currently allocated (according to the application).
        This does not count the memory still remaining in the buffer pool,
        but does count extra memory required for rounding off to the size
        of a buffer.
        Primarily useful for detecting leaks.*/
	// TODO: make me an atomic int!
	int bytesAllocated;

	BufferPool() {
		totalMallocs         = 0;

		mallocsFromTinyPool  = 0;
		mallocsFromSmallPool = 0;
		mallocsFromMedPool   = 0;

		bytesAllocated       = true;

		tinyPoolSize         = 0;
		tinyHeap             = NULL;

		smallPoolSize        = 0;

		medPoolSize          = 0;

		// Initialize the tiny heap as a bunch of pointers into one
		// pre-allocated buffer.
		tinyHeap = ::malloc(maxTinyBuffers * tinyBufferSize);
		for (int i = 0; i < maxTinyBuffers; ++i) {
			tinyPool[i] = (uint8*)tinyHeap + (tinyBufferSize * i);
		}
		tinyPoolSize = maxTinyBuffers;

#       ifdef G3D_WIN32
			InitializeCriticalSection(&mutex);
#       else
			pthread_mutex_init(&mutex, NULL);
#       endif
	}

	~BufferPool() {
		::free(tinyHeap);
#       ifdef G3D_WIN32
			DeleteCriticalSection(&mutex);
#       else
			// No destruction on pthreads
#       endif
	}

	void* realloc(void* ptr, size_t bytes) {
		if (ptr == NULL) {
			return malloc(bytes);
		}

		if (inTinyHeap(ptr)) {
			if (bytes <= tinyBufferSize) {
				// The old pointer actually had enough space.
				return ptr;
			} else {
				// Free the old pointer and malloc

				void* newPtr = malloc(bytes);
				System::memcpy(newPtr, ptr, tinyBufferSize);
				tinyFree(ptr);
				return newPtr;

			}
		} else {
			// In one of our heaps.

			// See how big the block really was
			size_t realSize = ((uint32*)ptr)[-1];
			if (bytes <= realSize) {
				// The old block was big enough.
				return ptr;
			}

			// Need to reallocate
			void* newPtr = malloc(bytes);
			System::memcpy(newPtr, ptr, realSize);
			free(ptr);
			return newPtr;
		}
	}

	void* malloc(size_t bytes) {
		lock();
		++totalMallocs;

		if (bytes <= tinyBufferSize) {

			void* ptr = tinyMalloc(bytes);

			if (ptr) {
				++mallocsFromTinyPool;
				unlock();
				return ptr;
			}

		}

		// Failure to allocate a tiny buffer is allowed to flow
		// through to a small buffer
		if (bytes <= smallBufferSize) {

			void* ptr = malloc(smallPool, smallPoolSize, bytes);

			if (ptr) {
				++mallocsFromSmallPool;
				unlock();
				return ptr;
			}

		} else  if (bytes <= medBufferSize) {
			// Note that a small allocation failure does *not* fall
			// through into a medium allocation because that would
			// waste the medium buffer's resources.

			void* ptr = malloc(medPool, medPoolSize, bytes);

			if (ptr) {
				++mallocsFromMedPool;
				unlock();
				return ptr;
			}
		}

		bytesAllocated += 4 + bytes;
		unlock();

		// Heap allocate

		// Allocate 4 extra bytes for our size header (unfortunate,
		// since malloc already added its own header).
		void* ptr = ::malloc(bytes + 4);

		if (ptr == NULL) {
			// Flush memory pools to try and recover space
			flushPool(smallPool, smallPoolSize);
			flushPool(medPool, medPoolSize);
			ptr = ::malloc(bytes + 4);
		}

		if (ptr == NULL) {
			if ((System::outOfMemoryCallback != NULL) &&
				(System::outOfMemoryCallback(bytes + 4, true) == true)) {
				// Re-attempt the malloc
				ptr = ::malloc(bytes + 4);
			}
		}

		if (ptr == NULL) {
			if (System::outOfMemoryCallback != NULL) {
				// Notify the application
				System::outOfMemoryCallback(bytes + 4, false);
			}
			return NULL;
		}

		*(uint32*)ptr = bytes;

		return (uint8*)ptr + 4;
	}

	void free(void* ptr) {
		if (ptr == NULL) {
			// Free does nothing on null pointers
			return;
		}

		debugAssert(isValidPointer(ptr));

		if (inTinyHeap(ptr)) {
			lock();
			tinyFree(ptr);
			unlock();
			return;
		}

		uint32 bytes = ((uint32*)ptr)[-1];

		lock();
		if (bytes <= smallBufferSize) {
			if (smallPoolSize < maxSmallBuffers) {
				smallPool[smallPoolSize] = MemBlock(ptr, bytes);
				++smallPoolSize;
				unlock();
				return;
			}
		} else if (bytes <= medBufferSize) {
			if (medPoolSize < maxMedBuffers) {
				medPool[medPoolSize] = MemBlock(ptr, bytes);
				++medPoolSize;
				unlock();
				return;
			}
		}
		bytesAllocated -= bytes + 4;
		unlock();

		// Free; the buffer pools are full or this is too big to store.
		::free((uint8*)ptr - 4);
	}

	std::string performance() const {
		if (totalMallocs > 0) {
			int pooled = mallocsFromTinyPool +
                         mallocsFromSmallPool +
                         mallocsFromMedPool;

			int total = totalMallocs;

			return format("malloc performance: %5.1f%% <= %db, %5.1f%% <= %db, "
                          "%5.1f%% <= %db, %5.1f%% > %db",
                          100.0 * mallocsFromTinyPool  / total,
                          BufferPool::tinyBufferSize,
                          100.0 * mallocsFromSmallPool / total,
                          BufferPool::smallBufferSize,
                          100.0 * mallocsFromMedPool   / total,
                          BufferPool::medBufferSize,
                          100.0 * (1.0 - (double)pooled / total),
                          BufferPool::medBufferSize);
		} else {
			return "No System::malloc calls made yet.";
		}
	}

	std::string status() const {
		return format("preallocated shared buffers: %5d/%d x %db",
			maxTinyBuffers - tinyPoolSize, maxTinyBuffers, tinyBufferSize);
	}
};

// Dynamically allocated because we need to ensure that
// the buffer pool is still around when the last global variable
// is deallocated.
static BufferPool* bufferpool = NULL;

std::string System::mallocPerformance() {
#ifndef NO_BUFFERPOOL
	return bufferpool->performance();
#else
	return "NO_BUFFERPOOL";
#endif
}

std::string System::mallocStatus() {
#ifndef NO_BUFFERPOOL
	return bufferpool->status();
#else
	return "NO_BUFFERPOOL";
#endif
}

void System::resetMallocPerformanceCounters() {
#ifndef NO_BUFFERPOOL
	bufferpool->totalMallocs         = 0;
	bufferpool->mallocsFromMedPool   = 0;
	bufferpool->mallocsFromSmallPool = 0;
	bufferpool->mallocsFromTinyPool  = 0;
#endif
}

#ifndef NO_BUFFERPOOL
inline void initMem() {
	// Putting the test here ensures that the system is always
	// initialized, even when globals are being allocated.
	static bool initialized = false;
	if (! initialized) {
		bufferpool = new BufferPool();
		initialized = true;
	}
}
#endif

void* System::malloc(size_t bytes) {
#ifndef NO_BUFFERPOOL
	initMem();
	return bufferpool->malloc(bytes);
#else
	return ::malloc(bytes);
#endif
}

void* System::calloc(size_t n, size_t x) {
#ifndef NO_BUFFERPOOL
	void* b = System::malloc(n * x);
	System::memset(b, 0, n * x);
	return b;
#else
	return ::calloc(n, x);
#endif
}

void* System::realloc(void* block, size_t bytes) {
#ifndef NO_BUFFERPOOL
	initMem();
	return bufferpool->realloc(block, bytes);
#else
	return ::realloc(block, bytes);
#endif
}

void System::free(void* p) {
#ifndef NO_BUFFERPOOL
	bufferpool->free(p);
#else
	return ::free(p);
#endif
}

void* System::alignedMalloc(size_t bytes, size_t alignment) {
#line 1514
	alwaysAssertM(isPow2(alignment), "alignment must be a power of 2");
#line 1517

	// We must align to at least a word boundary.
	alignment = iMax(alignment, sizeof(void *));

	// Pad the allocation size with the alignment size and the
	// size of the redirect pointer.
	size_t totalBytes = bytes + alignment + sizeof(void*);

	size_t truePtr = (size_t)System::malloc(totalBytes);

	if (truePtr == 0) {
		// malloc returned NULL
		return NULL;
	}

	debugAssert(isValidHeapPointer((void*)truePtr));
	#ifdef G3D_WIN32
	// The blocks we return will not be valid Win32 debug heap
	// pointers because they are offset
	//  debugAssert(_CrtIsValidPointer((void*)truePtr, totalBytes, TRUE) );
	#endif

	// The return pointer will be the next aligned location (we must at least
	// leave space for the redirect pointer, however).
	size_t  alignedPtr = truePtr + sizeof(void*);

	// 2^n - 1 has the form 1111... in binary.
	uint32 bitMask = (alignment - 1);

	// Advance forward until we reach an aligned location.
	while ((alignedPtr & bitMask) != 0) {
		alignedPtr += sizeof(void*);
	}

	debugAssert(alignedPtr - truePtr + bytes <= totalBytes);

	// Immediately before the aligned location, write the true array location
	// so that we can free it correctly.
	size_t* redirectPtr = (size_t *)(alignedPtr - sizeof(void *));
	redirectPtr[0] = truePtr;

	debugAssert(isValidHeapPointer((void*)truePtr));

	#ifdef G3D_WIN32
		debugAssert( _CrtIsValidPointer((void*)alignedPtr, bytes, TRUE) );
	#endif
	return (void *)alignedPtr;
}

void System::alignedFree(void* _ptr) {
	if (_ptr == NULL) {
		return;
	}

	size_t alignedPtr = (size_t)_ptr;

	// Back up one word from the pointer the user passed in.
	// We now have a pointer to a pointer to the true start
	// of the memory block.
	size_t* redirectPtr = (size_t*)(alignedPtr - sizeof(void *));

	// Dereference that pointer so that ptr = true start
	void* truePtr = (void*)redirectPtr[0];

	debugAssert(isValidHeapPointer((void*)truePtr));
	System::free(truePtr);
}

void System::setEnv(const std::string& name, const std::string& value) {
	std::string cmd = name + "=" + value;
#   ifdef G3D_WIN32
		_putenv(cmd.c_str());
#   else
		// Many linux implementations of putenv expect char*
		putenv(const_cast<char*>(cmd.c_str()));
#   endif
}

const char* System::getEnv(const std::string& name) {
	return getenv(name.c_str());
}

static void var(TextOutput& t, const std::string& name, const std::string& val) {
	t.writeSymbols(name,"=");
	t.writeString(val);
	t.writeNewline();
}

static void var(TextOutput& t, const std::string& name, const bool val) {
	t.writeSymbols(name, "=", val ? "Yes" : "No");
	t.writeNewline();
}

static void var(TextOutput& t, const std::string& name, const int val) {
	t.writeSymbols(name,"=");
	t.writeNumber(val);
	t.writeNewline();
}

void System::describeSystem(
	std::string&        s) {

	TextOutput t;
	describeSystem(t);
	t.commitString(s);
}

void System::describeSystem(
	TextOutput& t) {

	t.writeSymbols("OS", "{");
	t.writeNewline();
	t.pushIndent();
		var(t, "Name", System::operatingSystem());
	t.popIndent();
	t.writeSymbols("}");
	t.writeNewline();
	t.writeNewline();

	t.writeSymbols("CPU", "{");
	t.writeNewline();
	t.pushIndent();
		var(t, "Vendor", System::cpuVendor());
		var(t, "Architecture", System::cpuArchitecture());
		var(t, "hasCPUID", System::hasCPUID());
		var(t, "hasMMX", System::hasMMX());
		var(t, "hasSSE", System::hasSSE());
		var(t, "hasSSE2", System::hasSSE2());
		var(t, "has3DNow", System::has3DNow());
		var(t, "hasRDTSC", System::hasRDTSC());
	t.popIndent();
	t.writeSymbols("}");
	t.writeNewline();
	t.writeNewline();

	t.writeSymbols("G3D", "{");
	t.writeNewline();
	t.pushIndent();
		var(t, "Link version", G3D_VER);
		var(t, "Compile version", System::version());
	t.popIndent();
	t.writeSymbols("}");
	t.writeNewline();
	t.writeNewline();
}

int System::cpuSpeedMHz() {
	return _CPUSpeed;
}

}  // namespace

// ---- merged from System_alignedFree.cpp ----
#pragma intrinsic(_InterlockedDecrement)

namespace RBX {

class ServiceProvider;
struct ServiceAdded;

template<class Owner, class Event> class Listener;

// INFERRED: minimal declaration of the Notifier template used for removeListener
template<class Owner, class Event>
class Notifier
{
public:
    void removeListener(Listener<Owner, Event>* listener) const;
};

// INFERRED: minimal declarations for the base-class destructors
class VerbContainer
{
public:
    virtual ~VerbContainer();
};

class ServiceProvider
{
public:
    virtual ~ServiceProvider();
};

} // namespace RBX

// INFERRED: boost::detail::sp_counted_base layout (vtbl: dtor, dispose, destroy; use_count, weak_count)
struct roc_sp_counted_base
{
    virtual ~roc_sp_counted_base() {}
    virtual void dispose() = 0;
    virtual void destroy() { delete this; }
    long use_count_;
    long weak_count_;
};

static __forceinline void roc_release(roc_sp_counted_base* pi)
{
    if (pi != 0)
    {
        if (_InterlockedDecrement(&pi->use_count_) == 0)
        {
            pi->dispose();
            if (_InterlockedDecrement(&pi->weak_count_) == 0)
                pi->destroy();
        }
    }
}

// vtables written during destruction
extern "C" void* g_008303cc[];
extern "C" void* g_008303c0[];
extern "C" void* g_008303b8[];
extern "C" void* g_008303b0[];
extern "C" void* g_008303a0[];
extern "C" void* g_00830390[];
extern "C" void* g_00830380[];
extern "C" void* g_00830370[];
extern "C" void* g_00830360[];
extern "C" void* g_00830350[];
extern "C" void* g_00830340[];
extern "C" void* g_00830330[];
extern "C" void* g_00830320[];
extern "C" void* g_00830318[];
extern "C" void* g_0083030c[];
extern "C" void* g_00830304[];
extern "C" void* g_008302f8[];

// INFERRED: DataModel-like object; only offsets used here matter
struct DataModelObj
{
    char raw[0x268];
};

#define AT(T, off) (*(T*)((char*)self + (off)))

extern "C" void __fastcall fn_0057ad70(DataModelObj* self, int unusedEdx)
{
    AT(void*, 0x000) = g_008303cc;
    AT(void*, 0x010) = g_008303c0;
    AT(void*, 0x014) = g_008303b8;
    AT(void*, 0x020) = g_008303b0;
    AT(void*, 0x024) = g_008303a0;
    AT(void*, 0x044) = g_00830390;
    AT(void*, 0x064) = g_00830380;
    AT(void*, 0x084) = g_00830370;
    AT(void*, 0x0a4) = g_00830360;
    AT(void*, 0x0c4) = g_00830350;
    AT(void*, 0x130) = g_00830340;
    AT(void*, 0x150) = g_00830330;
    AT(void*, 0x170) = g_00830320;
    AT(void*, 0x1c8) = g_00830318;
    AT(void*, 0x1f0) = g_0083030c;
    AT(void*, 0x1f4) = g_00830304;
    AT(void*, 0x1f8) = g_008302f8;

    // Listener<ServiceProvider,ServiceAdded> sub-object at +0x1f8: unregister from provider
    char* provider = AT(char*, 0x20c);
    if (provider != 0)
    {
        ((RBX::Notifier<RBX::ServiceProvider, RBX::ServiceAdded>*)(provider + 0x170))
            ->removeListener((RBX::Listener<RBX::ServiceProvider, RBX::ServiceAdded>*)((char*)self + 0x1f8));
    }

    roc_release(AT(roc_sp_counted_base*, 0x260));

    ((std::string*)((char*)self + 0x234))->~basic_string();

    roc_release(AT(roc_sp_counted_base*, 0x228));
    roc_release(AT(roc_sp_counted_base*, 0x220));
    roc_release(AT(roc_sp_counted_base*, 0x218));
    roc_release(AT(roc_sp_counted_base*, 0x210));
    roc_release(AT(roc_sp_counted_base*, 0x208));
    roc_release(AT(roc_sp_counted_base*, 0x200));

    ((RBX::VerbContainer*)((char*)self + 0x1c8))->RBX::VerbContainer::~VerbContainer();
    ((RBX::ServiceProvider*)self)->RBX::ServiceProvider::~ServiceProvider();
}

// INFERRED: tail-call thunk; loads member at this+0x2e4 into ecx and jumps to 0x5e9520 (thiscall on that member).
extern "C" void __fastcall fn_005e9520(void* member, int unusedEdx);

struct Fn005a0e30Self {
    char pad[0x2e4];
    void* member;
};

extern "C" void __fastcall fn_005a0e30(Fn005a0e30Self* self, int unusedEdx)
{
    fn_005e9520(self->member, 0);
}

// INFERRED: Each three-word argument is a member-function pointer.
struct MemberPointer {
    void (*function)();
    int adjustment;
    int virtualOffset;
};

extern "C" void fn_005a05c0();
extern "C" void fn_005a5200();
extern "C" void __cdecl fn_007fe0b0();
extern "C" int __cdecl atexit(void (__cdecl*)());
extern "C" char g_009769d8;

extern "C" int __fastcall fn_005a3be0(
    void* self, int unusedEdx, const char* name, const char* category,
    MemberPointer getter, MemberPointer setter, int flags);

extern "C" void __cdecl fn_007f4ea0()
{
    MemberPointer setter = {fn_005a5200, 0, 0};
    MemberPointer getter = {fn_005a05c0, 0, 0};
    fn_005a3be0(&g_009769d8, 0, "CurrentCamera", "Data", getter, setter, 5);
    atexit(fn_007fe0b0);
}

// 005772b0 / 005772e0: boost::bind nullary call operators instantiated by DataModel.cpp
// (bound std::string(*)(std::string) and std::string(*)(std::string, std::string)).

template std::string boost::_bi::bind_t<
    std::string,
    std::string (__cdecl*)(std::string),
    boost::_bi::list1<boost::_bi::value<std::string> > >::operator()();

// INFERRED: 005772e0 calls list2<value<string>,value<string>>::operator() at 00576e50 (registry decorated name)
template std::string boost::_bi::bind_t<
    std::string,
    std::string (__cdecl*)(std::string, std::string),
    boost::_bi::list2<boost::_bi::value<std::string>, boost::_bi::value<std::string> > >::operator()();

// 2008-06 00578ca0 (428 B, ret 4): the DataModel's per-frame step. Picks whether the simulation steps (mode 0/3/4:
// the run object's +0x1b4 == 1; mode 1/2: debug global 00974e61), copies the shared render state (00577690), and runs
// the profiled sub-steps: workspace 005a2580 + run service 005571b0 or the idle 005a0e30, then 00557150.
// All class and member names are INFERRED from call shapes only (no header owns this function yet).
namespace RBX {
    namespace Profiling {
        class CodeProfiler;
        class Mark {
        public:
            Mark(CodeProfiler& profiler, bool enable);   // 005c3f80
            ~Mark();                                      // 005c42d0
        private:
            char storage[24];   // INFERRED: same Mark footprint as 00578e50
        };
    }
    struct RenderArrayState {   // see DataModelRecovery_00578c20.cpp
        char array[0xc];
        bool flagA;
        bool flagB;
    };
}
extern "C" int fn_00574fe0(void* self);                                    // run mode 0..4
extern "C" RBX::RenderArrayState* fn_00577690();                           // shared state static
extern bool g_flag_00974e61;                                               // INFERRED: debug global

struct Fn00578ca0State {   // local copy of the shared state; copy constructor is 00496ef0 (array copy)
    void* data;
    char rest[0x8];
    bool flagA;
    bool flagB;
    Fn00578ca0State(const RBX::RenderArrayState* src);   // 00496ef0
    ~Fn00578ca0State() { G3D::System::alignedFree(data); }
};
struct Fn00578ca0Run { char pad[0x1b4]; int mode; void step(float dt); void idleStep(float dt); };   // 005571b0 / 00557150 (INFERRED)
struct Fn00578ca0Owner {   // object at Self+0x204
    char pad[0x42c];
    RBX::Profiling::CodeProfiler* profilerStep;       // +0x42c
    RBX::Profiling::CodeProfiler* profilerIdle;       // +0x430
    RBX::Profiling::CodeProfiler* profilerRun;        // +0x434
    RBX::Profiling::CodeProfiler* profilerAfter;      // +0x438
    void idle();                                      // 005a0e30
};
extern double __stdcall fn_005a2580(float dt, Fn00578ca0Owner* owner, Fn00578ca0State* state);   // INFERRED: stdcall, double result dropped
struct Fn00578ca0Self {
    char pad0[0x204];
    Fn00578ca0Owner* owner;
    char pad1[0x20c - 0x208];
    Fn00578ca0Run* run;
    void applyRenderState(Fn00578ca0State* s);   // 00578c20
    void frame(float dt);                         // 00578ca0
};
void Fn00578ca0Self::frame(float dt)
{
    bool simulate = false;
    switch (fn_00574fe0(this)) {
    case 0:
    case 3:
    case 4:
        simulate = run->mode == 1;
        break;
    case 1:
    case 2:
        simulate = g_flag_00974e61;
        break;
    }
    RBX::RenderArrayState* shared = fn_00577690();
    Fn00578ca0State state(shared);
    state.flagA = shared->flagA;
    state.flagB = shared->flagB;
    if (g_flag_00974e61)
        applyRenderState(&state);
    if (simulate) {
        {
            RBX::Profiling::Mark mark(*owner->profilerStep, true);
            fn_005a2580(dt, owner, &state);
        }
        {
            RBX::Profiling::Mark mark(*owner->profilerRun, true);
            run->step(dt);
        }
    } else {
        RBX::Profiling::Mark mark(*owner->profilerIdle, true);
        owner->idle();
    }
    {
        RBX::Profiling::Mark mark(*owner->profilerAfter, true);
        run->idleStep(dt);
    }
}

// 2008-06 0057a6c0 (239 B, ret 4): DataModel adorn/render pass. Counts the pass (+0x250), lets the owner's adorn sink
// (+0x204 -> +0x1a0, vtable slot 3) and the JointsService bucket render the adorn, optionally the second sink
// (+0x3b0 -> +4), then - only when both debug globals are set - collects the per-process render state (00578c20) into
// a local array and hands it to 00608890. Names INFERRED from call shapes only.
struct Adorn;
struct IAdornSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void render(Adorn* a);   // vtable slot 3
};
struct Fn0057a6c0JointsBucket { void renderAdorn(Adorn* a); };   // 005dd360 at JointsService+0x138
struct Fn0057a6c0Joints { char pad[0x138]; Fn0057a6c0JointsBucket bucket; };
struct Fn0057a6c0Finder { Fn0057a6c0Joints* findJoints(); };      // 004b34c0 ServiceProvider::find<JointsService>
extern bool g_flag_00974e61;   // INFERRED: debug globals
extern bool g_flag_00974e62;

struct Fn0057a6c0Array {   // INFERRED: G3D-array-like local freed by its dtor
    void* data;
    int size;
    int alloc;
    bool b0;
    bool b1;
    Fn0057a6c0Array() { size = 0; alloc = 0; data = 0; b0 = false; b1 = true; }   // INFERRED: store order in 0057a6c0 is +4,+8,+0,+0xc,+0xd
    ~Fn0057a6c0Array() { G3D::System::alignedFree(data); }
    void consume(Adorn* a);   // 00608890
};
struct Fn0057a6c0SecondBase { virtual void vfFirst(); };
struct Fn0057a6c0Second : Fn0057a6c0SecondBase, IAdornSink {};   // INFERRED: IAdornSink is a second base at +4 (lea ecx,[eax+4] then vptr load)
struct Fn0057a6c0Owner {   // object at Self+0x204
    char pad0[0x1a0];
    IAdornSink sink0;
    char pad1[0x3b0 - 0x1a0 - sizeof(IAdornSink)];
    Fn0057a6c0Second* second;
};
struct Fn0057a6c0Self {
    char pad0[0x204];
    Fn0057a6c0Owner* owner;
    char pad1[0x230 - 0x208];
    bool flag230;
    char pad2[0x250 - 0x231];
    int passCount;
    char pad3[0x259 - 0x254];
    bool running;
    void collect(Fn0057a6c0Array* out);   // 00578c20 (see DataModelRecovery_00578c20.cpp)
    void renderAdorn(Adorn* adorn);       // 0057a6c0
};
void Fn0057a6c0Self::renderAdorn(Adorn* adorn)
{
    if (running) {
        ++passCount;
        if (adorn) {
            owner->sink0.render(adorn);
            Fn0057a6c0Joints* joints = ((Fn0057a6c0Finder*)this)->findJoints();
            if (joints)
                joints->bucket.renderAdorn(adorn);
            if (!flag230)
                owner->second->render(adorn);
            if (g_flag_00974e61 && g_flag_00974e62) {
                Fn0057a6c0Array arr;
                collect(&arr);
                arr.consume(adorn);
            }
        }
    }
}

// INFERRED: layout of the inner object and the owning class is unknown;
// only the accessed offsets are modeled.
struct fn_00575820_Inner {
    char pad[0x1b4];
    int state;
};

struct fn_00575820_Self {
    char pad[0x20c];
    fn_00575820_Inner* inner;
};

extern "C" bool __fastcall fn_00575820(fn_00575820_Self* self, int unusedEdx)
{
    return self->inner->state == 1;
}

// ---- merged from System_free.cpp ----
// =============================================================================
// AutoRecover_004d8f10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/System_free.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

extern "C" char g_00826c0c[];   // INFERRED: unnamed global at 0x00826c0c in the original

// INFERRED: the original sets ecx only and pushes nothing, so the callee is declared
// with the object pointer alone. A dummy edx argument would add an extra "xor edx, edx".
extern "C" int __fastcall fn_004d7e30(void* self);

// INFERRED: file-local types; layout from disassembly offsets
struct Local_004d8f10Payload {
	void* vtable;
	unsigned char data[12];
};

struct Local_004d8f10Node {
	unsigned char data[8];
	Local_004d8f10Payload value;
	Local_004d8f10Node* next;
};

struct Local_004d8f10Table {
	unsigned int field0;
	int size;
	Local_004d8f10Node** buckets;
	int bucketCount;
};

extern "C" void __fastcall fn_004d8f10(Local_004d8f10Table* self, int unusedEdx)
{
	for (int i = 0; i < self->bucketCount; ++i) {
		Local_004d8f10Node* node = self->buckets[i];
		while (node) {
			Local_004d8f10Node* next = node->next;
			// INFERRED: vtable pointer constant ((int)&g_00826c0c) from the original
			node->value.vtable = (void*)((int)&g_00826c0c);
			fn_004d7e30(&node->value);
			G3D::System::free(node);
			node = next;
		}
	}
	G3D::System::alignedFree(self->buckets);
	self->buckets = 0;
	self->bucketCount = 0;
	self->size = 0;
}

// ---- merged from System_malloc.cpp ----
extern "C" int __fastcall fn_004e7810(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e87c0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" int __fastcall fn_004d7dc0(void* self, int unusedEdx);
extern "C" void __fastcall fn_004e5e10(void* self, int unusedEdx, int n);

// INFERRED: vtable of G3D Array<int>; unknown global, address-taken
extern "C" char g_00826bf4[];

// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>>::set; 16-byte Array<int> value copied via fn_004e7810
struct Arr {
    void* vt;
    int d[3];
    Arr(const Arr& o) {
        vt = (void*)g_00826bf4;
        fn_004e7810(this, 0, (int)&o);
    }
};

struct Node {
    unsigned hash;
    unsigned key;
    Arr value;
    Node* next;
};

struct Tbl {
    int pad;
    int size;
    Node** bucket;
    unsigned numBuckets;
    void set(const unsigned* key, const Arr& value);
};

extern "C" void __fastcall fn_004e9070(Tbl* self, int unusedEdx, const unsigned* key, const Arr* value) {
    self->set(key, *value);
}

void Tbl::set(const unsigned* key, const Arr& value) {
    unsigned h = *key;
    unsigned b = h % numBuckets;
    Node* n = bucket[b];
    if (!n) {
        Node* m = (Node*)G3D::System::malloc(0x1c);
        Node* r = 0;
        if (m) {
            Arr tmp(value);
            r = (Node*)(void*)fn_004e87c0(m, 0, (int)*key, ((int*)&tmp)[0], ((int*)&tmp)[1], ((int*)&tmp)[2], ((int*)&tmp)[3], (int)h, 0);
        }
        bucket[b] = r;
        ++size;
        return;
    }
    int count = 1;
    bool conflict = true;
    while (n) {
        conflict = conflict && n->hash == h;
        if (h == n->hash && n->key == h) {
            Arr* v = &n->value;
            if (v != &value) {
                fn_004d7dc0(v, 0);
                fn_004e7810(v, 0, (int)&value);
            }
            return;
        }
        n = n->next;
        ++count;
    }
    if (!conflict && count > 5 && numBuckets < (unsigned)(size * 4)) {
        fn_004e5e10(this, 0, numBuckets * 2 + 1);
    }
    b = h % numBuckets;
    Node* m = (Node*)G3D::System::malloc(0x1c);
    Node* r = 0;
    if (m) {
        Arr tmp(value);
        r = (Node*)(void*)fn_004e87c0(
            m,
            0,
            (int)*key,
            ((int*)&tmp)[0],
            ((int*)&tmp)[1],
            ((int*)&tmp)[2],
            ((int*)&tmp)[3],
            (int)h,
            (int)bucket[b]);
    }
    bucket[b] = r;
    ++size;
}

// ---- merged from System_alignedMalloc.cpp ----
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct Tree {
    int pad[6];
    TreeNode* head;
    int size;
};

struct Registry {
    int unused0;
    int count;
    void* buckets;
    int capacity;
    char mutex[12];
    Tree decals;
    Tree textures;
};

extern "C" {
void fn_004d9810();
int __fastcall fn_004d8ea0(void* self, int unusedEdx);
void __fastcall fn_004d83e0(Tree* self, int unusedEdx, TreeNode* root);
void __fastcall fn_004d8470(Tree* self, int unusedEdx, TreeNode* root);
extern Registry* g_registry_0097272c;
extern long g_registryOnce_00972744;
}

namespace {
struct Lock {
    void* m;
    explicit Lock(void* mutex) : m(mutex) { ((RBX::GuidRegistryMutex*)m)->lock(); }
    ~Lock() { ((RBX::GuidRegistryMutex*)m)->unlock(); }
};

void resetTree(Tree* t) {
    TreeNode* head = t->head;
    head->parent = head;
    t->size = 0;
    head->left = head;
    t->head->right = t->head;
}
}

extern "C" void fn_004db130()
{
    boost::call_once(fn_004d9810, g_registryOnce_00972744);
    Registry* r = g_registry_0097272c;
    Lock lock(r->mutex);

    fn_004d8ea0(r, 0);
    r->capacity = 0x14;
    r->count = 0;
    r->buckets = G3D::System::alignedMalloc(0x50, 0x10);
    G3D::System::memset(r->buckets, 0, r->capacity * 4);

    fn_004d83e0(&r->decals, 0, r->decals.head->parent);
    resetTree(&r->decals);

    fn_004d8470(&r->textures, 0, r->textures.head->parent);
    resetTree(&r->textures);
}

// 004db9e0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::ViewNew::ViewG3D,bool>,boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewG3D *>,boost::arg<1> > > F;

// 004dbaa0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::ViewNew::ViewG3D,bool>,boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewG3D *>,boost::arg<1> > > F;

template boost::slot<boost::function<void (bool), std::allocator<void> > >::slot(const F&);
template boost::slot<boost::function<void (bool), std::allocator<void> > >::slot(const F&);

// ---- merged from System_init.cpp ----
// INFERRED: G3D::System statics (G3D 6.09 System.cpp), file-local stand-ins
static bool g_initialized;
static char g_version[0x100];
static bool g_rdtsc;
static int g_cpuIdMax;
static int g_cpuIdVendor[3];
static int g_cpuFamily;
static int g_cpuExt;
static char g_cpuArch[0x100];
static char g_osVersion[0x100];
static int g_one;

extern "C" void fn_00507990();   // G3D::initTime
extern "C" void fn_00507840();   // G3D::getStandardProcessorExtensions

extern "C" void fn_00508110()
{
    if (g_initialized) return;
    g_initialized = true;
    sprintf(g_version, "G3D %d.%02d", 6, 9);

    int info[4] = {0, 0, 0, 0};
    // INFERRED: original used __asm pushfd/cpuid; intrinsic used (no inline asm allowed here)
    __cpuid(info, 0);
    g_one = 1;
    g_rdtsc = info[0] != 0;

    if (g_rdtsc) {
        g_cpuIdVendor[0] = info[1];
        g_cpuIdVendor[1] = info[3];
        g_cpuIdVendor[2] = info[2];
        g_cpuFamily = info[0] & 0xffff;
        __cpuid(info, 0x80000000);
        g_cpuExt = info[0];
        if (info[1] == 0x68747541)
            strcpy(g_cpuArch, "AMD Processor");
        else if (info[1] == 0x69727943)
            strcpy(g_cpuArch, "Cyrix Processor");
        else if (info[1] == 0x756e6547)
            strcpy(g_cpuArch, "Intel Processor");
        else
            strcpy(g_cpuArch, "Unknown Processor Vendor");
    }

    SYSTEM_INFO si;
    GetSystemInfo(&si);
    const char* arch;
    switch (si.wProcessorArchitecture) {
    case 0: arch = "Intel"; break;
    case 1: arch = "MIPS"; break;
    case 2: arch = "Alpha"; break;
    case 3: arch = "Power PC"; break;
    default: arch = "Unknown"; break;
    }
    double n = (double)si.dwNumberOfProcessors;
    sprintf(g_cpuArch, "%d x %d-bit %s processor", si.dwNumberOfProcessors,
            (int)(log(n) / log(2.0) + 0.5), arch);

    OSVERSIONINFOA vi;
    vi.dwOSVersionInfoSize = sizeof(vi);
    if (GetVersionExA(&vi))
        sprintf(g_osVersion, "Windows %d.%d build %d Platform %d %s",
                vi.dwMajorVersion, vi.dwMinorVersion, vi.dwBuildNumber,
                vi.dwPlatformId, vi.szCSDVersion);
    else
        strcpy(g_osVersion, "Windows");

    fn_00507990();
    fn_00507840();
}

// INFERRED: object layout; only the FILE* at +4 is used by this function.
struct LogFile {
    int unknown0;
    FILE* file;
};

extern "C" int __fastcall fn_00509f30(void* self, int unusedEdx);

extern "C" int __fastcall fn_00509f30(void* self, int unusedEdx)
{
    LogFile* me = (LogFile*)self;
    __time64_t t;
    if (_time64(&t) == (__time64_t)-1) {
        std::string msg("[Error getting time]");
        if (me->file != 0) {
            // INFERRED: the disassembly calls the function's own address here.
            fn_00509f30(me, 0);
            // INFERRED: the format string at 0x827ab4 is assumed to be "%s".
            fprintf(me->file, "%s", msg.c_str());
        }
    }
    // INFERRED: return value is not used by the code; eax is left as is.
    return 0;
}
