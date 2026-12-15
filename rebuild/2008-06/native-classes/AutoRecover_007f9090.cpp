// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <string>
#include <new>
#include <stdlib.h>

// INFERRED: global std::string at 0x97da68 literal fixed from the exe initializer; storage defined elsewhere
extern std::string g_0097daa0;

// INFERRED: atexit destructor stub for g_0097daa0 at 0x801470
// std::string dtor is the MSVCP90 import (/MD): explicit destructor call -> tail jmp [__imp_??1basic_string].
// 008014c0 = mov ecx,g_0097daa0 ; jmp [0x802468]
extern "C" void __cdecl fn_008014c0(void) { g_0097daa0.~basic_string(); }

extern "C" void __cdecl fn_007f9090(void)
{
    new (&g_0097daa0) std::string("explosion/explosion1\n"
"{\n"
"\tquota\t400\n"
"\tmaterial\texplosion/explosionMatl\n"
"\tparticle_width\t5\n"
"\tparticle_height\t5\n"
"\tcull_each\tfalse\n"
"\trenderer\tbillboard\n"
"\tsorted\tfalse\n"
"\tlocal_space\tfalse\n"
"\titeration_interval\t0\n"
"\tnonvisible_update_timeout\t0\n"
"\tbillboard_type\tpoint\n"
"\tbillboard_origin\tcenter\n"
"\tbillboard_rotation_type\tvertex\n"
"\tcommon_up_vector\t0 1 0\n"
"\tpoint_rendering\tfalse\n"
"\taccurate_facing\tfalse\n"
"\n"
"\temitter Point\n"
"\t{\n"
"\t\tangle\t180\n"
"\t\tcolour\t0.3 0.3 0.3 .6\n"
"\t\tcolour_range_start\t0.25 0.25 0.25 1\n"
"\t\tcolour_range_end\t0.5 0.5 0.5 1\n"
"\t\tdirection\t0 -1 0\n"
"\t\temission_rate\t20000\n"
"\t\tposition\t0 0 0\n"
"\t\tvelocity\t30\n"
"\t\tvelocity_min\t20\n"
"\t\tvelocity_max\t30\n"
"\t\ttime_to_live\t0.3\n"
"\t\ttime_to_live_min\t0.25\n"
"\t\ttime_to_live_max\t0.35\n"
"\t\tduration\t1.2\n"
"\t\tduration_min\t1.2\n"
"\t\tduration_max\t1.2\n"
"\t\trepeat_delay\t10000\n"
"\t\trepeat_delay_min\t10000\n"
"\t\trepeat_delay_max\t10000\n"
"\t}\n"
"\n"
"\taffector DeflectorPlane\n"
"\t{\n"
"\t\tplane_point\t0 0 0\n"
"\t\tplane_normal\t0 1 0\n"
"\t\tbounce\t0\n"
"\t}\n"
"\n"
"\taffector DirectionRandomiser\n"
"\t{\n"
"\t\trandomness\t0\n"
"\t\tscope\t1\n"
"\t\tkeep_velocity\tfalse\n"
"\t}\n"
"}\n"
"");
    atexit(fn_008014c0);
}
