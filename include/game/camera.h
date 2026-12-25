#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include "port/types.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "math/color.h"
#include "math/geom.h"
#include "game/array.h"
#include "game/check.h"
#include "game/collision.h"
#include "game/events.h"
#include "game/text.h"

class CActor;
class CAvatar;
struct ts_Actor;
struct Instance;
class Path;
class CCameraMgr;
class FlexibleCamera;
struct DatabaseTable;
struct ProcModel;
struct SceneNode;
struct VertexBufferRef;

extern "C" int FindCameraSurface(CSurfaceTable* types, const char* name, int none) asm("CSurfaceTable__FindType");

// Type ids of the cameras. The names are the strings of the table at 0x8035F108.
enum CameraType {
    kUnknownCam = 0,
    kBanjoCam = 1,
    k1stPersonCam = 2,
    kTetherCam = 3,
    kGeneralCam = 4,
    kAttachedCam = 5,
    kSpectatorCam = 6,
    kRaceCam = 7,
    kCinematicCam = 8,
    kLinkCam = 9,
    kFollowCam = 10,
    kPathCam = 11,
    kSidePathCam = 12,
    kUserCam = 13,
    kBoardCam = 14,
    kFlexibleCam = 15,
    kStickCam = 16,
    kFreeCam = 17,
    kOrbitCam = 18,
    kCollisionCam = 19,
    kFixedCam = 20
};

// An angle, offset, speed or height that is not set. The setters keep the old value.
#define kCameraUnset -1000.0f

// Argument `pass` of the functions of FollowCamera and FCB_CollisionSphere that collect contacts.
enum ContactPass {
    kPassNearest = 0,                     // the contact point nearest to the camera
    kPassSecond = 1                       // one on the other side of the camera
};

// Base of every camera, a node in the ring of a CameraStack. Descriptive name.
class Camera {
public:
    GP(Camera) next;
    GP(Camera) prev;
    S32 id;                               // CameraType
    // vtable pointer at 0xC

    Camera() { next = 0; prev = 0; id = 0; }
    virtual ~Camera();                    // slot 0, 0x80005654
    virtual void ComputeMatrix(Mtx44* out);  // slot 1, 0x80005688: writes the view matrix (original name)
    virtual void Camera_v02();            // slot 2, 0x80005610: called when the camera becomes the current one
    virtual void Camera_v03();            // slot 3, 0x80005614: called when the camera is added, loads its settings
    virtual int Camera_v04();             // slot 4, 0x80005618: the type id

    void SetId(int n) { id = n; }
    // Links n in after this node.
    void Insert(Camera* n)
    {
        Camera* nx = next;
        next = n;
        n->prev = this;
        n->next = nx;
        if (nx) {
            nx->prev = n;
        } else {
            n->next = this;
            prev = n;
        }
    }
};
SIZE_CHECK(Camera, 0x10);

// The cameras of one player and the current one; forwards to it. Descriptive name.
class CameraStack : public Camera {
public:
    GP(Camera) cur;                       // 0x10

    CameraStack() { cur = 0; }
    virtual ~CameraStack();               // 0x80218DFC
    virtual void ComputeMatrix(Mtx44* out);  // 0x80218E30
    virtual int Camera_v04();             // 0x80218E70

    int SetCurrent(int type) asm("CameraStack__SetCurrent");  // 1 when there is a camera of that type
    // Type of the current camera, 0 without one.
    int CurrentId()
    {
        int r;
        if (!cur) r = 0;
        else r = cur->Camera_v04();
        return r;
    }
    void Add(Camera* n)
    {
        if (cur) {
            cur->Insert(n);
        } else {
            cur = n;
            n->Camera_v02();
        }
        n->Camera_v03();
    }
};
SIZE_CHECK(CameraStack, 0x14);

// The view of one player: matrix, position, camera stack, blend between cameras and shake. Descriptive name.
class CCameraMgr {
public:
    Mtx44 view;                           // world to camera
    Vec3f pos;                            // 0x40
    Mtx33 rot;                            // 0x4C, camera to world; row 2 points backwards
    CameraStack stack;                    // 0x70
    S32 blending;                         // 0x84, Camera__EnableTransitions
    F32 blendTime;                        // 0x88, Camera__SetTransitionTime
    F32 blendLeft;                        // 0x8C
    S32 blendOnce;                        // 0x90, clears blending when the blend ends
    Vec3f fromPos;                        // 0x94
    Mtx33 fromRot;                        // 0xA0
    F32 shakeAmplitude;                   // 0xC4
    F32 shakeSpeed;                       // 0xC8
    F32 shakeTime;                        // 0xCC
    F32 shakePhase;                       // 0xD0
    S32 shakeEnabled;                     // 0xD4
    S32 unk_0D8;
    S32 unk_0DC;

    CCameraMgr();                         // 0x80214700

    CameraStack& GetStack() { return stack; }
    // Starts a blend from the current view.
    void BlendFromHere()
    {
        blendLeft = blendTime;
        fromPos = pos;
        fromRot.Assign(rot);
    }
    // Switches the camera and starts a blend, whether transitions are enabled or not. SetMode tests it.
    void CutTo(int type) { if (stack.SetCurrent(type)) BlendFromHere(); }
    // Switches the camera; blends when transitions are enabled.
    void SetMode(int type)
    {
        if (stack.SetCurrent(type)) {
            blendLeft = 0.0f;
            if (blending) BlendFromHere();
        }
    }
};
SIZE_CHECK(CCameraMgr, 0xE0);
OFFSET_CHECK(CCameraMgr, stack, 0x70);
OFFSET_CHECK(CCameraMgr, blending, 0x84);
OFFSET_CHECK(CCameraMgr, fromRot, 0xA0);
OFFSET_CHECK(CCameraMgr, shakeEnabled, 0xD4);

// Looks at a point above the player from beside another actor. Name from the type string "StickCam".
class StickCamera : public Camera {
public:
    GP(CAvatar) player;                   // 0x10
    GP(CActor) target;                    // 0x14
    Vec3f look;                           // 0x18
    Vec3f eye;                            // 0x24
    F32 angle;                            // 0x30, degrees, or kCameraUnset
    F32 heading;                          // 0x34, radians
    F32 distance;                         // 0x38
    F32 xModelOffset;                     // 0x3C, Camera__StickCamSetXModelOffsetPlayer
    F32 focusAboveActor;                  // 0x40, Camera__StickCamSetFocusAboveActor
    S32 eyeLocked;                        // 0x44
    Vec3f up;                             // 0x48
    S32 savedCamera;                      // 0x54, CameraType to return to

