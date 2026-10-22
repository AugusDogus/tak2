// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x3f800000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x3f800000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=-1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x3f800000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x41200000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x40000000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x3f800000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe0,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x3f800000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=0x80405778=0x92100000,0x9210002c=0
// ppcdiff-plain: off the object list is random memory; the runs build a two-object list
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char* const lbl_80405778;               // object manager
extern S32 lbl_803C5D1C[];               // class id / mask
extern char lbl_8035C010[];              // property name
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B65C8(char*, int);            // set state
int fn_802ABAD4(char*, int, char*);      // model int property
}
// Look for a nest (class lbl_803C5D1C, type 0xe1) near the creature's home point (+0xa84): the nearest one found
// so far that is also within range (squared, +0x838) becomes the target (+0x94c); if its occupancy property is at
// least the creature's rank (+0x894) the creature heads for the point 10 above it (state 0x15); a negative value
// sends it back to state 1 with +0x868 cleared. Returns whether any nest was taken.
extern "C" int fn_800D3908(char* s)
{
    int found = 0;
    F(GP(char), s, 0x94c) = 0;
    float best = 3.38999991291338e+38f;
    for (char* n = F(GP(char), lbl_80405778, 0x2c); n != 0; n = F(GP(char), n, 0x14)) {
        char* o = F(GP(char), n, 0);
        if ((F(S32, o, 0) & lbl_803C5D1C[1]) != lbl_803C5D1C[0]) continue;
        if (F(S32, o, 0x1fc) != 0xe1) continue;
        float dx = F(F32, s, 0xa84) - F(F32, o, 0x34);
        float dy = F(F32, s, 0xa88) - F(F32, o, 0x38);
        float dz = F(F32, s, 0xa8c) - F(F32, o, 0x3c);
        float d2 = dx * dx + dy * dy + dz * dz;
        if (OGe(d2, best)) continue;
        best = d2;
        if (OGe(d2, F(F32, s, 0x838))) continue;
        F(GP(char), s, 0x94c) = o;
        found = 1;
        int v = fn_802ABAD4(F(GP(char), o, 0x80), 3, lbl_8035C010);
        if (v >= F(S32, s, 0x894)) {
            PORT_TEMP0(Vec3f, p);
            p.x = F(F32, o, 0x34) + 0.0f;
            p.y = F(F32, o, 0x38) + 10.0f;
            p.z = F(F32, o, 0x3c) + 0.0f;
            fn_800B5820(s, &p);
            fn_800B65C8(s, 0x15);
        } else if (v < 0) {
            F(S32, s, 0x868) = 0;
            fn_800B65C8(s, 1);
        }
    }
    return found;
}
