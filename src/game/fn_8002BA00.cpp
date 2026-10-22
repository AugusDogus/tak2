#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
char* fn_8021467C(void*, int);           // camera mode object by id

}
struct G { U32 v; G() : v(0) {} G(const G& o) : v(o.v) {} G operator|(unsigned x) const { G r; r.v = v | x; return r; } };
struct O { char pad[0x1c]; G fl; };

// Script (object): set flag bits 0x00200000 | 0x80000000 and +0x514 = 1.
extern "C" void fn_8002BA00(char* a, void* b) {
    O* o = (O*)fn_801D5FBC(a, b, 0);
    o->fl = o->fl | 0x200000 | 0x80000000;
    F(int, o, 0x514) = 1;
}
