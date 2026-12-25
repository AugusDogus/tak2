// The weapon table: what each type of weapon looks like, how it is held, whom it hits and how its missiles fly.
#include "game/functions.h"
#include "game/level.h"
#include "game/missile.h"
#include "game/weapons.h"

// WeaponRecord::levels, one bit for each level.
#define IN(level) (1ULL << (level))
#define kEveryLevel (~0ULL)
#define kNotSandboard (~IN(LEVEL_D_SANDAIR))

enum { kNoLaunchFrame = 0xFFFF };

// Hit data. The table does not use the records whose names end with Unused.
static MeleeRecord gClubRecord = { 0.08f, 1.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.9f }, "ClubHit", "club_hit" };
static MeleeRecord gBlowgunRecord = { 0.11f, 3.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.4f }, "BASIC_hit", "blowgun_hit" };
static MeleeRecord gRattleUnusedRecord = { 0.3f, 3.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.2f }, "BASIC_hit", "d_ratl_hit_1" };
static MeleeRecord gRattleRecord = { 0.3f, 3.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.75f }, "BASIC_hit", "d_ratl_hit_1" };
static MeleeRecord gTikiRecord = { 0.0f, 3.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.6f }, 0, 0 };
static MeleeRecord gMelee07Record = { 0.2f, 5.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0 };
static MeleeRecord gGremlinSwimRecord = { 0.2f, 5.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.4f }, 0, 0 };
static MeleeRecord gStrongZapRecord = { 0.4f, 8.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, "strong_zap" };
static MeleeRecord gMelee0ARecord = { 0.2f, 8.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.4f }, 0, 0 };
static MeleeRecord gHitDaveUnusedRecord = { 0.3f, 15.0f, { 0.0f, 0.0f, -0.5f }, { 0.0f, 0.0f, 0.8f }, 0, "o_hit_dave" };
static MeleeRecord gHitNothingUnusedRecord = { 0.0f, 15.0f, { 0.0f, 0.0f, -0.5f }, { 0.0f, 0.0f, 0.8f }, 0, 0 };
static MeleeRecord gClawsRecord = { 0.1f, 5.0f, { 0.0f, 0.0f, -0.5f }, { 0.0f, 0.0f, 0.8f }, "BASIC_hit", 0 };
static MeleeRecord gOctopusRecord = { 0.1f, 15.0f, { 0.0f, 0.0f, -0.5f }, { 0.0f, 0.0f, 0.8f }, "BASIC_hit", 0 };
static MeleeRecord gEnemyClubRecord = { 0.3f, 16.0f, { 0.0f, 0.0f, -0.5f }, { 0.0f, 0.0f, 0.8f }, "BASIC_hit", "o_hit_dave" };
static MeleeRecord gMelee33Record = { 1.0f, 15.0f, { 0.0f, 0.0f, -0.5f }, { 0.0f, 0.0f, 0.8f }, 0, "o_hit_dave" };
static MeleeRecord gMelee34Record = { 0.3f, 15.0f, { 0.0f, 0.0f, -0.5f }, { 0.0f, 0.0f, 0.8f }, 0, "o_hit_dave" };
static MeleeRecord gSidewaysRecord = { 0.1f, 12.0f, { 0.0f, 0.0f, -0.5f }, { 0.0f, 0.0f, 0.8f }, 0, "o_hit_dave" };
static MeleeRecord gMelee38Record = { 0.2f, 5.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.4f }, 0, 0 };
static MeleeRecord gMelee39Record = { 0.35f, 5.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.7f }, 0, 0 };
static MeleeRecord gMelee3ARecord = { 1.0f, 15.0f, { 0.0f, 0.0f, -0.5f }, { 0.0f, 0.0f, 0.8f }, 0, "o_hit_dave" };
static MeleeRecord gMelee2DRecord = { 0.3f, 15.0f, { 0.0f, 0.0f, -0.5f }, { 0.0f, 0.0f, 0.8f }, 0, "o_hit_dave" };
static MeleeRecord gMelee3FRecord = { 0.05f, 15.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.9f }, 0, "o_hit_dave" };

