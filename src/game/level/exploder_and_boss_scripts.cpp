// Script natives of breakable objects, of the training dummy and the mirror image, and of the health bars of the bosses.
#define OWNS_8002BAB0
#include "game/functions.h"
#include "game/actor.h"
#include "game/array.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/events.h"
#include "game/menu.h"
#include "game/model.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/world.h"

extern "C" {
extern Vec3f lbl_803D6148;              // the x axis, first row of an identity matrix
int ActorTypeId(const char* name) asm("ActorTypeIdFromName");
}

static inline int HasActorType(const CSimple* actor, const char* name)
{
    int type = actor->actorType;
    return type == ActorTypeId(name);
}

static inline Bone* BoneAt(Skeleton* skeleton, int i) { return &skeleton->bones[i]; }
// Copies the matrix as words; the assignment of Mtx44 copies floats.
struct MatrixWords { F32 m[16]; };
static inline void CopyPose(Bone* to, const Bone* from) { *(MatrixWords*)&to->world = *(const MatrixWords*)&from->world; }

extern "C" {
void Exploder__Explode(ts_Actor* ts, int thread) {
    CActor* exploder = ts_PopActor(ts, thread, 0);
    Vec3f push(0.0f, 1.0f, 0.0f);
    CExploder__Break(exploder, &push);
}

// Arguments: exploder, name of the instances that are its pieces.
void Exploder__SetupPieces(ts_Actor* ts, int thread) {
    int owned = 0;
    CActor* exploder = ts_PopActor(ts, thread, 0);
    char* basePiece = ts_PopString(ts, thread, &owned);
    CExploder__SetupPieces((char*)exploder, basePiece);
    if (owned && basePiece) delete[] basePiece;
}

// Arguments: exploder, effect of the whole object, effect of each piece.
void Exploder__SetupParticles(ts_Actor* ts, int thread) {
    int baseOwned = 0;
    int pieceOwned = 0;
    CActor* exploder = ts_PopActor(ts, thread, 0);
    char* baseEmitter = ts_PopString(ts, thread, &baseOwned);
    char* pieceEmitter = ts_PopString(ts, thread, &pieceOwned);
    CExploder__SetupParticles((char*)exploder, baseEmitter, pieceEmitter);
    if (baseOwned && baseEmitter) delete[] baseEmitter;
    if (pieceOwned && pieceEmitter) delete[] pieceEmitter;
}

void Exploder__SetupSound(ts_Actor* ts, int thread) {
    int owned = 0;
    CActor* exploder = ts_PopActor(ts, thread, 0);
    char* sound = ts_PopString(ts, thread, &owned);
    CExploder__SetupSound((char*)exploder, sound);
    if (owned && sound) delete[] sound;
}

// Arguments: exploder, type of the special attack that breaks it, -1 for none.
void Exploder__SetSpecialAttack(ts_Actor* ts, int thread) {
    CActor* exploder = ts_PopActor(ts, thread, 0);
    CExploder__SetSpecialAttack((char*)exploder, ts_PopInt(ts, thread));
}

// The object breaks at the next hit. If it is breakable it also leaves the layer 0x400.
void Exploder__SetMeleeBreaks(ts_Actor* ts, int thread) {
    CExploder* exploder = (CExploder*)ts_PopActor(ts, thread, 0);
    int breaks = ts_PopInt(ts, thread) == 1;
    exploder->hitsLeft = 1;
    exploder->meleeBreaks = breaks;
    if (breaks) exploder->category.v &= ~0x400;
}

void Exploder__SetProjectileBreaks(ts_Actor* ts, int thread) {
    CExploder* exploder = (CExploder*)ts_PopActor(ts, thread, 0);
    int breaks = ts_PopInt(ts, thread) == 1;
    exploder->hitsLeft = 1;
    exploder->projectileBreaks = breaks;
    if (breaks) exploder->category.v &= ~0x400;
}

// One frame of hovering in a figure eight, 6 units wide, across the heading of the dummy.
// Arguments: centre, an unused number, phase in radians. Pushes 1 and the new phase; the phase grows by 2 per second.
void Dummy__ProcessIdleMovement(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    Vec3f center;
    Vec3f offset;
    Vec3f unused;                       // takes room on the stack in the original
    Vec3f* c = &center;
    Vec3f* pos = &self->pos;
    center.x = ts_PopFloat(ts, thread);
    c->y = ts_PopFloat(ts, thread);
    c->z = ts_PopFloat(ts, thread);
    ts_PopInt(ts, thread);
    float phase = ts_PopFloat(ts, thread) + (gTime.dt + gTime.dt);
    center - *pos;                      // the result is not used in the original either
    if (phase > lbl_80406F6C) phase -= lbl_80406F6C;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.x = sinf(phase) * 3.0f;
    offset.y = sinf(phase + phase) * 1.5f;
    offset = offset * self->rot;
    offset = offset + center;
    *pos = offset;
    ts_PushInt(ts, thread, 1);
    ts_PushFloat(ts, thread, phase);
}

// One frame of a swoop at a target. Arguments: target, speed forwards, speed sideways.
// The dummy sinks towards the target while it is above it. The sideways speed is multiplied by the frame time twice.
// Pushes the new forward speed, which grows by 0.45 per call until it reaches 5.
void Dummy__ProcessSwoop(ts_Actor* ts, int thread) {
    CActor* target = ts_PopActor(ts, thread, 0);
    float speed = ts_PopFloat(ts, thread);
    int strafe = ts_PopInt(ts, thread);
    CActor* self = ts->actorInfo.actor;
    Vec3f* pos = &self->pos;
    Vec3f velocity(0.0f, 0.0f, speed);
    Vec3f* v = &velocity;
    if (target->pos.y < pos->y) v->y = (target->pos.y - pos->y) * 1.5f;
    float dt = gTime.dt;
    velocity.x = (float)strafe * dt + velocity.x;
    velocity = *v * self->rot;
    *pos = *pos + *v * dt;
    if (speed < 5.0f) speed += 0.45f;
    ts_PushFloat(ts, thread, speed);
}

// Arguments: actor, name of an actor type. Never frees the name.
void EnvActor__IsActorType(ts_Actor* ts, int thread) {
    int owned = 0;
    CActor* actor = ts_PopActor(ts, thread, 0);
    char* name = ts_PopString(ts, thread, &owned);
    if (IsType(actor, kClass_Simple) && HasActorType((CSimple*)actor, name)) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

// Mirrors an actor onto the script's own actor. Arguments: the original, the mirror (its z axis is the normal of the
// plane), and the bone map from the last call or 0. The map gives the bone of the original with the same name for each
// bone of the image; bones without one (-1) are hidden. Pushes the map.
void MirrorImage__Update(ts_Actor* ts, int thread) {
    CActor* original = ts_PopActor(ts, thread, 0);
    CActor* mirror = ts_PopActor(ts, thread, 0);
    ArrayS32* map = (ArrayS32*)ts_PopInt(ts, thread);
    CActor* image = ts->actorInfo.actor;
    Vec3f origin = mirror->pos;
    Vec3f normal = mirror->rot.Fwd();
    Vec3f d = original->pos - origin;
    Vec3f inPlane = d - normal * Dot(d, normal);
    image->pos = original->pos - (d - inPlane) * 2.0f;

    Vec3f fwd = original->ts->mtx.Fwd();
    fwd.Normalize();
    inPlane = fwd - normal * Dot(fwd, normal);
    Vec3f newFwd = inPlane * 2.0f - fwd;
    Vec3f newUp = lbl_803D6148;
    if (!(__builtin_fabsf(normal.y) < 1e-7f)) {
        Vec3f up = original->ts->mtx.Up();
        up.Normalize();
        inPlane = up - normal * Dot(up, normal);
        newUp = inPlane * 2.0f - up;
    }
    Vec3f newRight = Cross(newUp, newFwd);
    image->rot.SetRows(newRight, newUp, newFwd);

    if (original->ts->skeleton && image->ts->skeleton) {
        if (!map) {
            map = new ArrayS32(original->ts->skeleton->boneCount, 8);
            Bone* bone = image->ts->skeleton->bones;
            for (int i = 0; i < image->ts->skeleton->boneCount; i++, bone++) {
                Bone* other = original->ts->skeleton->bones;
                S32 found = 0;
                while (found < original->ts->skeleton->boneCount && strcmp(other->def->name, bone->def->name)) {
                    found++;
                    other++;
                }
                if (found == original->ts->skeleton->boneCount) found = -1;
                if (i == 0) found = i;
                map->Add(found);
                if (found == -1) Bone__SetVisible(bone, 0);
            }
        }
        Bone* bone = image->ts->skeleton->bones;
        for (int i = 0; i < image->ts->skeleton->boneCount; i++, bone++) {
            int other = (*map)[i];
            if (other != -1) CopyPose(bone, BoneAt(original->ts->skeleton, other));
        }
    }
    ts_PushInt(ts, thread, (int)map);
}

// Argument: address of a float.
void Pressure__GetFloat(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, *(F32*)ts_PopInt(ts, thread));
}

void Hud__ForceShowHealth(ts_Actor* ts, int thread) {
    int force = ts_PopInt(ts, thread) != 0;
    gWorld->hud->ShowHealth(force);
}

// Arguments: image of the marker, position, scale, slot from 0 to 4. An old bar in the slot is deleted.
void Hud__InitializeEnemyHealthBar(ts_Actor* ts, int thread) {
    int markerImage = ts_PopInt(ts, thread);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float scaleX = ts_PopFloat(ts, thread);
    float scaleY = ts_PopFloat(ts, thread);
    int slot = ts_PopInt(ts, thread);
    if (lbl_80390DDC[slot]) delete lbl_80390DDC[slot];
    lbl_80390DDC[slot] = new HudMeter;
    lbl_80390DDC[slot]->textures = (void*)dblLoad("worlds\\d_phnx\\meters.dbl", 0, 0);
    lbl_80390DDC[slot]->Setup(markerImage, x, y, scaleX, scaleY);
}

void Hud__DeleteEnemyHealthBar(ts_Actor* ts, int thread) {
    int slot = ts_PopInt(ts, thread);
    if (lbl_80390DDC[slot]) {
        delete lbl_80390DDC[slot];
        lbl_80390DDC[slot] = 0;
    }
}

// Arguments: health from 0 to 1, slot.
void Hud__UpdateEnemyHealthBar(ts_Actor* ts, int thread) {
    float health = ts_PopFloat(ts, thread);
    int slot = ts_PopInt(ts, thread);
    if (lbl_80390DDC[slot]) {
        lbl_80390DDC[slot]->value = health;
        lbl_80390DDC[slot]->Update();
    }
}

// Argument: instance, 0 for the one that runs the script.
void Instance__SetClockwiseVertices(ts_Actor* ts, int thread) {
    Instance* instance = (Instance*)ts_PopInt(ts, thread);
    if (!instance) instance = ts;
    instance->flags |= 2;
}
}
