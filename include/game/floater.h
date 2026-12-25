#ifndef GAME_FLOATER_H
#define GAME_FLOATER_H
// Actors that move: CFloater along paths and to points, CMover on the ground, CFighter with weapons, CEnemy with an AI.
#include "port/types.h"
#include "math/vec.h"
#include "math/quat.h"
#include "game/check.h"
#include "game/array.h"
#include "game/ring.h"
#include "game/simple.h"
#include "game/weapons.h"

class BezierPath;
class CEnemy;
class Path;
struct ControlSurface;
struct EnemyGroup;
struct EnemyPiece;

// Follows a path (name from matched functions). Members are named after the level settings and the script natives.
class PathFollower {
public:
    GP(CActor) actor;
    GP(Path) path;                  // 0x04
    GP(Path) unk_8;                 // never set, deleted with the follower
    GP(BezierPath) ownPath;         // 0x0C, made from points (PathFollower__SetPathFromPoints), deleted with the follower
    GP(BezierPath) boundPaths[2];   // 0x10, path and its mate, random paths stay between them; 0 without a mate
    F32 boundBlend;                 // 0x18, where a random path starts and ends between the two, 0 to 1
    F32 distance;                   // 0x1C, along the path (PathFollower__SetDistanceFromT)
    F32 unk_20;                     // only saved
    F32 cruiseSpeed;                // 0x24, path_target_speed
    F32 targetSpeed;                // 0x28, speed that is approached now
    F32 speed;                      // 0x2C, path_init_speed, Floater__SetPathCurrentSpeed
    F32 acceleration;               // 0x30, path_accel
    F32 maxGees;                    // 0x34, path_max_g, Floater__SetTurningGeesMaximum
    Vec3f dir;                      // 0x38
    Vec3f pos;                      // 0x44
    Quat orientation;               // 0x50, of the direction
    F32 heading;                    // 0x60
    F32 resetDelay;                 // 0x64, path_reset_delay
    F32 unk_68;                     // only saved, as the next one
    F32 unk_6C;
    F32 startDelay;                 // 0x70, negative until the follower starts
    U32 state;                      // 0x74, 0 waits, 1 runs, 2 brakes, 3 runs back, 4 brakes
    S32 wrapped;                    // 0x78, passed the end of a closed path
    S32 atEndPoint;                 // 0x7C, Floater__SetPathSetAtEndPoint
    S32 keepOrient;                 // 0x80, path_keep_orient
    S32 reverseAtEnd;               // 0x84, path_reverse_at_end
    S32 faceMovementDirection;      // 0x88, path_face_movement_direction
    S32 constantSpeed;              // 0x8C, targetSpeed without acceleration
    S32 dropOnGround;               // 0x90, path_drop_on_ground
    S32 trueGroundTest;             // 0x94, path_true_ground_test
    S32 orientYAngleOnly;           // 0x98, path_orient_y_angle_only
    S32 faceForward;                // 0x9C, Floater__SetFaceDirectionForward
    // vtable pointer at 0xA0