    StickCamera();                        // 0x8000512C
    virtual ~StickCamera();               // 0x80005620
    virtual void ComputeMatrix(Mtx44* out);  // 0x80005490
};
SIZE_CHECK(StickCamera, 0x58);
OFFSET_CHECK(StickCamera, up, 0x48);

// One breadcrumb of the target's way; FollowCamera keeps 40 of them. Descriptive name.
struct FollowCrumb {
    S32 used;
    Vec3f pos;
    S32 serial;                           // 0x10
};
SIZE_CHECK(FollowCrumb, 0x14);

// Bits of ts_Actor::scriptFlags of a player.
enum PlayerCameraFlags {
    kScriptCamTarget = 0x200,             // the follow camera looks at CAvatar::camTarget
    kScriptCameraSwing = 0x20000          // a UserCamera swings around the player
};

enum { kNumCrumbs = 40 };

// FollowCamera::flags
enum FollowCameraFlags {
    kFollowEasing = 0x1,                  // FollowCamera__EaseDistance changes the distance
    kFollowPlaceHidden = 0x2,             // no free line to the place that FollowCamera__FindFreeView tries
    kFollowPathHidden = 0x20,             // no free line from the focus to the place at the end of a detour
    kFollowPushed = 0x40,                 // moved out of an obstacle
    kFollowTurned = 0x200,                // turned by the stick
    kFollowTurnLeft = 0x2000,             // turn without the stick
    kFollowTurnRight = 0x4000,
    kFollowHoldHeading = 0x8000,          // do not swing around the target
    kFollowGoalHidden = 0x20000,          // no free line from the target to the wanted place
    kFollowEyeHidden = 0x40000,           // nor to the place after the move of this step; simple actors do not push the camera then
    kFollowDetour = 0x80000,              // goes to a breadcrumb
    kFollowDetourDone = 0x100000,         // stays there until the target moves on
    kFollowGrounded = 0x200000,
    kFollowClose = 0x400000,              // near the target, uses a fixed height
    kFollowUseTargetHeading = 0x800000,
    kFollowRecenter = 0x1000000,          // swings behind the target fast; FollowCamera__SlowDown does nothing
    kFollowRecenterLatched = 0x4000000    // sets kFollowRecenter again until it is there or the target moves
};

// FollowCamera::moveState
enum FollowCameraMoveState { kTargetStands = 4, kTargetMoves = 8 };

// FollowCamera::mode
enum FollowCameraMode { kFollowChase = 1, kFollowFreeLook = 2, kFollowKeepFreeEye = 4 };

// Argument `mode` of FollowCamera__SetDistance, SetHeight and SetFocalHeight.
enum FollowSetMode {
    kFollowSet = 0,                       // a locked value stays, the new one is kept for the unlocking
    kFollowSetAndLock = 1,
    kFollowUnlock = 2                     // sets the value that was kept, if there is one
};

// The normal camera behind the player. Name from the type string "FollowCam".
class FollowCamera : public Camera {
public:
    GP(CAvatar) target;                   // 0x10
    U32 flags;                            // 0x14, FollowCameraFlags
    Vec3f unk_018;
    Vec3f angles;                         // 0x24, degrees; y is the heading
    Vec3f eye;                            // 0x30
    Vec3f focus;                          // 0x3C
    Vec3f lastFocus;                      // 0x48
    Vec3f anchor;                         // 0x54, focus at the start of a detour
    F32 anchorYaw;                        // 0x60
    Vec3f offset;                         // 0x64, from the stick
    Vec3f targetCentre;                   // 0x70
    Vec3f targetGrip;                     // 0x7C
    Vec3f crumbPos;                       // 0x88
    Vec3f crumbRaw;                       // 0x94
    Vec3f ridePos;                        // 0xA0
    S32 crumb;                            // 0xAC, index of the breadcrumb used
    F32 crumbYaw;                         // 0xB0
    S32 moveState;                        // 0xB4, FollowCameraMoveState
    S32 noCollide;                        // 0xB8, surface type "CamNoCollide"
    F32 blockedTime;                      // 0xBC
    S32 unk_0C0;
    F32 unk_0C4;
    F32 unk_0C8;
    F32 measuredDistance;                 // 0xCC, negative like all distances here
    F32 lastDistance;                     // 0xD0
    S32 unk_0D4;
    F32 heading;                          // 0xD8, degrees
    F32 pitch;                            // 0xDC, radians, from the stick
    F32 turn;                             // 0xE0, degrees, from the stick
    F32 lift;                             // 0xE4, height added to the focus while the pitch is negative
    F32 targetSpeed;                      // 0xE8
    F32 acceleration;                     // 0xEC
    F32 speed;                            // 0xF0
    F32 maxSpeed;                         // 0xF4
    F32 nearDistance;                     // 0xF8, distance + 0.7
    F32 distance;                         // 0xFC
    F32 farDistance;                      // 0x100, distance - 0.3
    F32 height;                           // 0x104
    F32 savedHeight;                      // 0x108
    S32 heightSaved;                      // 0x10C
    S32 heightLocked;                     // 0x110
    F32 savedFocalHeight;                 // 0x114
    S32 focalHeightSaved;                 // 0x118
    S32 focalHeightLocked;                // 0x11C
    F32 savedDistance;                    // 0x120
    S32 distanceSaved;                    // 0x124
    S32 distanceLocked;                   // 0x128
    F32 distanceRate;                     // 0x12C
    F32 easedDistance;                    // 0x130
    F32 unk_134;
    S32 distanceEasing;                   // 0x138
    S32 grounded;                         // 0x13C, or state 10 of the target
    S32 holding;                          // 0x140
    F32 Distance;                         // 0x144, setting (original name)
    F32 FollowHeight;                     // 0x148, setting (original name)
    F32 FocalHeight;                      // 0x14C, setting (original name)
    F32 radius;                           // 0x150, of the collision query
    F32 loadedDistance;                   // 0x154, the settings as they were in the file
    F32 loadedFollowHeight;               // 0x158
    F32 loadedFocalHeight;                // 0x15C
    F32 defaultDistance;                  // 0x160
    F32 defaultHeight;                    // 0x164
    F32 defaultFocalHeight;               // 0x168
    S32 mode;                             // 0x16C, FollowCameraMode; 2: moved with the pad, 4: stays at freeEye
    Vec3f freeAngles;                     // 0x170, radians
    Vec3f freeEye;                        // 0x17C
    F32 freeDistance;                     // 0x188
    S32 unk_18C;
    S32 unk_190;
    S32 pitchStep;                        // 0x194
    S32 crumbCursor;                      // 0x198, next breadcrumb to write, -1: none yet
    S32 crumbSerial;                      // 0x19C
    Aabb boxBounds;                       // 0x1A0
    Vec3f boxHalf;                        // 0x1B8
    Vec3f boxCentre;                      // 0x1C4
    Mtx33 boxRot;                         // 0x1D0
    ObbShape box;                         // 0x1F4, placed by boxRot and boxCentre
    S32 unk_21C;
    Vec3f queryPos;                       // 0x220, centre of the sphere query
    Vec3f queryDelta;                     // 0x22C, queryPos - nearest
    Vec3f nearest;                        // 0x238
    Vec3f second;                         // 0x244, second contact, from the nearest
    F32 secondDist;                       // 0x250, squared
    F32 nearestDist;                      // 0x254, squared
    S32 contactState;                     // 0x258
    F32 reach;                            // 0x25C, of distance and height together, at least 3.5

