#include "port/types.h"
// ppcdiff-sweep: args=a2 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
// gptr=lbl_80404EDC
extern char* const lbl_80404EDC;               // front-end state (+0xac screen, +0xdc object, +0xe8/+0xec/+0xf0 flags, +0x140 float)
extern char* const lbl_80404F64;               // game globals (+0x3a0 mode object, +0x3878 audio object, +0x388c)
extern char* const lbl_80405788;               // sound/streaming object
extern S32 lbl_803C64B4[];               // selection counters: [1] last, [3] [4] [5] [6] [7] current ids
extern S32 lbl_803C64B8, lbl_803C64C0, lbl_803C64C8, lbl_803C64CC, lbl_803C64D0;
extern GP(char) lbl_8039117C[];             // help texts for screens 3.. (4 per screen)
extern GP(char) lbl_803911FC[];             // help texts for screens 0xb.. (4 per screen)
extern S32 lbl_80390F8C[], lbl_80391094[], lbl_803910CC[];   // {id, sound} 8-byte entries
extern char lbl_80399440[];              // item table (0x34 bytes per entry, flags at +0x20)
extern F32 lbl_8034CE58[], lbl_8034CE5C[], lbl_8034CE60[], lbl_8034CE64[];
extern char lbl_8034C660[], lbl_8034CCB4[];
extern char lbl_8034CDC4[], lbl_8034CDCC[], lbl_8034CDDC[], lbl_8034CDE4[], lbl_8034CDF0[], lbl_8034CDFC[];
extern char lbl_8034CE0C[], lbl_8034CE1C[], lbl_8034CE28[], lbl_8034CE34[], lbl_8034CE48[];
char* fn_8003DB30(char*);                // current item widget
int fn_8003DB9C(char*, char*);           // item index
void fn_800680E4(char*, int, int);       // switch the game mode/level
void fn_80070A80(char*);
void fn_8004A4E4(char*);
void fn_801C09A4(char*, int, float, float);   // play a sound
void fn_802602B8(char*, float);
void fn_802605D0(char*, float);
void fn_80260538(char*);
void fn_8025DC20(char*, int, int, float, float);
}

// Menu screen (vptr at +8): vtable entry +0x48 is the click feedback, +0x138 shows a message text;
// audio objects: entry +0x10 stops (vptr at +8, or at +0xc4 for the front-end object).
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
#define CLICK(o) VFN(void, (char*), o, 8, 0x48)(VTHIS(o, 8, 0x48))
#define SAY(o, m) VFN(void, (char*, const char*), o, 8, 0x138)(VTHIS(o, 8, 0x138), m)
#define STOP8(o) VFN(void, (char*), o, 8, 0x10)(VTHIS(o, 8, 0x10))
#define STOPC4(o) VFN(void, (char*), o, 0xc4, 0x10)(VTHIS(o, 0xc4, 0x10))
#define G lbl_80404EDC
#define GAME lbl_80404F64

