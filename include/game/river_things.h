#ifndef GAME_RIVER_THINGS_H
#define GAME_RIVER_THINGS_H
// What floats down a river: driftwood, tipping discs and the Woodies in their kayaks.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/array.h"
#include "game/fighter.h"
#include "game/floating_body.h"

// A disc that tips under its riders. Descriptive name; adds no data to a floater.
class CTippyDisc : public CFloater {
public:
    CTippyDisc();                                                       // 0x800E1A5C
    virtual ~CTippyDisc();                                              // slot 6, 0x800E1ABC
    virtual int GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part); // ActorInterface slot 11, 0x800E1B10
};
SIZE_CHECK(CTippyDisc, 0x4EC);

// Tuning of the Woodies on the river, section "RiverRunWoodies" (original names).
struct RiverRunWoodyTuning {
    F32 min_distance_between_buddies;               // 0x00
    F32 buddy_push_force;                           // 0x04
    F32 far_push_force_with_tiki;                   // 0x08
    F32 far_push_force;                             // 0x0C
    F32 near_push_force;                            // 0x10
    F32 max_distance_aheadof_avatar;                // 0x14
    F32 max_distance_behind_avatar;                 // 0x18
    F32 max_distance_behind_avatar_with_tiki;       // 0x1C
    F32 min_distance_from_avatar;                   // 0x20
    F32 extreme_distance_from_avatar;               // 0x24
    F32 respawn_distance_from_avatar;               // 0x28
    F32 to_tak_push_force;                          // 0x2C
    F32 attack_distance;                            // 0x30
    S32 chance_to_die_when_colliding;               // 0x34, percent
    F32 tak_death_blossom_radius;                   // 0x38
    F32 collision_box_y_scale;                      // 0x3C
    S32 chance_to_die_when_hit_by_tak;              // 0x40, percent
};
SIZE_CHECK(RiverRunWoodyTuning, 0x44);

// A Woody in a kayak. Descriptive name (the type table calls it "GolumGruntKayak").
class CRiverRunWoody : public CFighter {
public:
    FloatingBody body;              // 0x7C8
    AvatarFloatTuning floatTuning;  // 0x8EC
    S32 unk_998;
    S32 unk_99C;
    S32 dieWanted;                  // 0x9A0
    S32 onRiver;                    // 0x9A4
    GP(RiverRunWoodyTuning) tuning; // 0x9A8
    AvatarVoice voice;              // 0x9AC
    F32 lastHitTime;                // 0x9C8
    S32 deathStarted;               // 0x9CC

    CRiverRunWoody();                                                   // 0x800DF6B8
    virtual ~CRiverRunWoody();                                          // slot 6, 0x800DF8B4
    virtual int GetSaveSize();                                            // slot 22, 0x80184510
    virtual int SaveRestore(void* record, int save);                      // slot 23, 0x80184518
    virtual void BeginStep(F32 dt);                               // slot 25, 0x800DFA4C
    virtual void Move(F32 dt);                               // slot 26, 0x800DFAA8
    virtual void EndStep(F32 dt);                               // slot 27, 0x800DFBE4
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 31, 0x800E15B4
    virtual void OnTouched(CActor* other, Contact* contact);      // slot 33, 0x800E15D8
    virtual int Setup();                                           // slot 45, 0x800DF9F0
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800E132C
};
SIZE_CHECK(CRiverRunWoody, 0x9D0);
OFFSET_CHECK(CRiverRunWoody, floatTuning, 0x8EC);
OFFSET_CHECK(CRiverRunWoody, onRiver, 0x9A4);

// Driftwood and other things that float down a river. Descriptive name (the type table calls it "River Floater").
class CRiverFloater : public CSimple {
public:
    FloatingBody body;              // 0x40C
    AvatarFloatTuning tuning;       // 0x530
    F32 lifeTime;                   // 0x5DC, then it sinks
    F32 age;                        // 0x5E0
    S32 unk_5E4;
    S32 collides;                   // 0x5E8, setting river_floaters_collide of the exploder that made it; nothing reads it
    S32 removing;                   // 0x5EC
    S32 started;                    // 0x5F0

    CRiverFloater();                                                    // 0x800DF2D0
    virtual ~CRiverFloater();                                           // slot 6, 0x800DF380
    virtual void BeginStep(F32 dt);                               // slot 25, 0x800DF4BC
    virtual void Move(F32 dt);                               // slot 26, 0x800DF510
    virtual int Setup();                                           // slot 45, 0x800DF3C8
};
SIZE_CHECK(CRiverFloater, 0x5F4);
OFFSET_CHECK(CRiverFloater, tuning, 0x530);
OFFSET_CHECK(CRiverFloater, lifeTime, 0x5DC);

extern "C" {
extern Array<GP(CRiverRunWoody)> gRiverRunWoodies;  // all Woodies on the river
}

#endif