    FollowCamera();                       // 0x800F48C8
    virtual ~FollowCamera();              // 0x80182440
    virtual void ComputeMatrix(Mtx44* out);  // 0x800F4D2C
    virtual void Camera_v03();            // 0x800FC714
};
SIZE_CHECK(FollowCamera, 0x260);
OFFSET_CHECK(FollowCamera, crumb, 0xAC);
OFFSET_CHECK(FollowCamera, speed, 0xF0);
OFFSET_CHECK(FollowCamera, Distance, 0x144);
OFFSET_CHECK(FollowCamera, loadedDistance, 0x154);
OFFSET_CHECK(FollowCamera, freeAngles, 0x170);
OFFSET_CHECK(FollowCamera, box, 0x1F4);
OFFSET_CHECK(FollowCamera, reach, 0x25C);

// Flies along a path. Original name.
class PathCamera : public Camera {
public:
    F32 height;                           // 0x10, above the path
    F32 speed;                            // 0x14
    F32 distance;                         // 0x18, along the path
    F32 chaseSpeed;                       // 0x1C
    GP(Instance) look;                    // 0x20, looked at while the camera moves
    GP(Instance) target;                  // 0x24, looked at after the end of the path
    S32 unk_028;
    S32 active;                           // 0x2C, Camera__PathActive
    Vec3f focus;                          // 0x30
    S32 caught;                           // 0x3C
    GP(Path) path;                        // 0x40

    PathCamera();                         // 0x800FF7B8
    virtual ~PathCamera();                // 0x80182474
    virtual void ComputeMatrix(Mtx44* out);  // 0x800FF8C4
};
SIZE_CHECK(PathCamera, 0x44);

// Moves on a path to the point nearest its target. Original name.
class SidePathCamera : public Camera {
public:
    F32 height;                           // 0x10, above the path
    F32 distance;                         // 0x14, along the path
    GP(Instance) target;                  // 0x18
    S32 unk_01C;
    S32 unk_020;
    Vec3f look;                           // 0x24
    S32 unk_030;
    GP(Path) path;                        // 0x34

    SidePathCamera();                     // 0x800FFE44
    virtual ~SidePathCamera();            // 0x801824A8
    virtual void ComputeMatrix(Mtx44* out);  // 0x800FFE8C
};
SIZE_CHECK(SidePathCamera, 0x38);

// Fixed in the frame of an actor. Name from the type string "AttachedCam".
class AttachedCamera : public Camera {
public:
    GP(CActor) target;                    // 0x10
    Vec3f offset;                         // 0x14
    Mtx33 rot;                            // 0x20

    AttachedCamera(CActor* actor = 0);    // 0x801000AC
    virtual ~AttachedCamera();            // 0x80100110
    virtual void ComputeMatrix(Mtx44* out);  // 0x801001D0
};
SIZE_CHECK(AttachedCamera, 0x44);

// Stands still and looks at an actor. Name from the type string "SpectatorCam".
class SpectatorCamera : public Camera {
public:
    Vec3f eye;                            // 0x10
    GP(CActor) target;                    // 0x1C

    SpectatorCamera();                    // 0x80101FA8
    virtual ~SpectatorCamera();           // 0x8018240C
    virtual void ComputeMatrix(Mtx44* out);  // 0x80101FF0
};
SIZE_CHECK(SpectatorCamera, 0x20);

// What a UserCamera does (UserCamera::mode). Descriptive names.
enum UserCameraMode {
    kUserCamPlayer = 0,                   // half a metre above the player
    kUserCamChaseFar = 1,
    kUserCamMove = 2,                     // moves to wantedEye and wantedLook in the blend time (Camera__CutTarget)
    kUserCamChase = 3,
    kUserCamSmooth = 4,                   // eased moves (Camera__SmoothTo)
    kUserCamBehind = 5,                   // behind an actor
    kUserCamSwing = 6,                    // swings around the player
    kUserCamFront = 7,                    // looks from the player to an actor (Camera__UserCamFront*)
    kUserCamReverse = 8                   // looks from behind the player at it
};

// Camera of scripts, with several modes. Name from the type string "UserCam".
class UserCamera : public Camera {
public:
    GP(CAvatar) player;                   // 0x10
    GP(CActor) frontActor;                // 0x14, Camera__UserCamFrontCamSetCActor
    S32 mode;                             // 0x18, UserCameraMode
    S32 savedCamera;                      // 0x1C, CameraType to return to
    Vec3f look;                           // 0x20
    Vec3f eye;                            // 0x2C
    F32 angle;                            // 0x38, or kCameraUnset
    Vec3f wantedLook;                     // 0x3C
    Vec3f wantedEye;                      // 0x48
    S32 unk_054;
    F32 unk_058;
    F32 distance;                         // 0x5C
    F32 heading;                          // 0x60, degrees
    F32 frontOffset;                      // 0x64
    char unk_068[0x30];
    Vec3f eyeVel;                         // 0x98
    Vec3f lookVel;                        // 0xA4
    S32 arrived;                          // 0xB0
    S32 swingFlags;                       // 0xB4, 1: swinging, 0x100: slowed down
    F32 swingTime;                        // 0xB8
    F32 swingLeft;                        // 0xBC, radians
    F32 swingTotal;                       // 0xC0
    F32 swingStep;                        // 0xC4, per frame
    Vec3f swingStart;                     // 0xC8, eye before the swing
    GP(CActor) behindActor;               // 0xD4
    GP(CActor) targetActor;               // 0xD8, Camera__UserCamSetTargetActor; nothing reads it
    S32 unk_0DC;
    Vec3f up;                             // 0xE0
    Vec3f eyeFrom;                        // 0xEC
    Vec3f eyeTo;                          // 0xF8
    F32 eyeDuration;                      // 0x104
    F32 eyeStart;                         // 0x108
    Vec3f lookFrom;                       // 0x10C
    Vec3f lookTo;                         // 0x118
    F32 lookDuration;                     // 0x124
    F32 lookStart;                        // 0x128