    PathFollower();                                                         // 0x801FCE74
    virtual ~PathFollower();                                                // slot 0, 0x801FCF3C
    virtual void PathFollower_v01(int orFirstPath);                         // slot 1, 0x801FCFD4: reads the level settings
    virtual void PathFollower_v02(const char* name, F32 initSpeed, F32 targetSpeed, F32 accel, F32 maxG, F32 resetDelay,
        int dropOnGround, int trueGroundTest, int keepOrient, int reverseAtEnd, int faceMovementDirection, int orientYAngleOnly,
        int boundedWithMate, int calcIn3D, int orFirstPath);                // slot 2, 0x801FD230: starts on a named path
    virtual int PathFollower_v03(F32 dt);                                   // slot 3, 0x801FE124: one step
    virtual int PathFollower_v04(F32 dt);                                   // slot 4, 0x801FE1C4: one step with the states
    virtual Vec3f PathFollower_v05(Vec3f* dir, F32 dt);                     // slot 5, 0x801FE558: moves pos along dir
    virtual Vec3f PathFollower_v06();                                       // slot 6, 0x801FD67C: position from distance
    virtual void PathFollower_v07();                                        // slot 7, 0x801FDC60: orientation from dir
    virtual void PathFollower_v08(F32 distance);                            // slot 8, 0x801FDF2C: advances
    virtual void PathFollower_v09(F32 dt);                                  // slot 9, 0x801FE0E8: advances by speed
    virtual void PathFollower_v10(F32 dt);                                  // slot 10, 0x801FD5C8: new speed
    virtual int PathFollower_v11(Path* path);                               // slot 11, 0x801FD558: sets the path, 0 for none
    virtual void PathFollower_v12(F32 distance);                            // slot 12, 0x801FD574: sets the distance
    virtual void SetDistanceFromT(F32 t);                                   // slot 13, 0x801FD57C: t from 0 to 1
    virtual void PathFollower_v14(Vec3f* point);                            // slot 14, 0x8020C37C: nearest distance to point
    virtual void PathFollower_v15(F32 speed);                               // slot 15, 0x8020C3E8: sets targetSpeed
    virtual void PathFollower_v16(F32 speed);                               // slot 16, 0x8020C3F0: sets speed
    virtual F32 PathFollower_v17(F32 dt);                                   // slot 17, 0x801FF480: speed after dt
    virtual F32 PathFollower_v18(F32 dt);                                   // slot 18, 0x801FF53C: speed after dt when braking
    virtual void PathFollower_v19(F32 dt);                                  // slot 19, 0x801FF5D0: speeds up
    virtual void PathFollower_v20(F32 dt);                                  // slot 20, 0x801FF61C: brakes
    virtual void PathFollower_v21(F32 dt);                                  // slot 21, 0x801FF66C: speeds up backwards
    virtual void PathFollower_v22();                                        // slot 22, 0x8020C3F8
    virtual int PathFollower_v23(F32 dt);                                   // slot 23, 0x801FE640: slow enough for the next turn

    int HasPath()
    {
        int r = 1;
        if (path == 0) r = 0;
        return r;
    }
};
SIZE_CHECK(PathFollower, 0xA4);
OFFSET_CHECK(PathFollower, distance, 0x1C);
OFFSET_CHECK(PathFollower, speed, 0x2C);
OFFSET_CHECK(PathFollower, pos, 0x44);
OFFSET_CHECK(PathFollower, resetDelay, 0x64);
OFFSET_CHECK(PathFollower, state, 0x74);
OFFSET_CHECK(PathFollower, keepOrient, 0x80);
OFFSET_CHECK(PathFollower, faceForward, 0x9C);

// FloaterMove::axes
enum MoveAxis {
    MOVE_AXIS_X = 1,
    MOVE_AXIS_Y = 2,
    MOVE_AXIS_Z = 4
};

// Movement of a floater to a point (descriptive name).
struct FloaterMove {
    Vec3f from;
    Vec3f to;                       // 0x0C
    Vec3f startVel;                 // 0x18
    Vec3f endVel;                   // 0x24
    S32 axes;                       // 0x30, MoveAxis
    S32 smooth;                     // 0x34, uses the two velocities
    F32 time;                       // 0x38
    F32 oldTime;                    // 0x3C, at the start of the step
    F32 duration;                   // 0x40
};
SIZE_CHECK(FloaterMove, 0x44);

// Actor that moves without the ground (original name, printed with its size).
class CFloater : public CSimple, public PathFollower {
public:
    S32 followingPath;              // 0x4B0, Floater__SetFollowingPath
    S32 stationary;                 // 0x4B4, Floater__SetStationary
    S32 movingToPos;                // 0x4B8, Floater__MovingToPos
    S32 oldMovingToPos;             // 0x4BC, the old values are from the start of the step
    Vec3f oldPos;                   // 0x4C0
    Vec3f oldVel;                   // 0x4CC
    GP(FloaterMove) move;           // 0x4D8
    F32 moveSpeed;                  // 0x4DC, Floater__SetSpeed without a path
    Vec3f requestedVel;             // 0x4E0, Floater__RequestXVelocity and its siblings, 3.39e38 for none

