// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
struct Player {
    char pad0[0x34];
    Vec3f pos;                           // +0x34
    char pad40[0x36c - 0x40];
    F32 heading;                         // +0x36c
    char pad370[0x60fc - 0x370];
    S32 hud;                             // +0x60fc
};
struct Tracker { char pad0[0x48]; S32 restart; };
struct Ride {
    GP(Player) player;
    char pad4[0x370 - 4];
    char widget[0x938 - 0x370];          // +0x370
    F32 m938; S32 m93c, m940, m944;
    char pad948[0x954 - 0x948];
    S32 m954, m958, m95c, m960;
    char pad964[0x974 - 0x964];
    S32 m974;
    char pad978[0x988 - 0x978];
    char sound[0x9d0 - 0x988];           // +0x988
    F32 m9d0, m9d4;
    char pad9d8[0xa00 - 0x9d8];
    F32 ma00, ma04; S32 ma08, ma0c; F32 ma10;
    char pada14[0xa3c - 0xa14];
    S32 ma3c;
    char pada40[0xa5c - 0xa40];
    Tracker tracker;                     // +0xa5c
    char padaa8[0xbec - 0xaa8];
    Vec3f velocity;                      // +0xbec
};
extern "C" {
extern const F32 lbl_80406F8C;           // radians to degrees
void fn_80050A04(int i);
void fn_8016F8F8(Ride*, const Vec3f&);
void fn_80173DE4(Ride*, Vec3f, Vec3f);
void fn_80177C6C(Tracker*, int);
void fn_80177F34(Tracker*, float, int);
void fn_801B74A0(float, float, Vec3f*, Vec3f*);   // direction of a heading in degrees
void fn_801C0E70(char*);
void fn_802D2A60(void*);
void fn_802D3E3C(void*);
}
// Put the ride (s; *s = player) at a position and heading and reset its run state: the player is moved and turned,
// the lane tracker +0xa5c restarted with zeroed channels, the velocity zeroed, the frame built from the heading
// (direction of heading + 90 degrees, flattened and normalised, with up = +y), the HUD widget +0x370 refreshed,
// the sound +0x988 stopped and the player's HUD slot reset.
extern "C" void fn_8016BF3C(Ride* s, Vec3f* pos, float heading)
{
    s->player->pos = *pos;
    s->player->heading = heading;
    s->m954 = 0;
    s->m95c = 0;
    s->m960 = 0;
    Tracker* t = &s->tracker;
    fn_80177C6C(t, 0);
    fn_80177F34(t, 0.0f, 0);
    fn_80177F34(t, 0.0f, 1);
    fn_80177F34(t, 0.0f, 2);
    Vec3f zero(0.0f, 0.0f, 0.0f);
    fn_8016F8F8(s, zero);
    t->restart = 1;
    Zero(s->velocity);
    Vec3f org; Zero(org);
    Vec3f dir;
    Vec3f up(0.0f, 1.0f, 0.0f);
    s->m944 = 1;
    s->m974 = 0;
    fn_801B74A0(heading * lbl_80406F8C + 90.0f, 1.0f, &org, &dir);
    SetY(dir, 0.0f);
    NormFast(dir);
    fn_80173DE4(s, dir, up);
    s->m9d4 = 0.0f;
    s->m9d0 = 0.0f;
    s->ma08 = 0;
    s->ma3c = 0;
    fn_802D3E3C(s->widget);
    fn_802D2A60(s->widget);
    s->ma10 = 0.0f;
    fn_801C0E70(s->sound);
    fn_80050A04(s->player->hud);
    s->m93c = 0;
    s->ma00 = 0.0f;
    s->m938 = 10.0f;
}
