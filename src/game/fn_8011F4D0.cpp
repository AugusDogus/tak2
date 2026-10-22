#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern F32 lbl_803D527C;                 // game time
extern char lbl_803D5340[];              // message hub
extern GP(char) lbl_80404EDC;            // HUD
extern GP(char) lbl_8040572C;            // camera manager (0xe0 bytes per player)
extern U32 lbl_80405BFC;                 // object flag "has a rider"
void fn_8010F194(void*, void*);
char* fn_8012A2BC(void*);
void fn_802B0364(char*);
char* fn_8012A2F0(void*);
void fn_801CA6EC(void*, int, void*, void*, void*);
int fn_8012A234(void*);                  // mounting a creature (else a vehicle)
char* fn_8012A244(void*);                // current mount
char* fn_8012A260(void*);                // current vehicle
void fn_800E3D24(char*, int);
void fn_801187FC(char*, int, int, int, int, int);
void fn_8005559C(char*, int, int, float);       // button hint
void fn_80250BD4(void*, void*);          // attach to a carrier
char* fn_8021467C(void*, int);           // camera mode object by id
void fn_800FE714(void*, int, float, float);
void fn_800FE834(void*, int, float);
void fn_800FE91C(void*, int, float);
void fn_8011B9B8(void*, int, int, float);
void fn_8011B814(void*, int, int);
void fn_800FC4C8(char* p, int b);
}
// Player state entry: getting onto a mount or into a vehicle (state machine s+0xf0). Announces it (hub message
// 0x20012), plays the mounting animation (0x3200 on a creature, with a button hint for kind 0x1a; 0x6800 into a
// vehicle after message 0xa0012), marks the carrier (flag lbl_80405BFC, back pointer) and attaches the player. For a
// vehicle the chase camera (mode 10) parameters are saved (s+0x17c..+0x184) and replaced. Then the ride state is
// reset, power 5 is switched off on creature kinds 0x1a / 0x26, and the camera mode gets flag 0x5000000.
extern "C" void fn_8011F4D0(char* s)
{
    fn_8010F194(F(GP(void), s, 0), s + 8);
    fn_802B0364(fn_8012A2BC(F(GP(void), s, 0xf0)) + 0x108);
    {
        char* pl = F(GP(char), s, 0);
        fn_801CA6EC(lbl_803D5340, 0x20012, 0, pl, fn_8012A2F0(F(GP(void), s, 0xf0)));
    }
    S32 creature = fn_8012A234(F(GP(void), s, 0xf0));
    if (creature != 0) {
        char* mnt = fn_8012A244(F(GP(void), s, 0xf0));
        S32 kind = F(S32, mnt, 0x1fc);
        F(S32, mnt, 0x580) = F(S32, F(GP(char), s, 0), 0x60fc);
        fn_801187FC(F(GP(char), s, 0), 0x3200, 1, 1, 0, 1);
        if (kind == 0x1a)
            fn_8005559C(lbl_80404EDC + 0x516c, 0x34, 1, 5.0f);
        F(U32, mnt, 0x10) = F(U32, mnt, 0x10) | lbl_80405BFC;
        fn_80250BD4(F(GP(void), s, 0), mnt);
        F(GP(char), mnt, 0x578) = F(GP(char), s, 0);
    } else {
        fn_801CA6EC(lbl_803D5340, 0xa0012, 0, F(GP(char), s, 0), 0);
        char* veh = fn_8012A260(F(GP(void), s, 0xf0));
        fn_800E3D24(veh, F(S32, F(GP(char), s, 0), 0x60fc));
        fn_801187FC(F(GP(char), s, 0), 0x6800, 1, 1, 0, 1);
        F(U32, veh, 0x10) = F(U32, veh, 0x10) | lbl_80405BFC;
        fn_80250BD4(F(GP(void), s, 0), veh);
        F(GP(char), veh, 0x2bbc) = F(GP(char), s, 0);
        F(S32, lbl_8040572C + F(S32, F(GP(char), s, 0), 0x60fc) * 0xe0, 0x84) = 1;
        char* cam = fn_8021467C(F(GP(char), F(GP(char), s, 0), 0x5bc4) + 0x70, 0xa);
        F(F32, s, 0x17c) = F(F32, cam, 0x160);
        fn_800FE714(cam, 0, -5.0f, 3.38999991291338e+38f);
        F(F32, s, 0x180) = F(F32, cam, 0x164);
        fn_800FE834(cam, 0, 1.5f);
        F(F32, s, 0x184) = F(F32, cam, 0x168);
        fn_800FE91C(cam, 0, 2.0f);
        F(S32, lbl_8040572C + F(S32, F(GP(char), s, 0), 0x60fc) * 0xe0, 0x84) = 0;
    }
    F(F32, s, 0x18c) = 0.4f;
    F(F32, s, 0x174) = 0.0f;
    F(S32, s, 0x190) = 0;
    F(F32, s, 0x188) = 0.4f;
    F(S32, s, 0x194) = 0;
    F(F32, s, 0x1a0) = lbl_803D527C;
    if (fn_8012A234(F(GP(void), s, 0xf0))) {
        char* mnt = fn_8012A244(F(GP(void), s, 0xf0));
        if (F(S32, mnt, 0x1fc) == 0x1a || F(S32, mnt, 0x1fc) == 0x26) {
            F(S32, s, 0x194) = 1;
            fn_8011B9B8(F(GP(void), F(GP(char), s, 0), 0x5bf8), 5, 0, 1.0f);
            fn_8011B814(F(GP(void), F(GP(char), s, 0), 0x5bf8), 5, 0);
        }
    }
    fn_800FC4C8(fn_8021467C(lbl_8040572C + 0x70, 0xa), 0x5000000);
    F(S32, s, 0x198) = 0;
}
// ppcdiff-run: PPC_RET=fn_8012A234=1,fn_8012A244=0x92640000,fn_8012A260=0x92650000,fn_8021467C=0x92660000,fn_8012A2BC=0x92670000,fn_8012A2F0=0x92680000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xf0=0x92610000,0x926060fc=0,0x92605bc4=0x92620000,0x92605bf8=0x92630000,0x80404EDC=0x92800000,0x8040572C=0x92900000,0x80405BFC=0x400,0x926401fc=0x1a,0x92640010=1,0x92650010=2
// ppcdiff-run: PPC_RET=fn_8012A234=1,fn_8012A244=0x92640000,fn_8012A260=0x92650000,fn_8021467C=0x92660000,fn_8012A2BC=0x92670000,fn_8012A2F0=0x92680000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xf0=0x92610000,0x926060fc=1,0x92605bc4=0x92620000,0x92605bf8=0x92630000,0x80404EDC=0x92800000,0x8040572C=0x92900000,0x80405BFC=0x400,0x926401fc=0x24,0x92640010=1,0x92650010=2
// ppcdiff-run: PPC_RET=fn_8012A234=0,fn_8012A244=0x92640000,fn_8012A260=0x92650000,fn_8021467C=0x92660000,fn_8012A2BC=0x92670000,fn_8012A2F0=0x92680000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xf0=0x92610000,0x926060fc=0,0x92605bc4=0x92620000,0x92605bf8=0x92630000,0x80404EDC=0x92800000,0x8040572C=0x92900000,0x80405BFC=0x400,0x926401fc=0x26,0x92640010=1,0x92650010=2
// ppcdiff-run: PPC_RET=fn_8012A234=1,fn_8012A244=0x92640000,fn_8012A260=0x92650000,fn_8021467C=0x92660000,fn_8012A2BC=0x92670000,fn_8012A2F0=0x92680000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xf0=0x92610000,0x926060fc=1,0x92605bc4=0x92620000,0x92605bf8=0x92630000,0x80404EDC=0x92800000,0x8040572C=0x92900000,0x80405BFC=0x400,0x926401fc=5,0x92640010=1,0x92650010=2
// ppcdiff-run: PPC_RET=fn_8012A234=1,fn_8012A244=0x92640000,fn_8012A260=0x92650000,fn_8021467C=0x92660000,fn_8012A2BC=0x92670000,fn_8012A2F0=0x92680000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xf0=0x92610000,0x926060fc=0,0x92605bc4=0x92620000,0x92605bf8=0x92630000,0x80404EDC=0x92800000,0x8040572C=0x92900000,0x80405BFC=0x400,0x926401fc=0x30,0x92640010=1,0x92650010=2
// ppcdiff-run: PPC_RET=fn_8012A234=0,fn_8012A244=0x92640000,fn_8012A260=0x92650000,fn_8021467C=0x92660000,fn_8012A2BC=0x92670000,fn_8012A2F0=0x92680000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xf0=0x92610000,0x926060fc=1,0x92605bc4=0x92620000,0x92605bf8=0x92630000,0x80404EDC=0x92800000,0x8040572C=0x92900000,0x80405BFC=0x400,0x926401fc=0x1a,0x92640010=1,0x92650010=2
// ppcdiff-run: PPC_RET=fn_8012A234=1,fn_8012A244=0x92640000,fn_8012A260=0x92650000,fn_8021467C=0x92660000,fn_8012A2BC=0x92670000,fn_8012A2F0=0x92680000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xf0=0x92610000,0x926060fc=0,0x92605bc4=0x92620000,0x92605bf8=0x92630000,0x80404EDC=0x92800000,0x8040572C=0x92900000,0x80405BFC=0x400,0x926401fc=0x24,0x92640010=1,0x92650010=2
// ppcdiff-run: PPC_RET=fn_8012A234=1,fn_8012A244=0x92640000,fn_8012A260=0x92650000,fn_8021467C=0x92660000,fn_8012A2BC=0x92670000,fn_8012A2F0=0x92680000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xf0=0x92610000,0x926060fc=1,0x92605bc4=0x92620000,0x92605bf8=0x92630000,0x80404EDC=0x92800000,0x8040572C=0x92900000,0x80405BFC=0x400,0x926401fc=0x26,0x92640010=1,0x92650010=2
// ppcdiff-run: PPC_RET=fn_8012A234=0,fn_8012A244=0x92640000,fn_8012A260=0x92650000,fn_8021467C=0x92660000,fn_8012A2BC=0x92670000,fn_8012A2F0=0x92680000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xf0=0x92610000,0x926060fc=0,0x92605bc4=0x92620000,0x92605bf8=0x92630000,0x80404EDC=0x92800000,0x8040572C=0x92900000,0x80405BFC=0x400,0x926401fc=5,0x92640010=1,0x92650010=2
// ppcdiff-run: PPC_RET=fn_8012A234=1,fn_8012A244=0x92640000,fn_8012A260=0x92650000,fn_8021467C=0x92660000,fn_8012A2BC=0x92670000,fn_8012A2F0=0x92680000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xf0=0x92610000,0x926060fc=1,0x92605bc4=0x92620000,0x92605bf8=0x92630000,0x80404EDC=0x92800000,0x8040572C=0x92900000,0x80405BFC=0x400,0x926401fc=0x30,0x92640010=1,0x92650010=2
