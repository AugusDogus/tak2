#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
extern GP(char) lbl_80404E04;   // meters HUD
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo lbl_80399440[];
void fn_800F1588(char*);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
static inline char* Player(unsigned i) {
    Globals* g = (Globals*)lbl_80404F64;
    return i < g->count ? g->players[i] : 0;
}

// Script: update the meters HUD with both players' health fractions (second player only in
// two-player levels).
extern "C" void fn_8001E30C(void) {
    char* h = lbl_80404E04;
    if (h) {
        char* g = lbl_80404F64;
        char* p = F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
        char* g2 = lbl_80404EDC;
        F(float, h, 0x24) = F(float, p, 0x21c) / F(float, p, 0x220);
        unsigned f = lbl_80399440[F(int, F(char*, g, 0x3a0), 0x4)].flags;
        int two = (f & 0x10) || (F(int, g2, 0xf0) && (f & 0x40));
        if (two) {
            char* q = Player(1);
            F(float, lbl_80404E04, 0x240) = F(float, q, 0x21c) / F(float, q, 0x220);
        }
        fn_800F1588(lbl_80404E04);
    }
}
