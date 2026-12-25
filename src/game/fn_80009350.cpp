#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" { char* ts_PopInt(void*, void*); }
struct Contact { char pad[0x48]; Vec3f push; char pad54[0x18]; };
struct ContactList { char pad[8]; S32 count; char pad0c[0x30]; GP(Contact) recs; 
};
static inline void FlatY(Vec3f& v) { v.y = 0.0f; }
// Script: store a horizontal push (unit direction caller -> object, scaled) into the object's
// latest contact record (list at +0xa0, 0x6c-byte records, vector at +0x48).
extern "C" void Bear__SwingBeehive(char* a, void* b) {
    char* o = ts_PopInt(a, b);
    Vec3f d = F(Vec3f, o, 0x34) - F(Vec3f, F(GP(char), a, 0xc8), 0x34);
    d.Normalize();
    FlatY(d);
    d *= 100.0f;
    ContactList* list = F(GP(ContactList), F(GP(char), o, 0xa0), 0x0);
    int last = list->count - 1;
    list->recs[last].push = d;
}
