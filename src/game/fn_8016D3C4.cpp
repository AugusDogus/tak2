#include "port/types.h"
#include "math/vec.h"
extern "C" const F32 lbl_80406F68, lbl_80406F6C, lbl_80406F88;   // pi, 2 pi, degrees to radians
static inline Vec3f operator-(const Vec3f& a) { return Vec3f(-a.x, -a.y, -a.z); }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Rad(float d) { return d * lbl_80406F88; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
struct Rot {
    F32 m[9];
    Vec3f Row(int k) const { return Vec3f(m[k * 3], m[k * 3 + 1], m[k * 3 + 2]); }
    void SetRow(int k, const Vec3f& v) { m[k * 3] = v.x; m[k * 3 + 1] = v.y; m[k * 3 + 2] = v.z; }
};
struct Path {
    char pad[0x14];
    virtual void v0(); virtual Vec3f PosAt(float t); virtual Vec3f DirAt(float t); virtual float Nearest(Vec3f* p);
};
struct Ground { char pad0[0xa]; S16 kind; };     // surface kind: type in the high byte, sub type in the low byte
struct Model { char pad0[0xf0]; GP(Ground) ground; };
struct Player {
    char pad0[0x34];
    Vec3f pos;                           // +0x34
    Rot rot;                             // +0x40
    Vec3f vel;                           // +0x64
    char pad70[0x80 - 0x70];
    GP(Model) model;                     // +0x80
    char pad84[0x8c - 0x84];
    S32 mortal, health;                  // +0x8c
    char pad94[0x114 - 0x94];
    F32 frozen;                          // +0x114
    char pad118[0x21c - 0x118];
    F32 power, maxPower;                 // +0x21c
    char pad224[0x330 - 0x224];
    GP(char) pad;                        // +0x330
    char pad334[0x36c - 0x334];
    F32 heading;                         // +0x36c
    char pad370[0x60fc - 0x370];
    S32 hud;                             // +0x60fc
    char pad6100[0x633c - 0x6100];
    GP(char) effect;                     // +0x633c
    char pad6340[0x6370 - 0x6340];
    F32 fade;                            // +0x6370
    int Dead() const { int d = 0; if (mortal && health <= 0) d = 1; return d; }
};
struct Text { char data[0x1ec]; };
struct Tracker {
    char pad0[0x48];
    S32 restart;                         // +0x48
    char pad4c[0x174 - 0x4c];
    S32 score;                           // +0x174
    int Score() const { return score; }
};
struct Ride {
    GP(Player) player;
    char pad4[0x370 - 4];
    Text warn;                           // +0x370
    Text timer;                          // +0x55c
    Text label;                          // +0x748
    F32 time, m938;                      // +0x934
    S32 m93c, m940, m944, m948;
    F32 m94c, m950;
    S32 grounded, m958, wasGrounded, m960, m964, m968, m96c, m970, active;   // +0x954
    char pad978[0x9d0 - 0x978];
    F32 m9d0;                            // +0x9d0
    char pad9d4[0xa08 - 0x9d4];
    S32 flipped;                         // +0xa08
    F32 ma0c, wrongTime;                 // +0xa0c
    char pada14[0xa18 - 0xa14];
    F32 boost;                           // +0xa18
    char pada1c[0xa28 - 0xa1c];
    F32 ma28, ma2c;                      // +0xa28
    char pada30[0xa5c - 0xa30];
    Tracker tracker;                     // +0xa5c
    char padbd4[0xbec - 0xbd4];
    Vec3f velocity;                      // +0xbec
    char padbf8[0xcfc - 0xbf8];
    S32 finished, done;                  // +0xcfc
};
struct Level { S32 pad, id; char pad8[8]; S32 players; };
struct World { char pad[0x3a0]; GP(Level) level; };
struct Clock { char pad0[0x1c]; F32 dt, time, real; };
extern "C" {
extern GP(World) gWorld;
extern S32 lbl_804050E8;
extern F32 lbl_8040641C[2];               // per-player result
extern char gEvents[];              // message hub
extern Clock gTime;
int fn_8010F17C(Player*);
int Emitter__Activate(char*);
int Emitter__Deactivate(char*);
void fn_80177F44(Tracker*, int);
void fn_8004FFCC(int, float, float, float);
int GetPathMgr();
int fn_8026C1CC(int, const char*);
Path* PathManager__FindPath(int, const char*, int);
void CEventDispatcher_SendTo(char*, int, F32*, void*, void*);   // in a3=1
float cosf(float);                // cosf
int SphereText__IsDrawable(void*);
void fn_802D3DC0(void*);
void fn_802D3E3C(void*);
void CMenuItem_Draw(void*);
// the text buffer is filled by sprintf (stubbed in the harness) and overlays other locals in the original frame
void CTextItem_SetText(void*, const char*);    // in a2=16 ign a2=0 a2=1 a2=2 a2=3 a2=4 a2=5 a2=6 a2=7 a2=8 a2=9 a2=10 a2=11 a2=12 a2=13 a2=14 a2=15
int sprintf(char*, const char*, ...);   // in a1=16 ign a1=0 a1=1 a1=2 a1=3 a1=4 a1=5 a1=6 a1=7 a1=8 a1=9 a1=10 a1=11 a1=12 a1=13 a1=14 a1=15
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Board ride HUD / state per frame: airborne and landed transitions, boost meters, the turn-around when sliding
// backwards, the "wrong way" warning against the course path "TheRightWay", and the air-time / score text.
extern "C" void fn_8016D3C4(Ride* s)
{
    if (fn_8010F17C(s->player) && s->active == 0) {
        s->m944 = 0;
        s->active = 1;
        if (s->player->effect) Emitter__Activate(s->player->effect);
        s->finished = 0;
        s->done = 0;
        fn_80177F44(&s->tracker, 0);
    }
    if (!fn_8010F17C(s->player)) {
        s->active = 0;
        s->m944 = 1;
        if (s->player->effect) Emitter__Deactivate(s->player->effect);
        fn_80177F44(&s->tracker, 1);
    }
    if (s->player->pad) {
        s->m948 = 0;
    } else {
        s->m948 = 0;
        s->m94c = 0.0f;
        s->m950 = 0.0f;
    }
    if (s->ma0c > 0.0f) s->ma0c -= gTime.dt;
    float glow = 0.0f;
    if (s->boost > 0.0f) {
        glow = s->ma2c * 1.8f + 0.1f;
        if (glow > 1.0f) glow = 1.0f;
    }
    float power = s->player->power / s->player->maxPower;
    if (power < 0.0f) power = 0.0f;
    fn_8004FFCC(s->player->hud, s->boost * (1.0f / 6.0f) + s->ma28, glow, power);
    Vec3f& vel = s->velocity;
    if (vel.x < -5.0f && (s->player->model->ground->kind & 0xff) != 6) {
        vel.x = -vel.x;
        vel.z = -vel.z;
        Vec3f a;
        a = s->player->rot.Row(0);
        s->player->rot.SetRow(0, -a);
        s->player->heading = WrapPi(Rad(180.0f) + s->player->heading);
        s->m9d0 = -s->m9d0;
        s->flipped ^= 1;
    }
    if ((s->player->model->ground->kind & 0xff00) == 0x1900) s->tracker.restart = 1;
    Path* path = PathManager__FindPath(GetPathMgr(), "TheRightWay", fn_8026C1CC(GetPathMgr(), "TheRightWay"));
    if (path) {
        float t;
        { PORT_TEMP(Vec3f, at)(s->player->pos); t = path->Nearest(&at); }
        Vec3f p = path->PosAt(t);
        Vec3f d = path->DirAt(t);
        Vec3f v = s->player->vel;
        if (s->player->pos.y - Y(p) < -100.0f && s->player->frozen == 0.0f && !s->player->Dead()) {
            PORT_TEMP0(F32, half);
            half = 0.5f;
            CEventDispatcher_SendTo(gEvents, 0x30021, &half, 0, s->player);
        }
        SetY(d, 0.0f);
        SetY(v, 0.0f);
        d.Normalize();
        v.Normalize();
        float dot = (d * v).Ref().Sum();
        int wrong = 0;
        if (dot < -cosf(Rad(30.0f))) wrong = s->player->fade <= 0.0f;
        if (wrong) s->wrongTime += gTime.dt;
        else s->wrongTime = 0.0f;
        if (wrong) {
            if (!SphereText__IsDrawable(&s->warn) && s->wrongTime > 1.0f) {
                fn_802D3DC0(&s->warn);
                CMenuItem_Draw(&s->warn);
            }
        } else {
            s->wrongTime = 0.0f;
            if (SphereText__IsDrawable(&s->warn)) {
                fn_802D3E3C(&s->warn);
                CMenuItem_Draw(&s->warn);
            }
        }
    }
    float time = s->time;
    int min = (int)(time * (1.0f / 60.0f));
    time -= (float)(min * 60);
    int sec = (int)time;
    int hund = (int)((time - (float)sec) * 100.0f);
    if (s->m970 == 0 && lbl_804050E8 == 0 && fn_8010F17C(s->player)) {
        char buf[64];
        switch (gWorld->level->id) {
        case 0x19:
            CTextItem_SetText(&s->timer, "");
            break;
        case 0x1b:
            if (gWorld->level->players > 1) sprintf(buf, "Air Time: %d:%02d:%02d", min, sec, hund);
            else sprintf(buf, "Air Time: %d:%02d:%02d / %d:%02d:%02d", min, sec, hund, 1, 0, 0);
            lbl_8040641C[s->player->hud] = s->time;
            CTextItem_SetText(&s->timer, buf);
            break;
        case 0x1a:
            if (gWorld->level->players > 1) sprintf(buf, "Score: %d", s->tracker.Score());
            else sprintf(buf, "Score: %d / %d", s->tracker.Score(), 50000);
            lbl_8040641C[s->player->hud] = (float)s->tracker.Score();
            CTextItem_SetText(&s->timer, buf);
            break;
        }
        CMenuItem_Draw(&s->timer);
    } else {
        CTextItem_SetText(&s->timer, "");
        CMenuItem_Draw(&s->timer);
    }
}
