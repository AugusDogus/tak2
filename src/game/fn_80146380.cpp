#include "port/types.h"
struct Path { char p0[0x608]; S32 engaged; };
struct Swing {
    char p0[0x38];
    F32 turnRate, forward, backward, pull, drag, pullBack;   // +0x38
    char p50[0x2c];
    GP(Path) path;                       // +0x7c
    char p80[0x18];
    F32 turn, drive;                     // +0x98
};
struct Level { S32 f0, type; };
struct Game { char p0[0x3a0]; GP(Level) level; };
extern "C" {
extern GP(Game) gWorld;
int Sfx_Play3D(const char* name, char* obj, float, float, GP(void)*);   // start a looping sound on an object (handle out)
void SfxLoop_Stop(GP(void)*);             // stop a sound handle
}
struct State {
    GP(char) avatar;
    S32 f4, stopped;
    GP(Swing) swing;
    char p10[0x158];
    S32 locked, gear;                    // +0x168
    GP(void) sound;                      // +0x170
    void Idle()
    {
        if (gear != 1 && sound) SfxLoop_Stop(&sound);
        gear = 1;
        if (swing->path->engaged) swing->drive = -swing->drag;
        else swing->drive = 0.0f;
    }
};
// Driving input of a vehicle component (s; vehicle record s+0xc): steering outside a +-0.2 dead zone gives the turn
// demand (+0x98 = -steer * +0x38); throttle beyond +-0.2 gives the drive demand (+0x9c, scaled 1.25; an engaged
// drive train, vehicle+0x7c -> +0x608, blends in the drag term +0x48; level type 0x1c triples forward drive), with
// gear state s+0x16c (0 forward, 1 idle, 2 reverse) and the reverse sound handle s+0x170. Locked (s+0x168) or
// stopped (s+8) vehicles idle.
extern "C" void fn_80146380(State* s, float steer, float thr)
{
    if (steer < -0.2f || !(steer <= 0.2f)) s->swing->turn = -steer * s->swing->turnRate;
    else s->swing->turn = 0.0f;
    if (!s->locked && !s->stopped) {
        if (!(thr <= 0.2f)) {
            if (s->gear != 0 && s->sound) SfxLoop_Stop(&s->sound);
            s->gear = 0;
            if (s->swing->path->engaged)
                s->swing->drive = ((thr - 0.2f) * s->swing->pull - (1.0f - thr) * s->swing->drag) * 1.25f;
            else if (gWorld->level->type == 0x1c) {
                float t = (thr - 0.2f) * 3.0f;
                s->swing->drive = s->swing->forward * t * 1.25f;
            } else
                s->swing->drive = s->swing->forward * (thr - 0.2f) * 1.25f;
        } else if (!(thr >= -0.2f)) {
            if (s->gear != 2 && !s->sound) Sfx_Play3D("slippery_rope", s->avatar, 1.0f, 0.0f, &s->sound);
            s->gear = 2;
            if (s->swing->path->engaged)
                s->swing->drive = ((thr + 0.2f) * s->swing->pullBack - (thr + 1.0f) * s->swing->drag) * 1.25f;
            else
                s->swing->drive = s->swing->backward * (thr + 0.2f) * 1.25f;
        } else {
            s->Idle();
        }
    } else {
        s->Idle();
    }
}
