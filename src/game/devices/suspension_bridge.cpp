// CSuspensionBridge: a hanging bridge whose boards and rails sag, tilt and swing under the avatar that crosses it.
#define OWNS_800A1EB0
#include "game/functions.h"
#include "game/actor.h"
#include "game/camera.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/events.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/script.h"
#include "game/world.h"
#include "math/geom.h"

// The bridge lies along z in its own space. Cable 0 carries the edge at -x, cable 1 the one at +x.

// The flags at 0x768 where the code tests or sets them as a word.
enum { kMoving = 0x80000000, kLoadOnLeft = 0x20000000 };

enum { kMaxBoards = 15, kMaxPosts = 16, kNoBone = 0xFF, kCurveSteps = 9 };

#define kNoSetting 3.39e38f         // what the settings reader returns for a missing value

struct CurvePoints { Vec3f at[kMaxPosts]; };
struct RailCurve { Vec3f nearEnd, nearInner, farInner, farEnd; };
struct EdgePoints { Vec3f at[2]; };     // one point on each cable
struct RollAngles { F32 at[2][2]; };    // radians, by model and side

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern char gAttrReader[];              // reader of the level settings
extern Mtx33 lbl_803D60B8;              // rotation by 90 degrees about y
extern S32 lbl_803D6A94[];              // number of the current frame
extern F32 lbl_80405084;                // spring stiffness of the angles
extern F32 lbl_80405088;                // and damping
extern F32 lbl_8040508C;                // spring stiffness of the lengths
extern F32 lbl_80405090;                // and damping
extern F32 lbl_80405094[2];             // sag of the rails, by model
extern F32 lbl_803A0DB4[11];            // sag angle in degrees by load position, in steps of 0.1
extern F32 lbl_803A0DE0[10];            // stretch by load position, in steps of 0.1
extern F32 lbl_803A0E08[][2];           // sideways bend of the rails, by model and rail
extern Vec3f lbl_803C6074;              // offset of the load from the middle line of the bridge
extern F32 lbl_803C6E88[][20];          // curve parameters at equal distances, for two curves

// Tables that are filled on first use.
extern Vec3f railAnchors[2][2][2] asm("lbl_803BF6DC");      // by model and rail: near and far end
extern S32 railAnchorsAreSet asm("lbl_80405B8C");
extern RollAngles userRoll asm("lbl_803BF73C");
extern S32 userRollIsSet asm("lbl_80405B90");

// Point and direction of a cubic Bezier curve at t from 0 to 1.
void EvaluateCurve(const Vec3f* curve, Vec3f* point, Vec3f* direction, float t) asm("BezierCurve__Evaluate");
Vec3f GetBonePosition(CActor* actor, int bone) asm("CActor__GetBoneStartModelPos");

int CSuspensionBridge__CreateRail(CSuspensionBridge* bridge, int rail, const char* name);
int CSuspensionBridge__DeleteRail(CSuspensionBridge* bridge, int rail);
void CSuspensionBridge__ComputeRailOffsets(CSuspensionBridge* bridge);
void CSuspensionBridge__PoseBoards(CSuspensionBridge* bridge);
void CSuspensionBridge__UpdateUserBone(CSuspensionBridge* bridge);
void CSuspensionBridge__BuildCurveTable(CSuspensionBridge* bridge, const Vec3f* curve, int table, int count);
float CSuspensionBridge__GetCableAngle(CSuspensionBridge* bridge, int end);
void CSuspensionBridge__UpdateCableEnd(CSuspensionBridge* bridge, BridgeCable* cable, int end);
void CSuspensionBridge__LocateLoad(CSuspensionBridge* bridge, const Vec3f& load);
void CSuspensionBridge__ApplyLoad(CSuspensionBridge* bridge, const Vec3f& load);
void CSuspensionBridge__Shake(CSuspensionBridge* bridge, Vec3f point);
}

static inline void LowerY(Vec3f& v, float d) { v.y -= d; }
// Heading of the direction from a to b.
static inline float Heading(const Vec3f& a, const Vec3f& b)
{
    float dx = b.x - a.x, dz = b.z - a.z;
    return Atan2(dx, dz);
}