    CFloater();                                                             // 0x801E200C
    CFloater(const TypeId& id);                                             // 0x801E2090
    virtual const char* GetTypeName();                                      // slot 4, 0x801E4304
    virtual ~CFloater();                                                    // slot 6, 0x801E210C
    virtual int Actor_v22();                                                // slot 22, 0x801E3F90
    virtual int Actor_v23(void* record, int save);                          // slot 23, 0x801E3FF8
    virtual void Protagonist_v25(F32 dt);                                   // slot 25, 0x801E3D9C
    virtual void Protagonist_v26(F32 dt);                                   // slot 26, 0x801E3E30
    virtual int Simple_v45();                                               // slot 45, 0x801E2198
    virtual int Simple_v51();                                               // slot 51, 0x801E3D34
    virtual int Simple_v54();                                               // slot 54, 0x8020C438: stationary
    virtual int Simple_v55();                                               // slot 55, 0x801E3F38
    virtual int Floater_v56(Vec3f* to, F32 seconds);                        // slot 56, 0x801E2348: moves to a point
    virtual void Floater_v57(Vec3f* from, F32 speed);                       // slot 57, 0x801E28D0: XZ velocity away from a point
    virtual void Floater_v58(Vec3f* from, F32 speed);                       // slot 58, 0x801E2A88: velocity away from a point
};
SIZE_CHECK(CFloater, 0x4EC);
OFFSET_CHECK(CFloater, followingPath, 0x4B0);
OFFSET_CHECK(CFloater, oldPos, 0x4C0);
OFFSET_CHECK(CFloater, move, 0x4D8);

// Flight under gravity to a point (name from MathUtil__AdvanceBallisticPath).
struct BallisticPath {
    S32 active;
    S32 paused;                     // 0x04, never set
    S32 hasTarget;                  // 0x08, ends at `to` after `duration`
    Vec3f from;                     // 0x0C
    Vec3f vel;                      // 0x18, at the start
    F32 gravity;                    // 0x24
    F32 time;                       // 0x28
    F32 duration;                   // 0x2C
    Vec3f to;                       // 0x30

    BallisticPath() { active = 0; }
};
SIZE_CHECK(BallisticPath, 0x3C);

// MoverNavigator::state
enum NavigateState {
    NAVIGATE_TURN = 0,              // starts to turn towards the waypoint
    NAVIGATE_TURNING = 1,           // turns on the spot
    NAVIGATE_START = 2,
    NAVIGATE_CURVE = 3,             // turns while it walks
    NAVIGATE_STRAIGHT = 4,
    NAVIGATE_ARRIVED = 5
};

// Way to a target around obstacles (name from the natives Mover__InitNavigate, Mover__Navigate).
struct MoverNavigator {
    GP(CSimple) owner;
    S32 state;                      // 0x04, NavigateState
    GP(CActor) target;              // 0x08, 0 for a point
    GP(Vec3f) targetPoint;          // 0x0C, point that is followed when it moves, or 0; used without a target
    Vec3f waypoint;                 // 0x10, the point that the owner walks to now
    Vec3f targetPos;                // 0x1C, fixed point, used without target and targetPoint
    Vec3f targetAdjust;             // 0x28, Mover__SetNavigateTargetAdjust
    F32 radius;                     // 0x34, near enough to the target
    F32 radiusSq;                   // 0x38
    GP(CActor) auxIgnore[2];        // 0x3C, Mover__SetNavigateAuxIgnore
    GP(CActor) ignore[3];           // 0x44, target and auxIgnore without gaps (Mover__CompactStateList)
    F32 speed;                      // 0x50
    F32 turnSpeed;                  // 0x54
    char unk_58[4];
    S32 moveAnim;                   // 0x5C
    S32 turnRightAnim;              // 0x60
    S32 turnLeftAnim;               // 0x64
    S32 blocked;                    // 0x68, directions in which something is in the way, bits of MoverNavigator__ProbeDirection
    S32 probed;                     // 0x6C, directions that were tested
    Vec3f probe;                    // 0x70, in front of the owner
    S32 moveWhileTurning;           // 0x7C, walks at once instead of turning on the spot
    S32 stopAtRadius;               // 0x80
    S32 snapToRadius;               // 0x84, put back onto the circle when it is nearer
    S32 unk_88;
    S32 avoidObstacles;             // 0x8C
    S32 detour;                     // 0x90, waypoint is beside an obstacle
    S32 detourPositive;             // 0x94, the last detour was at a positive angle
    S32 waypointMoved;              // 0x98, waypoint or the speed changed, turns again
    S32 leadTarget;                 // 0x9C, aims ahead of a target that moves
    S32 cliffCheck;                 // 0xA0, Mover__SetNavigateCliffCheck
};
SIZE_CHECK(MoverNavigator, 0xA4);
OFFSET_CHECK(MoverNavigator, targetAdjust, 0x28);
OFFSET_CHECK(MoverNavigator, auxIgnore, 0x3C);
OFFSET_CHECK(MoverNavigator, probe, 0x70);
OFFSET_CHECK(MoverNavigator, detour, 0x90);
OFFSET_CHECK(MoverNavigator, cliffCheck, 0xA0);

