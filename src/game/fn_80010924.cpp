#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId kClass_Avatar[], kClass_Simple[];
char* ts_PopActor(void*, void*, int);  // script object argument
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void Simple__GetWeaponHitInfo(int, void*, int, int, int, int, int, int);
}
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
struct Info { U32 kind; };
struct Rec { GP(Info) info; };

// Script (object, id): classify the object: 1/3/5 by the kind of record id for type
// kClass_Avatar (4 for kind 0x3e), 4 for a kind-0x29 kClass_Simple, else 0.
extern "C" void Actor__WeaponHitType(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int id = ts_PopInt(a, b);
    int r = 0;
    if (IsType(o, kClass_Avatar)) {
        Rec* rec;
        Simple__GetWeaponHitInfo(id, &rec, 0, 0, 0, 0, 0, 0);
        switch (rec->info->kind) {
        // The compiled test tree shows that more kinds than 0x27 and 0x2d..0x34 are listed here
        // and that the last run has a gap. Which ones is not recoverable: they equal the default.
        case 0x1e: case 0x1f:
        case 0x27:
        case 0x2d: case 0x2e: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34:
        case 0x62:
        default:
            r = 1;
            break;
        case 0x29:
        case 0x2c:
            r = 5;
            break;
        case 0x2a:
        case 0x2b:
            r = 3;
            break;
        case 0x3e:
            r = 4;
            break;
        }
    } else if (IsType(o, kClass_Simple) && F(int, o, 0x1fc) == 0x29) {
        r = 4;
    }
    ts_PushInt(a, b, r);
}
