// PathFollower: creation, and how it gets its path from the level settings or by name.
#include "game/functions.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/path.h"
#include "game/variables.h"

extern "C" {
}

// What the reader returns when an actor has no settings.

PathFollower::PathFollower()
{
    actor = 0;
    path = 0;
    unk_8 = 0;
    ownPath = 0;
    boundPaths[0] = 0;
    boundPaths[1] = 0;
    distance = 0.0f;
    cruiseSpeed = 0.0f;
    wrapped = 0;
    atEndPoint = 0;
    keepOrient = 0;
    reverseAtEnd = 1;
    faceMovementDirection = 1;
    faceForward = 1;
    constantSpeed = 0;
    dropOnGround = 0;
    trueGroundTest = 0;
    orientYAngleOnly = 0;
    ZeroVec(orientation.V());
    orientation.w = 1.0f;
    speed = 1.0f;
    targetSpeed = 1.0f;
    cruiseSpeed = 1.0f;
    acceleration = 1.0f;
    maxGees = 1.0f;
    state = 0;
    resetDelay = 0.0f;
    startDelay = 0.0f;
    ZeroVec(pos);
    ZeroVec(dir);
}

PathFollower::~PathFollower()
{
    if (unk_8) delete unk_8;
    if (ownPath) delete ownPath;
}

// Reads the settings of the section path_info. The reader ignores the names and returns the values in
// the order in which they are stored.
void PathFollower::ReadSettings(int orFirstPath)
{
    PropertyStream__OnRead(&gAttrReader);
    AttribReader_BeginSection(&gAttrReader, "path_info");
    path = 0;
    const char* name = Attr__ReadString(&gAttrReader, "path_name", "path_name");
    if (name && *name) {
        float initSpeed = Attr__ReadFloat(&gAttrReader, "path_init_speed", "initial_speed");
        float targetSpeed = Attr__ReadFloat(&gAttrReader, "path_target_speed", "target_speed");
        float accel = Attr__ReadFloat(&gAttrReader, "path_accel", "acceleration");
        float maxG = Attr__ReadFloat(&gAttrReader, "path_max_g", "max_gees");
        float resetDelay = Attr__ReadFloat(&gAttrReader, "path_reset_delay", "reset_delay");
        int dropOnGround = Attr__ReadInt(&gAttrReader, "path_drop_on_ground", "drop_on_ground");
        int trueGroundTest = Attr__ReadInt(&gAttrReader, "path_true_ground_test", "true_ground_test");
        int keepOrient = Attr__ReadInt(&gAttrReader, "path_keep_orient", "keep_orient");
        int reverseAtEnd = Attr__ReadInt(&gAttrReader, "path_reverse_at_end", "reverse_at_end");
        int faceMovementDirection = Attr__ReadInt(&gAttrReader, "path_face_movement_direction", "face_movement_direction");
        int orientYAngleOnly = Attr__ReadInt(&gAttrReader, "path_orient_y_angle_only", "orient_y_angle_only");
        int boundedWithMate = Attr__ReadInt(&gAttrReader, "path_bounded_with_mate", "bounded_with_mate");
        int calcIn3D = Attr__ReadInt(&gAttrReader, "path_calcIn3D", "calcIn3D");
        StartOnPath(name, initSpeed, targetSpeed, accel, maxG, resetDelay, dropOnGround, trueGroundTest, keepOrient, reverseAtEnd,
            faceMovementDirection, orientYAngleOnly, boundedWithMate, calcIn3D, orFirstPath);
    }
}

// Starts on the path with this name. "none" leaves the follower without a path, "random" finds none either. If there is
// no such path, orFirstPath takes PathManager::circuit. Settings that are kNoSetting or kNoIntSetting stay as they are.
void PathFollower::StartOnPath(const char* name, F32 initSpeed, F32 targetSpeed, F32 accel, F32 maxG, F32 resetDelay,
    int dropOnGround, int trueGroundTest, int keepOrient, int reverseAtEnd, int faceMovementDirection, int orientYAngleOnly,
    int boundedWithMate, int calcIn3D, int orFirstPath)
{
    path = 0;
    if (!name || !*name) return;
    if (!strcasecmp(name, "none")) return;
    if (strcasecmp(name, "random")) {
        Path* found = PathManager__FindPath(GetPathMgr(), name, PathManager::kAllGroups);
        path = found;
        if (found) goto settings;
        if (orFirstPath) path = GetPathMgr()->circuit;
    }
    if (path == 0) {
        CmdCon__PrintNotify(gConsole, "Could not find path \"%s\"\n", name);
        return;
    }
settings:
    if (initSpeed != kNoSetting) speed = initSpeed;
    if (targetSpeed != kNoSetting) {
        this->targetSpeed = targetSpeed;
        cruiseSpeed = targetSpeed;
    }
    if (accel != kNoSetting) acceleration = accel;
    if (maxG != kNoSetting) maxGees = maxG;
    if (resetDelay != kNoSetting) this->resetDelay = resetDelay;
    if (dropOnGround != kNoIntSetting) this->dropOnGround = dropOnGround != 0;
    if (trueGroundTest != kNoIntSetting) this->trueGroundTest = trueGroundTest != 0;
    if (keepOrient != kNoIntSetting) this->keepOrient = keepOrient != 0;
    if (reverseAtEnd != kNoIntSetting) this->reverseAtEnd = reverseAtEnd != 0;
    if (faceMovementDirection != kNoIntSetting) this->faceMovementDirection = faceMovementDirection != 0;
    if (orientYAngleOnly != kNoIntSetting) this->orientYAngleOnly = orientYAngleOnly != 0;
    pos = path->EvaluateAtDistance(distance);
    dir = path->GetTangentAtDistance(distance);
    if (boundedWithMate != kNoIntSetting && boundedWithMate != 0) PathFollower__SetupBoundingMatePaths(this);
    if (calcIn3D != kNoIntSetting && path) {
        if (calcIn3D != 0) Path__SetMeasureHeight(path, 1);
        else Path__SetMeasureHeight(path, 0);
    }
}

int PathFollower::SetPath(Path* newPath)
{
    if (newPath) {
        path = newPath;
        return 1;
    }
    return 0;
}

void PathFollower::SetDistance(F32 newDistance) { distance = newDistance; }