static ProjectileRecord gCoconutRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 1.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "coconut", 1.5f, 1.2f, 0.3f, 1.0f,
    "", 0, 0.01f, "CoconutWhack2", 0, "BlockMissile",
    "whoosh", "", "g_coco_hit", "g_coco_hit2", 0, 0,
    0, 0, 0, 0, 10.0f
};
static ProjectileRecord gGremlinSpitRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 1.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "coconut", 1.5f, 1.2f, 0.3f, 1.0f,
    "", 0, 0.01f, "CoconutWhack2", 0, 0,
    "", "", "grem_spit_hit", "grem_spit_hit2", 0, 0,
    0, 0, 0, 0, 10.0f
};
static ProjectileRecord gSnowballUnusedRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 0.8f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 5.0f, 0.0f, 0.3f, 1.0f,
    "", 0, 0.01f, "Melon_Splat", 0, 0,
    "whoosh", "", "snowball_hit2", "g_mln_splt", 0, 0,
    0, 0, CMissile__BecomePickup, 0, 10.0f
};
static ProjectileRecord gAcornRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 1.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "coconut", 1.5f, 1.2f, 0.1f, 1.0f,
    "", 0, 0.01f, "CoconutWhack2", 0, "BlockMissile",
    "squirrel_throwing_whoosh", "", "g_coco_hit", "g_coco_hit2", 0, 0,
    0, 0, 0, 0, 10.0f
};
static ProjectileRecord gReturnedAcornRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 1.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "coconut", 1.5f, 1.2f, 0.01f, 1.0f,
    "", "zipline_smoke", 0.01f, "CoconutWhack2", 0, "BlockMissile",
    "whoosh", "", "g_coco_hit", "g_coco_hit2", 0, 0,
    0, 0, 0, 0, 10.0f
};
static ProjectileRecord gGreenDartRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 0.5f, "weapon", 4.0f, 0.0f, 0.18f, 0.0f,
    "", "Dart_Trail_Green", 0.0f, "Dart_Hit_Green", 0, 0,
    "dart_shoot", "dart_fly", "", "dart_hit", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 10.0f
};
static ProjectileRecord gPurpleDartRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 0.5f, "weapon", 4.0f, 0.0f, 0.18f, 0.0f,
    "", "Dart_Trail_Purple", 0.0f, "Dart_Hit_Purple", 0, 0,
    "whoosh", "", "", "g_mln_splt", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 10.0f
};
static ProjectileRecord gBlueDartRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 0.5f, "weapon", 4.0f, 0.0f, 0.18f, 0.0f,
    "", "Dart_Trail_Blue", 0.0f, "Dart_Hit_Blue", 0, 0,
    "dart_shoot", "dart_fly", "", "dart_hit", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 10.0f
};
static ProjectileRecord gYellowDartRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 0.5f, "weapon", 4.0f, 0.0f, 0.18f, 0.0f,
    "", "Dart_Trail_Yellow", 0.0f, "Dart_Hit_Yellow", 0, 0,
    "dart_shoot", "dart_fly", "", "dart_hit", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 10.0f
};
static ProjectileRecord gRedDartRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 0.5f, "weapon", 4.0f, 0.0f, 0.18f, 0.0f,
    "", "Dart_Trail_Red", 0.0f, "Dart_Hit_Red", 0, 0,
    "dart_shoot", "dart_fly", "", "dart_hit", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 10.0f
};
static ProjectileRecord gPeaRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.0f, 0.0f, 0.0f, 0.0f,
    "", "SpriteTrail", 0.01f, "HeadPop", "Blowgun_Muzzle_Flash", 0,
    "d_blogunsht", "", "acorn_hit1", "g_acornhit2", 0, 0,
    0, 0, 0, 0, 20.0f
};
static ProjectileRecord gFireBallRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.0f, 0.0f, 0.1f, 0.0f,
    "", "FireBall", 0.01f, "FireBallHit", 0, 0,
    "", "", "", "", 0, 0,
    0, 0, 0, 0, 20.0f
};
static ProjectileRecord gFlameThrowerRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.0f, 0.0f, 0.1f, 0.0f,
    "", "FlameThrower", 0.01f, "FlameThrowerHit", 0, 0,
    "", "", "", "", 0, 0,
    0, 0, 0, 0, 20.0f
};
static ProjectileRecord gGrenadeRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.2f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.0f, 0.0f, 0.334f, 3.0f,
    "", "GrenadeTrail", 0.01f, "GrenadeExp", 0, 0,
    "", "", "", "g_egg_xpld", 0, 0,
    0, Missile__ImpactExplode, 0, 0, 20.0f
};
static ProjectileRecord gHomingMissileRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.0f, 0.0f, 0.1f, 0.0f,
    "", "Missile", 0.01f, "MissileHit", 0, 0,
    "", "", "", "", 0, 0,
    0, 0, 0, CMissile__ThinkHoming, 20.0f
};
static ProjectileRecord gFortressFireBallRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.0f, 0.0f, 0.1f, 0.0f,
    "", "FireBall", 0.01f, "FireBallHit", 0, 0,
    "yellow_shoot", "", "", "yellow_impact", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 20.0f
};
static ProjectileRecord gFortressFlameThrowerRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.0f, 0.0f, 0.1f, 0.0f,
    "", "FlameThrower", 0.01f, "FlameThrowerHit", 0, 0,
    "red_shoot", "", "", "red_impact", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 20.0f
};
static ProjectileRecord gFortressGrenadeRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.2f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.0f, 0.0f, 0.2f, 3.0f,
    "", "GrenadeTrail", 0.01f, "GrenadeExp", 0, 0,
    "green_shoot", "", "", "g_egg_xpld", 0, 0,
    Missile__LaunchWithLight, Missile__ImpactExplode, 0, CMissile__ThinkMoveLight, 20.0f
};
static ProjectileRecord gFortressMissileRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.0f, 0.0f, 0.1f, 0.0f,
    "", "Missile", 0.01f, "MissileHit", 0, 0,
    "blue_shoot", "", "", "blue_impact", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkHoming, 20.0f
};
static ProjectileRecord gBolaRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 12.0f, 1, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 1000.0f, 0.0f }, "bolas", 1.5f, "weapon", 1.0f, 0.0f, 0.2f, 0.0f,
    "", "FireAcornTrail", 0.01f, "FireAcornHit", "", 0,
    "bola_release", "", "", "bola_hit", 0, 0,
    0, 0, 0, CMissile__ThinkBolas, 20.0f
};
static ProjectileRecord gBindBolaRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 12.0f, 1, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 1000.0f, 0.0f }, "bolas", 1.0f, "weapon", 1.0f, 0.0f, 0.2f, 0.0f,
    "BolaStreak", "FireAcornTrail", 0.01f, "BolaHitJuju", "", 0,
    "bola_release", "", "", "Juju_bola_hit", 0, 0,
    0, 0, 0, CMissile__ThinkBolas, 10.0f
};
static ProjectileRecord gMervBolaRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 12.0f, 1, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 1000.0f, 0.0f }, "bolas", 1.0f, "weapon", 1.0f, 0.0f, 0.2f, 0.0f,
    "BolaStreak", "FireAcornTrail", 0.01f, "BolaHitJuju", "", 0,
    "bola_release", "", "", "Juju_bola_hit", 0, 0,
    0, 0, 0, CMissile__ThinkBolas, 10.0f
};
static ProjectileRecord gGrapnelBolaRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 12.0f, 1, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 1000.0f, 0.0f }, "bolas", 1.0f, "weapon", 1.5f, 0.0f, 0.2f, 0.0f,
    "", "BolaStreak", 0.01f, "FireAcornHit", "", 0,
    "bola_release", "", "", "Big_bola_hit", 0, 0,
    Missile__LaunchSendEvent, CMissile__ImpactTether, 0, CMissile__ThinkBolas, 20.0f
};
static ProjectileRecord gThwarkThrowRecord = {
    kNoLaunchFrame, 0, { 0.0f, 3.0f, 0.0f }, 1.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "coconut", 2.0f, 0.0f, 0.3f, 1.0f,
    "", "rattle_glitz", 0.01f, "ThwarkThrowHit", 0, 0,
    "whoosh", "", "g_coco_hit", "Thwark_rock_impact", 0, 0,
    0, Missile__ImpactDreamBob, 0, 0, 12.0f
};
static ProjectileRecord gThwarkShotRecord = {
    kNoLaunchFrame, 0, { 0.0f, 3.0f, 0.0f }, 1.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "coconut", 2.0f, 0.0f, 0.4f, 2.0f,
    "", "ThwarkShot", 0.01f, "JujuExp", 0, 0,
    "whoosh", "", "g_coco_hit", "thwark_xpld", 0, 0,
    0, Missile__ImpactExplode, 0, 0, 12.0f
};
static ProjectileRecord gThwarkChargedRecord = {
    kNoLaunchFrame, 0, { 0.0f, 2.0f, 0.0f }, 1.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "coconut", 3.0f, 0.0f, 0.4f, 2.0f,
    "", "thwarkChargedUp", 0.01f, "JujuExp", 0, 0,
    "whoosh", "", "g_coco_hit", "thwark_xpld", 0, 0,
    0, Missile__ImpactExplode, 0, 0, 18.0f
};
static ProjectileRecord gThwarkThrow2Record = {
    kNoLaunchFrame, 0, { 0.0f, 2.0f, 0.0f }, 1.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "coconut", 2.0f, 0.0f, 0.4f, 2.0f,
    "", "rattle_glitz", 0.01f, "ThwarkThrowHit", 0, 0,
    "whoosh", "", "g_coco_hit", "Thwark_rock_impact", 0, 0,
    0, 0, 0, 0, 18.0f
};
static ProjectileRecord gShamanFireRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 1.0f, 0.0f, 0.2f, 0.0f,
    "", "WoodyShaFire", 0.01f, "FireAcornHit", "", "BlockMissile",
    "", "", "", "", 0, 0,
    0, 0, 0, 0, 15.0f
};
static ProjectileRecord gHappyShotRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 1.0f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 10.0f, 0.0f, 0.2f, 0.0f,
    "", "GMShot", 0.01f, "GMShotHit", "", 0,
    "happy_squirt", "", "", "", 0, 0,
    0, 0, 0, 0, 15.0f
};
static ProjectileRecord gSpiderShotRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 5.0f, 0.0f, 0.2f, 0.0f,
    "", "SpiderShot", 0.01f, "FireAcornHit", "", "BlockMissile",
    "spider_shoot", "", "", "spider_shot_explode", 0, 0,
    0, 0, 0, 0, 15.0f
};
static ProjectileRecord gSpiderAnglerShotRecord = {
    kNoLaunchFrame, 0, { 0.0f, 1.0f, 0.0f }, 1.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 15.0f, 0.0f, 0.2f, 0.0f,
    "", "SpanglerShot", 0.01f, "FireAcornHit", "", "BlockMissile",
    "spiderAngler_shoot", "", "", "", 0, 0,
    0, 0, 0, 0, 15.0f
};
static ProjectileRecord gSpiderAnglerShot2Record = {
    kNoLaunchFrame, 0, { 0.0f, 2.0f, 0.0f }, 4.0f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 15.0f, 0.0f, 0.2f, 0.0f,
    "", "SpanglerShot", 0.01f, "FireAcornHit", "", "BlockMissile",
    "spiderAngler_shoot", "", "", "", 0, 0,
    0, 0, 0, 0, 15.0f
};
static ProjectileRecord gGuardianFireballRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 3.0f, 0.0f, 0.2f, 1.0f,
    "", "G_Fireball", 0.01f, "G_FireballHit", "", "",
    "guardian_shoot", "", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gGuardianFireball4Record = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 3.0f, 0.0f, 0.2f, 5.0f,
    "", "F_4Fireball", 0.01f, "G_FireballHit", "", "",
    "guardian_shoot", "", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gGuardianRapidFireballRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 3.0f, 0.0f, 0.2f, 1.0f,
    "", "F_RapidFireball", 0.01f, "G_FireballHit", "", "",
    "guardian_shoot", "", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gGuardianFlameRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 2.0f, 0.0f, 0.01f, 0.0f,
    "", "G_FlameThrow", 0.1f, "", "", "",
    "", "", "", "", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gGuardianFlame2Record = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 2.0f, 0.0f, 0.01f, 0.0f,
    "", "F_FlameThrow", 0.1f, "", "", "",
    "", "", "", "", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gFireballARecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 2.0f, 0.0f, 0.2f, 0.0f,
    "", "FF_FireballB", 0.01f, "FF_FireballBExpl", "", "",
    "", "guardian_throw_blue", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactReportMiss, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gShot57Record = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 2.0f, 0.0f, 0.2f, 0.0f,
    "", "FF_FireballU", 0.01f, "FF_FireballUExpl", "", "",
    "", "guardian_throw_green", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactReportMiss, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gShot58Record = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 3.0f, 0.0f, -0.075f, 0.0f,
    "", "G_Fireball", 0.01f, "G_FireballHit", "", "",
    "", "", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gShot59Record = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 8.0f, 0.0f, 0.33f, 0.0f,
    "", "FF_HowShot", 0.01f, "", "", "",
    "", "guardian_throw_green", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, Missile__ImpactExplode, 0, CMissile__ThinkMoveLight, 125.0f
};
static ProjectileRecord gFireball5ARecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 2.0f, 0.0f, 0.2f, 0.0f,
    "", "FF_FireballB", 0.01f, "FF_FireballBExpl", "", "",
    "", "", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactReportMiss, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gFireballBRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 2.0f, 0.0f, 0.55f, 0.0f,
    "", "FF_FireballB", 0.01f, "FF_FireballBExpl", "", "",
    "", "guardian_throw_blue", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gFireball5BRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 2.0f, 0.0f, 0.55f, 0.0f,
    "", "FF_FireballB", 0.01f, "FF_FireballBExpl", "", "",
    "", "guardian_throw_blue", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gFireballCRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 2.0f, 0.0f, 0.55f, 0.0f,
    "", "FF_FireballC", 0.01f, "FF_FireballCExpl", "", "",
    "", "guardian_throw_purple", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gFireballDRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 2.0f, 0.0f, 0.55f, 0.0f,
    "", "FF_FireballD", 0.01f, "FF_FireballDExpl", "", "",
    "", "guardian_big_throw", "", "guardian_shot_explode", 0, 0,
    Missile__LaunchWithLight, CMissile__ImpactRemoveLight, 0, CMissile__ThinkMoveLight, 25.0f
};
static ProjectileRecord gGunkShotRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 1.0f, 0.0f, 0.0f, 0.0f,
    "", "ReGunkShot", 0.01f, "ReGunkShotHitSm", "", "BlockMissile",
    "happy_squirt", "", "gunk_hit_wall", "gunk_hit_wall", "gunk_hit_wall", 0,
    0, Missile__ImpactRestorePartner, 0, 0, 15.0f
};
static ProjectileRecord gMagicSphereRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.0f, 1, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.0f, 0.0f, 0.0f, 0.0f,
    "sphere_flight", "Sphere", 0.01f, "SphereHit", "Blowgun_Muzzle_Flash", 0,
    "sphere_flight", "", "", "sphere_hit", 0, 0,
    0, 0, 0, 0, 20.0f
};
static ProjectileRecord gEggRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 1.0f, 1, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 15.0f, 0.0f, 0.334f, 5.0f,
    "", 0, 0.01f, "Egg_Bomb_Explode", 0, 0,
    "whoosh", "", "snowball_hit2", "g_egg_xpld", 0, 0,
    0, Missile__ImpactExplode, 0, 0, 10.0f
};
static ProjectileRecord gMervShotRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 8.0f, 1, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 1000.0f, 0.0f }, 0, 1.0f, "weapon", 0.7f, 0.0f, 0.2f, 0.0f,
    "", "MERVStreaks", 0.01f, "MERVExp2", "", 0,
    "", "", "", "", 0, 0,
    0, 0, 0, 0, 15.0f
};
static ProjectileRecord gCannonSmallRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 0.5f, "weapon", 5.0f, 0.0f, 0.5f, 2.0f,
    "", "KillShot", 0.01f, "KillShotHit", "KillMzlFlash", 0,
    "cannon_shoot", "", "g_mln_thmp", "cannon_blowup_2", 0, 0,
    0, 0, 0, 0, 100.0f
};
static ProjectileRecord gCannonLargeRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 0.5f, "weapon", 10.0f, 0.0f, 0.5f, 2.0f,
    "", "JumperTrail", 0.01f, "JumperHitDie", "JumperMzlFlash", 0,
    "cannon_shoot", "", "g_mln_thmp", "electric_hit", 0, 0,
    0, 0, 0, 0, 100.0f
};
static ProjectileRecord gSkullRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 0.5f, "weapon", 5.0f, 0.0f, 0.5f, 2.0f,
    "", "GraySkull", 0.01f, "RiftExplode", "", 0,
    "", "", "", "Lightning_strike1", 0, 0,
    0, 0, 0, CMissile__ThinkDriftToTarget, 10.0f
};
static ProjectileRecord gGroundLightningRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 2.0f, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 0.5f, "weapon", 2.0f, 0.0f, 0.1f, 15.0f,
    "", "GroundShotTrail", 0.01f, "RiftExplode", "", 0,
    "tlaloc_lightning_attack_charge", "", "", "tlaloc_lightning_attack_burst", 0, 0,
    0, 0, 0, 0, 10.0f
};
static ProjectileRecord gCatapultStoneRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.2f, 0.0f }, 20.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 600.0f, "weapon", 4.0f, 0.0f, 1.0f, 3.0f,
    "", "CatShotTrail", 0.01f, "CatRockHit", 0, 0,
    "WhooshMed", "", "cata_stn_bn", "cata_stn_bk", 0, 0,
    0, Missile__ImpactExplode, 0, 0, 10.0f
};
static ProjectileRecord gChaosStoneRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.2f, 0.0f }, 20.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 600.0f, "weapon", 4.0f, 0.0f, 1.0f, 12.0f,
    "", "CatShotTrail", 0.01f, "CatRockHit", 0, 0,
    "WhooshMed", "", "cata_stn_bn", "cata_stn_bk", 0, 0,
    0, Missile__ImpactExplode, 0, 0, 10.0f
};
static ProjectileRecord gChaosStoneBackwardsRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.2f, 0.0f }, 2.4f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 600.0f, "weapon", 1.0f, 1.2f, 1.0f, 1.5f,
    "", "CatShotTrail", 0.01f, "CatRockHit", 0, 0,
    "WhooshMed", "", "cata_stn_bn", "cata_stn_bk", 0, 0,
    0, Missile__ImpactExplode, 0, 0, 10.0f
};
static ProjectileRecord gDreamManaRecord = {
    kNoLaunchFrame, 0, { 0.0f, -0.5f, 0.0f }, 10.0f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 600.0f, "weapon", 3.5f, 0.0f, 0.0f, 0.0f,
    "", "NMHappyBallShot", 0.01f, "HappyBallExp", "PNMannaLaunch", 0,
    "manaball_shoot", "manaball_fly", 0, "manaball_blowup", 0, 0,
    0, CMissile__ImpactDreamMana, 0, 0, 100.0f
};
static ProjectileRecord gTlalocShotRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 3.5f, 0.0f, 0.2f, 0.0f,
    "", "FFFFShot", 0.01f, "FFFFShotHit", 0, 0,
    "tlaloc_weapon_shoot", "", "", "tlaloc_weapon_explode", 0, 0,
    0, 0, 0, 0, 30.0f
};
static ProjectileRecord gImpSpawnerRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 999.0f, 0.0f, 0.1f, 0.0f,
    "", "BolaStreak", 0.01f, "BarrelExp", 0, 0,
    "", "", "", "", 0, 0,
    0, CMissile__ImpactSpawnImp, 0, 0, 999.0f
};
static ProjectileRecord gStalkerSpawnerRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.0f, 0, { 0.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "pea", 999.0f, 0.0f, 0.1f, 0.0f,
    "", "BolaStreak", 0.01f, "BarrelExp", 0, 0,
    "", "", "", "", 0, 0,
    0, CMissile__ImpactSpawnStalker, 0, 0, 999.0f
};
static ProjectileRecord gHappyTrail4ERecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 10.0f, 0.0f, 0.2f, 0.0f,
    "", "NMHappyBallTrail", 0.01f, "FireAcornHit", "", "BlockMissile",
    "", "", "", "", 0, 0,
    0, 0, 0, 0, 15.0f
};
static ProjectileRecord gHappyTrail68Record = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 1.0f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 10.0f, 0.0f, 0.2f, 0.0f,
    "", "NMHappyBallTrail", 0.01f, "FireAcornHit", "", "BlockMissile",
    "", "", "", "", 0, 0,
    0, 0, 0, 0, 15.0f
};

