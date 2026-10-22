#include "port/types.h"
extern "C" char lbl_803E0290[];
extern "C" const char lbl_8038AF0C[];
extern "C" int fn_8018E650(char*, const char*, ...);
// "Sprite%d_%s": a is the name STRING (was declared int: a truncated host pointer), b the index (2026-10-07).
extern "C" char* fn_803069EC(const char* a, int b) { fn_8018E650(lbl_803E0290, lbl_8038AF0C, b, a); return lbl_803E0290; }
