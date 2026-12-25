#include "port/types.h"
struct Helper { char p0[0xa4]; };
struct Block { S32 w[15]; };
struct Mover {
    char p0[0x108];
    S32 id;
    char p10c[0x4f0 - 0x10c];
    S32 f4f0, f4f4, f4f8, f4fc, f500, f504, f508, f50c, f510;
    char p514[0x524 - 0x514];
    F32 f524, f528;
    S32 f52c;
    F32 f530, f534;
    Block block;
    char p574[0x57c - 0x574];
    GP(Mover) f57c;
    S32 f580;
    GP(Helper) helper;
    GP(Mover) f588;
    char p58c[4];
    F32 f590;
    char p594[0x5c8 - 0x594];
    S32 f5c8;
};
// 0x74 bytes, followed by the helper's record when hasHelper is set. The flags are bit-fields, first one in the top bit.
struct Rec {
    S32 magic;
    F32 f524, f528, f530, f534;
    S32 f52c, f580, f1c;
    F32 f590;
    Block block;
    S32 f60, id57c, id588;
    U32 b4f0 : 1;
    U32 b4f4 : 1;
    U32 hasHelper : 1;
    U32 b4f8 : 1;
    U32 b4fc : 1;
    U32 b500 : 1;
    U32 b504 : 1;
    U32 b508 : 1;
    U32 b50c : 1;
    U32 b510 : 1;
    S32 f5c8;
};
extern "C" {
int fn_801FCD24(Helper*, void*, int save);
int fn_801E3FF8(Mover*, void*, int save);
int fn_801F8B64(Mover*);
Mover* fn_802A5D44(int id);
int fn_801F98C4(Mover*);
}
static inline int Align16(int n) { return n + (((n ^ 15) + 1) & 15); }
// Saves (save != 0) or loads the state of the mover to or from the record; linked movers are stored by id. Returns the size used.
extern "C" int fn_801F9900(Mover* o, Rec* rec, int save)
{
    int size = 0x74;
    if (save) {
        rec->magic = 0x12345678;
        rec->f524 = o->f524;
        rec->f528 = o->f528;
        rec->f530 = o->f530;
        rec->f534 = o->f534;
        rec->f52c = o->f52c;
        rec->f580 = o->f580;
        rec->f590 = o->f590;
        rec->block = o->block;
        rec->b4f0 = o->f4f0;
        rec->b4f4 = o->f4f4;
        rec->f60 = 0;
        rec->hasHelper = 0;
        rec->b4f8 = o->f4f8;
        rec->b4fc = o->f4fc;
        rec->b500 = o->f500;
        rec->b504 = o->f504;
        rec->b508 = o->f508;
        rec->b50c = o->f50c;
        rec->id57c = o->f57c ? o->f57c->id : 0;
        rec->id588 = o->f588 ? o->f588->id : 0;
        rec->b510 = o->f510;
        rec->f5c8 = o->f5c8;
        if (o->helper) {
            rec->hasHelper = 1;
            fn_801FCD24(o->helper, (char*)rec + size, 1);
            size = 0x118;
        }
        size = Align16(size);
        fn_801E3FF8(o, (char*)rec + size, save);
    } else {
        o->f524 = rec->f524;
        o->f528 = rec->f528;
        o->f530 = rec->f530;
        o->f534 = rec->f534;
        o->f52c = rec->f52c;
        o->f580 = rec->f580;
        o->f590 = rec->f590;
        o->block = rec->block;
        o->f4f0 = rec->b4f0;
        o->f4f4 = rec->b4f4;
        o->f4f8 = rec->b4f8;
        o->f4fc = rec->b4fc;
        o->f500 = rec->b500;
        o->f504 = rec->b504;
        o->f508 = rec->b508;
        o->f50c = rec->b50c;
        o->f57c = 0;
        if (rec->id57c) o->f57c = fn_802A5D44(rec->id57c);
        o->f588 = 0;
        if (rec->id588) o->f588 = fn_802A5D44(rec->id588);
        o->f510 = rec->b510;
        o->f5c8 = rec->f5c8;
        int has = rec->hasHelper;
        if (has) {
            char* p = (char*)rec + 0x74;
            if (!o->helper) fn_801F8B64(o);
            fn_801FCD24(o->helper, p, 0);
            size = 0x118;
        } else {
            if (o->helper) delete o->helper;
            o->helper = 0;
        }
        size = Align16(size);
        fn_801E3FF8(o, (char*)rec + size, save);
    }
    return fn_801F98C4(o);
}