static MeleeRecord gSarlacRecord = { 0.5f, 12.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 3.0f }, "ClubHit", "sarlac_hit_tak" };
static MeleeRecord gJaguarRecord = { 1.0f, 1.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 3.5f }, "ClubHit", "jaguar_impact" };

static ProjectileRecord gPiranhaRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.1f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 5.0f, 0.0f, 0.0f, 0.0f,
    "", "SAPiranha", 0.01f, "", "", "",
    "pirranha_launch", "pirranha_bubbles_loop", "", "", 0, 0,
    Missile__LaunchPiranha, CMissile__ImpactPiranha, 0, CMissile__ThinkPiranha, 10.0f
};
static ProjectileRecord gPestRecord = {
    kNoLaunchFrame, 0, { 0.0f, 0.0f, 0.0f }, 4.5f, 1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "weapon", 0.75f, 2.0f, 0.7f, 0.3f,
    "", "", 0.01f, "", "", "",
    "", "", "", "", 0, 0,
    Missile__LaunchPest, 0, 0, CMissile__ThinkHoverBeforeOwner, 10.0f
};
static ProjectileRecord gSlakShotRecord = {
    kNoLaunchFrame, 0, { 0.0f, 2.0f, 0.0f }, 1.0f, 1, { 1.0f, 0.0f, 0.0f }, { 1.15f, 1.15f }, 0,
    { 0.0f, 0.0f, 0.0f }, 0, 1.0f, "coconut", 4.0f, 0.0f, 0.4f, 2.0f,
    "", "SlakShot", 0.01f, "SlakShotExp", 0, 0,
    "sarlac_shoot", "", "g_coco_hit", "sarlac_shot_explode", 0, 0,
    0, 0, 0, 0, 25.0f
};

