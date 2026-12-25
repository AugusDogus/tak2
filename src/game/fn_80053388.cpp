#include "port/types.h"
struct Game { virtual ~Game(); };
struct Start { S32 a; S32 level; S32 prev; char pad[0x20 - 0xc]; S16 x20, x22; };
struct LevelInfo { S32 id; GP(const char) movie; char p8[8]; S32 next; char p14[0xc]; S32 flags; char p24[0x10]; };
struct Opts {
    char pad[0x20];
    S32 state;
    S32 x24;
    F32 music;
    F32 sfx;
    char pad2[0x18];
    void Clear() { x24 = 0; }
    void Started() { state = 1; }
    void ApplyVolume();                 // pass the stored volumes to the sound system
};
struct Flags { char d[4]; };
struct Hud {
    S32 x0;
    GP(Game) cur;                       // +0x4
    char pad8[0x108];
    GP(Game) game;                      // +0x110
    Opts opts;                          // +0x114
    Flags flags;                        // +0x15c
};
extern "C" {
extern Start lbl_803C64B4;
extern LevelInfo gLevels[];        // level table
extern GP(void) gSound;           // sound system
extern GP(Hud) gGame;            // HUD
void fn_80272310(void);
void* Heap_New(unsigned int);        // operator new
Game* fn_8003C2E8(void*, void*, void*);
Game* fn_8003CA9C(void*, void*, void*);
Game* CWorld_ctor(void*, void*, void*);
void* FmvQueue__Construct(void*);               // movie ctor
int FmvQueue__AddMovie(void*, const char*, int);   // add movie file
void fn_802C78D8(const char*);
int fn_802384E8(void*, char* (*)(unsigned int));
int fn_802386CC(void*, S32*);           // play step
void fn_802388AC(void*);
void FmvQueue__Destroy(void*, int);           // movie dtor
void fn_802C7904(void);
char* fn_8004F378(unsigned int);
void fn_80070D2C(Game*, int);
int Audio__SetMasterSfxVolume(void*, float);
int Audio__SetMasterMusicVolume(void*, float);
int Audio__SetMasterDialogVolume(void*, float);
void fn_80055000(void*, const char*, unsigned int);   // store a flag word by name
}

inline void Opts::ApplyVolume() {
    Audio__SetMasterSfxVolume(gSound, music);
    Audio__SetMasterMusicVolume(gSound, sfx);
    Audio__SetMasterDialogVolume(gSound, music);
}

// Switch the game mode: front end (1), title (2), intro movies then game (4), or game with the
// level's cut-scene movies first (3).
extern "C" void CGameMgr_SetMode(Hud* h, int mode) {
    if (h->game) delete h->game;
    h->game = 0;
    fn_80272310();
    switch (mode) {
    case 1:
        h->game = fn_8003C2E8(Heap_New(0xef0), h, &h->opts);
        break;
    case 2:
        h->game = fn_8003CA9C(Heap_New(0x46a08), h, &h->opts);
        break;
    case 4: {
        void* m = FmvQueue__Construct(Heap_New(0x14));
        S32 done = 0;
        FmvQueue__AddMovie(m, "thq", 1);
        FmvQueue__AddMovie(m, "nick", 1);
        FmvQueue__AddMovie(m, "avlogo", 1);
        FmvQueue__AddMovie(m, "BinkLogo", 1);
        fn_802C78D8("fonts\\karavan");
        fn_802384E8(m, fn_8004F378);
        while (!done && fn_802386CC(m, &done)) {}
        fn_802388AC(m);
        if (m) FmvQueue__Destroy(m, 3);
        fn_802C7904();
        h->game = CWorld_ctor(Heap_New(0x3914), h, &h->opts);
        h->opts.Clear();
        break;
    }
    case 3: {
        h->game = CWorld_ctor(Heap_New(0x3914), h, &h->opts);
        if (lbl_803C64B4.level == 0x34 && h->opts.state == 5) {
            lbl_803C64B4.level = 0x40;
            fn_80070D2C(h->game, 0);
        }
        while (gLevels[lbl_803C64B4.level].flags & 8) {
            fn_802C78D8("fonts\\karavan");
            void* m = FmvQueue__Construct(Heap_New(0x14));
            S32 done = 0;
            h->opts.ApplyVolume();
            if (lbl_803C64B4.level == 0x40) FmvQueue__AddMovie(m, gLevels[lbl_803C64B4.level].movie, 1);
            else FmvQueue__AddMovie(m, gLevels[lbl_803C64B4.level].movie, 0);
            fn_80055000(&gGame->flags, gLevels[lbl_803C64B4.level].movie, 1);
            fn_802384E8(m, fn_8004F378);
            while (!done && fn_802386CC(m, &done)) {}
            fn_802388AC(m);
            if (m) FmvQueue__Destroy(m, 3);
            fn_802C7904();
            lbl_803C64B4.level = gLevels[lbl_803C64B4.level].next;
            if (lbl_803C64B4.level == 0x34) h->opts.Started();
        }
        break;
    }
    }
    if (h->game) h->cur = h->game;
}
