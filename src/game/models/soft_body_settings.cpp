// Soft bodies (cloth): how much work each one gets by its distance (MeshLOD), and their settings by name (SoftBodyParams).
// Before that, an instance without a model for actors that consist of soft bodies only.
#define OWNS_802806DC
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/chain.h"
#include "game/model.h"
#include "game/variables.h"

// Entry in the list of the soft bodies that use the same settings.
struct SoftBodyUser {
    GP(void) body;
    GP(SoftBodyUser) prev;
    GP(SoftBodyUser) next;          // 0x08
};
SIZE_CHECK(SoftBodyUser, 0xC);

static inline float Depth(const Vec3f& local) { return local.z; }

extern "C" {
extern F32 lbl_80406F8C;            // degrees in a radian
int BindVector(CConsole* console, const char* context, const char* name, Vec3f* target, int normalize, int flags, int changeEvent,
               EventHandler* listener) asm("VarVector__Create");

void MeshLOD__Clear(MeshLOD* self);
void MeshLOD__LoadSettings(MeshLOD* self, char* name);
float MeshLOD__DegreesToCosSquared(float degrees);
float MeshLOD__CosSquaredToDegrees(float cosSq);
SoftBodyUser* SoftBodyUser__Construct(SoftBodyUser* self);
SoftBodyParams* SoftBodyParams__Construct(SoftBodyParams* self);
void SoftBodyParams__Destroy(SoftBodyParams* self, int flags);
void SoftBodyParams__Load(SoftBodyParams* self, char* name, char* directory);
int SoftBodyParams__HasUser(SoftBodyParams* self, void* body);
void SoftBodyParams__AddUser(SoftBodyParams* self, void* body);
void SoftBodyParams__RemoveUser(SoftBodyParams* self, void* body);

// Sets up an instance that draws nothing.
void Instance__InitDummy(Instance* inst, InstanceInfo* info)
{
    memset(inst, 0, sizeof(Instance));
    memset(info, 0, sizeof(InstanceInfo));
    inst->info = info;
    inst->state = kInstanceEffect;
    inst->effect = 0;
    inst->mtx.SetIdentity();
    inst->flags = 0;
    inst->info->unk_00 = 0;
    for (int i = 0; i < 2; i++) inst->info->unk_04[i] = 0;
    inst->alpha = 1.0f;
    strncpy(inst->info->name, "MeshList Dummy", 0x14);
    inst->info->linked = 0;
    inst->info->actor = 0;
    ZeroVec(inst->center);
    inst->radius = 0.0f;
    ZeroVec(inst->box.lo);
    ZeroVec(inst->box.hi);
    inst->textureAnim = 0;
}

// Draws the shapes of all soft bodies of an actor, for debugging.
void SecondaryModelSet__DebugDraw(SecondaryModelSet* self)
{
    for (int i = 0; i < self->count; i++) SecondaryModel__DebugDraw(self->instances[i].effect);
}

}

MeshLOD::MeshLOD()
{
    viewCount = 0;
    views = 0;
}

MeshLOD::~MeshLOD()
{
    MeshLOD__Clear(this);
}

