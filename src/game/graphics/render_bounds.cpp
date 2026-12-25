// RenderBounds and RenderNode, the bases of the render effects with bounds of their own, and small members of other
// effects that the game's source had inline in its headers.
#include "game/functions.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/light.h"
#include "game/surface_pairs.h"

inline RenderEffect::~RenderEffect() {}
inline RenderBounds::~RenderBounds() {}

extern "C" {
extern F32 gTireTrackInvSegmentLength;            // 1 / distance between two pairs of points of a tire track
extern F32 kTireTrackPairStep;            // 1 / 15, a piece of track has 16 pairs
extern F32 gTireTrackPairV[];          // v at each pair of a piece
}

Aabb* RenderBounds::GetBox() { return &box; }

// RenderBounds::GetName. As a member it would bring a vtable of RenderBounds, which the game does not have.
extern "C" void RenderBounds__GetName(RenderBounds* self, Instance* inst) { strncpy(inst->info->name, self->name, sizeof(self->name)); }

// Moves the sphere to the place of the instance and puts the box around it.
void RenderBounds::UpdateBounds(Instance* inst)
{
    inst->center = inst->mtx.Transform(center);
    inst->box.lo = inst->center - inst->radius;
    inst->box.hi = inst->center + inst->radius;
}

void RenderBounds::UpdateBoundsScaled(Instance* inst, float scale)
{
    inst->radius = radius * scale;
    UpdateBounds(inst);
}

// Bounds of the instance from the box; the sphere goes around the box.
void RenderBounds::InitBounds(Instance* inst)
{
    AABB__Transform(&box, &inst->box, &inst->mtx);
    inst->center = AABB__GetCenter(&inst->box);
    inst->radius = (inst->center - inst->box.lo).Length();
}

RenderNode::~RenderNode()
{
    SceneMgr__DetachInstance(instance, 0);
    MemFree(instance);
    MemFree(instanceInfo);
}

extern "C" {
// Sets the bounds of an instance from its effect, or from the box of its nearest model.
void Instance__InitBounds(Instance* self)
{
    if (self->state & kInstanceEffect) {
        self->effect->InitBounds(self);
    } else {
        Model* model = self->Lod(0.0f);
        if (model) {
            AABB__Transform(&model->box, &self->box, &self->mtx);
            self->center = AABB__GetCenter(&self->box);
            self->radius = (self->center - self->box.lo).Length();
        }
    }
}

// RecordTableBase::GetTypeName and GetVersion of the table of particles for collisions
const char* CollPartRecord__GetTypeName(void* self) { return "CollPart"; }
int CollPartRecord__GetVersion(void* self) { return 1; }
}

LevelObject::~LevelObject() {}

void LevelObject::Draw(const Mtx44& view) {}

extern "C" {
float Clampf(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

// Writes a pair of points of a tire track, the vertices index and index + 1. length: distance from the last full pair.
void TireTrackEffect__SetPair(TireTrackEffect* self, int index, Vec3f* left, Vec3f* right, float length)
{
    VertexBufferRef__BeginWrite(&self->vertices);
    self->vertices.SetColor(index, self->color);
    self->vertices.SetColor(index + 1, self->color);
    self->vertices.SetPos(index, *left);
    self->vertices.SetPos(index + 1, *right);
    Vec2f a, b;
    a.x = 1.0f;
    b.x = 0.0f;
    a.y = length * gTireTrackInvSegmentLength * kTireTrackPairStep + gTireTrackPairV[index >> 1];
    b.y = a.x;
    self->vertices.SetTexCoord(index, a);
    self->vertices.SetTexCoord(index + 1, b);
    VertexBufferRef__Flush(&self->vertices);
}
}