// Actor that walks, falls and pushes (original name, printed with its size).
class CMover : public CFloater {
public:
    F32 defaultGravity;             // 0x4EC, -9.8
    S32 frictionEnabled;            // 0x4F0, Mover__EnableFriction
    S32 ignoreGroundCol;            // 0x4F4, Mover__SetIgnoreGroundCol
    S32 keepAwayFromWall;           // 0x4F8, Mover__SetKeepAwayFromWall
    S32 allowDisplace;              // 0x4FC, Mover__SetAllowDisplace
    S32 onGround;                   // 0x500, Mover__CheckOnGround
    S32 noCliffFalls;               // 0x504, Mover__NoCliffFalls
    S32 planeFitAlwaysVertical;     // 0x508, Mover__PlaneFitAlwaysVertical
    S32 positionLocked;             // 0x50C, Mover__SetPositionLocked
    S32 playerDisplace;             // 0x510, Mover__SetPlayerDisplace: avatars can push it
    S32 noDisplace;                 // 0x514, never pushed out of others
    S32 wallTouches;                // 0x518, steep walls ahead that it touched in this step, then it sends itself event 0x2D
    S32 oldBallistic;               // 0x51C, ballistic.active before the last change
    S32 limitBallisticRange;        // 0x520, removed when it flies too far from the start
    F32 groundY;                    // 0x524, -100000 when there is none
    F32 stepUpHeight;               // 0x528, Mover__SetStepupHeight, level setting mover_step_up
    S32 groundSurface;              // 0x52C, index of the surface, -1 for none
    F32 friction;                   // 0x530, of the two surfaces
    F32 gravity;                    // 0x534, Mover__SetGravity
    BallisticPath ballistic;        // 0x538, Mover__BallisticToTarget
    GP(ControlSurface) riderBone;   // 0x574, where a rider sits
    GP(CActor) rider;               // 0x578, Mover__GetRider
    GP(CMover) mount;               // 0x57C, Mover__GetMount
    S32 pad;                        // 0x580, controller of the player who steers it
    GP(MoverNavigator) navigator;   // 0x584
    GP(CActor) ignoreSupport;       // 0x588, Mover__SetIgnoreSupport
    F32 percentSubmerged;           // 0x58C, Mover__GetPercentSubmerged
    F32 density;                    // 0x590, Mover__SetDensity
    GP(ObbShape) attachment;        // 0x594, moves with this box instead of falling
    Vec3f attachmentPos;            // 0x598, local to attachment
    Array<S32> avoidedSurfaces;     // 0x5A4, surfaces that Mover__CheckPitVector takes for a pit
    Vec3f seatOffset;               // 0x5BC, Mover__SetSeatOffset
    S32 pushedHint;                 // 0x5C8, pushHint of the last actor that pushed it