// Menu input event: id is the activated command; changes the screen (+0xac), plays feedback and
// starts a mode change (fn_800680E4).
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0xffffffff,0x803C64B8=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x20,0x803C64B8=0x20
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=5,0x803C64B8=5
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x2a,0x803C64B8=0x2a
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0xffffffff,0x803C64B8=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x20,0x803C64B8=0x20
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=5,0x803C64B8=5
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x2a,0x803C64B8=0x2a
// ppcdiff-run: PPC_ARGS=a2=0x224 PPC_POKE=0x803C64C0=0xffffffff,0x803C64B8=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x224 PPC_POKE=0x803C64C0=0x20,0x803C64B8=0x20
// ppcdiff-run: PPC_ARGS=a2=0x224 PPC_POKE=0x803C64C0=5,0x803C64B8=5
// ppcdiff-run: PPC_ARGS=a2=0x224 PPC_POKE=0x803C64C0=0x2a,0x803C64B8=0x2a
// ppcdiff-run: PPC_ARGS=a2=0x226 PPC_POKE=0x803C64C0=0xffffffff,0x803C64B8=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x226 PPC_POKE=0x803C64C0=0x20,0x803C64B8=0x20
// ppcdiff-run: PPC_ARGS=a2=0x226 PPC_POKE=0x803C64C0=5,0x803C64B8=5
// ppcdiff-run: PPC_ARGS=a2=0x226 PPC_POKE=0x803C64C0=0x2a,0x803C64B8=0x2a
// ppcdiff-run: PPC_ARGS=a2=0x15d PPC_POKE=0x803C64D0=0x2a,0x80399494=0
// ppcdiff-run: PPC_ARGS=a2=0x15d PPC_POKE=0x803C64D0=3,0x80399494=0x40
// ppcdiff-run: PPC_ARGS=a2=0x15d PPC_POKE=0x803C64D0=3,0x80399494=0
// ppcdiff-run: PPC_ARGS=a2=0x15d PPC_POKE=0x803C64D0=3,0x80399494=0xffffffbf
// ppcdiff-run: PPC_ARGS=a2=0x177 PPC_POKE=0x803C64C4=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x177 PPC_POKE=0x803C64C4=2
// ppcdiff-run: PPC_ARGS=a2=0x178 PPC_POKE=0x803C64C8=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x179 PPC_POKE=0x803C64CC=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x178 PPC_POKE=0x803C64C8=1
// ppcdiff-run: PPC_ARGS=a2=0x179 PPC_POKE=0x803C64CC=1
// ppcdiff-run: PPC_ARGS=a2=0x175 PPC_POKE=0x803C64D0=1
// ppcdiff-run: PPC_ARGS=a2=0x176 PPC_POKE=0x803C64D0=1
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x18
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x18,0x803C64B8=0x18
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x17
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x17,0x803C64B8=0x17
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x2b
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x2b,0x803C64B8=0x2b
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x2e
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x2e,0x803C64B8=0x2e
extern "C" void fn_80041AE8(char* p, int id) {
    char* s = p;
    char* menu = p + 0x10;
    char* cur = fn_8003DB30(menu);
    switch (id) {
    case 0x110:
        F(S32, G, 0xac) = 0;
        lbl_803C64B4[1] = lbl_803C64B4[3];
        F(S32, F(GP(char), GAME, 0x3a0), 0x20) = 7;
        fn_800680E4(GAME, lbl_803C64B4[1], 0);
        CLICK(s);
        break;
    case 0x100:
    case 0x223:
    case 0x224:
    case 0x226:
        if (id != 0x100) {
            if (id == 0x223) lbl_803C64B4[3] = 1;
            if (id == 0x224) lbl_803C64C0 = 2;
            if (id == 0x226) lbl_803C64C0 = 0;
        }
        if (lbl_803C64B4[3] == -1) {
            F(S32, G, 0xac) = 0;
            F(S32, G, 0xe8) = 1;
            F(S32, GAME, 0x3888) = 1;
            fn_80070A80(GAME);
        } else if ((unsigned)(lbl_803C64B4[3] - 0x18) <= 0x12) {
            CLICK(s);
            lbl_803C64B4[1] = lbl_803C64B4[3];
            F(S32, G, 0xac) = 7;
            STOP8(F(GP(char), GAME, 0x3878));
        } else {
            F(S32, G, 0xac) = 0;
            lbl_803C64B4[1] = lbl_803C64B4[3];
            F(S32, F(GP(char), GAME, 0x3a0), 0x20) = 7;
            fn_800680E4(GAME, lbl_803C64B4[1], 0);
        }
        if ((unsigned)(lbl_803C64B8 - 0x18) > 0x12) CLICK(s);
        break;
    case 0x15d:
        CLICK(s);
        if (lbl_803C64B4[7] == 0x2a) {
            F(S32, G, 0xc8) = 0;
            F(S32, G, 0xc0) = -1;
            F(S32, G, 0xc4) = 1;
            lbl_803C64B4[1] = lbl_803C64B4[7];
            F(S32, F(GP(char), GAME, 0x3a0), 0x20) = 7;
            fn_800680E4(GAME, lbl_803C64B4[1], 0);
        } else {
            F(S32, G, 0xc8) = 1;
            int v = (F(U32, lbl_80399440 + 0x20, lbl_803C64B4[7] * 0x34) >> 6) & 1;
            if (v) {
                F(S32, G, 0xac) = 1;
                STOP8(F(GP(char), GAME, 0x3878));
            } else {
                STOPC4(F(GP(char), G, 0xdc));
                F(S32, G, 0xac) = v;
                F(S32, F(GP(char), GAME, 0x3a0), 0x20) = 7;
                fn_800680E4(GAME, lbl_803C64B4[7], 0);
            }
        }
        break;
    case 0x101:
        F(S32, G, 0xe8) = 1;
        F(S32, G, 0xac) = 0;
        F(S32, GAME, 0x3888) = 0;
        fn_80070A80(GAME);
        CLICK(s);
        break;
    case 0x12d:
        CLICK(s);
        F(S32, G, 0xac) = 1;
        STOP8(F(GP(char), GAME, 0x3878));
        break;
    case 0x152:
        CLICK(s);
        F(S32, GAME, 0x28) = 1;
        break;
    case 0x10d:
        CLICK(s);
        F(S32, G, 0xec) = 1;
        fn_8004A4E4(F(GP(char), GAME, 0x388c) + 0x30000 + 0x1ca4);
        fn_801C09A4(lbl_8034C660, 0, lbl_8034CE58[0], lbl_8034CE5C[0]);
        break;
    case 0x225:
        F(S32, G, 0xac) = 0;
        SAY(s, lbl_8034CDC4);
        break;
    case 0x122:
        F(S32, G, 0xac) = 2;
        SAY(s, lbl_8034CDCC);
        break;
    case 0x124:
        F(S32, G, 0xac) = 2;
        SAY(s, lbl_8034CDDC);
        break;
    case 0x125:
        F(S32, G, 0xac) = 2;
        SAY(s, lbl_8034CDE4);
        break;
    case 0x126:
        F(S32, G, 0xac) = 2;
        SAY(s, lbl_8034CDF0);
        break;
    case 0x123:
        F(S32, G, 0xac) = 2;
        SAY(s, lbl_8034CDFC);
        break;
    case 0x135:
        SAY(s, lbl_8034CE0C);
        break;
    case 0x130:
        F(S32, G, 0xac) = 2;
        SAY(s, lbl_8034CE1C);
        break;
    case 0x151:
        F(S32, G, 0xac) = 1;
        SAY(s, lbl_8034CE28);
        break;
    case 0x174:
        CLICK(s);
        F(S32, G, 0xac) = F(S32, G, 0xac) + 1;
        STOP8(F(GP(char), GAME, 0x3878));
        break;
    case 0x170:
        CLICK(s);
        F(S32, G, 0xac) = 2;
        STOP8(F(GP(char), GAME, 0x3878));
        break;
    case 0x171:
        CLICK(s);
        F(S32, G, 0xac) = 3;
        STOP8(F(GP(char), GAME, 0x3878));
        break;
    case 0x172:
        CLICK(s);
        F(S32, G, 0xac) = 0xb;
        STOP8(F(GP(char), GAME, 0x3878));
        break;
    case 0x173:
        CLICK(s);
        F(S32, G, 0xac) = 0xd;
        STOP8(F(GP(char), GAME, 0x3878));
        lbl_803C64B4[6] = -1;
        lbl_803C64B4[4] = -1;
        lbl_803C64B4[5] = -1;
        break;
    case 0x12e:
        SAY(s, lbl_8034CE34);
        break;
    case 0x17b:
        SAY(s, lbl_8034CE48);
        break;
    case 0x175:
        SAY(s, lbl_8039117C[(F(S32, G, 0xac) - 3) * 4 + fn_8003DB9C(menu, cur)]);
        break;
    case 0x176:
        SAY(s, lbl_803911FC[(F(S32, G, 0xac) - 0xb) * 4 + fn_8003DB9C(menu, cur)]);
        break;
    case 0x177:
        if (lbl_803C64B4[4] == -1) {
            fn_801C09A4(lbl_8034CCB4, 0, lbl_8034CE58[0], lbl_8034CE60[0]);
        } else {
            fn_802602B8(lbl_80405788, lbl_8034CE58[0]);
            F(S32, lbl_80405788, 0x7c) = 0;
            F(S32, lbl_80405788, 0x88) = 3;
            fn_802605D0(lbl_80405788, F(F32, G, 0x140));
            fn_80260538(lbl_80405788);
            fn_8025DC20(lbl_80405788, lbl_80390F8C[lbl_803C64B4[4] * 2 + 1], 1, lbl_8034CE64[0], lbl_8034CE5C[0]);
        }
        break;
    case 0x178:
        if (lbl_803C64C8 == -1) fn_801C09A4(lbl_8034CCB4, 0, lbl_8034CE58[0], lbl_8034CE60[0]);
        else fn_801C09A4((char*)lbl_80391094[lbl_803C64C8 * 2 + 1], 0, lbl_8034CE58[0], lbl_8034CE5C[0]);
        break;
    case 0x179:
        if (lbl_803C64CC == -1) fn_801C09A4(lbl_8034CCB4, 0, lbl_8034CE58[0], lbl_8034CE60[0]);
        else fn_801C09A4((char*)lbl_803910CC[lbl_803C64CC * 2 + 1], 0, lbl_8034CE58[0], lbl_8034CE5C[0]);
        break;

    case 0x15b:
        F(S32, G, 0xac) = 0;
        STOPC4(F(GP(char), G, 0xdc));
        F(S32, G, 0xf0) = 0;
        F(S32, F(GP(char), GAME, 0x3a0), 0x20) = 7;
        fn_800680E4(GAME, lbl_803C64D0, 0);
        break;
    case 0x15c:
        F(S32, G, 0xac) = 0;
        STOPC4(F(GP(char), G, 0xdc));
        F(S32, G, 0xf0) = 1;
        F(S32, F(GP(char), GAME, 0x3a0), 0x20) = 7;
        fn_800680E4(GAME, lbl_803C64D0, 0);
        break;
    }
}