    UserCamera();                         // 0x80102180
    virtual ~UserCamera();                // 0x801824DC
    virtual void ComputeMatrix(Mtx44* out);  // 0x801021D8
};
SIZE_CHECK(UserCamera, 0x12C);
OFFSET_CHECK(UserCamera, distance, 0x5C);
OFFSET_CHECK(UserCamera, eyeVel, 0x98);
OFFSET_CHECK(UserCamera, swingStart, 0xC8);
OFFSET_CHECK(UserCamera, eyeFrom, 0xEC);

// BoardCamera::state
enum BoardCameraState {
    kBoardCamFollow = 0,
    kBoardCamSnap = 2                     // take over the heading of the target at the next update
};

// Chase camera of the board rides. Name from the type string "BoardCam".
class BoardCamera : public Camera {
public:
    GP(CAvatar) target;                   // 0x10
    Vec3f unk_014;
    Vec3f unk_020;
    Vec3f eye;                            // 0x2C
    S32 state;                            // 0x38, BoardCameraState
    F32 unk_03C;
    F32 unk_040;
    F32 unk_044;
    F32 unk_048;
    F32 unk_04C;
    F32 unk_050;
    F32 heading;                          // 0x54, radians
    F32 turnSpeed;                        // 0x58
    S32 airborne;                         // 0x5C, turns at half the speed
    S32 rising;                           // 0x60
    F32 lift;                             // 0x64
    F32 startVelY;                        // 0x68, velocity of the target when rising started

    BoardCamera();                        // 0x80104CDC
    virtual ~BoardCamera();               // 0x80182510
    virtual void ComputeMatrix(Mtx44* out);  // 0x80104DC0

    void SetAirborne(int v) { if (v) v = 1; airborne = v; }
};
SIZE_CHECK(BoardCamera, 0x6C);
OFFSET_CHECK(BoardCamera, heading, 0x54);

// Which value of the flexible camera a behaviour contributes to, in the order of evaluation. Descriptive names.
enum FCBStage {
    kFCBAnchor = 0,
    kFCBLook = 1,
    kFCBEye = 2,
    kFCBUp = 3,
    kFCBEyeCollide = 4,
    kFCBLookSmooth = 5,
    kFCBEyeSmooth = 6,
    kFCBUpSmooth = 7,
    kFCBEyeFinal8 = 8,
    kFCBEyeFinal9 = 9,
    kFCBEyeFinal10 = 10,
    kFCBAll = 12                          // for FlexibleCamera__RemoveAllBehaviors
};

// A behaviour of the flexible camera. FCB_ is the original prefix, the name of the base is descriptive.
class FCB_Behavior {
public:
    F32 time;                             // seconds to fade out after the fade in, 0: stays
    // vtable pointer at 0x4

    FCB_Behavior() { time = 0.0f; }
    FCB_Behavior(float t) { time = t; }
    virtual Vec3f FCB_Behavior_v00(FlexibleCamera* camera, float dt) = 0;  // slot 0: the value
    virtual void FCB_Behavior_v01();      // slot 1, 0x80182544: called when added and when the camera starts
};
SIZE_CHECK(FCB_Behavior, 8);

// Up vector: normal of the ground below an avatar.
class FCB_Behavior_36B148 : public FCB_Behavior {
public:
    GP(CAvatar) avatar;                   // 0x8

    FCB_Behavior_36B148(CAvatar* a) { avatar = a; }
    virtual Vec3f FCB_Behavior_v00(FlexibleCamera* camera, float dt);  // 0x80168024
};
SIZE_CHECK(FCB_Behavior_36B148, 0xC);

// Adds a vector to the position for a short time.
class FCB_Behavior_36E748 : public FCB_Behavior {
public:
    Vec3f offset;                         // 0x8

    FCB_Behavior_36E748(float t, Vec3f v) : FCB_Behavior(t), offset(v) {}
    virtual Vec3f FCB_Behavior_v00(FlexibleCamera* camera, float dt);  // 0x801092D4
};
SIZE_CHECK(FCB_Behavior_36E748, 0x14);

// Position of an actor.
class FCB_Behavior_36E7E8 : public FCB_Behavior {
public:
    GP(CActor) actor;                     // 0x8

    FCB_Behavior_36E7E8(CActor* a) { actor = a; }
    virtual Vec3f FCB_Behavior_v00(FlexibleCamera* camera, float dt);  // 0x80107F4C
};
SIZE_CHECK(FCB_Behavior_36E7E8, 0xC);

// Spring towards the goal. Original name.
class FCB_MassMovement : public FCB_Behavior {
public:
    F32 mass;                             // 0x8
    F32 damping;                          // 0xC
    F32 power;                            // 0x10
    Vec3f vel;                            // 0x14

    FCB_MassMovement(float m, float d, float p) { mass = m; damping = d; power = p; }
    virtual Vec3f FCB_Behavior_v00(FlexibleCamera* camera, float dt);  // 0x80107BA0
    virtual void FCB_Behavior_v01();      // 0x80182548
};
SIZE_CHECK(FCB_MassMovement, 0x20);

// Pushes the position out of the scene. Original name.
class FCB_CollisionSphere : public FCB_Behavior {
public:
    F32 radius;                           // 0x8
    F32 nearestDist;                      // 0xC, squared
    Vec3f nearest;                        // 0x10
    S32 hasSecond;                        // 0x1C
    F32 secondDist;                       // 0x20, squared
    Vec3f second;                         // 0x24, second contact, from the nearest
    Vec3f delta;                          // 0x30, pos - nearest
    Vec3f pos;                            // 0x3C
    S32 noCollide;                        // 0x48, surface type "CamNoCollide"

    FCB_CollisionSphere(float r)
    {
        radius = r;
        noCollide = FindCameraSurface(gSurfaces, "CamNoCollide", -1);
    }
    virtual Vec3f FCB_Behavior_v00(FlexibleCamera* camera, float dt);  // 0x80108824
};
SIZE_CHECK(FCB_CollisionSphere, 0x4C);
OFFSET_CHECK(FCB_CollisionSphere, pos, 0x3C);

