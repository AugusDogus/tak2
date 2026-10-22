#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_8003A998(char*);
int fn_8003A0A0(char*);
int fn_8003A27C(char*);
int fn_8003A328(char*);
void fn_8003A534(char*, int);
void fn_80038370(char*);
int fn_80038530(char*);
void fn_80039688(char*, float);
void fn_800399C8(char*);
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
static inline char* Player(unsigned i) {
    Globals* g = (Globals*)lbl_80404F64;
    return i < g->count ? g->players[i] : 0;
}

// Command type 5 per-frame update: run the due script commands (a position command can be
// relative to player 0 when flag 0x8000000 is set).
extern "C" int fn_80037118(char* p, float t) {
    if (!(F(float, p, 0x114) > t)) {
        do {
            if (!fn_8003A998(p)) return 0;
            switch (F(int, p, 0x20c)) {
            case 5:
                if (!fn_8003A0A0(p)) return 0;
                break;
            case 6:
                if (!fn_8003A27C(p)) return 0;
                if (F(unsigned, p, 0x130) & 0x8000000) F(Vec3f, p, 0x68) += F(Vec3f, Player(0), 0x34);
                break;
            case 8:
                if (!fn_8003A328(p)) return 0;
                break;
            case 10:
                fn_8003A534(p, 0);
                break;
            case 11:
                fn_8003A534(p, 1);
                break;
            default:
                fn_80038370(p);
                return 0;
            }
            if (!fn_80038530(p)) return 0;
        } while (F(float, p, 0x114) <= t);
    }
    fn_80039688(p, t);
    fn_800399C8(p);
    return 1;
}
