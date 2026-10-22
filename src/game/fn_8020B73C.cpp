#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* fn_802A5D44(int, char*, char*, char*, char*, char*);
void fn_8020B34C(char*);
int fn_8020B6F8(char*);
void fn_802524A4(char*, char*, int);
int fn_8020B700(char*);
}
char* fn_802A5D44b(int) asm("fn_802A5D44");   // the second call of the original passes only the id

// Save (flag != 0) or load the state of object o to/from the record rec: 14 vectors (rec+4+12i), four floats, ids of the
// two linked objects (+0xc8 / +0xd8 via +0x108), and 22 flag bits packed into rec+0xdc (the load skips o+0x254), then
// the tail calls of fn_8020B6F8 / fn_802524A4 / fn_8020B700.
extern "C" int fn_8020B73C(char* o, char* rec, int save) {
    if (save) {
        F(int, rec, 0) = 0x12345678;
        F(Vec3f, rec, 0x4) = F(Vec3f, o, 0x27c);
        F(Vec3f, rec, 0x10) = F(Vec3f, o, 0x288);
        F(Vec3f, rec, 0x1c) = F(Vec3f, o, 0x294);
        F(Vec3f, rec, 0x28) = F(Vec3f, o, 0x2a0);
        F(Vec3f, rec, 0x34) = F(Vec3f, o, 0x2ac);
        F(Vec3f, rec, 0x40) = F(Vec3f, o, 0x2b8);
        F(Vec3f, rec, 0x4c) = F(Vec3f, o, 0x2c4);
        F(Vec3f, rec, 0x58) = F(Vec3f, o, 0x2d0);
        F(Vec3f, rec, 0x64) = F(Vec3f, o, 0x2dc);
        F(Vec3f, rec, 0x70) = F(Vec3f, o, 0x2e8);
        F(Vec3f, rec, 0x7c) = F(Vec3f, o, 0x2f4);
        F(Vec3f, rec, 0x88) = F(Vec3f, o, 0x308);
        F(Vec3f, rec, 0x94) = F(Vec3f, o, 0x380);
        F(Vec3f, rec, 0xa0) = F(Vec3f, o, 0x3c4);
        F(float, rec, 0xac) = F(float, o, 0x300);
        F(float, rec, 0xb0) = F(float, o, 0x304);
        F(float, rec, 0xb4) = F(float, o, 0x38c);
        F(float, rec, 0xb8) = F(float, o, 0x390);
        F(int, rec, 0xc0) = F(int, o, 0x370);
        F(int, rec, 0xc8) = 0;
        F(int, rec, 0xc4) = F(int, o, 0x200);
        if (F(char*, o, 0x3b8) != 0) {
            F(int, rec, 0xc8) = F(int, F(char*, o, 0x3b8), 0x108);
            F(char, rec, 0xcc) = F(char, o, 0x3bc);
            F(float, rec, 0xd0) = F(float, o, 0x3c0);
        }
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x80000000u) | ((F(unsigned, o, 0x20c) & 1u) << 31);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x40000000u) | ((F(unsigned, o, 0x210) & 1u) << 30);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x20000000u) | ((F(unsigned, o, 0x214) & 1u) << 29);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x10000000u) | ((F(unsigned, o, 0x218) & 1u) << 28);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x08000000u) | ((F(unsigned, o, 0x208) & 1u) << 27);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x04000000u) | ((F(unsigned, o, 0x21c) & 1u) << 26);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x02000000u) | ((F(unsigned, o, 0x220) & 1u) << 25);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x01000000u) | ((F(unsigned, o, 0x224) & 1u) << 24);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00800000u) | ((F(unsigned, o, 0x228) & 1u) << 23);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00400000u) | ((F(unsigned, o, 0x23c) & 1u) << 22);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00200000u) | ((F(unsigned, o, 0x240) & 1u) << 21);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00080000u) | ((F(unsigned, o, 0x24c) & 1u) << 19);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00040000u) | ((F(unsigned, o, 0x250) & 1u) << 18);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00020000u) | ((F(unsigned, o, 0x25c) & 1u) << 17);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00010000u) | ((F(unsigned, o, 0x260) & 1u) << 16);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00008000u) | ((F(unsigned, o, 0x264) & 1u) << 15);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00004000u) | ((F(unsigned, o, 0x268) & 1u) << 14);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00002000u) | ((F(unsigned, o, 0x3f8) & 1u) << 13);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00001000u) | ((F(unsigned, o, 0x3fc) & 1u) << 12);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00000800u) | ((F(unsigned, o, 0x400) & 1u) << 11);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00000400u) | ((F(unsigned, o, 0x254) & 1u) << 10);
        F(unsigned, rec, 0xdc) = (F(unsigned, rec, 0xdc) & ~0x00000200u) | ((F(unsigned, o, 0x258) & 1u) << 9);
        F(int, rec, 0xd8) = 0;
        F(int, rec, 0xd4) = F(int, o, 0x1f8);
        if (F(char*, o, 0x378) != 0) F(int, rec, 0xd8) = F(int, F(char*, o, 0x378), 0x108);
    } else {
        F(Vec3f, o, 0x27c) = F(Vec3f, rec, 0x4);
        F(Vec3f, o, 0x288) = F(Vec3f, rec, 0x10);
        F(Vec3f, o, 0x294) = F(Vec3f, rec, 0x1c);
        F(Vec3f, o, 0x2a0) = F(Vec3f, rec, 0x28);
        F(Vec3f, o, 0x2ac) = F(Vec3f, rec, 0x34);
        F(Vec3f, o, 0x2b8) = F(Vec3f, rec, 0x40);
        F(Vec3f, o, 0x2c4) = F(Vec3f, rec, 0x4c);
        F(Vec3f, o, 0x2d0) = F(Vec3f, rec, 0x58);
        F(Vec3f, o, 0x2dc) = F(Vec3f, rec, 0x64);
        F(Vec3f, o, 0x2e8) = F(Vec3f, rec, 0x70);
        F(Vec3f, o, 0x2f4) = F(Vec3f, rec, 0x7c);
        F(Vec3f, o, 0x308) = F(Vec3f, rec, 0x88);
        F(Vec3f, o, 0x380) = F(Vec3f, rec, 0x94);
        F(Vec3f, o, 0x3c4) = F(Vec3f, rec, 0xa0);
        F(float, o, 0x300) = F(float, rec, 0xac);
        F(float, o, 0x304) = F(float, rec, 0xb0);
        F(float, o, 0x38c) = F(float, rec, 0xb4);
        F(float, o, 0x390) = F(float, rec, 0xb8);
        F(int, o, 0x370) = F(int, rec, 0xc0);
        F(int, o, 0x3b8) = save;
        F(int, o, 0x200) = F(int, rec, 0xc4);
        if (F(int, rec, 0xc8) != 0) F(char*, o, 0x3b8) = fn_802A5D44(F(int, rec, 0xc8), o + 0x2a0, o + 0x2e8, rec + 0x58, o + 0x2b8, o + 0x3c4);
        F(char, o, 0x3bc) = F(char, rec, 0xcc);
        F(float, o, 0x3c0) = F(float, rec, 0xd0);
        F(int, o, 0x20c) = (F(unsigned, rec, 0xdc) >> 31) & 1;
        F(int, o, 0x210) = (F(unsigned, rec, 0xdc) >> 30) & 1;
        F(int, o, 0x214) = (F(unsigned, rec, 0xdc) >> 29) & 1;
        F(int, o, 0x218) = (F(unsigned, rec, 0xdc) >> 28) & 1;
        F(int, o, 0x208) = (F(unsigned, rec, 0xdc) >> 27) & 1;
        F(int, o, 0x21c) = (F(unsigned, rec, 0xdc) >> 26) & 1;
        F(int, o, 0x220) = (F(unsigned, rec, 0xdc) >> 25) & 1;
        F(int, o, 0x224) = (F(unsigned, rec, 0xdc) >> 24) & 1;
        F(int, o, 0x228) = (F(unsigned, rec, 0xdc) >> 23) & 1;
        F(int, o, 0x23c) = (F(unsigned, rec, 0xdc) >> 22) & 1;
        F(int, o, 0x240) = (F(unsigned, rec, 0xdc) >> 21) & 1;
        F(int, o, 0x24c) = (F(unsigned, rec, 0xdc) >> 19) & 1;
        F(int, o, 0x250) = (F(unsigned, rec, 0xdc) >> 18) & 1;
        F(int, o, 0x25c) = (F(unsigned, rec, 0xdc) >> 17) & 1;
        F(int, o, 0x260) = (F(unsigned, rec, 0xdc) >> 16) & 1;
        F(int, o, 0x264) = (F(unsigned, rec, 0xdc) >> 15) & 1;
        F(int, o, 0x268) = (F(unsigned, rec, 0xdc) >> 14) & 1;
        F(int, o, 0x3f8) = (F(unsigned, rec, 0xdc) >> 13) & 1;
        F(int, o, 0x3fc) = (F(unsigned, rec, 0xdc) >> 12) & 1;
        F(int, o, 0x400) = (F(unsigned, rec, 0xdc) >> 11) & 1;
        F(int, o, 0x258) = (F(unsigned, rec, 0xdc) >> 9) & 1;
        F(int, o, 0x374) = save;
        F(int, o, 0x1f8) = F(int, rec, 0xd4);
        F(int, o, 0x378) = save;
        if (F(int, rec, 0xd8) != 0) {
            char* r = fn_802A5D44b(F(int, rec, 0xd8));
            F(char*, o, 0x378) = r;
            if (r != 0) F(int, o, 0x374) = F(int, r, 0x98);
        }
        fn_8020B34C(o);
    }
    int n = fn_8020B6F8(o);
    fn_802524A4(o, rec + n, save);
    return fn_8020B700(o);
}
