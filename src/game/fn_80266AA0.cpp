// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct EnvZone { char pad[0x60]; F32 priority; S32 env; char pad2[0x10]; char sound[4]; };
struct Zone { S32 f0; GP(char) vt; };
struct EnvPlayer {
    char pad[0xb0];
    S32 tree, b4;
    GP(GP(EnvZone)) zones;
    S32 maxZones, env;
    F32 volume;
    char pad2[8];
    char emitter[4];
};
void SfxEnvPlayer__ReserveTriggerQuery(EnvPlayer*, int);
void SfxEnvPlayer__ApplyEnvironment(EnvPlayer*, int, float);
void AmbientMixer__QueueTrack(void*, void*);
int fn_802C4FC8(int);
int fn_802C502C(int, int, GP(EnvZone)*, int, int);
float fn_80265804(EnvZone*, int);
}
static inline int IsActive(EnvZone* z)
{
    char* vt = PORT_F(GP(char), z, 4);
    return PORT_FNAT(int, (void*), vt, 0x2c)((char*)z + PORT_F(S16, vt, 0x28));
}
static inline void UseDefault(EnvPlayer* p) { SfxEnvPlayer__ApplyEnvironment(p, p->env, p->volume); }
// Plays the active zone with the lowest priority value at the position, or the default environment when there is none.
extern "C" void SfxEnvPlayer__UpdateEnvironmentZones(EnvPlayer* p, int pos)
{
    if (p->tree == 0 || fn_802C4FC8(p->tree) == 0) {
        UseDefault(p);
        return;
    }
    SfxEnvPlayer__ReserveTriggerQuery(p, fn_802C4FC8(p->tree));
    if (p->zones == 0) {
        UseDefault(p);
        return;
    }
    EnvZone* best = 0;
    int n = fn_802C502C(p->tree, pos, p->zones, p->maxZones, 0);
    for (int i = 0; i < n; i++) {
        EnvZone* z = p->zones[i];
        if (IsActive(z) && (best == 0 || !(z->priority >= best->priority)))
            best = z;
    }
    if (best == 0) {
        UseDefault(p);
        return;
    }
    SfxEnvPlayer__ApplyEnvironment(p, best->env, fn_80265804(best, pos));
    AmbientMixer__QueueTrack(p->emitter, best->sound);
}