// The same with a second, larger sphere that pushes with a factor. Original name.
class FCB_DoubleCollisionSphere : public FCB_CollisionSphere {
public:
    F32 outerRadius;                      // 0x4C
    F32 outerPush;                        // 0x50

    FCB_DoubleCollisionSphere(float r, float outer, float push) : FCB_CollisionSphere(r)
    {
        outerRadius = outer;
        outerPush = push;
    }
    virtual Vec3f FCB_Behavior_v00(FlexibleCamera* camera, float dt);  // 0x80109190
};
SIZE_CHECK(FCB_DoubleCollisionSphere, 0x54);

// Point behind the anchor, seen from the look point. Original name.
class FCB_LineOfSite : public FCB_Behavior {
public:
    F32 distance;                         // 0x8
    F32 height;                           // 0xC

    FCB_LineOfSite(float d, float h) { distance = d; height = h; }
    virtual Vec3f FCB_Behavior_v00(FlexibleCamera* camera, float dt);  // 0x80107F74
};
SIZE_CHECK(FCB_LineOfSite, 0x10);

// Point on the path nearest the anchor. Original name.
class FCB_SplineBased : public FCB_Behavior {
public:
    GP(const char) name;                  // 0x8, path group; "A" and "B" in front of it name a pair of groups
    F32 lead;                             // 0xC, distance ahead on the path

    FCB_SplineBased() {}
    void Set(const char* n, float l) { lead = l; name = n; }  // the constructor needs it, declared first
    FCB_SplineBased(const char* n, float l) { Set(n, l); }
    virtual Vec3f FCB_Behavior_v00(FlexibleCamera* camera, float dt);  // 0x80107980
    virtual void FCB_Behavior_v01();      // 0x80107B10
};
SIZE_CHECK(FCB_SplineBased, 0x10);

// A behaviour in the list of a flexible camera, with its fading weight. Descriptive name.
struct FCBEntry {
    S32 stage;                            // FCBStage
    GP(FCB_Behavior) behavior;
    F32 weight;                           // 0x8
    F32 wantedWeight;                     // 0xC
    F32 rate;                             // 0x10, change of the weight per second
    S32 removeWhenDone;                   // 0x14
    S32 id;                               // 0x18
};
SIZE_CHECK(FCBEntry, 0x1C);

// Camera built from weighted behaviours. Name from the script functions FlexibleCamera__*.
class FlexibleCamera : public Camera {
public:
    Array<Vec3f> anchors;                 // 0x10, values of the behaviours of stage kFCBAnchor
    Vec3f anchor;                         // 0x28
    Vec3f look;                           // 0x34
    Vec3f eye;                            // 0x40
    Vec3f up;                             // 0x4C
    Vec3f nextLook;                       // 0x58
    Vec3f nextEye;                        // 0x64
    Vec3f nextUp;                         // 0x70
    S32 reset;                            // 0x7C, take over the next values without smoothing
    Vec3f goal;                           // 0x80, input of the smoothing behaviours
    Vec3f pos;                            // 0x8C, input of the behaviours that move a point
    S32 nextId;                           // 0x98
    Array<FCBEntry> behaviors;            // 0x9C

    FlexibleCamera();                     // 0x80106A6C
    virtual ~FlexibleCamera();            // 0x80106B04
    virtual void ComputeMatrix(Mtx44* out);  // 0x801073D0
    virtual void Camera_v02();            // 0x80106B88
    virtual void Camera_v03();            // 0x80106B94

    Vec3f Anchor() const { return anchor; }
    Vec3f NextLook() const { return nextLook; }
    Vec3f Goal() const { return goal; }
    Vec3f Pos() const { return pos; }
};
SIZE_CHECK(FlexibleCamera, 0xB4);
OFFSET_CHECK(FlexibleCamera, reset, 0x7C);
OFFSET_CHECK(FlexibleCamera, behaviors, 0x9C);

// Keeps a distance to its target that grows with the speed. Name from the type string "TetherCam".
class TetherCamera : public Camera {
public:
    Vec3f eye;                            // 0x10
    Vec3f wantedEye;                      // 0x1C
    Vec3f look;                           // 0x28
    GP(CActor) target;                    // 0x34
    F32 closest;                          // 0x38
    F32 minDist;                          // 0x3C
    F32 maxDist;                          // 0x40, at fullSpeed
    F32 fullSpeed;                        // 0x44
    F32 eyeHeight;                        // 0x48
    F32 lookHeight;                       // 0x4C
    Vec3f viewEye;                        // 0x50, eye of the view matrix

    TetherCamera();                       // 0x80218648
    virtual ~TetherCamera();              // 0x80219098
    virtual void ComputeMatrix(Mtx44* out);  // 0x802186F4
};
SIZE_CHECK(TetherCamera, 0x5C);

// The game's TetherCamera. The Tak prefix is ours.
class TakTetherCamera : public TetherCamera {
public:
    TakTetherCamera() {}
    virtual ~TakTetherCamera();           // 0x80182304
    virtual void Camera_v02();            // 0x801007A0
};
SIZE_CHECK(TakTetherCamera, 0x5C);

// Flown with the pad for debugging. Name from the type string "FreeCam".
class FreeCamera : public Camera {
public:
    S32 port;                             // 0x10
    Vec3f eye;                            // 0x14
    F32 pitch;                            // 0x20, degrees
    F32 yaw;                              // 0x24, degrees
    F32 moveSpeed;                        // 0x28
    F32 turnSpeed;                        // 0x2C
    TextItem posText;                     // 0x30
    TextItem focusText;                   // 0x21C
    S32 showText;                         // 0x408

    FreeCamera();                         // 0x802165EC
    virtual ~FreeCamera();                // 0x80218F20
    virtual void ComputeMatrix(Mtx44* out);  // 0x8021691C
    virtual void FreeCamera_v05(F32* ahead, F32* side, F32* up, F32* pitch, F32* yaw);  // slot 5, 0x802166E4: reads the pad
};
SIZE_CHECK(FreeCamera, 0x40C);

// The game's FreeCamera; starts near an actor. The Tak prefix is ours.
class TakFreeCamera : public FreeCamera {
public:
    GP(CActor) target;                    // 0x40C

    TakFreeCamera();                      // 0x801006E4
    virtual ~TakFreeCamera();             // 0x80182290
    virtual void ComputeMatrix(Mtx44* out);  // 0x80100780
    virtual void Camera_v02();            // 0x80100728
};
SIZE_CHECK(TakFreeCamera, 0x410);

