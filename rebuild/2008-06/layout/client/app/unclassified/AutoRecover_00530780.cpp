// =============================================================================
// AutoRecover_00530780.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00530780.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: minimal local layouts of the libjpeg structs (j_common_struct, jpeg_memory_mgr),
// only the members this function reads: cinfo->mem at +4, mem->max_memory_to_use at +0x2c.
struct jpeg_memory_mgr_local {
    char pad[0x2c];
    long max_memory_to_use;
};

struct jpeg_common_local {
    void* err;
    jpeg_memory_mgr_local* mem;
};

// INFERRED: real name is jpeg_mem_available (jmemansi.c); using the fn_<addr> convention for the unnamed target.
extern "C" long fn_00530780(jpeg_common_local* cinfo, long min_bytes_needed,
                            long max_bytes_needed, long already_allocated)
{
    return cinfo->mem->max_memory_to_use - already_allocated;
}
