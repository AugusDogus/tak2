// Searches for actors: the nearest one of a list of types, and the test whether an actor is inside the cone of a FindTargetEvent.
#include "game/functions.h"
#include "math/geom.h"
#include "game/actor_mgr.h"
#include "game/events.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/inline/level_animals.h"

static inline U32 ScriptFlag(CSimple* actor, U32 flag) { return actor->ts->scriptFlags & flag; }

static inline float ClampCosine(float c)
{
    if (c < -1.0f) c = -1.0f;
    if (c > 1.0f) c = 1.0f;
    return c;
}

// The CSimple nearest to `from` whose type is one of the `count` types, 0 if there is none. `from` and `exclude` are skipped.
// With `filter`, pickups that are taken do not count, and squirrels, bees, bears and frogs skip some targets by their script flags.
extern "C" CSimple* CActorMgr__FindNearestOfTypes(S32* types, int count, CActor* from, CActor* exclude, int filter)
{
    int fromType = -1;
    if (IsType(from, kClass_Simple)) fromType = ((CSimple*)from)->actorType;
    float bestDistSq = 3.39e38f;
    CSimple* best = 0;
    int inProtagonists = 1;
    ActorListNode* node = gActorMgr->protagonists.head;
    if (node) do {
        CSimple* actor = (CSimple*)(CActor*)node->actor;
        if (inProtagonists) {
            node = gActorMgr->protagonists.Next(node);
            if (!node) {
                node = gActorMgr->nonProtagonists.head;
                inProtagonists = 0;
            }
        } else {
            node = gActorMgr->nonProtagonists.Next(node);
        }
        if (actor == from || actor == exclude) continue;
        if (!IsType(actor, kClass_Simple)) continue;
        int type = actor->actorType;
        int i;
        for (i = 0; i < count && type != types[i]; i++) {}
        if (i == count) continue;
        if (filter) {
            if (IsType(actor, kClass_Pickup) && ((CPickup*)actor)->taken) continue;
            if (fromType == ACTOR_SQUIRREL) {
                if (type == ACTOR_ACORNPILE || type == ACTOR_VINEATTACH) {
                    if (!ScriptFlag(actor, 1)) continue;
                }
            } else if (fromType == ACTOR_BEES) {
                if (ScriptFlag(actor, 0x200000)) continue;
                if (type == ACTOR_BEEHIVE && ScriptFlag(actor, 1)) continue;
                if (type == ACTOR_FROG && ScriptFlag(actor, 0x80)) continue;
            } else if (fromType == ACTOR_BEAR) {
                if (type == ACTOR_BEEHIVE) {
                    if (!ScriptFlag(actor, 1)) continue;
                }
            } else if (fromType == ACTOR_FROG) {
                if (type == ACTOR_BEEHIVE) {
                    if (!ScriptFlag(actor, 1)) continue;
                }
            }
        }
        float distSq = LenSq(from->Pos() - actor->Pos());
        if (distSq < bestDistSq) {
            bestDistSq = distSq;
            best = actor;
        }
    } while (node);
    return best;
}

// The CSimple nearest to a point whose type is one of the `count` types, 0 if there is none. `exclude` is skipped.
extern "C" CSimple* CActorMgr__FindNearestOfTypesToPoint(S32* types, int count, Vec3f* point, CActor* exclude)
{
    float bestDistSq = 3.39e38f;
    CSimple* best = 0;
    int inProtagonists = 1;
    ActorListNode* node = gActorMgr->protagonists.head;
    if (node) do {
        CSimple* actor = (CSimple*)(CActor*)node->actor;
        if (inProtagonists) {
            node = gActorMgr->protagonists.Next(node);
            if (!node) {
                node = gActorMgr->nonProtagonists.head;
                inProtagonists = 0;
            }
        } else {
            node = gActorMgr->nonProtagonists.Next(node);
        }
        if (actor == exclude || !IsType(actor, kClass_Simple)) continue;
        int type = actor->actorType;
        int i;
        for (i = 0; i < count && type != types[i]; i++) {}
        if (i == count) continue;
        float distSq = LenSq(*point - actor->Pos());
        if (distSq < bestDistSq) {
            bestDistSq = distSq;
            best = actor;
        }
    } while (node);
    return best;
}

// Tests whether an actor is in the range and the cone of the request and, once something was found, nearer to the middle of
// the cone than that. If so, stores its angle; the caller stores the actor. Members of the request without a name:
// unk_14 is the full width of the cone in degrees (negative: the cone points backwards), unk_18 its heading in radians,
// unk_24 the angle of the best actor so far in degrees, unk_28 the largest angle above or below the horizontal in degrees, 0 for any.
extern "C" int FindTargetEvent__TestActor(FindTargetEvent* find, CActor* actor)
{
    Vec3f delta, dir, level;
    delta = actor->Pos() - find->pos;
    if (LenSq(delta) > find->range * find->range) return 0;
    // Stays unset if the actor is exactly above or below the point.
    F32 angle;
    Camera__TryComputeHeadingBetweenXZPoints(&find->pos, actor->Pos().x, actor->Pos().z, &angle);
    float heading;
    if (!(find->arc < 0.0f)) heading = WrapPi(find->heading);
    else heading = WrapPi(Rad(180.0f) + find->heading);
    angle = WrapPi(Rad(angle) - heading) * kRadToDeg;
    if (Abs(angle) > Abs(find->arc * 0.5f)) return 0;
    if (find->maxPitch != 0.0f) {
        dir = actor->Pos() - find->pos;
        level = dir;
        dir.Normalize();
        SetY(level, 0.0f);
        level.Normalize();
        float cosine = Dot(dir, level);
        cosine = ClampCosine(cosine);
        if (Abs(acosf(cosine)) > Rad(find->maxPitch)) return 0;
    }
    if (find->found == 0) {
        find->bestAngle = Abs(angle);
    } else {
        if (!(Abs(angle) < find->bestAngle)) return 0;
        find->bestAngle = Abs(angle);
    }
    return 1;
}

// Retail has only the strings of this function: nothing calls it, so the linker dropped it. What it did is a guess.
static inline void SetRespawnPoint(ts_Actor* ts, int thread, const Vec3f& pos)
{
    ts_SetVarFloat(ts, thread, "respawnX", pos.x);
    ts_SetVarFloat(ts, thread, "respawnY", pos.y);
    ts_SetVarFloat(ts, thread, "respawnZ", pos.z);
}