// Finds the bones of the boards ("Board1".. or "MissingBoard1..", 15 at most), reads the settings y_rotation and sag, hangs
// up the two cables and makes the collision boxes and the rails.
int CSuspensionBridge::Simple_v45()
{
    int i;
    if (!CSimple::Simple_v45()) return 0;
    CSimple__SetSurfaceTypeByName(this, "Bridge", 0);
    int missingCount = 0;
    U8 bones[16];
    S32 missing[16];
    {
        char boneName[16];
        for (boardCount = 0; boardCount < kMaxBoards; boardCount++) {
            sprintf(boneName, "Board%d", boardCount + 1);
            CActor__GetBoneMatrix(this, boneName, &bones[boardCount]);
            missing[boardCount] = 0;
            if (bones[boardCount] == kNoBone) {
                sprintf(boneName, "MissingBoard%d", boardCount + 1);
                CActor__GetBoneMatrix(this, boneName, &bones[boardCount]);
                if (bones[boardCount] != kNoBone) {
                    missingCount++;
                    missing[boardCount] = 1;
                }
            }
            if (bones[boardCount] == kNoBone) break;
        }
    }
    if (boardCount == 0) return 0;
    modelIndex = 0;
    switch (boardCount) {
    case 10: modelIndex = 0; break;
    case 15: modelIndex = 1; break;
    }
    modelInfo = &lbl_8040507C[modelIndex];
    if (!modelInfo->ready) {
        modelInfo->ready = 1;
        for (i = 0; i < boardCount; i++) {
            modelInfo->boardBones[i] = bones[i];
            Bone__GetParentSpaceMatrix(CActor__GetBoneById(this, modelInfo->boardBones[i]), &modelInfo->boardMatrices[i]);
            modelInfo->boardPositions[i] = GetBonePosition(this, modelInfo->boardBones[i]);
        }
    }
    if (!envActiveLocked) {
        envActive = 1;
        CSimple__UpdateCollisionMask(this);
    }
    ZeroVec(vel);
    ZeroVec(angVel);
    user = 0;
    loadPosition = 0.0f;
    sag = 1.0f;
    lastUser = 0;
    sagAngle = 0.0f;
    if (hasAttributes) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "suspension_bridge_info");
        if (!sourceInstance) {
            float degrees = Attr__ReadFloat(gAttrReader, "unsupported_key", "y_rotation");
            if (degrees != kNoSetting) {
                SetY(angles, Rad(degrees));
                rot.SetRotY(Y(angles));
            }
        }
        float setting = Attr__ReadFloat(gAttrReader, "suspension_bridge_sag", "sag");
        if (setting != kNoSetting) {
            sag = setting;
            sagAngle = (setting - 1.0f) * 20.0f;
        }
    }
    switch (modelIndex) {
    case 0:
    default: length = 15.0f; break;
    case 1: length = 21.0f; break;
    }
    Vec3f along(sinf(Y(angles)) * length, 0.0f, cosf(Y(angles)) * length);
    char unused[6];                 // never used, but the stack frame has room for it
    start = pos;
    end = pos + along;
    side = end - start;
    SetY(side, 0.0f);
    side = side * lbl_803D60B8;
    heading = Heading(start, end);
    for (int k = 0; k <= 1; k++) {
        BridgeCable& c = cables[k];
        c.points[0].Set(0.0f, 0.0f, 0.0f);
        c.points[3].Set(0.0f, 0.0f, length);
        c.points[1] = c.points[0] + (c.points[3] - c.points[0]) * 0.25f;
        c.points[2] = c.points[3] + (c.points[0] - c.points[3]) * 0.25f;
        LowerY(c.points[1], 2.0f);
        LowerY(c.points[2], 2.0f);
        for (i = 0; i <= 1; i++) {
            c.restAngle[i] = CSuspensionBridge__GetCableAngle(this, i);
            if (i == 0) c.restLength[i] = (c.points[1] - c.points[0]).Length();
            else c.restLength[i] = (c.points[2] - c.points[3]).Length();
            c.goalAngle[i] = c.angle[i] = c.restAngle[i];
            c.angleSpeed[i] = 0.0f;
            c.length[i] = c.restLength[i];
            c.goalLength[i] = c.restLength[i];
            c.lengthSpeed[i] = 0.0f;
        }
    }
    sway = 0.0f;
    swaySpeed = 0.0f;
    memset(&userBone, 0, sizeof(userBone));
    memset(&userBoneDef, 0, sizeof(userBoneDef));
    userBone.def = &userBoneDef;
    userBone.world.SetIdentity();
    userBoneDef.bind.SetIdentity();
    Aabb userBox;
    Aabb boardBox;
    userBox.lo.Set(-0.1f, -1.5f, -1.0f);
    userBox.hi.Set(0.1f, 1.5f, 1.0f);
    boardBox.lo.Set(-0.1f, -0.75f, 0.5f);
    boardBox.hi.Set(0.1f, 0.75f, 3.5f);
    CProtagonist__CreateVolumes(this, boardCount - missingCount + 1);
    for (i = 0; i < boardCount; i++)
        if (!missing[i]) CProtagonist__AddBoneVolume(this, CActor__GetBoneById(this, modelInfo->boardBones[i]), &boardBox);
    CProtagonist__AddBoneVolume(this, &userBone, &userBox);
    CProtagonist__EndVolumes(this);
    Protagonist_v37(1);
    CSuspensionBridge__CreateRail(this, 0, "railb");
    CSuspensionBridge__CreateRail(this, 1, "raila");
    postCount = 0;
    for (i = 0; i <= 1; i++)
        if (rails[i]) postCount = rails[i]->count;
    if (postCount) CSuspensionBridge__ComputeRailOffsets(this);
    OFF(U32, this, 0x768) |= kMoving | kLoadOnLeft;
    Actor_v20();
    Actor_v16();
    moving = 0;
    return 1;
}

