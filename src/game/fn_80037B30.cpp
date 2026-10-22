#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
extern char lbl_8034BAE8[];             // ".wav"
int fn_8003A998(char*);
int fn_8003A27C(char*);
int fn_800384C4(char*, int);
int fn_80038374(char*, int, int, int);  // read next token of the given kind
char* fn_80191110(const char*, const char*);   // strstr
void fn_801C0974(const char*, int);     // play 2D sound
void fn_801C0A78(const char*, Vec3f*, int, int);   // play 3D sound
void fn_80038370(char*);
int fn_80038530(char*);
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
static inline char* Player(unsigned i) {
    Globals* g = (Globals*)lbl_80404F64;
    return i < g->count ? g->players[i] : 0;
}

// Command type 10 (sound) per-frame update: run the due script commands (position, at player 0,
// play a sound by name: 2D when the optional keyword 0x35 is 1, else at the position).
extern "C" int fn_80037B30(char* p, float t) {
    if (!(F(float, p, 0x114) > t)) {
        do {
            if (!fn_8003A998(p)) return 0;
            switch (F(int, p, 0x20c)) {
            case 6:
                if (!fn_8003A27C(p)) return 0;
                break;
            case 7:
                F(Vec3f, p, 0x68) = F(Vec3f, Player(0), 0x34);
                break;
            case 9: {
                int flat = 0;
                if (fn_800384C4(p, 0x35)) flat = F(int, p, 0x1a0) == 1;
                if (!fn_80038374(p, 0x1d, -1, -1)) return 0;
                char* name = p + 0x1a8;
                if (!fn_80191110(name, lbl_8034BAE8)) {
                    if (flat) fn_801C0974(name, 0);
                    else fn_801C0A78(name, &F(Vec3f, p, 0x68), 0, 0);
                }
                break;
            }
            default:
                fn_80038370(p);
                return 0;
            }
            if (!fn_80038530(p)) return 0;
        } while (F(float, p, 0x114) <= t);
    }
    return 1;
}
