// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x2a
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x2f
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x30
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x2d
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x33
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x2b
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x34
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x10
#include "port/types.h"
struct Creature {
    char p0[0x1fc];
    S32 type;               // +0x1fc
    char p1[0x824 - 0x200];
    S32 kind;               // +0x824
    S32 f828, f82c;
    F32 health;             // +0x830
    F32 f834, f834Sq;       // four ranges and their squares
    F32 f83c, f83cSq;
    F32 f844, f844Sq;
    F32 f84c, f84cSq;
    F32 f854;
    S32 f858, f85c, f860, f864, f868, f86c, f870, f874, f878, f87c, f880;
    F32 f884, f888;
    S32 f88c;
    F32 f890;
    S32 f894, f898, f89c[3];
    char p2[0x8dc - 0x8a8];
    S32 f8dc, f8e0;
    char p3[0x990 - 0x8e4];
    S32 f990[5];
    char p4[0xac0 - 0x9a4];
    S32 fac0;
};
// Set up the tuning of a creature by its kind (object type - 0x2a): health, the four ranges (and their squares)
// and three flags; then the runtime fields are cleared.
static inline float Sq(float x) { return x * x; }
extern "C" void fn_800D0554(Creature* s)
{
    s->kind = s->type - 0x2a;
    switch (s->kind) {
    case 0:
        s->f834 = 10.0f;
        s->f84c = 1.0f;
        s->f860 = 0;
        s->health = 1.0f;
        s->f874 = 0;
        s->f87c = 1;
        break;
    case 5:
        s->f834 = 10.0f;
        s->f84c = 1.0f;
        s->f860 = 0;
        s->f874 = 0;
        s->health = 1.0f;
        s->f87c = 0;
        break;
    case 6:
        s->f834 = 10.0f;
        s->f844 = 4.0f;
        s->f83c = 1.0f;
        s->f860 = 0;
        s->f874 = 0;
        s->health = 1.0f;
        s->f87c = 0;
        break;
    case 3:
        s->f834 = 10.0f;
        s->f844 = 4.0f;
        s->f83c = 1.0f;
        s->f860 = 0;
        s->f874 = 0;
        s->health = 1.0f;
        s->f87c = 0;
        s->f84c = 2.0f;
        break;
    case 9:
        s->f834 = 15.0f;
        s->f83c = 5.0f;
        s->f84c = 2.0f;
        s->health = 2.4f;
        s->f860 = 0;
        s->f874 = 0;
        s->f87c = 0;
        break;
    default:
        s->f834 = 10.0f;
        s->f84c = 2.0f;
        s->health = 1.0f;
        s->f860 = 0;
        s->f874 = 0;
        s->f83c = 0.0f;
        s->f87c = 0;
        s->f844 = 0.0f;
        break;
    }
    s->f880 = 0;
    s->f884 = 0.0f;
    s->f888 = 0.0f;
    s->f828 = 0;
    s->f82c = 0;
    s->f85c = 0;
    s->f8dc = 0;
    s->f8e0 = 0;
    s->f894 = 0;
    s->f878 = 0;
    s->f88c = 0;
    s->f898 = 0;
    s->f858 = 0;
    s->f868 = 0;
    s->f86c = 0;
    s->f834Sq = Sq(s->f834);
    s->f83cSq = Sq(s->f83c);
    s->f844Sq = Sq(s->f844);
    s->f84cSq = Sq(s->f84c);
    s->f890 = 0.0f;
    s->f870 = 0;
    s->f854 = 1.0f;
    int i;
    for (i = 0; i < 3; i++) s->f89c[i] = 0;
    for (i = 0; i < 5; i++) s->f990[i] = 0;
    s->fac0 = 0;
}
