#include "port/types.h"
struct Item { char pad[0x10]; U32 flags; };
struct Player;
struct Creature : Item { char pad14[0x1e8]; S32 kind; char pad200[0x378]; GP(Player) rider; char pad57c[4]; S32 riderId; };
struct Vehicle : Item { char pad14[0x2ba8]; GP(Player) rider; };
struct Inv;
struct View { char pad[0x70]; char modes[4]; };
struct Player { char pad[0x5bc4]; GP(View) view; char pad5bc8[0x30]; GP(Inv) inv; char pad5bfc[0x500]; S32 id; };
struct CamMode { char pad[0x160]; F32 m160, m164, m168; };
struct CamSlot { char pad[0x84]; S32 m84; char pad88[0x58]; };
struct Hud { char pad[0x516c]; char hints[4]; };
struct Hub { S32 x[10]; };
struct Clock { F32 t, b, c; };
struct Ride { char pad[4]; };
struct S {
    GP(Player) pl;
    char pad4[4];
    char m8[0xe8];
    GP(Ride) ride;
    char padf4[0x80];
    F32 m174, m178, m17c, m180, m184, m188, m18c;
    S32 m190, m194, m198, m19c;
    F32 m1a0;
};
extern "C" {
extern Clock lbl_803D527C;               // game time
extern Hub lbl_803D5340;                 // message hub
extern GP(Hud) lbl_80404EDC;             // HUD
extern GP(CamSlot) lbl_8040572C;         // camera manager (0xe0 bytes per player)
extern U32 lbl_80405BFC;                 // object flag "has a rider"
void fn_8010F194(Player*, char*);
char* fn_8012A2BC(Ride*);
int fn_802B0364(char*);
char* fn_8012A2F0(Ride*);
void fn_801CA6EC(Hub*, int, int, Player*, char*);
int fn_8012A234(Ride*);                  // mounting a creature (else a vehicle)
Creature* fn_8012A244(Ride*);            // current mount
Vehicle* fn_8012A260(Ride*);             // current vehicle
void fn_800E3D24(Vehicle*, int);
int fn_801187FC(Player*, int, int, int, int, int);
void fn_8005559C(char*, int, float, int);       // button hint
int fn_80250BD4(Player*, Item*);         // attach to a carrier
CamMode* fn_8021467C(char*, int);        // camera mode object by id
void fn_800FE714(CamMode*, int, float, float);
void fn_800FE834(CamMode*, int, float);
void fn_800FE91C(CamMode*, int, float);
int fn_8011B9B8(Inv*, int, int, float);
int fn_8011B814(Inv*, int, int);
void fn_800FC4C8(CamMode*, int);
}
// Player state entry: getting onto a mount or into a vehicle (state machine s+0xf0). Announces it (hub message
// 0x20012), plays the mounting animation (0x3200 on a creature, with a button hint for kind 0x1a; 0x6800 into a
// vehicle after message 0xa0012), marks the carrier (flag lbl_80405BFC, back pointer) and attaches the player. For a
// vehicle the chase camera (mode 10) parameters are saved (s+0x17c..+0x184) and replaced. Then the ride state is
// reset, power 5 is switched off on creature kinds 0x1a / 0x26, and the camera mode gets flag 0x5000000.
extern "C" void fn_8011F4D0(S* s)
{
    fn_8010F194(s->pl, s->m8);
    fn_802B0364(fn_8012A2BC(s->ride) + 0x108);
    fn_801CA6EC(&lbl_803D5340, 0x20012, 0, s->pl, fn_8012A2F0(s->ride));
    if (fn_8012A234(s->ride)) {
        Creature* mnt = fn_8012A244(s->ride);
        mnt->riderId = s->pl->id;
        switch (mnt->kind) {
        case 0x26:
        default:
            fn_801187FC(s->pl, 0x3200, 1, 1, 0, 1);
            break;
        case 0x1a:
            fn_801187FC(s->pl, 0x3200, 1, 1, 0, 1);
            fn_8005559C(lbl_80404EDC->hints, 0x34, 5.0f, 1);
            break;
        case 0x24:
            fn_801187FC(s->pl, 0x3200, 1, 1, 0, 1);
            break;
        }
        mnt->flags |= lbl_80405BFC;
        fn_80250BD4(s->pl, mnt);
        mnt->rider = s->pl;
    } else {
        fn_801CA6EC(&lbl_803D5340, 0xa0012, 0, s->pl, 0);
        Vehicle* veh = fn_8012A260(s->ride);
        fn_800E3D24(veh, s->pl->id);
        fn_801187FC(s->pl, 0x6800, 1, 1, 0, 1);
        veh->flags |= lbl_80405BFC;
        fn_80250BD4(s->pl, veh);
        veh->rider = s->pl;
        lbl_8040572C[s->pl->id].m84 = 1;
        CamMode* cam = fn_8021467C(s->pl->view->modes, 0xa);
        s->m17c = cam->m160;
        fn_800FE714(cam, 0, -5.0f, 3.39e38f);
        s->m180 = cam->m164;
        fn_800FE834(cam, 0, 1.5f);
        s->m184 = cam->m168;
        fn_800FE91C(cam, 0, 2.0f);
        lbl_8040572C[s->pl->id].m84 = 0;
    }
    s->m174 = 0.0f;
    s->m190 = 0;
    s->m188 = 0.4f;
    s->m18c = 0.4f;
    s->m1a0 = lbl_803D527C.t;
    s->m194 = 0;
    if (fn_8012A234(s->ride)) {
        Creature* mnt = fn_8012A244(s->ride);
        if (mnt->kind == 0x1a || mnt->kind == 0x26) {
            s->m194 = 1;
            fn_8011B9B8(s->pl->inv, 5, 0, 1.0f);
            fn_8011B814(s->pl->inv, 5, 0);
        }
    }
    fn_800FC4C8(fn_8021467C((char*)(void*)lbl_8040572C + 0x70, 0xa), 0x5000000);
    s->m198 = 0;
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
