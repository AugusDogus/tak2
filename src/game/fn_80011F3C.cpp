#include "port/types.h"
extern "C" {
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_80207CA4(int id, void* rec, void* p2, void* p3, void* pos, void* v1, void* v2, void* p7);  // record lookup
}
struct Info { U32 kind; };
struct Rec { GP(Info) info; };

// Script (id): kind of record id.
extern "C" void fn_80011F3C(char* a, void* b) {
    Rec* rec;
    fn_80207CA4(fn_802AB650(a, b), &rec, 0, 0, 0, 0, 0, 0);
    fn_802AB564(a, b, rec->info->kind);
}
