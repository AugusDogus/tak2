// ppcdiff-plain: off random trials with a tiny pool and node pointers store the caller's stack address through the pool list head; steered runs use valid pools
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/rayhit.h"
#include "game/segquery.h"
extern "C" {
void fn_8021D378(void* mgr, void* node, void* pool, void* query);   // in a4=38 ign a4=28 a4=29 a4=30 a4=31 a4=32 a4=33 a4=35 a4=34 a4=36 a4=37
extern int lbl_803C5CEC[];               // sphere query filter
extern char lbl_80373530[];              // sphere query vtable
extern int lbl_80405BF4;                 // query class
void fn_80181AE4(void*, int);            // sphere query dtor
}
// Sphere query of class lbl_80405BF4 around the point at p+0x3c with radius r: returns the result node (hit list at
// +0x14) or 0. Same construction as fn_80092678.
extern "C" char* fn_801084D4(char* p, float r)
{
    PORT_TEMP0(RayQuery, sq);
    char* Q = (char*)&sq;
    char* R = Q + 0x5c;
    F(int, Q, 0x00) = lbl_803C5CEC[0];
    F(int, Q, 0x04) = lbl_803C5CEC[1];
    F(int, Q, 0x08) = lbl_803C5CEC[2];
    F(int, Q, 0x0c) = lbl_803C5CEC[3];
    F(int, Q, 0x10) = lbl_80405BBC;
    F(int, Q, 0x14) = lbl_80405BEC;
    F(int, Q, 0x18) = lbl_80405BBC;
    F(int, Q, 0x1c) = lbl_80405BBC;
    F(int, Q, 0x20) = lbl_80405BBC;
    F(int, Q, 0x24) = 1;
    F(int, Q, 0x28) = 0;
    F(int, Q, 0x2c) = 0;
    F(void*, Q, 0x30) = lbl_80381640;
    F(void*, Q, 0x30) = lbl_8037FC10;
    F(void*, Q, 0x38) = lbl_80344E68;
    F(int, Q, 0x3c) = 0;
    F(int, Q, 0x48) = 0;
    F(int, Q, 0x4c) = 0;
    F(int, Q, 0x50) = 0;
    F(int, Q, 0x54) = 0;
    F(int, Q, 0x58) = -1;
    F(int, Q, 0x10) |= lbl_80405BC8;
    F(int, Q, 0x40) = 0;
    F(int, Q, 0x44) = 0;
    F(int, Q, 0x34) = 0;
    F(int, Q, 0x24) = 1;
    F(int, Q, 0x28) = 0;
    F(void*, Q, 0x30) = lbl_80373530;
    F(int, R, 0) = 4;
    F(float, R, 0x04) = 0.0f;
    F(float, R, 0x08) = 0.0f;
    F(float, R, 0x0c) = 0.0f;
    F(float, R, 0x10) = 0.0f;
    F(int, Q, 0x34) = 1;
    F(char*, Q, 0x2c) = R;
    F(char*, Q, 0x3c) = R;
    char* sh = F(char*, Q, 0x40);
    if (!sh) {
        F(int, Q, 0x28) = 0;
        F(int, Q, 0x24) = 0;
    } else if (F(int, sh, 0x18) > 1) {
        F(int, Q, 0x24) = 1;
    } else {
        F(int, Q, 0x24) = 0;
        if (F(int, sh, 0x18) == 1) F(int, Q, 0x28) = F(int, F(char*, sh, 0x20), 0);
        else F(int, Q, 0x28) = 0;
    }
    F(float, R, 0x04) = F(F32, p, 0x3c);
    F(float, R, 0x08) = F(F32, p, 0x40);
    F(float, R, 0x0c) = F(F32, p, 0x44);
    F(float, R, 0x10) = r;
    F(int, Q, 0x14) = lbl_80405BF4;
    SegPoolReset();
    char* node = SegQueryCast(&sq);
    fn_80181AE4(&sq, 2);
    return node;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x10,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0x40,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a3+0xc=0x500 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a3+0xc=0x500 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0x40,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
