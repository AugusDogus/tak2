#include "port/types.h"
extern "C" {
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void Simple__GetWeaponHitInfo(int id, void* rec, void* p2, void* p3, void* pos, void* v1, void* v2, void* p7);  // record lookup
}
struct Info { U32 kind; };
struct Rec { GP(Info) info; };

// Script (id): kind of record id.
extern "C" void Simple__GetWeaponHitID(char* a, void* b) {
    Rec* rec;
    Simple__GetWeaponHitInfo(ts_PopInt(a, b), &rec, 0, 0, 0, 0, 0, 0);
    ts_PushInt(a, b, rec->info->kind);
}