// How strongly the wind blows across the bridge: the sine of its angle to the bridge, at least 0.1 to either side.
void CSuspensionBridge::Simple_v46()
{
    windScale = 0.0f;
    windy = 0;
    Vec3f* wind = WindMgr__GetWindDirection();
    if (!wind) return;
    windScale = sinf(WrapPi(Yaw(*wind) - heading));
    if (windScale < 0.0f) windScale = MinN(windScale, -0.1f);
    else windScale = MaxN(windScale, 0.1f);
}

extern "C" {
// 10 to the power of the number of digits, at most INT_MAX.
static inline int PowerOfTen(int digits)
{
    int v = 1;
    for (; digits > 0; digits--) {
        if (v > 0x7FFFFFFF / 10) {
            v = 0x7FFFFFFF;
            break;
        }
        v *= 10;
    }
    return v;
}

// Makes the chain of a rail from the bones "<name>1", "<name>2", ... Without them the bridge has no such rail and the result
// is 0. The name of a bone has 16 characters, which limits the number.
int CSuspensionBridge__CreateRail(CSuspensionBridge* bridge, int rail, const char* name)
{
    bridge->rails[rail] = (DynamicBoneChain*)new BoneChain;
    if (!bridge->rails[rail]) return 0;
    if (!BoneChain__SetName(bridge->rails[rail], (char*)name)) return CSuspensionBridge__DeleteRail(bridge, rail);
    int limit = PowerOfTen(16 - strlen(name));
    Skeleton* skeleton = bridge->ts->skeleton;
    char boneName[24];
    Bone* bone;
    int count;
    for (count = 1; count < limit; count++) {
        sprintf(boneName, "%s%d", name, count);
        if (!Skeleton__FindBoneByName(skeleton, &bone, boneName)) break;
    }
    if (!bridge->rails[rail]->AllocateBones(count)) return CSuspensionBridge__DeleteRail(bridge, rail);
    for (int i = 1; i < count; i++) {
        sprintf(boneName, "%s%d", name, i);
        Skeleton__FindBoneByName(skeleton, &bone, boneName);
        if (!bridge->rails[rail]->SetBone(i, bone)) return CSuspensionBridge__DeleteRail(bridge, rail);
    }
    if (!bridge->rails[rail]->Attach(bridge->ts, &bridge->ts->mtx)) return CSuspensionBridge__DeleteRail(bridge, rail);
    return 1;
}

// Deletes a rail that could not be made; returns 0.
int CSuspensionBridge__DeleteRail(CSuspensionBridge* bridge, int rail)
{
    bridge->rails[rail]->ClearBones();
    delete bridge->rails[rail];
    bridge->rails[rail] = 0;
    return 0;
}

// Sets the near and the far anchor of a rail.
static inline void SetRailAnchors(Vec3f* first, float x0, float y0, float z0, float x1, float y1, float z1)
{
    Vec3f* anchor = first;
    anchor->Set(x0, y0, z0);
    anchor++;
    anchor->Set(x1, y1, z1);
    anchor++;
}

// Works out where the posts of the rails stand, relative to the deck. A rail hangs between its two anchors like the deck
// between its ends, but bends sideways and sags a little more.
void CSuspensionBridge__ComputeRailOffsets(CSuspensionBridge* bridge)
{
    CSuspensionBridge__BuildCurveTable(bridge, bridge->cables[0].points, 0, bridge->boardCount);
    CurvePoints deckPoints;
    int i;
    for (i = 0; i < bridge->boardCount + 1; i++) EvaluateCurve(bridge->cables[0].points, &deckPoints.at[i], 0, lbl_803C6E88[0][i]);
    if (!railAnchorsAreSet) {
        // Without the copies of the pointers the code comes out different.
        Vec3f (*model)[2][2] = railAnchors;
        {
            Vec3f (*first)[2] = *model;
            Vec3f (*rail)[2] = first;
            SetRailAnchors(*rail, -2.16f, 1.185f, 1.27f, -1.93f, 1.185f, 13.32f);
            rail++;
            SetRailAnchors(*rail, 2.26f, 1.185f, 1.12f, 2.01f, 1.15f, 13.96f);
            rail++;
        }
        model++;
        {
            Vec3f (*first)[2] = *model;
            Vec3f (*rail)[2] = first;
            SetRailAnchors(*rail, -1.9f, 2.88f, 1.075f, -1.89f, 2.95f, 20.025f);
            rail++;
            SetRailAnchors(*rail, 2.0f, 2.88f, 1.075f, 1.93f, 2.95f, 20.43f);
            rail++;
        }
        model++;
        railAnchorsAreSet = 1;
    }
    for (int r = 0; r <= 1; r++) {
        RailCurve rail;
        rail.nearEnd = railAnchors[bridge->modelIndex][r][0];
        rail.nearInner = rail.nearEnd + (bridge->cables[0].points[1] - bridge->cables[0].points[0]);
        rail.nearInner.x += lbl_803A0E08[bridge->modelIndex][r];
        rail.nearInner.y -= lbl_80405094[bridge->modelIndex];
        rail.farEnd = railAnchors[bridge->modelIndex][r][1];
        rail.farInner = rail.farEnd + (bridge->cables[0].points[2] - bridge->cables[0].points[3]);
        rail.farInner.x += lbl_803A0E08[bridge->modelIndex][r];
        rail.farInner.y -= lbl_80405094[bridge->modelIndex];
        CSuspensionBridge__BuildCurveTable(bridge, &rail.nearEnd, 0, bridge->postCount - 1);
        for (i = 0; i < bridge->postCount; i++) {
            Vec3f point;
            EvaluateCurve(&rail.nearEnd, &point, 0, lbl_803C6E88[0][i]);
            bridge->modelInfo->railOffsets[r][i] = point - deckPoints.at[i];
        }
    }
}

static inline ChainLink& Link(BoneChain* chain, int i) { return chain->links[i]; }

// Lays the boards along the two cables, each with its pitch and roll, and the posts of the rails next to them.
// The axes of a board's bone are y, z and x of the bridge.
void CSuspensionBridge__PoseBoards(CSuspensionBridge* bridge)
{
    CSuspensionBridge__BuildCurveTable(bridge, bridge->cables[0].points, 0, bridge->boardCount);
    CSuspensionBridge__BuildCurveTable(bridge, bridge->cables[1].points, 1, bridge->boardCount);
    Vec3f cur[2];
    cur[0] = bridge->cables[0].points[0];
    cur[1] = bridge->cables[1].points[0];
    for (int i = 0; i < bridge->boardCount; i++) {
        EdgePoints next;
        EvaluateCurve(bridge->cables[0].points, &next.at[0], 0, lbl_803C6E88[0][i + 1]);
        EvaluateCurve(bridge->cables[1].points, &next.at[1], 0, lbl_803C6E88[1][i + 1]);
        if (bridge->modelInfo->boardBones[i] != kNoBone) {
            Vec3f mid = (next.at[0] + cur[0]) * 0.5f;
            float rise = (next.at[1].y + cur[1].y) * 0.5f - mid.y;
            mid.y -= Y(bridge->modelInfo->boardPositions[i]);
            mid.z -= Z(bridge->modelInfo->boardPositions[i]);
            Vec3f d = next.at[0] - cur[0];
            float pitch = Atan2N(-d.y, LenXZ(d));
            float roll = Atan2N(rise, 2.5f);
            Mtx44 move;
            move.SetRotZ(pitch);
            move.RotateY(roll);
            move.SetPos(mid.y, mid.z, mid.x);
            Mtx44 world;
            world.Mul(move, bridge->modelInfo->boardMatrices[i]);
            Bone__SetParentSpaceMatrix(CActor__GetBoneById(bridge, bridge->modelInfo->boardBones[i]), &world);
            if (i < bridge->postCount) {
                for (int j = 0; j < 2; j++) {
                    BoneChain* rail = bridge->rails[j];
                    if (rail) {
                        Vec3f post = cur[j] + bridge->modelInfo->railOffsets[j][i];
                        Link(rail, i).pos = bridge->ts->mtx.Transform(post);
                    }
                }
            }
        }
        cur[0] = next.at[0];
        cur[1] = next.at[1];
    }
    for (int j = 0; j < 2; j++) {
        if (bridge->rails[j]) {
            if (bridge->postCount > bridge->boardCount) {
                Vec3f post = cur[j] + bridge->modelInfo->railOffsets[j][bridge->boardCount];
                Link(bridge->rails[j], bridge->boardCount).pos = bridge->ts->mtx.Transform(post);
            }
            BoneChain__PoseBones(bridge->rails[j]);
        }
    }
    CSuspensionBridge__UpdateUserBone(bridge);
}

// The flag loadOnLeft as a masked word: the bit field gives other code.
static inline U32 IsLoadOnLeft(const CSuspensionBridge* bridge) { return OFF(U32, bridge, 0x768) & kLoadOnLeft; }

// Moves the bone of the user's collision box to the rail beside the load, leaning by a fixed angle.
void CSuspensionBridge__UpdateUserBone(CSuspensionBridge* bridge)
{
    int side = !IsLoadOnLeft(bridge);
    Vec3f pos;
    int i;
    {
        int count = bridge->boardCount;
        float t = bridge->loadPosition;
        i = (int)(t * (float)count);
        if (i >= count)
            pos = bridge->cables[side].points[3];
        else {
            float t0 = (float)i / (float)count;
            float t1 = (float)(i + 1) / (float)count;
            float u = (t - t0) / (t1 - t0);
            float a = lbl_803C6E88[side][i];
            float b = lbl_803C6E88[side][i + 1];
            EvaluateCurve(bridge->cables[side].points, &pos, 0, u * (b - a) + a);
        }
    }
    {
        int count = bridge->postCount;
        float t = bridge->loadPosition;
        i = (int)(t * (float)count);
        if (i >= count - 1)
            pos += bridge->modelInfo->railOffsets[side][count - 1];
        else {
            Vec3f a = bridge->modelInfo->railOffsets[side][i];
            Vec3f b = bridge->modelInfo->railOffsets[side][i + 1];
            float t0 = (float)i / (float)count;
            float t1 = (float)(i + 1) / (float)count;
            float u = (t - t0) / (t1 - t0);
            pos += a + (b - a) * u;
        }
    }
    if (!userRollIsSet) {
        float degree = lbl_80406F88;
        F32 roll[2][2] = { { degree * 35.0f, degree * -35.0f }, { degree * 15.0f, degree * -15.0f } };
        userRoll = *(RollAngles*)roll;
        userRollIsSet = 1;
    }
    bridge->userBone.world.SetTranslate(0.0f, -1.5f, 0.0f);
    bridge->userBone.world.RotateZ(userRoll.at[bridge->modelIndex][side]);
    bridge->userBone.world.PostTranslate(pos);
}

// Fills a table with the curve parameters at which 0/count, 1/count, ... of the length of the curve are covered. The curve is
// measured in nine steps; within a step the length counts as linear.
void CSuspensionBridge__BuildCurveTable(CSuspensionBridge* bridge, const Vec3f* curve, int table, int count)
{
    F32 length[kCurveSteps + 1];
    length[0] = 0.0f;
    Vec3f last = curve[0];
    int i;
    for (i = 1; i <= kCurveSteps; i++) {
        Vec3f point;
        float t = (float)i / 9.0f;
        EvaluateCurve(curve, &point, 0, t);
        length[i] = length[i - 1] + (point - last).Length();
        last = point;
    }
    float distance = length[kCurveSteps] / (float)count;
    lbl_803C6E88[table][0] = 0.0f;
    int step = 1;
    float t = 0.0f;
    float spacing = distance;
    float stepSize = 1.0f / 9.0f;
    for (i = 0; i < count; i++) {
        while (step <= kCurveSteps && distance > length[step]) {
            t += stepSize;
            step++;
        }
        lbl_803C6E88[table][i + 1] = (distance - length[step - 1]) / (length[step] - length[step - 1]) * stepSize + t;
        distance += spacing;
    }
}

// Angle of cable 0 at an end. For a hanging cable it is positive at the near end and negative at the far one.
float CSuspensionBridge__GetCableAngle(CSuspensionBridge* bridge, int end)
{
    if (!end) {
        const Vec3f& inner = bridge->cables[0].points[1];
        const Vec3f& outer = bridge->cables[0].points[0];
        float y = inner.y;
        return Atan2(outer.y - y, inner.z - outer.z);
    }
    const Vec3f& inner = bridge->cables[0].points[2];
    const Vec3f& outer = bridge->cables[0].points[3];
    return Atan2(inner.y - outer.y, -inner.z + outer.z);
}

// Places the inner point of a cable near one end, from the angle and length of its arm and the sway of the bridge.
void CSuspensionBridge__UpdateCableEnd(CSuspensionBridge* bridge, BridgeCable* cable, int end)
{
    Mat33 rot;
    rot.SetRotX(cable->angle[end]);
    if (end == 0) {
        float sway = bridge->sway;
        if (sway != 0.0f) rot.RotateY(sway);
        Vec3f arm(0.0f, 0.0f, cable->length[end]);
        arm = arm * rot;
        cable->points[1] = cable->points[0] + arm;
    } else {
        float sway = bridge->sway;
        if (sway != 0.0f) rot.RotateY(-sway);
        Vec3f arm(0.0f, 0.0f, -cable->length[end]);
        arm = arm * rot;
        cable->points[2] = cable->points[3] + arm;
    }
}

// The point of the line from a along d that is nearest to p.
static inline Vec3f ClosestOnLine(const Vec3f& p, const Vec3f& a, const Vec3f& d)
{
    Vec3f r = a + d.Ref() * (Dot(p - a, d.Ref()) / Dot(d.Ref(), d.Ref()));
    return r;
}
static inline Vec3f ClosestBetween(const Vec3f& p, const Vec3f& a, const Vec3f& b)
{
    Vec3f d = b - a;
    Vec3f r = a + d.Ref() * (Dot(p - a, d.Ref()) / Dot(d.Ref(), d.Ref()));
    return r;
}

// Works out how far along the bridge a load is, its offset from the middle line and on which side it is.
void CSuspensionBridge__LocateLoad(CSuspensionBridge* bridge, const Vec3f& load)
{
    Vec3f point = ClosestBetween(load, bridge->start, bridge->end);
    bridge->loadPosition = (point - bridge->start).Length() / bridge->length;
    bridge->loadPosition = Max(bridge->loadPosition, 0.0f);
    bridge->loadPosition = Min(bridge->loadPosition, 1.0f);
    lbl_803C6074 = load - point;
    bridge->loadOnLeft = Dot(bridge->side, lbl_803C6074) < 0.0f;
}

// Value at t between the entries i and next of a table with steps of 0.1.
static inline float Interpolate(float t, int i, int next, float a, float b)
{
    float t0 = (float)i * 0.1f;
    return (t - t0) / ((float)next * 0.1f - t0) * (b - a) + a;
}
// Degrees by which a load turns the end of the cables that is t away from it (1: the whole length).
static inline float SagAngle(float t)
{
    int i = (int)(t * 10.0f);
    if (i > 9) return lbl_803A0DB4[10];
    int next = i + 1;
    return Interpolate(t, i, next, lbl_803A0DB4[i], lbl_803A0DB4[next]);
}

// Sets the angles and lengths that the cables take under a load. Away from the ends a load beside the middle line tilts
// the bridge to its side.
void CSuspensionBridge__ApplyLoad(CSuspensionBridge* bridge, const Vec3f& load)
{
    CSuspensionBridge__LocateLoad(bridge, load);
    for (int i = 0; i < 2; i++) {
        float t = i == 0 ? bridge->loadPosition : 1.0f - bridge->loadPosition;
        float angle = SagAngle(t) + bridge->sagAngle;
        if (i == 0) bridge->cables[0].goalAngle[0] = Rad(angle) + bridge->cables[0].restAngle[0];
        else bridge->cables[0].goalAngle[1] = bridge->cables[0].restAngle[1] - Rad(angle);
        int n = (int)(t * 10.0f);
        if (n > 8)
            bridge->cables[0].goalLength[i] = lbl_803A0DE0[9];
        else {
            int next = n + 1;
            bridge->cables[0].goalLength[i] = Interpolate(t, n, next, lbl_803A0DE0[n], lbl_803A0DE0[next]);
        }
        bridge->cables[0].goalLength[i] *= bridge->sag;
        bridge->cables[0].goalLength[i] *= bridge->cables[0].restLength[i];
    }
    bridge->cables[1].goalAngle[0] = bridge->cables[0].goalAngle[0];
    bridge->cables[1].goalAngle[1] = bridge->cables[0].goalAngle[1];
    bridge->cables[1].goalLength[0] = bridge->cables[0].goalLength[0];
    bridge->cables[1].goalLength[1] = bridge->cables[0].goalLength[1];
    float fromEnd = bridge->loadPosition;
    if (fromEnd > 0.5f) fromEnd = 1.0f - fromEnd;
    fromEnd -= 0.1f;
    fromEnd = Max(fromEnd, 0.0f);
    if (fromEnd != 0.0f) {
        float tilt = LenXZ(lbl_803C6074) * 0.8f;
        tilt = Min(tilt, 1.0f);
        float a = tilt * 2.5f, b = Rad(3.0f);
        tilt = fromEnd * a * b;
        if (!bridge->loadOnLeft) tilt = -tilt;
        bridge->cables[0].goalAngle[0] += tilt;
        bridge->cables[0].goalAngle[1] -= tilt;
        bridge->cables[1].goalAngle[0] -= tilt;
        bridge->cables[1].goalAngle[1] += tilt;
    }
}

// Something hits the bridge at a point: the cables jump at random and, when nobody is on it, the bridge
// starts to sway, in a direction that depends on the side of the point.
void CSuspensionBridge__Shake(CSuspensionBridge* bridge, Vec3f point)
{
    bridge->cables[0].angleSpeed[0] += RandRange(&lbl_80405F88, -3.0f, 2.0f);
    bridge->cables[0].angleSpeed[1] += RandRange(&lbl_80405F88, -2.0f, 3.0f);
    bridge->cables[1].angleSpeed[0] += RandRange(&lbl_80405F88, -3.0f, 2.0f);
    bridge->cables[1].angleSpeed[1] += RandRange(&lbl_80405F88, -2.0f, 3.0f);
    if (!bridge->user) {
        float kick = RandRange(&lbl_80405F88, 0.5f, 1.5f);
        Vec3f closest = ClosestOnLine(point, bridge->start, bridge->end - bridge->start);
        if (!(Dot(bridge->side, point - closest) < 0.0f)) kick = -kick;
        bridge->swaySpeed += kick;
    }
    bridge->moving = 1;
}
}