    CMover();                                                               // 0x801E4310
    CMover(const TypeId& id);                                               // 0x801E43F0
    virtual const char* GetTypeName();                                      // slot 4, 0x801F9C9C
    virtual ~CMover();                                                      // slot 6, 0x801E44C8
    virtual void Actor_v12();                                               // slot 12, 0x801E5D58
    virtual void Actor_v14();                                               // slot 14, 0x801E4F90
    virtual void Actor_v16();                                               // slot 16, 0x801E5EE8
    virtual int Actor_v22();                                                // slot 22, 0x801F98C4
    virtual int Actor_v23(void* record, int save);                          // slot 23, 0x801F9900
    virtual void Protagonist_v25(F32 dt);                                   // slot 25, 0x801E4FF0
    virtual void Protagonist_v26(F32 dt);                                   // slot 26, 0x801E580C
    virtual void Protagonist_v27(F32 dt);                                   // slot 27, 0x801E5BBC
    virtual int Protagonist_v29(CActor* other);                             // slot 29, 0x801E7FB4
    virtual int Protagonist_v31(CActor* other, Contact* contact, int arg);  // slot 31, 0x801E8038
    virtual void Protagonist_v33(CActor* other, Contact* contact);          // slot 33, 0x801E84A4
    virtual int Simple_v45();                                               // slot 45, 0x801E4564
    virtual void Simple_v46();                                              // slot 46, 0x801E4724
    virtual void Simple_v50();                                              // slot 50, 0x801E4E8C
    virtual int Simple_v55();                                               // slot 55, 0x801E8554
    virtual int Floater_v56(Vec3f* to, F32 seconds);                        // slot 56, 0x801E4F50
    virtual void Mover_v59(Vec3f* out);                                     // slot 59, 0x801E85EC: position of the seat
    virtual void Mover_v60(Mtx33* out);                                     // slot 60, 0x801E8700: rotation of the seat
    virtual Vec3f Mover_v61(F32 scale);                                     // slot 61, 0x801E890C: point the stick aims at
    virtual F32 Mover_v62();                                                // slot 62, 0x801E8A90: forward and back of the stick
    virtual int Mover_v63(Vec3f* dir, F32 dist);                            // slot 63, 0x801F6068: Mover__CheckPitVector
    virtual int Mover_v64(Vec3f* dir, F32 dist);                            // slot 64, 0x801F64D4: Mover__CheckObstacleVector
};
SIZE_CHECK(CMover, 0x5CC);
OFFSET_CHECK(CMover, onGround, 0x500);
OFFSET_CHECK(CMover, playerDisplace, 0x510);
OFFSET_CHECK(CMover, groundY, 0x524);
OFFSET_CHECK(CMover, gravity, 0x534);
OFFSET_CHECK(CMover, ballistic, 0x538);
OFFSET_CHECK(CMover, rider, 0x578);
OFFSET_CHECK(CMover, navigator, 0x584);
OFFSET_CHECK(CMover, density, 0x590);
OFFSET_CHECK(CMover, seatOffset, 0x5BC);

// Mover with weapons (original name, printed with its size).
class CFighter : public CMover {
public:
    WeaponInventory weapons;        // 0x5CC
    S32 weaponPart;                 // 0x77C, part of the body that holds the weapon, number of a bone name in Weapon__GetBone
    S32 weaponEnabled;              // 0x780, Fighter__EnableWeapon
    S32 disableOnHit;               // 0x784, a hit turns the weapon off
    F32 firePower;                  // 0x788
    S32 fireStraightUp;             // 0x78C
    S32 firePending;                // 0x790, shoots in the next update
    Vec3f fireTarget;               // 0x794
    S32 hasFireTarget;              // 0x7A0
    RingRef<CActor> hitActors;      // 0x7A4, hit since the weapon was enabled, not hit again
    U32 emitter;                    // 0x7AC, id of an Emitter
    Vec3f spherePos;                // 0x7B0, of the effect "Sphere" at sphereBone
    U8 sphereBone;                  // 0x7BC, bone "handleft"
    S32 maxPiranhas;                // 0x7C0, as many may chase it at a time
    S32 numPiranhas;                // 0x7C4, that chase it now