// Looks along a direction. Name from the type string "1stPersonCam".
class FirstPersonCamera : public Camera {
public:
    Vec3f eye;                            // 0x10
    Vec3f dir;                            // 0x1C
    Vec3f up;                             // 0x28

    FirstPersonCamera();                  // 0x80215EE4
    virtual ~FirstPersonCamera();         // 0x80218EEC
    virtual void ComputeMatrix(Mtx44* out);  // 0x80216580
};
SIZE_CHECK(FirstPersonCamera, 0x34);

// The game's FirstPersonCamera, at the neck of the player. The Tak prefix is ours.
class TakFirstPersonCamera : public FirstPersonCamera {
public:
    GP(CAvatar) player;                   // 0x34
    F32 yaw;                              // 0x38

    TakFirstPersonCamera();               // 0x801007C4
    virtual ~TakFirstPersonCamera();      // 0x80182338
    virtual void ComputeMatrix(Mtx44* out);  // 0x80100814
    virtual void Camera_v02();            // 0x80100900
};
SIZE_CHECK(TakFirstPersonCamera, 0x3C);

// Turns around its target and keeps out of walls. Name from the type string "BanjoCam".
class BanjoCamera : public Camera {
public:
    GP(CActor) target;                    // 0x10
    F32 height;                           // 0x14, above the target
    F32 radius;                           // 0x18
    F32 spin;                             // 0x1C, angle still to turn, radians
    F32 decay;                            // 0x20, share of the spin that is turned per second
    F32 unk_024;
    F32 follow;                           // 0x28, share of the target's movement
    Vec3f eye;                            // 0x2C
    Vec3f viewEye;                        // 0x38, eye of the view matrix
    Vec3f lastFocus;                      // 0x44
    Vec3f look;                           // 0x50
    S32 side;                             // 0x5C, 1: behind, 2: in front, 3 and 4: beside the target
    char unk_060[0x18];
    S32 fixed;                            // 0x78
    S32 heightLocked;                     // 0x7C
    F32 easeLeft;                         // 0x80
    Vec3f easeEye;                        // 0x84
    Vec3f easeLook;                       // 0x90
    Vec3f feelers[12];                    // 0x9C, unit directions of the wall test

    BanjoCamera();                        // 0x80210EEC
    virtual ~BanjoCamera();               // 0x80218EB8
    virtual void ComputeMatrix(Mtx44* out);  // 0x80211AAC
    virtual void BanjoCamera_v05(Vec3f* start);  // slot 5, 0x80210FEC: starts at a point, or beside the target (0)

    void SetStartSide(int s) { side = s; }
    void SetSide(int s) { side = s; BanjoCamera_v05(0); }
};
SIZE_CHECK(BanjoCamera, 0x12C);
OFFSET_CHECK(BanjoCamera, fixed, 0x78);

// The game's BanjoCamera. The Tak prefix is ours.
class TakBanjoCamera : public BanjoCamera, public EventHandler {
public:
    S32 fixedDirection;                   // 0x148, cannot be turned, takes over all of the target's movement
    S32 unk_14C;
    S32 unk_150;
    S32 unk_154;
    S32 closeMode;                        // 0x158, 1: twice the distance, no lead
    S32 toggleMode;                       // 0x15C, switch closeMode at the next update
    F32 unk_160;
    F32 unk_164;
    F32 unk_168;
    F32 savedDistance;                    // 0x16C
    F32 savedLeadDistance;                // 0x170
    char unk_174[8];
    F32 unk_17C;
    F32 startHeight;                      // 0x180
    F32 stillTime;                        // 0x184
    Vec3f lastPos;                        // 0x188, of the target
    S32 seated;                           // 0x194

    TakBanjoCamera();                     // 0x80100E6C
    virtual ~TakBanjoCamera();            // 0x801823A0
    virtual void ComputeMatrix(Mtx44* out);  // 0x8010137C
    virtual void Camera_v02();            // 0x80101A68
    virtual void Camera_v03();            // 0x80101BD0
    virtual void BanjoCamera_v05(Vec3f* start);  // 0x80101350
    virtual void HandleEvent(int id, void* data, CActor* sender);  // 0x8010134C, does nothing
};
SIZE_CHECK(TakBanjoCamera, 0x198);
OFFSET_CHECK(TakBanjoCamera, closeMode, 0x158);

// Turns around an actor by fixed angles. Name from the type string "OrbitCam".
class OrbitCamera : public Camera {
public:
    F32 pitch;                            // 0x10, radians
    F32 yaw;                              // 0x14, radians
    F32 distance;                         // 0x18
    GP(CActor) target;                    // 0x1C
    Vec3f offset;                         // 0x20
    Vec3f look;                           // 0x2C

    OrbitCamera();                        // 0x80217E7C
    virtual ~OrbitCamera();               // 0x80219030
    virtual void ComputeMatrix(Mtx44* out);  // 0x80217ED0
};
SIZE_CHECK(OrbitCamera, 0x38);

// Looks at the middle between an actor and another one or a point. Name from the type string "LinkCam".
class LinkCamera : public Camera {
public:
    GP(CActor) target;                    // 0x10
    GP(CActor) other;                     // 0x14
    Vec3f otherPos;                       // 0x18, used without other
    F32 yaw;                              // 0x24, radians
    F32 pitch;                            // 0x28
    F32 minPitch;                         // 0x2C
    F32 maxPitch;                         // 0x30
    F32 height;                           // 0x34
    S32 port;                             // 0x38, pad that turns the camera, -1: none
    Vec3f offset;                         // 0x3C
    Vec3f eye;                            // 0x48
    Vec3f look;                           // 0x54

    LinkCamera();                         // 0x802175A0
    virtual ~LinkCamera();                // 0x80218FFC
    virtual void ComputeMatrix(Mtx44* out);  // 0x802177D0
    virtual void Camera_v02();            // 0x8021765C
};
SIZE_CHECK(LinkCamera, 0x60);

// Placed by its user. Name from the type string "GeneralCam".
class GeneralCamera : public Camera {
public:
    S32 useLook;                          // 0x10, 0: along dir, 1: at look
    Vec3f eye;                            // 0x14
    Vec3f dir;                            // 0x20
    Vec3f look;                           // 0x2C
    Vec3f up;                             // 0x38

    GeneralCamera();                      // 0x80217384
    virtual ~GeneralCamera();             // 0x80218FC8
    virtual void ComputeMatrix(Mtx44* out);  // 0x802173FC
};
SIZE_CHECK(GeneralCamera, 0x44);

