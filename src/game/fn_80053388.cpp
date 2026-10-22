#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=0x803C64B8=0x34,a1+0x134=5,0x8039a160=8,0x8039a150=0x34,0x80399ef0=0 PPC_AFTER=fn_802386CC:a2+0=1
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=0x803C64B8=0x10,a1+0x134=0,0x803997a0=8,0x80399790=0x11,0x803997d4=0 PPC_AFTER=fn_802386CC:a2+0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_SEEDSTUB=1 PPC_AFTER=fn_802386CC:a2+0=1 PPC_POKE=0x803C64B8=0x34
// ppcdiff-run: PPC_ARGS=a2=2 PPC_SEEDSTUB=1 PPC_AFTER=fn_802386CC:a2+0=1 PPC_POKE=0x803C64B8=0x34
// ppcdiff-run: PPC_ARGS=a2=3 PPC_SEEDSTUB=1 PPC_AFTER=fn_802386CC:a2+0=1 PPC_POKE=0x803C64B8=0x34
// ppcdiff-run: PPC_ARGS=a2=4 PPC_SEEDSTUB=1 PPC_AFTER=fn_802386CC:a2+0=1 PPC_POKE=0x803C64B8=0x34
// ppcdiff-run: PPC_ARGS=a2=5 PPC_SEEDSTUB=1 PPC_AFTER=fn_802386CC:a2+0=1 PPC_POKE=0x803C64B8=0x34
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=0x803C64B8=0x34 PPC_AFTER=fn_802386CC:a2+0=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=4 PPC_RET=fn_802386CC=0
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Game { virtual ~Game(); };
struct Start { S32 a; S32 level; S32 prev; char pad[0x20 - 0xc]; S16 x20, x22; };
struct LevelInfo { S32 id; GP(const char) movie; char p8[8]; S32 next; char p14[0xc]; S32 flags; char p24[0x10]; };
struct Opts { char pad[0x20]; S32 x20; S32 x24; F32 music; F32 sfx; };
extern "C" {
extern Start lbl_803C64B4;
extern LevelInfo lbl_80399440[];        // level table
extern GP(char) lbl_80405788;              // sound system
extern GP(char) lbl_80404EDC;              // HUD
extern char lbl_8034C344[];
extern char lbl_8034F1DC[], lbl_8034F1E0[], lbl_8034F1E8[], lbl_8034F1F0[];
void fn_80272310(void);
void* fn_801BB8D8(unsigned int);        // operator new
Game* fn_8003C2E8(void*, void*, void*);
Game* fn_8003CA9C(void*, void*, void*);
Game* fn_80064770(void*, void*, void*);
void* fn_802383FC(void*);               // movie ctor
int fn_8023857C(void*, const char*, int);   // add movie file
void fn_802C78D8(const char*);
int fn_802384E8(void*, char* (*)(unsigned int));
int fn_802386CC(void*, S32*);           // play step
void fn_802388AC(void*);
void fn_80238424(void*, int);           // movie dtor
void fn_802C7904(void);
char* fn_8004F378(unsigned int);
void fn_80070D2C(Game*, int);
int fn_8025BB40(void*, float);
int fn_8025BBB4(void*, float);
int fn_8025BC0C(void*, float);
void fn_80055000(void*, const char*, unsigned int);   // store a flag word by name
}

// Switch the game mode: front end (1), title (2), intro movies then game (4), or game with the
// level's cut-scene movies first (3).
extern "C" void fn_80053388(char* h, int mode) {
    delete F(Game*, h, 0x110);
    F(Game*, h, 0x110) = 0;
    fn_80272310();
    switch (mode) {
    case 1:
        F(Game*, h, 0x110) = fn_8003C2E8(fn_801BB8D8(0xef0), h, h + 0x114);
        break;
    case 2:
        F(Game*, h, 0x110) = fn_8003CA9C(fn_801BB8D8(0x46a08), h, h + 0x114);
        break;
    case 4: {
        Opts* o = (Opts*)(h + 0x114);
        void* m = fn_802383FC(fn_801BB8D8(0x14));
        int done = 0;
        fn_8023857C(m, lbl_8034F1DC, 1);
        fn_8023857C(m, lbl_8034F1E0, 1);
        fn_8023857C(m, lbl_8034F1E8, 1);
        fn_8023857C(m, lbl_8034F1F0, 1);
        fn_802C78D8(lbl_8034C344);
        fn_802384E8(m, fn_8004F378);
        while (!done && fn_802386CC(m, &done)) {}
        fn_802388AC(m);
        if (m) fn_80238424(m, 3);
        fn_802C7904();
        F(Game*, h, 0x110) = fn_80064770(fn_801BB8D8(0x3914), h, o);
        o->x24 = 0;
        break;
    }
    case 3: {
        Opts* o = (Opts*)(h + 0x114);
        F(Game*, h, 0x110) = fn_80064770(fn_801BB8D8(0x3914), h, o);
        if (lbl_803C64B4.level == 0x34 && F(int, h, 0x134) == 5) {
            lbl_803C64B4.level = 0x40;
            fn_80070D2C(F(Game*, h, 0x110), 0);
        }
        while (lbl_80399440[lbl_803C64B4.level].flags & 8) {
            fn_802C78D8(lbl_8034C344);
            void* m = fn_802383FC(fn_801BB8D8(0x14));
            int done = 0;
            fn_8025BB40(lbl_80405788, o->music);
            fn_8025BBB4(lbl_80405788, o->sfx);
            fn_8025BC0C(lbl_80405788, o->music);
            if (lbl_803C64B4.level == 0x40) fn_8023857C(m, lbl_80399440[0x40].movie, 1);
            else fn_8023857C(m, lbl_80399440[lbl_803C64B4.level].movie, 0);
            fn_80055000(lbl_80404EDC + 0x15c, lbl_80399440[lbl_803C64B4.level].movie, 1);
            fn_802384E8(m, fn_8004F378);
            while (!done && fn_802386CC(m, &done)) {}
            fn_802388AC(m);
            if (m) fn_80238424(m, 3);
            fn_802C7904();
            lbl_803C64B4.level = lbl_80399440[lbl_803C64B4.level].next;
            if (lbl_803C64B4.level == 0x34) o->x20 = 1;
        }
        break;
    }
    }
    if (F(Game*, h, 0x110)) F(Game*, h, 0x4) = F(Game*, h, 0x110);
}