    CFighter();                                                             // 0x80092A8C
    CFighter(const TypeId& id);                                             // 0x80092B50
    virtual const char* GetTypeName();                                      // slot 4, 0x80093CF0
    virtual ~CFighter();                                                    // slot 6, 0x80092C0C
    virtual void Actor_v12();                                               // slot 12, 0x80093134
    virtual void Actor_v14();                                               // slot 14, 0x800933A8
    virtual int Actor_v22();                                                // slot 22, 0x80093B58
    virtual int Actor_v23(void* record, int save);                          // slot 23, 0x80093B94
    virtual int Simple_v45();                                               // slot 45, 0x80092DFC
    virtual int Fighter_v65();                                              // slot 65, 0x80093D14: is dead
    virtual void Fighter_v66();                                             // slot 66, 0x80093D1C: sends itself event 0x2000F
    virtual void Fighter_v67();                                             // slot 67, 0x80093D64
};
SIZE_CHECK(CFighter, 0x7C8);
OFFSET_CHECK(CFighter, weaponPart, 0x77C);
OFFSET_CHECK(CFighter, firePower, 0x788);
OFFSET_CHECK(CFighter, fireTarget, 0x794);
OFFSET_CHECK(CFighter, emitter, 0x7AC);
OFFSET_CHECK(CFighter, maxPiranhas, 0x7C0);

// Kinds of enemies, CEnemy::kind: the actor type minus ACTOR_TIKIMENGRUNT.
enum EnemyKind {
    ENEMY_NONE = -1,
    ENEMY_GRUNT = 0,
    ENEMY_WARRIOR = 1,
    ENEMY_SHAMAN = 2,
    ENEMY_STALKER = 3,
    ENEMY_ANGLER = 4,
    ENEMY_IMP = 5,
    ENEMY_PUFFER = 6,
    ENEMY_SPAWNER = 7,
    ENEMY_OCTOPUS = 8,
    ENEMY_SPIDER = 9,
    ENEMY_SPIDER_ANG = 10,
    ENEMY_HAPPY = 11
};

// The last hit that an enemy took (descriptive name).
struct EnemyHit {
    GP(CActor) by;
    S32 byAvatar;                   // 0x04, or by a piranha
    S32 byEnemy;                    // 0x08
    S32 breaksShield;               // 0x0C, ends the phasing or drops the shield; bit 8 of CAvatar::hitFlags
    S32 pushes;                     // 0x10, stronger push; bit 0x10 of CAvatar::hitFlags
    S32 strength;                   // 0x14
    S32 kind;                       // 0x18, type of the weapon
    Vec3f from;                     // 0x1C, position of the attacker
    Vec3f normal;                   // 0x28
    Vec3f point;                    // 0x34, where the weapon hit
};
SIZE_CHECK(EnemyHit, 0x40);
OFFSET_CHECK(EnemyHit, from, 0x1C);
OFFSET_CHECK(EnemyHit, point, 0x34);

