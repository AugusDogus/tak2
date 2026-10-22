#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern const F32 lbl_80364D9C[];
void fn_801554D0(char*);
void fn_80086358(char*, int);
void fn_8010F7AC(char*, int);
void fn_80294BF0(char*);                      // release effect
}
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)

// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_AFTER=V@93000014:a2+0=0xbf800000 PPC_POKE=0x92000000=0x92100000,0x92106374=2,0x921003ec=0x92200000,0x92200004=0x92210000,0x92210010=0,0x92210014=0x93000014,0x921003f8=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x9300000c,0x920001f8=1,0x92000204=0x92500000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_AFTER=V@93000014:a2+0=0x3f800000 PPC_POKE=0x92000000=0x92100000,0x92106374=3,0x921003ec=0x92200000,0x92200004=0x92210000,0x92210010=0,0x92210014=0x93000014,0x921003f8=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x9300000c,0x920001f8=0,0x92000204=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_AFTER=V@93000014:a2+0=0x3f800000 PPC_POKE=0x92000000=0x92100000,0x92106374=2,0x921003ec=0x92200000,0x92200004=0x92210000,0x92210010=0,0x92210014=0x93000014,0x921003f8=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x9300000c,0x920001f8=1,0x92000204=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_AFTER=V@93000014:a2+0=0xbf800000 PPC_POKE=0x92000000=0x92100000,0x92106374=1,0x921003ec=0x92200000,0x92200004=0x92210000,0x92210010=0,0x92210014=0x93000014,0x921003f8=0x92300000,0x92300004=0x92310000,0x92310008=0,0x9231000c=0x9300000c,0x920001f8=0,0x92000204=0x92500000
// Leave the state: restore the saved body/controller bytes and mode, reset the animation, then re-enable input when the
// body's speed query is below the threshold, clear the pending flag and release the held effect.
extern "C" void fn_80161798(char* o) {
    fn_801554D0(o + 0x110);
    F(U8, F(GP(char), o, 0), 0x6330) = F(U8, o, 0x209);
    F(U8, F(GP(char), o, 0), 0x632f) = F(U8, o, 0x208);
    U8 x = F(U8, o, 0x20b);
    char* c = F(GP(char), o, 0xf0);
    U8 y = F(U8, o, 0x20a);
    F(U8, c, 0x28e0) = y;
    F(U8, c, 0x28e1) = x;
    if (F(S32, F(GP(char), o, 0), 0x6374) == 2) F(S32, F(GP(char), o, 0), 0x6374) = F(S32, o, 0x224);
    char* b = F(GP(char), o, 0);
    int one = 1;
    char* a = b + 0x5bfc;
    fn_80086358(b + 0x5c4c, 0x6a);
    F(S32, a, 0x3a4) = one;
    float k = lbl_80364D9C[0];
    F(F32, F(GP(char), o, 0xf0), 0x2800) = k;
    char* s = F(GP(char), F(GP(char), o, 0), 0x3f8);
    VFN(void, (char*, char*), s, 4, 8)(VTHIS(s, 4, 8), o + 0x1e4);
    PORT_TEMP0(F32, v);
    s = F(GP(char), F(GP(char), o, 0), 0x3ec);
    VFN(void, (char*, F32*), s, 4, 0x10)(VTHIS(s, 4, 0x10), &v);
    if (v < k) fn_8010F7AC(F(GP(char), o, 0), 0);
    if (F(S32, o, 0x1f8)) F(S32, o, 0x1f8) = 0;
    if (F(GP(char), o, 0x204)) {
        fn_80294BF0(F(GP(char), o, 0x204));
        F(GP(char), o, 0x204) = 0;
    }
}
