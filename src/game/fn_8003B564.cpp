#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_8040572C;              // spawn point table (0xe0-byte entries)
extern GP(char) lbl_80405788;
extern char lbl_8034BDA4[];             // "overfals"
extern const F32 lbl_8034BDB0[];
int fn_8029989C(int);
int fn_80299838(int);
int fn_80190C20(const char*, const char*);   // strcmp
void fn_80260484(void*);
int fn_8003AC08(char*, int);            // stop the running script
void fn_80299590(int, int, int);
void fn_802152F4(void*, int);
void fn_8003BAF4(char*);
void fn_80066AC8(void*, int);
}

static inline char* Player(unsigned i) {
    Globals* g = (Globals*)lbl_80404F64;
    return i < g->count ? g->players[i] : 0;
}

// End the running cutscene (if it may end now, or when forced): stop the script, restore the
// player, camera and spawn point; 1 if it ended.
extern "C" int fn_8003B564(char* p, int force) {
    unsigned f = F(unsigned, p, 0x4c);
    if (!(f & 0x800)) return 0;
    if (!(f & 0x20) && !force) return 0;
    int restore = 0;
    if (fn_8029989C(0) || fn_80299838(0)) restore = 1;
    if (!fn_80190C20(p + 0x20, lbl_8034BDA4)) restore = 1;
    fn_80260484(lbl_80405788 + 0xcc);
    fn_8003AC08(p, 0);
    if (restore) {
        char* g = lbl_80404F64;
        fn_80299590(2, 0, 0);
        F(int, g, 0x3910) = F(int, g, 0x40c) + 3;
    }
    fn_802152F4(lbl_8040572C + F(int, p, 0x64) * 0xe0, 1);
    if (!(F(unsigned, p, 0x4c) & 0x10)) fn_8003BAF4(p);
    char* g = lbl_80404F64;
    F(int, g, 0x38dc) = 0;
    fn_80066AC8(g, 1);
    F(float, Player(0), 0x224) = lbl_8034BDB0[0];
    return 1;
}