// Enemy with an AI (type name as CFighter, the class name is from the natives with Enemy in their name). The settings
// have the names of the level settings, the state members are descriptive.
class CEnemy : public CFighter {
public:
    Array<GP(void)> hitBy;          // 0x7C8
    char unk_7E0[4];
    S32 flightStarted;              // 0x7E4
    F32 flightStart;                // 0x7E8, time when it began to fly (CEnemy__StartFlightClock)
    char happySpawner[0x34];        // 0x7EC, sHappySpawner
    GP(CActor) spawner;             // 0x820, the actor named happySpawner
    S32 kind;                       // 0x824, iEnemy_type
    S32 idleBehavior;               // 0x828, iIdleBehavior
    S32 alertType;                  // 0x82C, iAlertType
    F32 health;                     // 0x830, fHealth
    F32 alertDist;                  // 0x834, fAlertDist
    F32 alertDistSq;                // 0x838
    F32 nearDist;                   // 0x83C, fNearDist
    F32 nearDistSq;                 // 0x840
    F32 farDist;                    // 0x844, fFarDist
    F32 farDistSq;                  // 0x848
    F32 attackRange;                // 0x84C, fAttackRange
    F32 attackRangeSq;              // 0x850
    F32 scaleHappy;                 // 0x854, fScaleHappy
    S32 groupId;                    // 0x858, iGroupID
    S32 startInactive;              // 0x85C, bStartInactive
    S32 ranged;                     // 0x860, bRanged
    S32 spawned;                    // 0x864, made without level settings, Enemy__KillAllSpawned removes it
    S32 patrol;                     // 0x868, bPatrol
    S32 isStationary;               // 0x86C, bStationary
    S32 teleportPoints;             // 0x870, bTeleportPoints, for ENEMY_HAPPY bHappyAttacks
    S32 shield;                     // 0x874, bShield
    S32 phasing;                    // 0x878, bPhasing
    S32 randomScale;                // 0x87C, bRandomScale
    S32 wander;                     // 0x880, bWander
    F32 maxDistance;                // 0x884, fMaxDistance
    F32 settingSpeed;               // 0x888, fSpeed
    S32 phasingBehavior;            // 0x88C, iPhasingBehavior, -1 without phasing
    F32 respawnTime;                // 0x890, fRespawnTime
    S32 gunkHits;                   // 0x894, iGunkHits, or the number of helpers
    S32 phasingState;               // 0x898, 2 half transparent, 4 invisible
    GP(CEnemy) helpers[3];          // 0x89C
    char patrolPath[0x34];          // 0x8A8, sPatrolPath
    U32 effects[2];                 // 0x8DC, ids of Emitters
    S32 clubTrail;                  // 0x8E4, id of the attached emitter WWMaceHeadTrail
    S32 loopSounds[2];              // 0x8E8
    GP(CActor) eagle;               // 0x8F0, the spirit eagle that carries it off, or 0
    F32 swingPitch;                 // 0x8F4, swings while it hangs (CEnemy__UpdateSwing)
    F32 swingRoll;                  // 0x8F8
    F32 swingPitchRate;             // 0x8FC
    F32 swingRollRate;              // 0x900
    S32 holding;                    // 0x904, holds its target
    GP(CActor) target;              // 0x908
    Vec3f goal;                     // 0x90C
    F32 targetDistSq;               // 0x918
    F32 targetYaw;                  // 0x91C
    F32 targetTurn;                 // 0x920, targetYaw relative to its own yaw
    U32 targetAnim;                 // 0x924, animation that the target plays
    S32 state;                      // 0x928, CEnemy__SetState
    S32 prevState;                  // 0x92C
    S32 unk_930;                    // -1 after a change to state 0
    S32 statePhase;                 // 0x934, step inside the state
    S32 unk_938;                    // -1 after a change to phase 0
    S32 prevStatePhase;             // 0x93C
    S32 groupCount;                 // 0x940, how many of its group were in the same state
    S32 event;                      // 0x944
    F32 stateValue;                 // 0x948, of the state: time of the next loss of health or puff, force of the burst, a height
    GP(CEnemy) partner;             // 0x94C
    F32 stateTime;                  // 0x950, when the state began
    Vec3f effectPos;                // 0x954
    S32 busy;                       // 0x960
    F32 busySince;                  // 0x964
    F32 busyUntil;                  // 0x968
    S32 stateLocked;                // 0x96C, CEnemy__SetState does nothing
    S32 armed;                      // 0x970
    U32 stateFlags;                 // 0x974
    Vec3f aim;                      // 0x978, CEnemy__TurnToward
    F32 aimYaw;                     // 0x984
    F32 aimTurn;                    // 0x988, aimYaw relative to its own yaw
    F32 aimDistSq;                  // 0x98C
    GP(void) trails[5];             // 0x990, ids of attached emitters
    char unk_9A4[0x78];
    S32 effectsShown;               // 0xA1C
    S32 moveOn;                     // 0xA20, moves with wantedSpeed
    S32 turnOn;                     // 0xA24, turns to or by wantedYaw
    S32 turnAbsolute;               // 0xA28, wantedYaw is no difference to its own yaw
    F32 wantedSpeed;                // 0xA2C
    F32 wantedYaw;                  // 0xA30
    F32 turnTime;                   // 0xA34, seconds for the turn, 0 turns at once
    EnemyHit hit;                   // 0xA38
    GP(EnemyPiece) pieces;          // 0xA78, list of the parts that flew off its body
    GP(EnemyGroup) group;           // 0xA7C, the enemies with the same groupId
    S32 shieldModel;                // 0xA80, model attached to a bone, the shield of a grunt
    Vec3f home;                     // 0xA84
    Vec3f startPos;                 // 0xA90
    Vec3f halfSize;                 // 0xA9C, of the box while the enemy flies or stands
    F32 height;                     // 0xAA8
    GP(Vec3f) namedPoints[5];       // 0xAAC, level settings named_point_1 to named_point_5
    S32 namedPoint;                 // 0xAC0, index of the one it uses
    S32 keepMoving;                 // 0xAC4, charges or was thrown: its animation does not stop it
    S32 madeBySpawner;              // 0xAC8, CEnemy__SpawnHelper
    GP(void) eyeGlow[2];            // 0xACC, ids of the particles WoodyEyeGlow
    S32 hasEyeGlow;                 // 0xAD4, both particles exist
    S32 eyeGlowShown;               // 0xAD8
    F32 eyeGlowPhase;               // 0xADC, of the flicker

