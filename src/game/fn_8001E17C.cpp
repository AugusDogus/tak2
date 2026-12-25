#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;
extern char* gGame;
extern char* gDinkMeters;   // meters HUD
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

extern char lbl_803469CC[];   // "worlds\\d_phnx\\meters.dbl"
void fn_800F09C4(void*, int);           // meters dtor
char* fn_800F04F4(void*);               // meters ctor
void* Heap_New(int);                 // new
int dblLoad(const char*, int, int); // load database
void fn_800F0FB8(char*);
}

// Script: (re)create the meters HUD from worlds\d_phnx\meters.dbl.
extern "C" void DinkMeters__ArenaStart(void) {
    if (gDinkMeters) fn_800F09C4(gDinkMeters, 3);
    gDinkMeters = fn_800F04F4(Heap_New(0xa60));
    int db = dblLoad(lbl_803469CC, 0, 0);
    char* m = gDinkMeters;
    F(int, m, 0) = db;
    fn_800F0FB8(m);
}