// An avatar steps on: the cables start to move towards their new goals at once.
void CSuspensionBridge::ProtagonistOn(CActor* who)
{
    CSimple::ProtagonistOn(who);
    if (!IsType(who, kClass_Avatar)) return;
    user = who;
    lastUser = 0;
    moving = 1;
    CSuspensionBridge__ApplyLoad(this, who->pos);
    for (int i = 0; i < 2; i++) {
        BridgeCable* cable = &cables[i];
        for (int k = 0; k < 2; k++) {
            if (cable->goalAngle[k] > cable->angle[k]) cable->angleSpeed[k] = 0.25f;
            else cable->angleSpeed[k] = -0.25f;
            if (cable->goalLength[k] > cable->length[k]) cable->lengthSpeed[k] = 2.5f;
            else cable->lengthSpeed[k] = -2.5f;
        }
    }
}

// The user steps off: the cables swing back to rest.
void CSuspensionBridge::ProtagonistOff(CActor* who)
{
    CSimple::ProtagonistOff(who);
    if (who && who == user) {
        lastUser = who;
        user = 0;
        for (int i = 0; i < 2; i++) {
            BridgeCable* cable = &cables[i];
            for (int k = 0; k < 2; k++) {
                cable->goalAngle[k] = cable->restAngle[k];
                cable->goalLength[k] = cable->restLength[k];
            }
        }
    }
}