// Position and two angles. Name from the type string "FixedCam".
class FixedCamera : public Camera {
public:
    Vec3f eye;                            // 0x10
    F32 pitch;                            // 0x1C, degrees
    F32 yaw;                              // 0x20, degrees

    FixedCamera();                        // 0x80217068
    virtual ~FixedCamera();               // 0x80218F94
    virtual void ComputeMatrix(Mtx44* out);  // 0x802170AC
};
SIZE_CHECK(FixedCamera, 0x24);

// Looks along bone 1 of a camera model, whose length sets the field of view. Nothing constructs it. Descriptive name.
class ModelCamera : public Camera {
public:
    GP(CActor) model;                     // 0x10

    virtual ~ModelCamera();               // ModelCamera__dtor
    virtual void ComputeMatrix(Mtx44* out);  // ModelCamera__ComputeMatrix
};
SIZE_CHECK(ModelCamera, 0x14);

// Looks at an actor from a fixed point. Nothing constructs it. Descriptive name.
class WatchCamera : public Camera {
public:
    GP(CActor) target;                    // 0x10
    Vec3f eye;                            // 0x14

    virtual ~WatchCamera();               // WatchCamera__dtor
    virtual void ComputeMatrix(Mtx44* out);  // WatchCamera__ComputeMatrix
};
SIZE_CHECK(WatchCamera, 0x20);

// Key curve holder of a TrackCamera. Descriptive name.
struct CameraTrackArray {
    GP(Vec3f) keys;                       // three per segment
    S32 count;                            // 0x4
    GP(F32) times;                        // 0x8
    F32 length;                           // 0xC, scale of the time
};
SIZE_CHECK(CameraTrackArray, 0x10);

// Key curve of a CameraEase; every third key is a point, the others are control points. Descriptive name.
struct CameraEaseCurve {
    char unk_000[0x40];
    S32 count;                            // 0x40
    S32 unk_044;
    Vec3f keys[1];                        // 0x48, time, value and an unused number
};
OFFSET_CHECK(CameraEaseCurve, keys, 0x48);

// Time curve of a TrackCamera. Descriptive name.
struct CameraEase {
    GP(CameraEaseCurve) curve;
    S32 loop;                             // 0x4
};
SIZE_CHECK(CameraEase, 8);

// Moves eye and look point along key tracks, steered by a script. Nothing constructs it. Descriptive name.
class TrackCamera : public Camera {
public:
    Vec3f eye;                            // 0x10
    Vec3f look;                           // 0x1C
    Vec3f eyeTo;                          // 0x28
    Vec3f lookTo;                         // 0x34
    Vec3f eyeFrom;                        // 0x40
    Vec3f lookFrom;                       // 0x4C
    F32 eyeTime;                          // 0x58
    F32 eyeLeft;                          // 0x5C
    F32 lookTime;                         // 0x60
    F32 lookLeft;                         // 0x64
    CameraTrackArray eyeTrack;            // 0x68
    CameraEase eyeEase;                   // 0x78
    CameraTrackArray lookTrack;           // 0x80
    CameraEase lookEase;                  // 0x90
    GP(ts_Actor) script;                  // 0x98, runs the script of the camera
    S32 scriptDone;                       // 0x9C
    S32 doneMessage;                      // 0xA0

    virtual ~TrackCamera();               // 0x80215ADC
    virtual void ComputeMatrix(Mtx44* out);  // 0x80215B50
};
SIZE_CHECK(TrackCamera, 0xA4);

// Indices of Frustum::local and Frustum::world.
enum FrustumPlane {
    kPlaneNear,
    kPlaneFar,
    kPlaneTop,
    kPlaneBottom,
    kPlaneRight,
    kPlaneLeft,
    kPlaneFogEnd,
    kPlaneFogStart
};

// View volume: planes, corners and bounds in camera and in world space. Descriptive name.
struct Frustum {
    Plane local[8];                       // FrustumPlane
    Plane world[8];                       // 0x80
    Vec3f corners[8];                     // 0x100, four near and four far ones
    Vec3f skyCorners[4];                  // 0x160, at a depth of 10000
    Aabb bounds;                          // 0x190
    Aabb skyBounds;                       // 0x1A8
    S32 fogCulls;                         // 0x1C0, the fog ends before the far plane
    S32 fogOn;                            // 0x1C4
    GP(Aabb) testBounds;                  // 0x1C8, bounds or skyBounds
    S8 testSky;                           // 0x1CC, the far plane is not tested
    char unk_1CD[3];
    S32 testFog;                          // 0x1D0
};
SIZE_CHECK(Frustum, 0x1D4);
OFFSET_CHECK(Frustum, bounds, 0x190);
OFFSET_CHECK(Frustum, fogCulls, 0x1C0);
OFFSET_CHECK(Frustum, testBounds, 0x1C8);

// Projection, fog, viewport and clear colour of a rendered view. Descriptive name.
struct View {
    F32 nearClip;
    F32 farClip;
    F32 fov;                              // 0x8, degrees, vertical
    F32 aspect;                           // 0xC
    F32 fogStart;                         // 0x10
    F32 fogEnd;                           // 0x14
    S32 fogOn;                            // 0x18
    Color fogColor;                       // 0x1C
    S32 fogMode;                          // 0x20
    F32 fogDensity;                       // 0x24
    Mtx44 projection;                     // 0x28
    S32 projectionDirty;                  // 0x68
    Vec4f viewport;                       // 0x6C, x, y, width, height as shares of the screen
    S32 useViewport;                      // 0x7C
    S32 width;                            // 0x80, pixels
    S32 height;                           // 0x84
    S32 frustumDirty;                     // 0x88
    Frustum frustum;                      // 0x8C
    Color clearColor;                     // 0x260
    S32 clearFlags;                       // 0x264
    S32 applying;                         // 0x268
    S32 savedFogOn;                       // 0x26C
    S32 savedFogCulls;                    // 0x270
    S32 savedFrustumFogOn;                // 0x274

    void SetFov(float v) { if (fov != v) { fov = v; frustumDirty = 1; projectionDirty = 1; } }
    void SetAspect(float v) { if (aspect != v) { aspect = v; frustumDirty = 1; projectionDirty = 1; } }
    void SetNearClip(float v) { if (nearClip != v) { nearClip = v; frustumDirty = 1; projectionDirty = 1; } }
    void SetFarClip(float v) { if (farClip != v) { farClip = v; frustumDirty = 1; projectionDirty = 1; } }
    void SetFogStart(float v) { if (fogStart != v) { fogStart = v; frustumDirty = 1; } }
    void SetFogEnd(float v) { if (fogEnd != v) { fogEnd = v; frustumDirty = 1; } }
    void SetFogOn(int v) { if (fogOn != v) { fogOn = v; frustumDirty = 1; } }
};
SIZE_CHECK(View, 0x278);
OFFSET_CHECK(View, projectionDirty, 0x68);
OFFSET_CHECK(View, frustumDirty, 0x88);
OFFSET_CHECK(View, clearColor, 0x260);

