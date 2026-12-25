// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=1,0x921001b8=1,0x921000c0=0
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=0xe,a1+0x448=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=1,0x921001b8=0xe,a1+0x448=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=1,0x921001b8=1,0x921000c0=0x3f800000,a1+0x448=1,a1+0x454=0x3f800000,a1+0x450=0x3a83126f,0x92000038=0xc2c80000
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=1,0x921001b8=1,0x921000c0=0x3f800000,a1+0x448=1,a1+0x454=0x3f800000,a1+0x450=0x461c4000,0x92000038=0xc2c80000
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92005bf8=0x92100000,0x921001b0=1,0x921001b8=1,0x921000c0=0x3f800000,a1+0x448=1,a1+0x454=0x3f800000,0x92000038=0x42c80000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Shape {
    char p0[4];
    Vec3f lo, hi;            // +4, +0x10
    char p1c[8];
    Vec3f* pos;              // +0x24
};
struct Body { VS8(a) VS6(b) virtual Shape* GetShape(); };   // slot 14
struct Entity {
    char p0[0x34];
    Vec3f pos;
    char p40[0x190 - 0x40];
};
struct Glider {
    char p0[0xc0];
    F32 fc0;
    char pc4[0x1b0 - 0xc4];
    S32 mode;
    S32 f1b4;
    S32 next;
    int Open() {
        int r = 0;
        if (mode == 0xe || next == 0xe || !(fc0 <= 0.0f)) r = 1;
        return r;
    }
};
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x5bf8 - 0x40];
    GP(Glider) glider;
};
struct Vent : Entity, Body {
    char p194[0x448 - 0x194];
    S32 sound;
    char p44c[4];
    F32 max;
    F32 rate;
    float Top() { float y = GetShape()->pos->y; return y + GetShape()->hi.y; }
    float Bottom() { float y = GetShape()->pos->y; return y + GetShape()->lo.y; }
};
extern "C" {
void fn_8010F2C8(Player*, Vec3f*, float, float, float);        // lift the player
int fn_801C0BD0(const char*, char*, float, float, S32*);   // sound on an object
}
// Updraft of a vent (s) on the player pl while the player's glider is open (meter +0x5bf8 in mode 0xe, or its
// +0xc0 above 0): the vent's loop sound starts (+0x448) and the player is lifted by (top of the vent - player
// height) * +0x454, at most +0x450, with the player's height above the vent's bottom and the vent's height
// passed along. The vent's top / bottom come from its shape (+0x190).
extern "C" void fn_800ACC68(Vent* s, Player* pl)
{
    if (!pl->glider->Open()) return;
    if (!s->sound) fn_801C0BD0("airgeyser2_L", (char*)s, 0.3f, 0.0f, &s->sound);
    Vec3f& p = pl->pos;
    float top = s->Top();
    float lift = (top - p.y) * s->rate;
    if (lift <= 0.0f) return;
    if (!(lift <= s->max)) lift = s->max;
    float bottom = s->Bottom();
    Vec3f& v = s->pos;
    fn_8010F2C8(pl, &v, lift, p.y - bottom, top - v.y);
}
