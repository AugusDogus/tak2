// The mode of a dead avatar with its only state, the bilinear lookup in square maps, and the empty virtuals that all modes and states share.
#define OWNS_800034A0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/offset.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/script.h"
#include "game/water.h"

extern "C" {
extern const S32 lbl_80407090;                      // 4: the avatar is pushed out of the contact
extern char lbl_80344E50[], lbl_80344EA0[];         // vtables of PooledListChunk and PooledObject
extern Vec3f sinkVelocity asm("lbl_803BE9A0");
extern S32 sinkVelocityIsSet asm("lbl_80405B40");
}

AvatarState_344D60::AvatarState_344D60(CAvatar* avatar) : AvatarState(avatar) {}

// Falls until it meets the ground. An avatar that died while swimming sinks slowly instead, 0.1 units per second.
// At stopTime the script gets label 1, for which CAvatar::Actor_v14 waits.
void AvatarState_344D60::Step(F32 dt)
{
    if (((AvatarMode_344CE0*)avatar->CurrentMode())->previous == AVATAR_MODE_SWIM) {
        // A static local of the original, set at the first use.
        if (!sinkVelocityIsSet) {
            sinkVelocity.Set(0.0f, -0.1f, 0.0f);
            sinkVelocityIsSet = 1;
        }
        avatar->CActor::pos = avatar->stepPos + sinkVelocity * dt;
        return;
    }
    if (landed == 0) {
        CQueryXZ query;
        query.includeMask = kLayerC0000000;
        query.Above(avatar->CActor::pos, 0.25f);
        if (CastQuery(&query)) {
            Vec3f& pos = avatar->CActor::pos;
            float ground = query.end.y;
            if (pos.y - 0.1f < ground) {
                pos.y = ground;
                landed = 1;
            }
        }
        if (landed == 0) {
            avatar->vel.y = -avatar->tuning.Gravity * dt + avatar->stepVel.y;
            avatar->CActor::pos = avatar->stepPos + avatar->vel * dt;
        }
    }
    if (gTime.prevTime > stopTime) {
        avatar->ts->threads[TS_THREAD_ANIM]->label = 1;
        stopTime = 3.39e+38f;   // never again
    }
}

AvatarMode_344CE0::AvatarMode_344CE0(CAvatar* avatar) : AvatarMode(avatar), state(avatar) { previous = AVATAR_MODE_NONE; }

AvatarState* AvatarMode_344CE0::Begin()
{
    CAvatar__SetInputMap(avatar, 0);
    AvatarState_344D60* s = &state;     // the same as s->Begin()
    s->landed = 0;
    s->stopTime = gTime.prevTime + 5.0f;
    return s;
}

void AvatarMode_344CE0::End() { previous = AVATAR_MODE_NONE; }

// Takes over when the avatar is dead, except while it floats. Remembers the mode in which the avatar died.
int AvatarMode_344CE0::WantsControl()
{
    int mode = avatar->mode;
    if (mode == AVATAR_MODE_FLOAT) return 0;
    if (avatar->healthState > 2) {
        if (mode != AVATAR_MODE_DEAD) previous = mode;
        return 1;
    }
    return 0;
}

extern "C" {
// Value of a map at a point of the unit square, bilinear between the four values around it.
float Bilinear__SampleFloatGrid(WaterPoolFloatMap* map, float u, float v)
{
    int width = map->width;
    float cells = (float)map->cells;
    float x = u * cells;
    float y = v * cells;
    int x0 = (int)x;
    int x1 = x0 + 1;
    int y0 = (int)y;
    int row0 = y0 * width;
    int row1 = (y0 + 1) * width;
    x -= (float)x0;
    y -= (float)y0;
    float v10 = ((F32*)map->data)[x1 + row0];
    float v00 = ((F32*)map->data)[x0 + row0];
    float v11 = ((F32*)map->data)[x1 + row1];
    float v01 = ((F32*)map->data)[x0 + row1];
    float ry = 1.0f - y;
    float rx = 1.0f - x;
    return v01 * (rx * y) + (v11 * (x * y) + (v00 * (rx * ry) + v10 * (x * ry)));
}

// The same for a map of bytes; the result is cut to a byte.
U8 Bilinear__SampleByteGrid(WaterPoolByteMap* map, float u, float v)
{
    int width = map->width;
    float cells = (float)map->cells;
    float x = u * cells;
    float y = v * cells;
    int x0 = (int)x;
    int x1 = x0 + 1;
    int y0 = (int)y;
    int row0 = y0 * width;
    int row1 = (y0 + 1) * width;
    x -= (float)x0;
    y -= (float)y0;
    int v10, v00, v11, v01;
    v00 = map->data[x0 + row0];
    v10 = map->data[x1 + row0];
    v11 = map->data[x1 + row1];
    v01 = map->data[x0 + row1];
    float value = (float)v00 * ((1.0f - x) * (1.0f - y)) + (float)v10 * (x * (1.0f - y))
        + (float)v11 * (x * y) + (float)v01 * ((1.0f - x) * y);
    return (int)value;
}
}