// The wind moves the bridge while it is drawn and within 35 units of a camera.
void CSuspensionBridge::Actor_v14()
{
    if (windScale != 0.0f && ts->info->drawnFrame == lbl_803D6A94[0] && gWorldObj3818->GetNearestCameraDistance(&pos) < 1225.0f) {
        moving = 1;
        windy = 1;
    } else
        windy = 0;
}

// Start of a step: keeps the state and works out the goals for where the user is now.
void CSuspensionBridge::Protagonist_v25(F32 dt)
{
    if (moving) {
        for (int i = 0; i < 2; i++) {
            BridgeCable* cable = &cables[i];
            for (int k = 0; k < 2; k++) {
                cable->lastAngle[k] = cable->angle[k];
                cable->lastAngleSpeed[k] = cable->angleSpeed[k];
                cable->lastLength[k] = cable->length[k];
                cable->lastLengthSpeed[k] = cable->lengthSpeed[k];
            }
        }
        lastSway = sway;
        lastSwaySpeed = swaySpeed;
        if (user) CSuspensionBridge__ApplyLoad(this, user->pos);
        else if (lastUser) CSuspensionBridge__LocateLoad(this, lastUser->pos);
    }
}

// Moves the angles and lengths of the cables towards their goals with damped springs, and the sway towards 0. An empty
// bridge also sways in the wind.
void CSuspensionBridge::Protagonist_v26(F32 dt)
{
    if (!moving || dt == 0.0f) return;
    for (int i = 0; i < 2; i++) {
        BridgeCable* cable = &cables[i];
        for (int k = 0; k < 2; k++) {
            float spring = lbl_80405084 * (cable->goalAngle[k] - cable->lastAngle[k]);
            float damping = -lbl_80405088 * cable->lastAngleSpeed[k];
            float acceleration = spring + damping;
            cable->angleSpeed[k] = cable->lastAngleSpeed[k] + acceleration * dt;
            cable->angle[k] = cable->lastAngle[k] + cable->angleSpeed[k] * dt;
            spring = lbl_8040508C * (cable->goalLength[k] - cable->lastLength[k]);
            damping = -lbl_80405090 * cable->lastLengthSpeed[k];
            acceleration = spring + damping;
            cable->lengthSpeed[k] = cable->lastLengthSpeed[k] + acceleration * dt;
            cable->length[k] = cable->lastLength[k] + cable->lengthSpeed[k] * dt;
        }
    }
    float spring = lbl_80405084 * -lastSway;
    float damping = -lbl_80405088 * lastSwaySpeed;
    float push = 0.0f;
    if (windy && windScale != 0.0f && !user && !lastUser) {
        Vec3f* wind = WindMgr__GetWindVelocity();
        if (wind) {
            Vec3f v(wind->x, wind->y, wind->z);
            push = windScale * v.Length() * 0.4f;
        } else
            windScale = 0.0f;
    }
    swaySpeed = lastSwaySpeed + (spring + damping + push) * dt;
    sway = lastSway + swaySpeed * dt;
}