extern "C" {

// Makes room for the matrices of `count` views and reads the settings from section `name`.
void MeshLOD__Initialize(MeshLOD* self, int count, char* name)
{
    if (self->views) delete[] self->views;
    if (count <= 0) {
        self->viewCount = 0;
        self->views = 0;
    }
    self->viewCount = count;
    self->views = new GP(Mtx44)[count];
    for (int i = 0; i < self->viewCount; i++) self->views[i] = 0;
    MeshLOD__LoadSettings(self, name);
}

// Frees the list of views.
void MeshLOD__Clear(MeshLOD* self)
{
    if (self->views) delete[] self->views;
    self->viewCount = 0;
    self->views = 0;
}

// Sets the world to view matrix of a view, 0 for a view that is not in use.
void MeshLOD__SetView(MeshLOD* self, int view, Mtx44* mtx)
{
    self->views[view] = mtx;
}

// Default values, then the settings file.
void MeshLOD__LoadSettings(MeshLOD* self, char* name)
{
    self->dist[0] = 100.0f;                     // 10
    self->dist[1] = 400.0f;                     // 20
    self->dist[2] = 900.0f;                     // 30
    self->PeripheryAcceptDist = 100.0f;         // 10
    self->PeripheryRejectDist = 2500.0f;        // 50
    self->PeripheryRejectAngle = 0.42f;         // about 50 degrees

    CmdCon__RemoveContext(gConsole, name);
    CmdCon__SetContextScriptPath(gConsole, name, name);
    VarRealUnit__Create(gConsole, name, "FocusDist", &self->dist[0], "real", (void*)MeshLOD__DistanceToSquared, (void*)MeshLOD__SquaredToDistance, 0, -1, 0);
    VarRealUnit__Create(gConsole, name, "HighDist", &self->dist[1], "real", (void*)MeshLOD__DistanceToSquared, (void*)MeshLOD__SquaredToDistance, 0, -1, 0);
    VarRealUnit__Create(gConsole, name, "MediumDist", &self->dist[2], "real", (void*)MeshLOD__DistanceToSquared, (void*)MeshLOD__SquaredToDistance, 0, -1, 0);
    VarRealUnit__Create(gConsole, name, "PeripheryAcceptDist", &self->PeripheryAcceptDist, "real", (void*)MeshLOD__DistanceToSquared,
                        (void*)MeshLOD__SquaredToDistance, 0, -1, 0);
    VarRealUnit__Create(gConsole, name, "PeripheryRejectDist", &self->PeripheryRejectDist, "real", (void*)MeshLOD__DistanceToSquared,
                        (void*)MeshLOD__SquaredToDistance, 0, -1, 0);
    VarRealUnit__Create(gConsole, name, "PeripheryRejectAngle", &self->PeripheryRejectAngle, "deg", (void*)MeshLOD__DegreesToCosSquared,
                        (void*)MeshLOD__CosSquaredToDegrees, 0, -1, 0);
    CConsole__ExecVarFile(gConsole, name);
    CmdCon__RemoveContext(gConsole, name);
}

// Level of detail at a point. With byDistance 0 to 3 by the distance to the nearest view; otherwise 4 if a view may see the
// point (it is near, or in front of the view and inside the cone), 5 if none does.
int MeshLOD__ComputeLevel(MeshLOD* self, const Vec3f* pos, int byDistance)
{
    if (byDistance) {
        float nearest = 3.39e38f;
        for (int i = 0; i < self->viewCount; i++) {
            Mtx44* view = self->views[i];
            if (view) {
                Vec3f local = *pos * *view;
                float distSq = LenSq(local);
                if (distSq < nearest) nearest = distSq;
            }
        }
        for (int level = 0; level < 3; level++)
            if (nearest < self->dist[level]) return level;
        return 3;
    }
    for (int i = 0; i < self->viewCount; i++) {
        Mtx44* view = self->views[i];
        if (view) {
            Vec3f local;
            local = *pos * *view;
            float distSq = LenSq(local);
            if (distSq < self->PeripheryAcceptDist ||
                (distSq < self->PeripheryRejectDist && Depth(local) > 0.0f &&
                 Depth(local) * Depth(local) / distSq > self->PeripheryRejectAngle))
                return 4;
        }
    }
    return 5;
}

// From degrees to the square of the cosine, the form in which PeripheryRejectAngle is stored.
float MeshLOD__DegreesToCosSquared(float degrees)
{
    float c = cosf(Rad(degrees));
    return c * c;
}

float MeshLOD__CosSquaredToDegrees(float cosSq)
{
    float c = sqrtf(cosSq);
    if (c < -1.0f) c = -1.0f;
    if (c > 1.0f) c = 1.0f;
    return acosf(c) * lbl_80406F8C;
}

// Constructor.
SoftBodyUser* SoftBodyUser__Construct(SoftBodyUser* self)
{
    self->body = 0;
    self->prev = 0;
    self->next = 0;
    return self;
}

// Constructor.
SoftBodyParams* SoftBodyParams__Construct(SoftBodyParams* self)
{
    self->prev = 0;
    self->next = 0;
    self->users = 0;
    self->name[0] = 0;
    self->userCount = 0;
    return self;
}

// Destructor. flags: 1 frees the settings too
void SoftBodyParams__Destroy(SoftBodyParams* self, int flags)
{
    if (self->prev) self->prev->next = self->next;
    if (self->next) self->next->prev = self->prev;
    SoftBodyUser* next;
    for (SoftBodyUser* user = (SoftBodyUser*)self->users; user; user = next) {
        next = user->next;
        delete user;
    }
    if (flags & 1) delete self;
}

// The settings called `name` for a soft body, loaded at the first use. The stored name is cut to 8 characters, so
// a longer one is never found again and gets new settings each time.
// New settings go to the head of the list, but the old head does not get its link back.
SoftBodyParams* SoftBodyParams__Acquire(void* body, char* name, char* directory)
{
    SoftBodyParams* params;
    for (params = lbl_80405808; params; params = params->next) {
        if (SoftBodyParams__HasUser(params, body)) return params;
    }
    for (params = lbl_80405808; params; params = params->next) {
        if (strncmp(params->name, name, sizeof(params->name)) == 0) {
            SoftBodyParams__AddUser(params, body);
            return params;
        }
    }
    params = SoftBodyParams__Construct((SoftBodyParams*)operator new(sizeof(SoftBodyParams)));
    params->prev = 0;
    params->next = lbl_80405808;
    lbl_80405808 = params;
    SoftBodyParams__Load(params, name, directory);
    SoftBodyParams__AddUser(params, body);
    return params;
}

// Takes a soft body off the settings it uses. Settings without users are freed.
void SoftBodyParams__Release(void* body)
{
    for (SoftBodyParams* params = lbl_80405808; params; params = params->next) {
        if (SoftBodyParams__HasUser(params, body)) {
            SoftBodyParams__RemoveUser(params, body);
            if (params->userCount > 0) return;
            if (params == lbl_80405808) lbl_80405808 = params->next;
            if (params) SoftBodyParams__Destroy(params, 3);
            return;
        }
    }
}

// Default values, then the settings file: `directory` and the name, or the name alone.
void SoftBodyParams__Load(SoftBodyParams* self, char* name, char* directory)
{
    char path[0x80];
    strncpy(self->name, name, 9);
    self->name[8] = 0;
    self->b.focusControlFlag = 0x6F;
    self->b.highControlFlag = 0x6F;
    self->b.mediumControlFlag = 0x4F;
    self->b.lowControlFlag = 0x47;
    self->b.peripheryControlFlag = 7;
    self->b.absentControlFlag = 0;
    self->iterationRate = 300.0f;
    self->globalDamping = 1.0f;
    self->decayTimeConstant = 2.0f;
    self->gravity.Set(0.0f, -9.81f, 0.0f);
    self->dragCoefficient = 0.1f;
    self->constraintDir.Set(0.0f, -1.0f, 0.0f);
    char* section;
    if (directory && *directory) {
        strcpy(path, directory);
        strcat(path, self->name);
        section = self->name;
    } else {
        directory = self->name;
        // The loop keeps the next assignment behind the call.
        do {
            strcpy(path, directory);
        } while (0);
        section = directory;
    }
    CmdCon__RemoveContext(gConsole, section);
    CmdCon__SetContextScriptPath(gConsole, section, path);
    VarInt8__Create(gConsole, section, "FocusControlFlag", &self->b.focusControlFlag, 1, 0, 0, -1, 0);
    VarInt8__Create(gConsole, section, "HighControlFlag", &self->b.highControlFlag, 1, 0, 0, -1, 0);
    VarInt8__Create(gConsole, section, "MediumControlFlag", &self->b.mediumControlFlag, 1, 0, 0, -1, 0);
    VarInt8__Create(gConsole, section, "LowControlFlag", &self->b.lowControlFlag, 1, 0, 0, -1, 0);
    VarInt8__Create(gConsole, section, "PeripheryControlFlag", &self->b.peripheryControlFlag, 1, 0, 0, -1, 0);
    VarInt8__Create(gConsole, section, "AbsentControlFlag", &self->b.absentControlFlag, 1, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "IterationRate", &self->iterationRate, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "GlobalDamping", &self->globalDamping, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "DecayTimeConstant", &self->decayTimeConstant, 0, 0, -1, 0);
    BindVector(gConsole, section, "Gravity", &self->gravity, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "DragCoefficient", &self->dragCoefficient, 0, 0, -1, 0);
    BindVector(gConsole, section, "ConstraintDir", &self->constraintDir, 0, 0, -1, 0);
    CConsole__ExecVarFile(gConsole, section);
    CmdCon__RemoveContext(gConsole, section);
}

// Whether a soft body is in the list of users.
int SoftBodyParams__HasUser(SoftBodyParams* self, void* body)
{
    for (SoftBodyUser* user = (SoftBodyUser*)self->users; user; user = user->next) {
        if (user->body == body) return 1;
    }
    return 0;
}

// Adds a user at the head of the list. The old head does not get its link back.
void SoftBodyParams__AddUser(SoftBodyParams* self, void* body)
{
    SoftBodyUser* user = SoftBodyUser__Construct((SoftBodyUser*)operator new(sizeof(SoftBodyUser)));
    user->prev = 0;
    user->next = (SoftBodyUser*)self->users;
    self->users = user;
    user->body = body;
    self->userCount++;
}

// Removes a user.
void SoftBodyParams__RemoveUser(SoftBodyParams* self, void* body)
{
    for (SoftBodyUser* user = (SoftBodyUser*)self->users; user; user = user->next) {
        if (user->body == body) {
            if (user == self->users) self->users = user->next;
            if (user->prev) user->prev->next = user->next;
            if (user->next) user->next->prev = user->prev;
            delete user;
            self->userCount--;
            return;
        }
    }
}

}
