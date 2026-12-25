#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_80289EA8=1 PPC_POKE=0x803d67e8=0,0x803d67e0=1,0x803d5278=0x3c83126f,0x803d5268=100,0x803d62d4=0x92100000,0x803d6414=0x92200000,0x803d6734=1,0x803d62e4=0,0x803d6424=0,0x803d6738=1,0x803d62f4=0,0x803d6434=0,0x803d673c=0,0x803d6304=0,0x803d6444=0,0x803d6740=0,0x803d6314=0,0x803d6454=0,0x803d6744=0,0x803d6324=0,0x803d6464=0,0x803d6748=0,0x803d6334=0,0x803d6474=0,0x803d674c=0,0x803d6344=0,0x803d6484=0,0x803d6750=0,0x803d6354=0,0x803d6494=0,0x803d6754=0,0x803d6364=0,0x803d64a4=0,0x803d6758=0,0x803d6374=0,0x803d64b4=0,0x803d675c=0,0x803d6384=0,0x803d64c4=0,0x803d6760=0,0x803d6394=0,0x803d64d4=0,0x803d6764=0,0x803d63a4=0,0x803d64e4=0,0x803d6768=0,0x803d63b4=0,0x803d64f4=0,0x803d676c=0,0x803d63c4=0,0x803d6504=0,0x803d6770=0,0x803d63d4=0,0x803d6514=0,0x803d6774=0,0x803d63e4=0,0x803d6524=0,0x803d6778=0,0x803d63f4=0,0x803d6534=0,0x803d677c=0,0x803d6404=0,0x803d6544=0,0x803d6780=0,0x92100004=0x0,0x921000c4=0x92110000,0x9210000c=0x92300000,0x92100030=0x3c23d70a,0x921000b4=0x92400000,0x92110004=0x2000000,0x921100c4=0x0,0x9211000c=0x92300000,0x92110030=0x40a00000,0x921100b4=0x92400000,0x92200004=0x0,0x922000c4=0x92210000,0x9220000c=0x92300000,0x92200030=0x3c23d70a,0x922000b4=0x92400000,0x92210004=0x2000000,0x922100c4=0x0,0x9221000c=0x92300000,0x92210030=0x40a00000,0x922100b4=0x92400000,0x92300054=0x0,0x803d671c=0x92500000,0x803d681c=1,0x803d6834=0x3f800000,0x803d6830=0x3f80a3d7
// ppcdiff-run: PPC_RET=fn_80289EA8=0 PPC_POKE=0x803d67e8=0,0x803d67e0=1,0x803d5278=0x3c83126f,0x803d5268=100,0x803d62d4=0x92100000,0x803d6414=0x92200000,0x803d6734=1,0x803d62e4=0,0x803d6424=0,0x803d6738=1,0x803d62f4=0,0x803d6434=0,0x803d673c=0,0x803d6304=0,0x803d6444=0,0x803d6740=0,0x803d6314=0,0x803d6454=0,0x803d6744=0,0x803d6324=0,0x803d6464=0,0x803d6748=0,0x803d6334=0,0x803d6474=0,0x803d674c=0,0x803d6344=0,0x803d6484=0,0x803d6750=0,0x803d6354=0,0x803d6494=0,0x803d6754=0,0x803d6364=0,0x803d64a4=0,0x803d6758=0,0x803d6374=0,0x803d64b4=0,0x803d675c=0,0x803d6384=0,0x803d64c4=0,0x803d6760=0,0x803d6394=0,0x803d64d4=0,0x803d6764=0,0x803d63a4=0,0x803d64e4=0,0x803d6768=0,0x803d63b4=0,0x803d64f4=0,0x803d676c=0,0x803d63c4=0,0x803d6504=0,0x803d6770=0,0x803d63d4=0,0x803d6514=0,0x803d6774=0,0x803d63e4=0,0x803d6524=0,0x803d6778=0,0x803d63f4=0,0x803d6534=0,0x803d677c=0,0x803d6404=0,0x803d6544=0,0x803d6780=0,0x92100004=0x800,0x921000c4=0x92110000,0x9210000c=0x92300000,0x92100030=0x40a00000,0x921000b4=0x92400000,0x92110004=0x0,0x921100c4=0x0,0x9211000c=0x92300000,0x92110030=0x3a83126f,0x921100b4=0x92400000,0x92200004=0x800,0x922000c4=0x92210000,0x9220000c=0x92300000,0x92200030=0x40a00000,0x922000b4=0x92400000,0x92210004=0x0,0x922100c4=0x0,0x9221000c=0x92300000,0x92210030=0x3a83126f,0x922100b4=0x92400000,0x92300054=0x2000,0x803d671c=0x92500000,0x803d681c=1,0x803d6834=0x3f800000,0x803d6830=0x3f80a3d7
// ppcdiff-run: PPC_RET=fn_80289EA8=1 PPC_POKE=0x803d67e8=0,0x803d67e0=1,0x803d5278=0x3c83126f,0x803d5268=100,0x803d62d4=0x92100000,0x803d6414=0x92200000,0x803d6734=1,0x803d62e4=0,0x803d6424=0,0x803d6738=1,0x803d62f4=0,0x803d6434=0,0x803d673c=0,0x803d6304=0,0x803d6444=0,0x803d6740=0,0x803d6314=0,0x803d6454=0,0x803d6744=0,0x803d6324=0,0x803d6464=0,0x803d6748=0,0x803d6334=0,0x803d6474=0,0x803d674c=0,0x803d6344=0,0x803d6484=0,0x803d6750=0,0x803d6354=0,0x803d6494=0,0x803d6754=0,0x803d6364=0,0x803d64a4=0,0x803d6758=0,0x803d6374=0,0x803d64b4=0,0x803d675c=0,0x803d6384=0,0x803d64c4=0,0x803d6760=0,0x803d6394=0,0x803d64d4=0,0x803d6764=0,0x803d63a4=0,0x803d64e4=0,0x803d6768=0,0x803d63b4=0,0x803d64f4=0,0x803d676c=0,0x803d63c4=0,0x803d6504=0,0x803d6770=0,0x803d63d4=0,0x803d6514=0,0x803d6774=0,0x803d63e4=0,0x803d6524=0,0x803d6778=0,0x803d63f4=0,0x803d6534=0,0x803d677c=0,0x803d6404=0,0x803d6544=0,0x803d6780=0,0x92100004=0x0,0x921000c4=0x92110000,0x9210000c=0x92300000,0x92100030=0x3a83126f,0x921000b4=0x92400000,0x92110004=0x0,0x921100c4=0x0,0x9211000c=0x92300000,0x92110030=0x3a83126f,0x921100b4=0x92400000,0x92200004=0x0,0x922000c4=0x92210000,0x9220000c=0x92300000,0x92200030=0x3a83126f,0x922000b4=0x92400000,0x92210004=0x0,0x922100c4=0x0,0x9221000c=0x92300000,0x92210030=0x3a83126f,0x922100b4=0x92400000,0x92300054=0x0,0x803d671c=0x92500000,0x803d681c=0,0x803d6834=0x3f800000,0x803d6830=0x3f80a3d7
// ppcdiff-run: PPC_POKE=0x803d67e8=1
// ppcdiff-run: PPC_POKE=0x803d67e8=0,0x803d67e0=0
// ppcdiff-run: PPC_POKE=0x803d67e8=0,0x803d67e0=1,0x803d5278=0
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct Def { char pad[0x54]; U32 flags; };
struct Part {
    char pad0[4];
    U32 flags;                 // +0x04
    char pad8[4];
    GP(Def) def;               // +0x0c
    char pad10[0x20];
    F32 life;                  // +0x30
    char pad34[0x80];
    GP(void) emitter;          // +0xb4
    char padb8[0xc];
    GP(Part) next;             // +0xc4
};
struct PartList { GP(Part) head; S32 pad[3]; };
struct Mgr {
    char pad0[0x20];
    PartList active[20];       // +0x020
    PartList timed[20];        // +0x160
    char pad2a0[0x468 - 0x2a0];
    GP(GP(Part)) order;        // +0x468
    S32 orderCount;            // +0x46c
    char pad470[0x480 - 0x470];
    S32 slots[20];             // +0x480
    char pad4d0[0x52c - 0x4d0];
    S32 enabled;               // +0x52c
    S32 pad530;
    S32 paused;                // +0x534
    F32 dt;                    // +0x538
    F32 realDt;                // +0x53c
    char pad540[0x568 - 0x540];
    S32 fading;                // +0x568
    char pad56c[0x57c - 0x56c];
    F32 fadeEnd, fadeTime;     // +0x57c
    char pad584[0x608 - 0x584];
    S32 busy;                  // +0x608
};
struct Clock {
    char pad0[0xc];
    U32 ms;
    char pad10[0xc];
    F32 dt;
    float Seconds() const { return ms * 0.001f; }
};
struct Counter { S32 n; S32 pad[3]; };
extern "C" {
extern Mgr lbl_803D62B4;
extern Clock lbl_803D525C;
extern Counter lbl_803D68BC;
void fn_80291B40(Part*);
void fn_8028DF44(void);
void fn_8028DBDC(void);
int fn_80289EA8(int, int);
void fn_80289F10(int, int);
void fn_801B791C(PartList*, Part*);
void fn_801B79F0(PartList*, Part*);
void fn_802935D0(void*);
void fn_80290630(Part*, int);
}
// Per-frame update of the particle manager.
extern "C" void fn_8028DC5C(void)
{
    if (lbl_803D62B4.paused || !lbl_803D62B4.enabled) return;
    lbl_803D62B4.dt = lbl_803D525C.dt;
    lbl_803D62B4.realDt = lbl_803D525C.Seconds();
    if (__builtin_fabsf(lbl_803D62B4.dt) < 1e-7f) return;
    lbl_803D62B4.busy = 1;
    int i;
    Part* p;
    Part* cur;
    for (i = 0; i < 20; i++) {
        p = lbl_803D62B4.active[i].head;
        while (p) {
            cur = p;
            p = cur->next;
            if (cur->flags & 0x800) continue;
            if (cur->def->flags & 0x2000) continue;
            fn_80291B40(cur);
        }
    }
    fn_8028DF44();
    fn_8028DBDC();
    int lights = fn_80289EA8(0, 3);
    if (lights) fn_80289F10(0, 0);
    for (i = 0; i < 20; i++) {
        if (!lbl_803D62B4.slots[i]) continue;
        p = lbl_803D62B4.timed[i].head;
        while (p) {
            cur = p;
            p = cur->next;
            float dt = (cur->flags & 0x2000000) ? lbl_803D62B4.realDt : lbl_803D62B4.dt;
            cur->life -= dt;
            if (cur->life <= 0.0f) {
                fn_801B791C(&lbl_803D62B4.timed[i], cur);
                fn_801B79F0(&lbl_803D62B4.active[i], cur);
                if (cur->emitter) fn_802935D0(cur->emitter);
            }
        }
        if (!lbl_803D62B4.active[i].head) {
            lbl_803D62B4.busy = 0;
            continue;
        }
        lbl_803D62B4.orderCount = 0;
        for (cur = lbl_803D62B4.active[i].head; cur; cur = cur->next) {
            lbl_803D62B4.order[lbl_803D62B4.orderCount++] = cur;
            cur->flags |= 1;
        }
        for (int j = 0; j < lbl_803D62B4.orderCount; j++) {
            cur = lbl_803D62B4.order[j];
            if (cur->flags & 1) fn_80290630(cur, lights);
        }
    }
    if (lbl_803D62B4.fading) {
        lbl_803D62B4.fadeTime += lbl_803D62B4.dt;
        if (!(lbl_803D62B4.fadeTime <= lbl_803D62B4.fadeEnd)) lbl_803D62B4.fading = 0;
    }
    lbl_803D68BC.n = 0;
}
