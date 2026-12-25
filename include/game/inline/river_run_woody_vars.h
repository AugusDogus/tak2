#ifndef GAME_INLINE_RIVER_RUN_WOODY_VARS_H
#define GAME_INLINE_RIVER_RUN_WOODY_VARS_H
// The values of the tuning table of the Woodies on the river, section RiverRunWoodies.
#include "game/river_things.h"
#include "game/functions.h"
#include "game/tuning.h"

template <> inline void TuningTableOf<RiverRunWoodyTuning>::Register()
{
    TuningTable__AddFloat(this, &values.min_distance_between_buddies, "min_distance_between_buddies", 2.0f, 0.0f, 4.0f, -1);
    TuningTable__AddFloat(this, &values.buddy_push_force, "buddy_push_force", 5.0f, 0.0f, 40.0f, -1);
    TuningTable__AddFloat(this, &values.far_push_force_with_tiki, "far_push_force_with_tiki", 10.0f, 0.0f, 40.0f, -1);
    TuningTable__AddFloat(this, &values.far_push_force, "far_push_force", 15.0f, 0.0f, 40.0f, -1);
    TuningTable__AddFloat(this, &values.near_push_force, "near_push_force", 25.0f, 0.0f, 40.0f, -1);
    TuningTable__AddFloat(this, &values.max_distance_aheadof_avatar, "max_distance_aheadof_avatar", 6.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.max_distance_behind_avatar, "max_distance_behind_avatar", 3.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.max_distance_behind_avatar_with_tiki, "max_distance_behind_avatar_with_tiki", 8.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.min_distance_from_avatar, "min_distance_from_avatar", 1.0f, 0.0f, 10.0f, -1);
    TuningTable__AddFloat(this, &values.extreme_distance_from_avatar, "extreme_distance_from_avatar", 16.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.respawn_distance_from_avatar, "respawn_distance_from_avatar", 12.0f, 0.0f, 20.0f, -1);
    TuningTable__AddFloat(this, &values.to_tak_push_force, "to_tak_push_force", 10.0f, 0.0f, 40.0f, -1);
    TuningTable__AddFloat(this, &values.attack_distance, "attack_distance", 2.0f, 0.0f, 5.0f, -1);
    DataVarInt(this, &values.chance_to_die_when_colliding, "chance_to_die_when_colliding", 0, 0, 100, -1);
    TuningTable__AddFloat(this, &values.tak_death_blossom_radius, "tak_death_blossom_radius", 2.0f, 0.0f, 10.0f, -1);
    TuningTable__AddFloat(this, &values.collision_box_y_scale, "collision_box_y_scale", 1.25f, 0.75f, 2.0f, -1);
    DataVarInt(this, &values.chance_to_die_when_hit_by_tak, "chance_to_die_when_hit_by_tak", 90, 0, 100, -1);
}

#endif
