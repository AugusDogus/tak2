// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0xbf800000 PPC_RET=fn_8012A234=1,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0xbf800000 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0 PPC_RET=fn_8012A234=1,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0x3f800000 PPC_RET=fn_8012A234=0,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0xbf800000 PPC_RET=fn_8012A234=0,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0 PPC_RET=fn_8012A234=0,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0x3f800000 PPC_RET=fn_8012A234=0,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0 PPC_RET=fn_8012A234=0,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0 PPC_RET=fn_8012A234=0,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0xbf800000 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0x3f800000 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0xbf800000 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0xbf800000 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0 PPC_RET=fn_8012A234=0,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0xbf800000 PPC_RET=fn_8012A234=0,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0x3f800000 PPC_RET=fn_8012A234=1,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0xbf800000 PPC_RET=fn_8012A234=1,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0x3f800000 PPC_RET=fn_8012A234=1,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92510000,0x8040572C=0x92000000,0x92405bc4=0x92410000,0x92100068=0 PPC_RET=fn_8012A234=0,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_ZEROSTACK=1 PPC_FEWVALS=3
// ppcdiff: vfill=3 vstk=0   (the shape virtual fills its six output records)
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D5340[];              // message hub
extern GP(char) lbl_8040572C;               // camera manager
extern U32 lbl_80405BFC;                 // "being ridden" flag bit
void fn_800E3D24(char*, int);
void fn_800FE714(void*, int, float, float);
void fn_800FE834(char*, int, float);
void fn_800FE91C(void*, int, float);
void fn_8010F520(char*, char*);
void fn_80119770(char* p, int b);
void fn_8012A15C(char*, char*);          // attach to a mount (0 = none)
int fn_8012A234(char*);                  // riding a mount object
int fn_8012A23C(char*);                  // riding a carrier
char* fn_8012A244(void*);                // the mount
char* fn_8012A260(void* h);              // the carrier
void* fn_8012A2F0(char*);
void fn_801CA6EC(void*, int, void*, void*, void*);     // post a message
char* fn_8021467C(void*, int);
void fn_80250BD4(void*, void*);
}
struct Shape { VS8(a) VS8(b) VS4(c) virtual void Get(Vec3f* a, F32* b, F32* c, F32* d, Vec3f* vel, F32* e); virtual void Set(Vec3f* vel, F32* e); };
// Dismount of the player's ride component (s; *s = player, ride handle s+0xf0): message 0x20013; an upward velocity
// of the mount (or of the carrier's shape, through its virtual slots 20 / 21) is cancelled; leaving a carrier also
// restores the player's camera (slot flag, the three saved camera values s+0x17c..s+0x184); the mount / carrier
// forgets its rider, the ridden object's flag bit lbl_80405BFC is cleared and the player is detached.
extern "C" void fn_80121568(char* s)
{
    fn_801CA6EC(lbl_803D5340, 0x20013, 0, s, fn_8012A2F0(F(GP(char), s, 0xf0)));
    if (fn_8012A234(F(GP(char), s, 0xf0)) != 0) {
        char* m = fn_8012A244(F(GP(void), s, 0xf0));
        float vx = F(F32, m, 0x64), vy = F(F32, m, 0x68), vz = F(F32, m, 0x6c);
        if (!OLe(vy, 0.0f)) {
            m = fn_8012A244(F(GP(void), s, 0xf0));
            F(F32, m, 0x64) = vx;
            F(F32, m, 0x6c) = vz;
            F(F32, m, 0x68) = 0.0f;
        }
    } else if (fn_8012A23C(F(GP(char), s, 0xf0)) != 0) {
        fn_80119770(F(GP(char), s, 0), 1);
        PORT_TEMP0(Vec3f, pos);
        PORT_TEMP0(F32, b[10]);
        PORT_TEMP0(F32, c[4]);
        PORT_TEMP0(F32, d[10]);
        PORT_TEMP0(Vec3f, vel);
        PORT_TEMP0(F32, e[4]);
        ((Shape*)(fn_8012A260(F(GP(void), s, 0xf0)) + 0x190))->Get(&pos, b, c, d, &vel, e);
        if (!OLe(vel.y, 0.0f)) {
            vel.y = 0.0f;
            ((Shape*)(fn_8012A260(F(GP(void), s, 0xf0)) + 0x190))->Set(&vel, e);
        }
        fn_8021467C(lbl_8040572C + 0x70, 0xa);
        F(S32, lbl_8040572C + F(S32, F(GP(char), s, 0), 0x60fc) * 0xe0, 0x84) = 1;
        char* cam = fn_8021467C(F(GP(char), F(GP(char), s, 0), 0x5bc4) + 0x70, 0xa);
        fn_800FE714(cam, 0, F(F32, s, 0x17c), 3.38999991291338e+38f);
        fn_800FE834(cam, 0, F(F32, s, 0x180));
        fn_800FE91C(cam, 0, F(F32, s, 0x184));
    }
    char* mount = 0;
    if (fn_8012A234(F(GP(char), s, 0xf0)) != 0)
        mount = fn_8012A244(F(GP(void), s, 0xf0));
    fn_8010F520(F(GP(char), s, 0), mount);
    int r = fn_8012A234(F(GP(char), s, 0xf0));
    if (r != 0) {
        F(S32, fn_8012A244(F(GP(void), s, 0xf0)), 0x578) = 0;
    } else if (fn_8012A23C(F(GP(char), s, 0xf0)) != 0) {
        F(S32, fn_8012A260(F(GP(void), s, 0xf0)), 0x2bbc) = r;
        fn_800E3D24(fn_8012A260(F(GP(void), s, 0xf0)), -1);
    }
    char* ridden = F(GP(char), F(GP(char), s, 0xf0), 0x538);
    F(U32, ridden, 0x10) = F(U32, ridden, 0x10) & ~lbl_80405BFC;
    fn_8012A15C(F(GP(char), s, 0xf0), 0);
    fn_80250BD4(F(GP(void), s, 0), 0);
    F(S32, F(GP(char), s, 0), 0x28) = 0;
}