// The cable that is tested for creaking. It is chosen by the half of the bridge the load is on, though the cables are the
// two edges.
static inline int CreakingCable(const CSuspensionBridge* bridge) { return bridge->loadPosition <= 0.5f; }

// Takes an int: storing 0 in the bit field directly gives other code.
static inline void SetMoving(CSuspensionBridge* bridge, int moving) { bridge->moving = moving; }

// End of a step: a fast cable creaks, the inner points of the cables follow their arms, and an empty bridge that hardly
// moves comes to rest. Both cables are tested separately, and either one puts the whole bridge to rest.
void CSuspensionBridge::Protagonist_v27(F32 dt)
{
    if (!moving || dt == 0.0f) return;
    BridgeCable* creaking = &cables[CreakingCable(this)];
    if (Abs(creaking->lengthSpeed[0]) > 2.5f) {
        if (!sounds->IsPlaying("bridge_creak1") && !sounds->IsPlaying("bridge_creak2") && !sounds->IsPlaying("bridge_creak3")) {
            DebugPrintf("Playing Sound: ");
            if (user) sounds->PlaySound("bridge_creak", (Vec3f*)&(user->pos - Pos()).Ref());
            else sounds->PlaySoundNoOffset("bridge_creak");
        }
    }
    for (int i = 0; i <= 1; i++) {
        BridgeCable* cable = &cables[i];
        int k;
        for (k = 0; k <= 1; k++) CSuspensionBridge__UpdateCableEnd(this, cable, k);
        if (!user && Abs(cable->angle[0] - cable->restAngle[0]) < 0.001f && Abs(cable->angleSpeed[0]) < 0.001f
            && Abs(cable->length[0] - cable->restLength[0]) < 0.001f && Abs(cable->lengthSpeed[0]) < 0.001f
            && Abs(cable->angle[1] - cable->restAngle[1]) < 0.001f && Abs(cable->angleSpeed[1]) < 0.001f
            && Abs(cable->length[1] - cable->restLength[1]) < 0.001f && Abs(cable->lengthSpeed[1]) < 0.001f
            && Abs(sway) < 0.001f && Abs(swaySpeed) < 0.001f) {
            for (k = 0; k <= 1; k++) {
                cable->angle[k] = cable->restAngle[k];
                cable->goalAngle[k] = cable->restAngle[k];
                cable->angleSpeed[k] = 0.0f;
                cable->length[k] = cable->restLength[k];
                cable->goalLength[k] = cable->restLength[k];
                cable->lengthSpeed[k] = 0.0f;
            }
            sway = 0.0f;
            swaySpeed = 0.0f;
            loadPosition = 0.0f;
            CSuspensionBridge__UpdateUserBone(this);
            lastUser = 0;
            SetMoving(this, 0);
        }
    }
}

