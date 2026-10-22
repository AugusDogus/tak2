#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char lbl_8034BB24[], lbl_8034BB30[], lbl_8034BB40[];  // "SplashBig", "SplashMedium", "SplashSmall" (merged strings)
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_8003A998(char*);
int fn_8003A27C(char*);
int fn_8003A328(char*);
int fn_80038374(char*, int, int, int);  // read next token of the given kind
int fn_80190C20(const char*, const char*);   // strcmp
void fn_80088880(void*, int, Vec3f*);   // water splash of a size
void fn_8028D774(const char* name, Vec3f* pos, int, int, int, int, float, float, float, float, int, int, int, int);   // spawn effect
void fn_80038370(char*);
int fn_80038530(char*);
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
static inline char* Player(unsigned i) {
    Globals* g = (Globals*)lbl_80404F64;
    return i < g->count ? g->players[i] : 0;
}

// Command type 6 (effect) per-frame update: run the due script commands (position, optionally
// relative to player 0 or at player 0, and effects: splashes or a named effect).
extern "C" int fn_800372CC(char* p, float t) {
    if (!(F(float, p, 0x114) > t)) {
        do {
            if (!fn_8003A998(p)) return 0;
            switch (F(int, p, 0x20c)) {
            case 6:
                if (!fn_8003A27C(p)) return 0;
                if (F(unsigned, p, 0x130) & 0x8000000) F(Vec3f, p, 0x68) += F(Vec3f, Player(0), 0x34);
                break;
            case 7:
                F(Vec3f, p, 0x68) = F(Vec3f, Player(0), 0x34);
                break;
            case 8:
                if (!fn_8003A328(p)) return 0;
                break;
            case 9: {
                if (!fn_80038374(p, 0x1c, -1, -1)) return 0;
                char* name = p + 0x1a8;
                if (!fn_80190C20(name, lbl_8034BB24))
                    fn_80088880(F(void*, lbl_80404F64, 0x38fc), 0, &F(Vec3f, p, 0x68));
                else if (!fn_80190C20(name, lbl_8034BB30))
                    fn_80088880(F(void*, lbl_80404F64, 0x38fc), 1, &F(Vec3f, p, 0x68));
                else if (!fn_80190C20(name, lbl_8034BB40))
                    fn_80088880(F(void*, lbl_80404F64, 0x38fc), 2, &F(Vec3f, p, 0x68));
                else
                    fn_8028D774(name, &F(Vec3f, p, 0x68), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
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
