#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Prop;
struct Actor;
extern "C" {
extern char gEvents[];              // message hub
int Sfx_Play3DAtPos(const char*, Vec3f*, int);    // sound at position
void CEventDispatcher_Send(void*, int, int, Prop*, int);     // post a message
void fn_8020B464(Prop*, int, int, Actor*);
void fn_8020B5C8(Prop*, int);
void CActor_MarkForDeath(Prop*, float);
void fn_80252418(Prop*);
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
int ParticleEmitter_Kill(void*);                 // stop an attached effect
}
struct Anim { char pad[0xc]; VS4(a) virtual void Play(const char* name); };
// What a prop does when it is hit.
struct PropDef {
    char p0[8];
    U32 flags;
    S32 fc;
    GP(char) effect;
    GP(char) anim;
    GP(char) sound;
    char p1c[0x24 - 0x1c];
    S32 msg, arg;
    char p2c[0x50 - 0x2c];
    F32 respawn;
    S32 maxHits;
};
struct Actor { char p0[0x64]; Vec3f vel; };
struct PropBase { char p0[0x30]; VS8(a) VS3(b) virtual void Hide(int); };
struct Prop : PropBase {
    Vec3f pos;
    char p40[0xa8 - 0x40];
    GP(Anim) anim;
    char pac[0x5dc - 0xac];
    GP(PropDef) def;
    char p5e0[0x5ec - 0x5e0];
    GP(void) loopFx;
    Vec3f home;
    char p5fc[0x640 - 0x5fc];
    F32 timer;
    S32 hits;
};
// A breakable/usable prop (p) is hit by `who`, driven by its descriptor: flag bits 0x10 / 0x20 send its
// message to the hub / to the hitter, 0x100 hides it; its looping effect stops; the optional hit animation,
// effect and sound play; then, when the descriptor has a respawn time, the prop goes dormant for it (hit count
// against the limit, bit 0x800000 returns it to its home, bit 0x2000000 carries it along the hitter's velocity).
extern "C" void fn_8009AF54(Prop* p, Actor* who)
{
    if (p->def->flags & 0x30) {
        if (p->def->flags & 0x10)
            CEventDispatcher_Send(gEvents, p->def->msg, p->def->arg, p, 0);
        if (p->def->flags & 0x20)
            fn_8020B464(p, p->def->msg, p->def->arg, who);
    }
    if (p->def->flags & 0x100)
        CActor_MarkForDeath(p, 0.0f);
    if (p->loopFx) {
        ParticleEmitter_Kill(p->loopFx);
        p->loopFx = 0;
    }
    if (p->def && p->def->anim && p->def->anim[0])
        p->anim->Play(p->def->anim);
    if (p->def && p->def->effect && p->def->effect[0])
        ParticleEffect_Spawn(p->def->effect, &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (p->def && p->def->sound && p->def->sound[0])
        Sfx_Play3DAtPos(p->def->sound, &p->pos, 0);
    if (p->def && p->def->respawn != 0.0f) {
        p->timer = p->def->respawn;
        p->hits++;
        if (p->def->flags & 0x800000)
            p->pos = p->home;
        if (p->def->maxHits && p->hits > p->def->maxHits)
            CActor_MarkForDeath(p, 0.0f);
        p->Hide(1);
        fn_8020B5C8(p, 1);
        fn_80252418(p);
        if (p->def->flags & 0x2000000)
            p->pos += who->vel * p->timer;
    }
}