// Poses the boards and the rails after the movement.
void CSuspensionBridge::Actor_v16()
{
    if (moving) {
        CSuspensionBridge__PoseBoards(this);
        CSimple::Actor_v16();
        Bone__UpdateTransform(ts->skeleton);
    }
}

// The point of the segment from a to b that is nearest to p.
static inline Vec3f ClosestOnSegment(const Vec3f& p, const Vec3f& a, const Vec3f& b)
{
    Vec3f d = b - a;
    float len = d.Ref().Length();
    if (len == 0.0f) return a;
    Vec3f n = d.Ref() * (1.0f / len);
    float t = Dot(p - a, n);
    Vec3f r;
    if (t < 0.0f) r = a;
    else if (t > len) r = b;
    else r = a + n * t;
    return r;
}

// A blast that reaches the bridge shakes it.
void CSuspensionBridge::HandleEvent(int id, void* data, CActor* sender)
{
    if (id == (EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_TO_AVATARS | EVENT_BLAST)) {
        BlastEvent* blast = (BlastEvent*)data;
        float distanceSq = LenSq(blast->pos.Ref().Ref() - ClosestOnSegment(blast->pos, start, end));
        if (distanceSq < blast->radius * blast->radius) CSuspensionBridge__Shake(this, blast->pos);
    }
}

// CSuspensionBridge::GetTypeName
extern "C" const char* CSuspensionBridge__GetTypeName(CSuspensionBridge* bridge) { return "SuspensionBridge"; }