    CEnemy();                                                               // 0x800B2608
    virtual ~CEnemy();                                                      // slot 6, 0x800B273C
    virtual void Actor_v12();                                               // slot 12, 0x800B2EAC
    virtual void Actor_v14();                                               // slot 14, 0x800B2ECC
    virtual int Actor_v22();                                                // slot 22, 0x800D7280
    virtual int Actor_v23(void* record, int save);                          // slot 23, 0x800D72BC
    virtual void Protagonist_v25(F32 dt);                                   // slot 25, 0x800B3048
    virtual void Protagonist_v26(F32 dt);                                   // slot 26, 0x800B3068
    virtual void Protagonist_v27(F32 dt);                                   // slot 27, 0x800B3088
    virtual int Protagonist_v31(CActor* other, Contact* contact, int arg);  // slot 31, 0x800B3178
    virtual void Protagonist_v33(CActor* other, Contact* contact);          // slot 33, 0x800B32F8
    virtual int Protagonist_v35(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b, char* xf, S32* result,
        int surface);                                                       // slot 35, 0x800B4BC4
    virtual int Simple_v45();                                               // slot 45, 0x800B295C
    virtual void Simple_v50();                                              // slot 50, 0x800B3124
    virtual int Fighter_v65();                                              // slot 65, 0x800B73F8
    virtual void Fighter_v66();                                             // slot 66, 0x800B7238
    virtual void Fighter_v67();                                             // slot 67, 0x800B717C
    virtual void HandleEvent(int id, void* data, CActor* sender);           // 0x800B3318
};
SIZE_CHECK(CEnemy, 0xAE0);
OFFSET_CHECK(CEnemy, happySpawner, 0x7EC);
OFFSET_CHECK(CEnemy, health, 0x830);
OFFSET_CHECK(CEnemy, attackRange, 0x84C);
OFFSET_CHECK(CEnemy, patrol, 0x868);
OFFSET_CHECK(CEnemy, gunkHits, 0x894);
OFFSET_CHECK(CEnemy, patrolPath, 0x8A8);
OFFSET_CHECK(CEnemy, effects, 0x8DC);
OFFSET_CHECK(CEnemy, target, 0x908);
OFFSET_CHECK(CEnemy, state, 0x928);
OFFSET_CHECK(CEnemy, stateTime, 0x950);
OFFSET_CHECK(CEnemy, aim, 0x978);
OFFSET_CHECK(CEnemy, moveOn, 0xA20);
OFFSET_CHECK(CEnemy, hit, 0xA38);
OFFSET_CHECK(CEnemy, home, 0xA84);
OFFSET_CHECK(CEnemy, namedPoints, 0xAAC);
OFFSET_CHECK(CEnemy, eyeGlow, 0xACC);

#endif