// Drawing counters of a scene, added up over all scenes per frame. Descriptive name.
struct SceneStats {
    S32 drawn;
    S32 culled;
    S32 unk_008;
    S32 unk_00C;
    S32 triangles;                        // 0x10
    S32 clippedTriangles;                 // 0x14, of instances that cross the frustum
    S32 unclippedTriangles;               // 0x18
    S32 vertices;                         // 0x1C, the debug overlay calls them strips
    S32 polygons;                         // 0x20
    S32 culledSpheres;                    // 0x24
    S32 culledBoxes;                      // 0x28
    S32 unk_02C[7];
    S32 shadowTriangles;                  // 0x48
    S32 frustumTriangles;                 // 0x4C
    S32 bonesComputed;                    // 0x50
    S32 bonesUpdated;                     // 0x54
    S32 bonesRendered;                    // 0x58
};
SIZE_CHECK(SceneStats, 0x5C);

// What a scene is for (Scene::type). Descriptive names.
enum SceneType {
    kSceneScreen = 0,
    kSceneTexture = 1,                    // drawn into a texture before the others
    kSceneAny = 2                         // for the SceneMgr__Find functions
};

// A list of model instances that is drawn through a view. Name from a related engine (SceneMgr).
struct Scene {
    GP(Scene) next;
    U32 handle;                           // 0x4, index in the upper half
    GP(Mtx44) camera;                     // 0x8, world to camera; the first member of a CCameraMgr
    View view;                            // 0xC
    Mtx44 cameraToWorld;                  // 0x284
    Vec3f pos;                            // 0x2C4, of the camera
    GP(SceneNode) root;                   // 0x2D0
    GP(DatabaseTable) partitions;         // 0x2D4
    S32 partitionCount;                   // 0x2D8
    S32 cullPartitions;                   // 0x2DC
    // The instances of a render bucket are sorted into slices by their distance.
    S32 sliceCount[5];                    // 0x2E0
    S32 sliceOrder[5];                    // 0x2F4, 0: drawn from far to near, 1: from near to far
    F32 sliceDepth[5];                    // 0x308
    S32 type;                             // 0x31C, SceneType
    U16 texture;                          // 0x320, target of a kSceneTexture
    S32 enabled;                          // 0x324
    S32 locked;                           // 0x328, no instances are added or removed
    Vec4f overlayColor;                   // 0x32C, drawn over the whole picture
    S32 overlayFlags;                     // 0x33C, bits 0 and 1: blend mode, 0x10: under bucket 2, 0x20: after the particles
    S32 overlayOn;                        // 0x340, the colour is not transparent
    GP(VertexBufferRef) overlayVertices;  // 0x344
    GP(ProcModel) overlayModel;           // 0x348
    SceneStats stats;                     // 0x34C
};
SIZE_CHECK(Scene, 0x3A8);
OFFSET_CHECK(Scene, pos, 0x2C4);
OFFSET_CHECK(Scene, type, 0x31C);
OFFSET_CHECK(Scene, stats, 0x34C);

// Interface of CameraLOD, without data. Descriptive name.
class CameraLODBase {
public:
    // vtable pointer at 0x0
    virtual int ComputeLevel(const Vec3f& p) = 0;                    // slot 0
    virtual float GetNearestCameraDistance(const Vec3f* p) = 0;      // slot 1, squared
};

// Level of detail from the distance to the nearest camera. Name from a related engine.
class CameraLOD : public CameraLODBase {
public:
    S32 level;                            // 0x4, fixed level, -1: computed
    F32 LODScale;                         // 0x8, settings (original names)
    F32 ONCAMERA;                         // 0xC
    F32 NEARCAMERA;                       // 0x10
    F32 MEDIUMCAMERA;                     // 0x14
    F32 FARCAMERA;                        // 0x18
    F32 OFFCAMERA;                        // 0x1C
    F32 behind;                           // 0x20, level 5 for points less than this in front of the camera
    F32 squared[6];                       // 0x24, squares of the six values before
    S32 cameraCount;                      // 0x3C
    GP(CCameraMgr) cameras[4];            // 0x40

    CameraLOD();                          // 0x801CD438
    virtual int ComputeLevel(const Vec3f& p);                        // 0x801CD7DC
    virtual float GetNearestCameraDistance(const Vec3f* p);          // 0x801CD85C
};
SIZE_CHECK(CameraLOD, 0x50);
OFFSET_CHECK(CameraLOD, squared, 0x24);

extern "C" {
extern GP(CCameraMgr) gCameraMgr;         // one per player
extern FollowCrumb lbl_803C60B0[kNumCrumbs];      // breadcrumbs of the follow camera
extern GP(Frustum) lbl_80406068;          // frustum of the running culling tests
extern GP(Scene) lbl_803D6A44[];          // scene being drawn
extern S32 lbl_80404DFC;                  // attribute volumes of the follow camera the player is in
extern S32 lbl_80405B58;                  // camera to return to after Camera__PathCut
extern S32 lbl_80405B5C;                  // camera to return to after Camera__Cut
extern S32 lbl_80405730;                  // pad port of the next FreeCamera
extern Vec3f lbl_803D6148;                // y axis, the up vector of most cameras
extern F32 lbl_803A9390[];                // how far in front of the eye the feelers of the banjo camera start
// Settings "PlatCam" of the banjo camera
extern F32 lbl_80405710;                  // Distance
extern F32 lbl_80405714;                  // Height
extern F32 lbl_80405718;                  // MinHeight
extern F32 lbl_8040571C;                  // MaxHeight
extern F32 lbl_80405720;                  // LeadDistance
extern F32 lbl_80405724;                  // LeadHeight
extern F32 lbl_80405728;                  // LeadGain
// Defaults of the tether camera
extern F32 lbl_80405738;                  // fullSpeed
extern F32 lbl_8040573C;                  // minDist
extern F32 lbl_80405740;                  // closest
extern F32 lbl_80405744;                  // maxDist
extern F32 lbl_80405748;                  // lookHeight
extern F32 lbl_8040574C;                  // eyeHeight
}

#endif