WeaponRecord gWeaponTable[] = {
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponAvatarClub, kWeaponAnimateWithOwner | kWeaponAtBoneStart, 0, 0x80000420, { -0.034f, -0.023f, 0.099f }, { -1.819f, -1.769f, 3.0899f }, { 0.6f, 0.5f, 0.9f },
        1.0f, 0.0f, 2.0f, -1, -9.8f, &gClubRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponAvatarClub2, kWeaponAnimateWithOwner | kWeaponAtBoneStart, 0, 0x80000420, { -0.034f, -0.023f, 0.099f }, { -0.9999f, -2.859f, 3.0899f }, { 0.6f, 0.5f, 0.9f },
        1.0f, 0.0f, 2.0f, -1, -9.8f, &gClubRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponBlowgunClub, kWeaponAnimateWithOwner | kWeaponAtBoneStart, 0, 0x80000420, { -0.034f, -0.023f, 0.099f }, { -0.9999f, -2.859f, 3.0899f }, { 0.5f, 0.3f, 1.4f },
        1.0f, 0.0f, 2.0f, -1, -9.8f, &gBlowgunRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponRattle, kWeaponAnimateWithOwner | kWeaponAtBoneStart, 0, 0x80000420, { 0.0239f, -0.477f, 0.27f }, { -1.819f, -1.769f, 3.2998f }, { 0.6f, 0.5f, 1.75f },
        1.0f, 0.0f, 2.0f, -1, -9.8f, &gRattleRecord }, 0 },
    { "tiki.dbl", 1, kWeaponMelee, 0, kNotSandboard,
      { kWeaponTiki, kWeaponAnimateWithOwner | kWeaponAtBoneStart, 0, 0x80000020, { -0.07f, 0.0f, 0.09f }, { 0.0f, 0.0f, 3.28f }, { 0.05f, 0.05f, 0.05f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gTikiRecord }, 0 },
    { "bolahead.dbl", 1, kWeaponMelee, 0, IN(LEVEL_ST1D2) | IN(LEVEL_HOLONED),
      { kWeaponBolaHead, kWeaponAnimateWithOwner | kWeaponAtBoneStart, 0, 0x80000020, { -0.024f, 0.054f, 0.043f }, { 0.66f, -1.27f, 3.13f }, { 0.05f, 0.05f, 0.05f },
        0.6f, 0.0f, 2.0f, -1, 0.0f, &gTikiRecord }, 0 },
    { "acorn.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponAcorn, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 0.0f, -1, -9.8f, &gAcornRecord }, 0 },
    { "acorn.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponReturnedAcorn, 0, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 0.0f, -1, 0.0f, &gReturnedAcornRecord }, 0 },
    { "magicsphere.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_D_HEAD),
      { kWeaponMagicSphere, kWeaponFlags38, 0, 0, { 0.05f, -0.05f, -0.154f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        1.0f, 0.0f, 3.0f, -1, 0.0f, &gMagicSphereRecord }, 0 },
    { "egg.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_D_HEAD),
      { kWeaponEgg, kWeaponAtBoneStart, 0, 0, { -0.061f, -0.096f, 0.098f }, { 0.0f, 0.0f, 0.0f }, { 0.05f, 0.05f, 0.05f },
        0.675f, 0.0f, 2.0f, -1, -9.8f, &gEggRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 7, kWeaponAtBoneStart, 0, 0x80000C20, { 0.0f, 0.121f, 0.006f }, { 0.0f, 0.0f, 0.0f }, { 0.42f, 0.34f, 0.33f },
        1.0f, 0.0f, 0.1f, -1, 0.0f, &gMelee07Record }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponGremlinSwim, kWeaponAtBoneStart, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.2f, 0.2f, 0.4f },
        1.0f, 0.0f, 0.1f, -1, 0.0f, &gGremlinSwimRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 9, kWeaponAtBoneStart, 0, 0x80000C20, { 0.0f, 0.016f, -0.161f }, { 0.0f, 0.0f, 0.0f }, { 0.82f, 1.19f, 1.7f },
        1.0f, 0.0f, 0.1f, -1, 0.0f, &gStrongZapRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 0xA, kWeaponAtBoneStart, 0, 0, { 0.0f, -0.745f, 0.46f }, { 0.7f, 0.0f, 3.12f }, { 1.0f, 1.64f, 0.71f },
        0.001f, 2.5f, 0.1f, -1, 0.0f, &gMelee0ARecord }, 0 },
    { 0, 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponCoconut, kWeaponAtBoneStart, 0, 0, { -0.09f, -0.1f, 0.1f }, { 0.0f, 0.0f, 0.0f }, { 0.08f, 0.08f, 0.08f },
        1.0f, 0.0f, 0.8f, -1, -9.8f, &gCoconutRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponGremlinSpit, kWeaponAtBoneStart, 0, 0, { -0.09f, -0.1f, 0.1f }, { 0.0f, 0.0f, 0.0f }, { 0.05f, 0.05f, 0.05f },
        1.0f, 0.0f, 0.8f, -1, -9.8f, &gGremlinSpitRecord }, 0 },
    { "dart.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDartGreen, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gGreenDartRecord }, 0 },
    { "dart.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDartGreenB, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.2f, 0.2f, 0.2f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gGreenDartRecord }, 0 },
    { "dart.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDartPurple, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gPurpleDartRecord }, 0 },
    { "dart.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDartPurpleB, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.2f, 0.2f, 0.2f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gPurpleDartRecord }, 0 },
    { "dart.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDartBlue, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gBlueDartRecord }, 0 },
    { "dart.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDartBlueB, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.2f, 0.2f, 0.2f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gBlueDartRecord }, 0 },
    { "dart.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDartYellow, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gYellowDartRecord }, 0 },
    { "dart.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDartYellowB, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.2f, 0.2f, 0.2f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gYellowDartRecord }, 0 },
    { "dart.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDartRed, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gRedDartRecord }, 0 },
    { "dart.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDartRedB, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.2f, 0.2f, 0.2f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gRedDartRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponClaws, kWeaponAtBoneStart, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.2f, 0.2f, 0.4f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gClawsRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponShamanFire, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.1f, -0.01f, 0.0f, -1, 0.0f, &gShamanFireRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponHappyShot, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.1f, -0.01f, 0.0f, -1, 0.0f, &gHappyShotRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponSpawner, kWeaponAtBoneStart, 0, 0x80000020, { 0.5f, 0.0f, -1.25f }, { 0.0f, 0.0f, 0.0f }, { 3.5f, 0.2f, 3.5f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gClawsRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponClub, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 3.75f },
        1.0f, 0.0f, 1.0f, -1, 0.0f, &gEnemyClubRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponGunkShot, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.1f, -0.01f, 0.0f, -1, 0.0f, &gGunkShotRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_D_PHNX),
      { kWeaponFireBall, kWeaponLaunchLevel | kWeaponFlags38, 0, 0, { -0.088f, -0.099f, -0.154f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        0.01f, 0.0f, 2.0f, -1, 0.0f, &gFireBallRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_D_PHNX),
      { kWeaponFlameThrower, kWeaponLaunchLevel | kWeaponFlags38, 0, 0, { -0.088f, -0.099f, -0.154f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        0.02f, 0.0f, 2.0f, -1, 0.0f, &gFlameThrowerRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_D_PHNX),
      { kWeaponGrenade, kWeaponLaunchLevel | kWeaponFlags38, 0, 0, { -0.088f, -0.099f, -0.154f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        0.04f, 0.0f, 2.0f, -1, -9.8f, &gGrenadeRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_D_PHNX),
      { kWeaponHomingMissile, kWeaponLaunchLevel | kWeaponFlags38, 0, 0, { -0.088f, -0.099f, -0.154f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        0.08f, 0.0f, 2.0f, -1, 0.0f, &gHomingMissileRecord }, 0 },
    { "sunsprite.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_D_PHNX),
      { kWeaponPea, kWeaponLaunchLevel | kWeaponFlags38, 0, 0, { -0.088f, -0.099f, -0.154f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gPeaRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_DRMFORT),
      { kWeaponFortressFireBall, kWeaponFlags38, 0, 0, { -0.088f, -0.099f, -0.154f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        0.01f, 0.0f, 2.0f, -1, 0.0f, &gFortressFireBallRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_DRMFORT),
      { kWeaponFortressFlameThrower, kWeaponLaunchLevel | kWeaponFlags38, 0, 0, { -0.088f, -0.099f, -0.154f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        0.02f, 0.0f, 2.0f, -1, 0.0f, &gFortressFlameThrowerRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_DRMFORT),
      { kWeaponFortressGrenade, kWeaponFlags38, 0, 0, { -0.088f, -0.099f, -0.154f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        0.04f, 0.0f, 2.0f, -1, -9.8f, &gFortressGrenadeRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_DRMFORT),
      { kWeaponFortressMissile, kWeaponFlags38, 0, 0, { -0.088f, -0.099f, -0.154f }, { 0.0f, 0.0f, 0.0f }, { -0.5f, -0.5f, 0.01f },
        0.08f, 0.0f, 2.0f, -1, 0.0f, &gFortressMissileRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_DRMTWR),
      { kWeaponGuardianFlame, kWeaponGrowByFactor, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.5f, 2.0f, -1, 0.0f, &gGuardianFlameRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_DRMTWR),
      { kWeaponGuardianFlame2, kWeaponGrowByFactor, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gGuardianFlame2Record }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_DRMTWR) | IN(LEVEL_ANMLPZZL),
      { kWeaponGuardianFireball, 0, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gGuardianFireballRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_DRMTWR) | IN(LEVEL_ANMLPZZL),
      { kWeaponGuardianFireball4, kWeaponKeepGrowing, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 2.0f, 2.0f, -1, 0.0f, &gGuardianFireball4Record }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_DRMTWR) | IN(LEVEL_ANMLPZZL),
      { kWeaponGuardianRapidFireball, 0, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.5f, 1.5f, 1.5f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gGuardianRapidFireballRecord }, 0 },
    { "bolas.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponBola, kWeaponLaunchLevel | kWeaponFixedAngles | kWeaponSpin | kWeaponFlags38, 0, 0x420, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.2f, 0.0f, 2.0f, -1, 0.0f, &gBolaRecord }, 0 },
    { "bolas.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponBindBola, kWeaponLaunchLevel | kWeaponFixedAngles | kWeaponSpin | kWeaponFlags38, 0, 0x420, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.2f, 0.0f, 2.0f, -1, 0.0f, &gBindBolaRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponMervShot, kWeaponLaunchLevel | kWeaponFlags38, 0, 0x420, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.2f, 0.0f, 2.0f, -1, 0.0f, &gMervShotRecord }, 0 },
    { "bolas.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponGrapnelBola, kWeaponLaunchLevel | kWeaponFixedAngles | kWeaponSpin | kWeaponFlags38, 0, 0x420, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.2f, 0.0f, 2.0f, -1, 0.0f, &gGrapnelBolaRecord }, 0 },
    { "bolas.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponMervBola, kWeaponLaunchLevel | kWeaponFixedAngles | kWeaponSpin | kWeaponFlags38, 0, 0x420, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.2f, 0.0f, 2.0f, -1, 0.0f, &gMervBolaRecord }, 0 },
    { "bolas.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponMervBola, kWeaponLaunchLevel | kWeaponFixedAngles | kWeaponSpin | kWeaponFlags38, 0, 0x420, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.2f, 0.0f, 2.0f, -1, 0.0f, &gMervBolaRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponThwarkThrow, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 0.0f, -1, -9.8f, &gThwarkThrowRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponThwarkShot, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 0.0f, -1, -9.8f, &gThwarkShotRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponThwarkCharged, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 0.0f, -1, -9.8f, &gThwarkChargedRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponThwarkThrow2, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 0.0f, -1, -9.8f, &gThwarkThrow2Record }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 0x2D, kWeaponAtBoneStart, 0, 0x80000220, { -0.1f, 0.0f, 0.2f }, { 0.0f, 0.0f, 0.0f }, { 0.8f, 0.8f, 0.8f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gMelee2DRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 0x2E, kWeaponAtBoneStart, 0, 0x80000220, { -0.1f, 0.0f, 0.2f }, { 0.0f, 0.0f, 0.0f }, { 0.8f, 0.8f, 0.8f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gMelee2DRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 0x30, kWeaponAtBoneStart, 0, 0x80000220, { -0.1f, 0.0f, 0.2f }, { 0.0f, 0.0f, 0.0f }, { 0.8f, 0.8f, 0.8f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gMelee2DRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 0x33, kWeaponAtBoneStart, 0, 0x80000220, { -0.1f, 0.0f, 0.2f }, { 0.0f, 0.0f, 0.0f }, { 0.8f, 0.8f, 1.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gMelee33Record }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 0x34, kWeaponAtBoneStart, 0, 0x80000220, { -0.1f, 0.0f, 0.2f }, { 0.0f, 0.0f, 0.0f }, { 0.8f, 0.8f, 0.8f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gMelee34Record }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponSideways, kWeaponAtBoneStart, 0, 0x80000020, { -0.1f, 0.0f, 0.2f }, { 0.0f, 0.0f, 0.0f }, { 0.8f, 0.8f, 0.8f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gSidewaysRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 0x38, kWeaponAtBoneStart, 0, 0x80000020, { 0.0f, 0.05f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.5f, 0.5f, 0.5f },
        1.0f, 0.0f, 0.1f, -1, 0.0f, &gMelee38Record }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 0x39, kWeaponAtBoneStart, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f },
        1.0f, 0.0f, 0.1f, -1, 0.0f, &gMelee39Record }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 0x3A, kWeaponAtBoneStart, 0, 0x80000220, { 0.0f, -0.15f, 0.1f }, { 0.0f, 0.0f, 0.0f }, { 1.2f, 1.4f, 1.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gMelee3ARecord }, 0 },
    { "catapultstone.DBL", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponCannonSmall, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.05f, 0.05f, 0.05f },
        1e-05f, 1e-05f, 1.0f, -1, 0.0f, &gCannonSmallRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponCannonLarge, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.45f, 0.45f, 0.45f },
        1e-05f, 1e-05f, 1.0f, -1, -9.8f, &gCannonLargeRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponSkull, kWeaponFlag1, 0, 0x1420, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.25f, 0.0f, 0.25f },
        1e-05f, 1e-05f, 1.0f, -1, 0.0f, &gSkullRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponGroundLightning, kWeaponFlag1, 0, 0x1420, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.25f, 0.0f, 0.25f },
        1e-05f, 1e-05f, 1.0f, -1, 0.0f, &gGroundLightningRecord }, 0 },
    { "catapultstone.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_ST1D3) | IN(LEVEL_ARENA) | IN(LEVEL_ST1N4) | IN(LEVEL_ST2RAA) | IN(LEVEL_D_PULT),
      { kWeaponCatapultStone, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.01f, 2.0f, 2.0f, -1, -9.8f, &gCatapultStoneRecord }, 0 },
    { "catapultstone.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_ST1D3) | IN(LEVEL_ARENA) | IN(LEVEL_ST1N4) | IN(LEVEL_ST2RAA) | IN(LEVEL_D_PULT),
      { kWeaponChaosStone, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.5f, 0.5f, 0.5f },
        0.01f, 2.0f, 2.0f, -1, -9.8f, &gChaosStoneRecord }, 0 },
    { "catapultstone.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_ST1D3) | IN(LEVEL_ARENA) | IN(LEVEL_ST1N4) | IN(LEVEL_ST2RAA) | IN(LEVEL_D_PULT),
      { kWeaponChaosStoneBackwards, kWeaponAtBoneStart, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.01f, 2.0f, 2.0f, -1, -9.8f, &gChaosStoneBackwardsRecord }, 0 },
    { "DreamMana.dbl", 1, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDreamMana, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.1f, -0.01f, 0.0f, -1, -9.8f, &gDreamManaRecord }, 0 },
    { "DreamMana.dbl", 1, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponDreamManaGift, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.1f, -0.01f, 0.0f, -1, -9.8f, &gDreamManaRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { 0x3F, kWeaponAtBoneStart, 0, 0x80000020, { -0.034f, -0.023f, 0.099f }, { -1.819f, -1.769f, 3.0899f }, { 0.6f, 0.5f, 0.9f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gMelee3FRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponTlalocShot, kWeaponFlags38, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        0.01f, 0.0f, 0.0f, -1, -9.8f, &gTlalocShotRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponImpSpawner, kWeaponFlags38, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        0.01f, 0.0f, 0.0f, -1, -9.8f, &gImpSpawnerRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponStalkerSpawner, kWeaponFlags38, 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.01f, 0.01f, 0.01f },
        0.01f, 0.0f, 0.0f, -1, -9.8f, &gStalkerSpawnerRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponFireballA, 0, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gFireballARecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponShot57, 0, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gShot57Record }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponShot58, 0, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gShot58Record }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponShot59, 0, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gShot59Record }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponFireball5A, 0, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gFireball5ARecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponFireballB, 0, 0, 0x1000, { 0.0f, 0.0f, 0.5f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gFireballBRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponFireball5B, 0, 0, 0x1000, { 0.0f, 0.0f, 0.5f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gFireball5BRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponFireballC, 0, 0, 0x1000, { 0.0f, 0.0f, 0.5f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gFireballCRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponFireballD, 0, 0, 0x1000, { 0.0f, 0.0f, 0.5f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gFireballDRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponFireball5B, 0, 0, 0x1000, { 0.0f, 0.0f, 0.5f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gFireball5BRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponFireballC, 0, 0, 0x1000, { 0.0f, 0.0f, 0.5f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gFireballCRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_FINAL),
      { kWeaponFireballD, 0, 0, 0x1000, { 0.0f, 0.0f, 0.5f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gFireballDRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponOctopus, kWeaponAtBoneStart, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 2.5f, 0.1f, 2.5f },
        1.0f, 0.0f, 1.0f, -1, 0.1f, &gOctopusRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponSpiderShot, 0, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gSpiderShotRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponSpiderAnglerShot, 0, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, -9.8f, &gSpiderAnglerShotRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponSpiderAnglerShot2, 0, 0, 0x1000, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 2.0f, -1, 0.0f, &gSpiderAnglerShot2Record }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_ANMLPZZL),
      { 0x4E, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.1f, -0.01f, 0.0f, -1, 0.0f, &gHappyTrail4ERecord }, 0 },
    { "pirahna.dbl", 0, kWeaponProjectile, 0, kNotSandboard,
      { kWeaponPiranha, kWeaponIgnoreHits | kWeaponFollowActor, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.1f, -0.01f, 0.0f, -1, 1.0f, &gPiranhaRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponPest, kWeaponIgnoreHits, 0, 0x80000020, { 0.0f, 0.5f, 0.5f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.1f, 0.5f, 0.0f, -1, 0.1f, &gPestRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponJaguar, kWeaponAnimateWithOwner | kWeaponAtBoneStart, 0, 0x80000420, { 0.0f, 0.0f, 1.75f }, { 0.0f, 0.0f, 1.0f }, { 1.5f, 0.5f, 3.5f },
        1.0f, 0.0f, 0.0f, -1, -9.8f, &gJaguarRecord }, 0 },
    { 0, 0, kWeaponMelee, 0, kEveryLevel,
      { kWeaponSarlac, kWeaponAtBoneStart, 0, 0x80000420, { 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.0f }, { 0.35f, 0.35f, 3.0f },
        1.0f, 0.0f, 1.0f, -1, -9.8f, &gSarlacRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponSlakShot, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 0.0f, -1, -5.0f, &gSlakShotRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, kEveryLevel,
      { kWeaponSlakShot2, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        1.0f, 0.0f, 0.0f, -1, -10.0f, &gSlakShotRecord }, 0 },
    { "null.dbl", 0, kWeaponProjectile, 0, IN(LEVEL_ANMLPZZL),
      { 0x68, 0, 0, 0x80000020, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        0.1f, -0.01f, 0.0f, -1, 0.0f, &gHappyTrail68Record }, 0 },
};

U32 gWeaponTableCount = sizeof(gWeaponTable) / sizeof(gWeaponTable[0]);

#undef IN
#undef kEveryLevel
#undef kNotSandboard
