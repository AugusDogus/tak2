#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
char* CameraList_Find(void*, int);           // camera mode object by id

}
struct G { U32 v; G() : v(0) {} G(const G& o) : v(o.v) {} G operator|(unsigned x) const { G r; r.v = v | x; return r; } };
struct O { char pad[0x1c]; G fl; };

// Script (object): set flag bits 0x00200000 | 0x80000000 and +0x514 = 1.
extern "C" void Protagonist__SetPositiveExcludeRiftKill(char* a, void* b) {
    O* o = (O*)ts_PopActor(a, b, 0);
    o->fl = o->fl | 0x200000 | 0x80000000;
    F(int, o, 0x514) = 1;
}
