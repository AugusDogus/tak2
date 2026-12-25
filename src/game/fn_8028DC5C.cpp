#include "port/types.h"
struct Def { char pad[0x54]; U32 flags; };
struct Part {
    char pad0[4];
    U32 flags;                 // +0x04
    char pad8[4];
    GP(Def) def;               // +0x0c
    char pad10[0x20];
    F32 life;                  // +0x30
    char pad34[0x80];
    GP(void) emitter;          // +0xb4
    char padb8[0xc];
    GP(Part) next;             // +0xc4
};
struct PartList { GP(Part) head; S32 pad[3]; };
struct Mgr {
    char pad0[0x20];
    PartList active[20];       // +0x020
    PartList timed[20];        // +0x160
    char pad2a0[0x468 - 0x2a0];
    GP(GP(Part)) order;        // +0x468
    S32 orderCount;            // +0x46c
    char pad470[0x480 - 0x470];
    S32 slots[20];             // +0x480
    char pad4d0[0x52c - 0x4d0];
    S32 enabled;               // +0x52c
    S32 pad530;
    S32 paused;                // +0x534
    F32 dt;                    // +0x538
    F32 realDt;                // +0x53c
    char pad540[0x568 - 0x540];
    S32 fading;                // +0x568
    char pad56c[0x57c - 0x56c];
    F32 fadeEnd, fadeTime;     // +0x57c
    char pad584[0x608 - 0x584];
    S32 busy;                  // +0x608
};
struct Clock {
    char pad0[0xc];
    U32 ms;
    char pad10[0xc];
    F32 dt;
    float Seconds() const { return ms * 0.001f; }
};
struct Counter { S32 n; S32 pad[3]; };
extern "C" {
extern Mgr gParticleSystem;
extern Clock gTime;
extern Counter lbl_803D68BC;
void Particle__FreeEntry(Part*);
void ParticleMgr__UpdateEmitters(void);
void ParticleMgr__FlushSpawnRequests(void);
int WindMgr__CollectActive(int, int);
void fn_80289F10(int, int);
void IntrusiveList__Remove(PartList*, Part*);
void IntrusiveList__PushFront(PartList*, Part*);
int Emitter__Activate(void*);
void fn_80290630(Part*, int);
}
// Per-frame update of the particle manager.
extern "C" void fn_8028DC5C(void)
{
    if (gParticleSystem.paused || !gParticleSystem.enabled) return;
    gParticleSystem.dt = gTime.dt;
    gParticleSystem.realDt = gTime.Seconds();
    if (__builtin_fabsf(gParticleSystem.dt) < 1e-7f) return;
    gParticleSystem.busy = 1;
    int i;
    Part* p;
    Part* cur;
    for (i = 0; i < 20; i++) {
        p = gParticleSystem.active[i].head;
        while (p) {
            cur = p;
            p = cur->next;
            if (cur->flags & 0x800) continue;
            if (cur->def->flags & 0x2000) continue;
            Particle__FreeEntry(cur);
        }
    }
    ParticleMgr__UpdateEmitters();
    ParticleMgr__FlushSpawnRequests();
    int lights = WindMgr__CollectActive(0, 3);
    if (lights) fn_80289F10(0, 0);
    for (i = 0; i < 20; i++) {
        if (!gParticleSystem.slots[i]) continue;
        p = gParticleSystem.timed[i].head;
        while (p) {
            cur = p;
            p = cur->next;
            float dt = (cur->flags & 0x2000000) ? gParticleSystem.realDt : gParticleSystem.dt;
            cur->life -= dt;
            if (cur->life <= 0.0f) {
                IntrusiveList__Remove(&gParticleSystem.timed[i], cur);
                IntrusiveList__PushFront(&gParticleSystem.active[i], cur);
                if (cur->emitter) Emitter__Activate(cur->emitter);
            }
        }
        if (!gParticleSystem.active[i].head) {
            gParticleSystem.busy = 0;
            continue;
        }
        gParticleSystem.orderCount = 0;
        for (cur = gParticleSystem.active[i].head; cur; cur = cur->next) {
            gParticleSystem.order[gParticleSystem.orderCount++] = cur;
            cur->flags |= 1;
        }
        for (int j = 0; j < gParticleSystem.orderCount; j++) {
            cur = gParticleSystem.order[j];
            if (cur->flags & 1) fn_80290630(cur, lights);
        }
    }
    if (gParticleSystem.fading) {
        gParticleSystem.fadeTime += gParticleSystem.dt;
        if (!(gParticleSystem.fadeTime <= gParticleSystem.fadeEnd)) gParticleSystem.fading = 0;
    }
    lbl_803D68BC.n = 0;
}
