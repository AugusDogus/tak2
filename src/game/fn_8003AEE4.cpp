#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Path30 { S32 w[7]; S16 h; };
extern "C" {
extern GP(char) gWorld;              // game globals
extern GP(char) gGame;              // HUD
extern GP(void) gSound;
extern char lbl_8034BBF0[];             // "shamanlevel"
extern Path30 lbl_8034BBFC;             // "CutScene\\AnmlTmpl\\PSNewAb.cut"
extern char lbl_8034BC1C[];             // "CutScene\\%s\\%s.cut"
extern char lbl_8034BC30[];             // "Cut scene \"%s\" plays here."
extern const F32 lbl_8034BD68[];      // 3.0
extern const F32 lbl_8034BD6C[];      // 10000.0
extern const F32 lbl_8034BD70[];      // 0.0
extern GP(char) lbl_80390EB0[];            // cutscenes with a title card ("" terminated)
int fn_8003AC08(char*, int);            // stop the running script
char* strncpy(char*, const char*, int);  // strncpy
int strcasecmp(const char*, const char*);   // strcmp
const char* CWorld_GetLevelDir(void*);         // current level name
int sprintf(char*, const char*, ...);    // sprintf
int StreamQueue__SetPaused(void*, int);
void* UberFile_OpenAsync(const char*, void*, void*);   // load file
void fn_8005574C(void*, float, const char*, int);   // show message
void fn_801B7718(const char*, int);
void fn_80066AC8(void*, int);
void fn_80055000(void*, const char*, int);   // show title card
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
static inline char* Player(unsigned i) {
    Globals* g = (Globals*)gWorld;
    return i < g->count ? g->players[i] : 0;
}

static inline char* PlayerOf(char* g, unsigned i) {
    Globals* G = (Globals*)g;
    return i < G->count ? G->players[i] : 0;
}

static inline void Begin(char* p, char* g) {
    F(unsigned, p, 0x4c) |= 0x4c00;
    fn_80066AC8(g, 0);
}

// Start a cutscene script by name: stop the current one, load CutScene\<level>\<name>.cut and
// set up the player and HUD. If the file is missing, a placeholder message is shown.
extern "C" int fn_8003AEE4(char* p, const char* name, int a, int b, int c) {
    int was = fn_8003AC08(p, 0);
    F(unsigned, p, 0x4c) = 0;
    if (a) F(unsigned, p, 0x4c) = 0x20;
    if (!c) F(unsigned, p, 0x4c) |= 0x100;
    F(int, p, 0x64) = b;
    F(int, p, 0x58) = 0;
    if (was) F(unsigned, p, 0x4c) |= 0x1000;
    strncpy(p + 0x20, name, 0x20);
    F(char, p, 0x3f) = 0;
    F(unsigned, p, 0x4c) |= 0x80000;
    char path[100];
    if (!strcasecmp(name, lbl_8034BBF0)) {
        __builtin_memcpy(path, &lbl_8034BBFC, 30);
        F(unsigned, p, 0x4c) |= 0x8000000;
    } else {
        sprintf(path, lbl_8034BC1C, CWorld_GetLevelDir(gWorld), name);
    }
    StreamQueue__SetPaused(gSound, 1);
    F(int, p, 0xa4) = 30;
    F(void*, p, 0x0) = UberFile_OpenAsync(path, p + 0x4, p + 0x8);
    if (!F(void*, p, 0x0)) {
        char msg[100];
        sprintf(msg, lbl_8034BC30, name);
        fn_8005574C(gGame + 0x516c, lbl_8034BD68[0], msg, 1);
        fn_801B7718(path, 1);
        return 0;
    }
    Begin(p, gWorld);
    char* g = gWorld;
    F(int, g, 0x38dc) = 1;
    F(float, PlayerOf(g, 0), 0x224) = lbl_8034BD6C[0];
    int i;
    for (i = 0; strcasecmp(name, lbl_80390EB0[i]) && lbl_80390EB0[i][0]; i++)
        ;
    if (lbl_80390EB0[i][0]) fn_80055000(gGame + 0x15c, lbl_80390EB0[i], 1);
    g = gWorld;
    F(float, p, 0xa8) = lbl_8034BD70[0];
    F(int, g, 0x3910) = 0x7fffffff;
    return 1;
}
