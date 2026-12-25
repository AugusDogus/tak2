#ifndef GAME_FLOATER_H
#define GAME_FLOATER_H
// Actors that move: CFloater along paths and to points, CMover on the ground. CFighter is in fighter.h, CEnemy in enemy_class.h.
#include "port/types.h"
#include "math/vec.h"
#include "math/quat.h"
#include "game/check.h"
#include "game/array.h"
#include "game/path.h"
#include "game/ring.h"
#include "game/simple.h"
#include "game/weapons.h"

class CEnemy;
class CMover;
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

    int IsWaiting() const { return startDelay > 0.0f; }     // called by nothing, a guess from its constant

    PathFollower();                                                         // 0x801FCE74
    virtual ~PathFollower();                                                // slot 0, 0x801FCF3C
    virtual void ReadSettings(int orFirstPath);                         // slot 1, 0x801FCFD4: reads the level settings
    virtual void StartOnPath(const char* name, F32 initSpeed, F32 targetSpeed, F32 accel, F32 maxG, F32 resetDelay,
        int dropOnGround, int trueGroundTest, int keepOrient, int reverseAtEnd, int faceMovementDirection, int orientYAngleOnly,
        int boundedWithMate, int calcIn3D, int orFirstPath);                // slot 2, 0x801FD230: starts on a named path
    virtual int FollowPath(F32 dt);                                   // slot 3, 0x801FE124: one step
    virtual int FollowBackAndForth(F32 dt);                                   // slot 4, 0x801FE1C4: one step with the states
    virtual Vec3f MoveAlongDirection(Vec3f* dir, F32 dt);                     // slot 5, 0x801FE558: moves pos along dir
    virtual Vec3f DropOnGround();                                       // slot 6, 0x801FD67C: position from distance
    virtual void UpdateOrientation();                                        // slot 7, 0x801FDC60: orientation from dir
    virtual void AdvanceDistance(F32 distance);                            // slot 8, 0x801FDF2C: advances
    virtual void AdvanceTime(F32 dt);                                  // slot 9, 0x801FE0E8: advances by speed
    virtual void UpdateSpeed(F32 dt);                                  // slot 10, 0x801FD5C8: new speed
    virtual int SetPath(Path* path);                               // slot 11, 0x801FD558: sets the path, 0 for none
    virtual void SetDistance(F32 distance);                            // slot 12, 0x801FD574: sets the distance
    virtual void SetDistanceFromT(F32 t);                                   // slot 13, 0x801FD57C: t from 0 to 1
    virtual void SetNearestDistance(Vec3f* point) { distance = path->GetNearestDistance(*point); }                           // slot 14, 0x8020C37C: nearest distance to point
    virtual void SetTargetSpeed(F32 speed) { targetSpeed = speed; }                              // slot 15, 0x8020C3E8: sets targetSpeed
    virtual void SetSpeed(F32 speed) { this->speed = speed; }                              // slot 16, 0x8020C3F0: sets speed
    virtual F32 ComputeSpeed(F32 dt);                                   // slot 17, 0x801FF480: speed after dt
    virtual F32 ComputeBrakingSpeed(F32 dt);                                   // slot 18, 0x801FF53C: speed after dt when braking
    virtual void Accelerate(F32 dt);                                  // slot 19, 0x801FF5D0: speeds up
    virtual void Brake(F32 dt);                                  // slot 20, 0x801FF61C: brakes
    virtual void AccelerateBackwards(F32 dt);                                  // slot 21, 0x801FF66C: speeds up backwards
    virtual void DebugDrawPath() { ((BezierPath*)path)->DebugDrawCurve(0.25f); }                                       // slot 22, 0x8020C3F8
    virtual int IsSlowEnoughForTurn(F32 dt);                                   // slot 23, 0x801FE640: slow enough for the next turn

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
    virtual int GetSaveSize();                                                // slot 22, 0x801E3F90
    virtual int SaveRestore(void* record, int save);                          // slot 23, 0x801E3FF8
    virtual void BeginStep();                                   // slot 25, 0x801E3D9C
    virtual void Move(F32 dt);                                   // slot 26, 0x801E3E30
    virtual int Setup();                                               // slot 45, 0x801E2198
    virtual int IsRotationDriven();                                               // slot 51, 0x801E3D34
    virtual int IsStationary() { return stationary; }                                              // slot 54, 0x8020C438: stationary
    virtual int GetCollisionUse();                                               // slot 55, 0x801E3F38
    virtual int MoveToPos(Vec3f* to, F32 seconds);                        // slot 56, 0x801E2348: moves to a point
    virtual void MoveAwayFromXZ(Vec3f* from, F32 speed);                       // slot 57, 0x801E28D0: XZ velocity away from a point
    virtual void MoveAwayFrom(Vec3f* from, F32 speed);                       // slot 58, 0x801E2A88: velocity away from a point

    F32 MovesPerSecond() const { return 1.0f / move->duration; }    // called by nothing, a guess from its constant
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
    GP(CActor) ignore[3];           // 0x44, target and auxIgnore without gaps (MoverNavigator__CollectIgnored)
    F32 speed;                      // 0x50
    F32 turnSpeed;                  // 0x54
    char unk_58[4];
    S32 moveAnim;                   // 0x5C
    S32 turnLeftAnim;               // 0x60, for a growing yaw
    S32 turnRightAnim;              // 0x64
    S32 blocked;                    // 0x68, directions in which something is in the way, bits of MoverNavigator__ProbeDirection
    S32 probed;                     // 0x6C, directions that were tested
    Vec3f probe;                    // 0x70, in front of the owner
    S32 moveWhileTurning;           // 0x7C, walks at once instead of turning on the spot
    S32 stopAtRadius;               // 0x80
    S32 snapToRadius;               // 0x84, put back onto the circle when it is nearer
    S32 unk_88;                     // no code uses it
    S32 avoidObstacles;             // 0x8C
    S32 detour;                     // 0x90, waypoint is beside an obstacle
    S32 detourPositive;             // 0x94, the last detour was at a positive angle
    S32 waypointMoved;              // 0x98, waypoint or the speed changed, turns again
    S32 leadTarget;                 // 0x9C, aims ahead of a target that moves
    S32 cliffCheck;                 // 0xA0, Mover__SetNavigateCliffCheck

    MoverNavigator(CMover* owner);                                          // 0x801F9DC8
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
    S32 oldBallistic;               // 0x51C, ballistic.active when the collision mask was last updated for it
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

    int GetIgnoreGroundCol() { return ignoreGroundCol; }                    // 0x8020C440
    // Called by nothing, guesses from their constants
    F32 PercentDry() const { return 1.0f - percentSubmerged; }
    F32 Volume() const { return 1.0f / density; }

    CMover();                                                               // 0x801E4310
    CMover(const TypeId& id);                                               // 0x801E43F0
    virtual const char* GetTypeName();                                      // slot 4, 0x801F9C9C
    virtual ~CMover();                                                      // slot 6, 0x801E44C8
    virtual void UpdateModel();                                               // slot 12, 0x801E5D58
    virtual void PreUpdate();                                               // slot 14, 0x801E4F90
    virtual void PostUpdate();                                               // slot 16, 0x801E5EE8
    virtual int GetSaveSize();                                                // slot 22, 0x801F98C4
    virtual int SaveRestore(void* record, int save);                          // slot 23, 0x801F9900
    virtual void BeginStep();                                   // slot 25, 0x801E4FF0
    virtual void Move(F32 dt);                                   // slot 26, 0x801E580C
    virtual void EndStep(F32 dt);                                   // slot 27, 0x801E5BBC
    virtual int GetPushHint(CActor* other);                             // slot 29, 0x801E7FB4
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 31, 0x801E8038
    virtual void OnTouched(CActor* other, Contact* contact);          // slot 33, 0x801E84A4
    virtual int Setup();                                               // slot 45, 0x801E4564
    virtual void PostSetup();                                              // slot 46, 0x801E4724
    virtual void UpdateEnvActive();                                              // slot 50, 0x801E4E8C
    virtual int GetCollisionUse();                                               // slot 55, 0x801E8554
    virtual int MoveToPos(Vec3f* to, F32 seconds);                        // slot 56, 0x801E4F50
    virtual void GetSeatPosition(Vec3f* out);                                     // slot 59, 0x801E85EC: position of the seat
    virtual void GetSeatRotation(Mtx33* out);                                     // slot 60, 0x801E8700: rotation of the seat
    virtual Vec3f GetStickTarget(F32 scale);                                     // slot 61, 0x801E890C: point the stick aims at
    virtual F32 GetStickY();                                                // slot 62, 0x801E8A90: forward and back of the stick
    virtual int CheckPitVector(Vec3f* dir, F32 dist);                            // slot 63, 0x801F6068: Mover__CheckPitVector
    virtual int CheckObstacleVector(Vec3f* dir, F32 dist);                            // slot 64, 0x801F64D4: Mover__CheckObstacleVector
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

#endif
