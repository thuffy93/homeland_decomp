// alone Host1199F0, server Host1199F0: functions drafted with m2c (see
// tools/codegen/README.md); the callees are reached through
// game/ScriptBuiltinCallees.h by their alone address. Function names
// are placeholders (their alone address).
#include "types.h"
#define SBD_DECLARE
// The header declares the random names as an int; this unit defines them.
#define sRandomNames sRandomNames_decl
#include "game/ScriptBuiltinCallees.h"
#undef sRandomNames

extern u32 sRandomNames[4];

#include "shared/system/Host1199F0.m2c.inc"

static u32 sUnused[3]; // unreferenced; puts the names at +0x60
u32 sRandomNames[4];