int CollisionInterface::CollisionInterface_v01(CollisionPair* pair) { return 0; }
void CollisionInterface::CollisionInterface_v02(int report, Touch* touch) {}
CollisionInterface* CollisionInterface::CollisionInterface_v03() { return 0; }
void* SingleShapeInterface::CollisionInterface_v00() { return shape; }

// Destructor of PooledListChunk: deletes the contacts that belong to the list. It is not written as ~PooledListChunk
// because an inline ~PooledObject, which it needs, would leave a second copy of that destructor in this file.
extern "C" void PooledListChunk__dtor(PooledListChunk* self, int flags)
{
    OFF(void*, self, 0x10) = lbl_80344E50;
    while (self->items) {
        Contact* c = self->items;
        if (c->owned) {
            self->items = c->next;
            if (c) PoolDelete(c);
        } else {
            self->items = c->next;
        }
    }
    OFF(void*, self, 0x10) = lbl_80344EA0;
    if (flags & 1) Heap_Delete(self);
}

CQueryXZ::~CQueryXZ() {}

// The empty virtuals of the modes. Init is not written as a member, that would put the vtable of the base class into this file.
extern "C" void AvatarMode__Init(AvatarMode* self) {}
void AvatarMode::TuningChanged() {}
int AvatarMode::AcceptsStart(Vec3f* pos, float heading) { return 0; }
void AvatarMode::Update(F32 dt) {}
void AvatarMode::Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power) {}
int AvatarMode::GetSaveSize() { return 0; }
int AvatarMode::Save(void* data, int save) { return 0; }

// The same of the states, Init first.
extern "C" void AvatarState__Init(AvatarState* self) {}
void AvatarState::TuningChanged() {}
void AvatarState::Place(Vec3f* pos, float heading) {}
void AvatarState::AvatarState_v03() {}
void AvatarState::AvatarState_v04() {}
void AvatarState::End() {}
void AvatarState::Think() {}
void AvatarState::BeginStep(F32 dt) {}
void AvatarState::EndStep(F32 dt) {}
void AvatarState::AfterSteps() {}
void AvatarState::AvatarState_v12() {}
void AvatarState::AvatarState_v13() {}
CollisionInterface* AvatarState::AvatarState_v14(CStageEntity* other) { return 0; }
int AvatarState::AvatarState_v15(CActor* other, Contact* contact, U32* mine, U32* theirs) { return 0; }
int AvatarState::AvatarState_v16(CActor* other, Contact* contact, int arg) { return lbl_80407090; }
int AvatarState::AvatarState_v17(CActor* other, Contact* contact) { return 0; }
void AvatarState::Touch(CActor* other, Contact* contact) {}
ActorInterface* AvatarState::AvatarState_v19() { return 0; }
void AvatarState::AvatarState_v20(int arg) {}
void AvatarState::HandleEvent(int id, void* data, CActor* sender) {}
int AvatarState::AvatarState_v22() { return 0; }
int AvatarState::AvatarState_v23() { return 0; }
int AvatarState::AvatarState_v24(int a, int b, int kind, int c, float d, float amount, U32* flags) { return 0; }
int AvatarState::GetSaveSize() { return 0; }
int AvatarState::Save(void* data, int save) { return 0; }
void AvatarState::AvatarState_v27() {}

void AvatarState_344D60::Begin()
{
    landed = 0;
    stopTime = gTime.prevTime + 5.0f;
}

void AvatarMode_344CE0::Place(Vec3f* pos, float heading) {}
void AvatarMode_344CE0::AvatarMode_v04() {}
void AvatarMode_344CE0::AvatarMode_v05() {}
AvatarState* AvatarMode_344CE0::Continue() { return &state; }

PooledObject::~PooledObject() {}
