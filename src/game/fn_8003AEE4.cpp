#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Path30 { S32 w[7]; S16 h; };
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // HUD
extern GP(void) lbl_80405788;
extern char lbl_8034BBF0[];             // "shamanlevel"
extern Path30 lbl_8034BBFC;             // "CutScene\\AnmlTmpl\\PSNewAb.cut"
extern char lbl_8034BC1C[];             // "CutScene\\%s\\%s.cut"
extern char lbl_8034BC30[];             // "Cut scene \"%s\" plays here."
extern const F32 lbl_8034BD68[];      // 3.0
extern const F32 lbl_8034BD6C[];      // 10000.0
extern const F32 lbl_8034BD70[];      // 0.0
extern GP(char) lbl_80390EB0[];            // cutscenes with a title card ("" terminated)
int fn_8003AC08(char*, int);            // stop the running script
char* fn_80191044(char*, const char*, int);  // strncpy
int fn_80190C20(const char*, const char*);   // strcmp
const char* fn_80068908(void*);         // current level name
int fn_8018E650(char*, const char*, ...);    // sprintf
void fn_8026063C(void*, int);
void* fn_801B8D84(const char*, void*, void*);   // load file
void fn_8005574C(void*, const char*, int, float);   // show message
void fn_801B7718(const char*, int);
void fn_80066AC8(void*, int);
void fn_80055000(void*, const char*, int);   // show title card
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
static inline char* Player(unsigned i) {
    Globals* g = (Globals*)lbl_80404F64;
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
    fn_80191044(p + 0x20, name, 0x20);
    F(char, p, 0x3f) = 0;
    F(unsigned, p, 0x4c) |= 0x80000;
    char path[100];
    if (!fn_80190C20(name, lbl_8034BBF0)) {
        __builtin_memcpy(path, &lbl_8034BBFC, 30);
        F(unsigned, p, 0x4c) |= 0x8000000;
    } else {
        fn_8018E650(path, lbl_8034BC1C, fn_80068908(lbl_80404F64), name);
    }
    fn_8026063C(lbl_80405788, 1);
    F(int, p, 0xa4) = 30;
    F(void*, p, 0x0) = fn_801B8D84(path, p + 0x4, p + 0x8);
    if (!F(void*, p, 0x0)) {
        char msg[100];
        fn_8018E650(msg, lbl_8034BC30, name);
        fn_8005574C(lbl_80404EDC + 0x516c, msg, 1, lbl_8034BD68[0]);
        fn_801B7718(path, 1);
        return 0;
    }
    Begin(p, lbl_80404F64);
    char* g = lbl_80404F64;
    F(int, g, 0x38dc) = 1;
    F(float, PlayerOf(g, 0), 0x224) = lbl_8034BD6C[0];
    int i;
    for (i = 0; fn_80190C20(name, lbl_80390EB0[i]) && lbl_80390EB0[i][0]; i++)
        ;
    if (lbl_80390EB0[i][0]) fn_80055000(lbl_80404EDC + 0x15c, lbl_80390EB0[i], 1);
    g = lbl_80404F64;
    F(float, p, 0xa8) = lbl_8034BD70[0];
    F(int, g, 0x3910) = 0x7fffffff;
    return 1;
}
