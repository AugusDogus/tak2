#ifndef GAME_INLINE_RENDER_EFFECT_H
#define GAME_INLINE_RENDER_EFFECT_H
#include "game/functions.h"
#include "game/gfx.h"

inline RenderEffect::~RenderEffect() {}
// Clears the name of the instance: an effect without a name of its own.
inline void RenderEffect::GetName(Instance* inst) { inst->info->name[0] = 0; }

inline RenderBounds::~RenderBounds() {}
inline Aabb* RenderBounds::GetBox() { return &box; }
inline void RenderBounds::GetName(Instance* inst) { strncpy(inst->info->name, name, sizeof(name)); }

// Moves the sphere to the place of the instance and puts the box around it.
inline void RenderBounds::UpdateBounds(Instance* inst)
{
    inst->center = inst->mtx.Transform(center);
    inst->box.lo = inst->center - inst->radius;
    inst->box.hi = inst->center + inst->radius;
}

inline void RenderBounds::UpdateBoundsScaled(Instance* inst, float scale)
{
    inst->radius = radius * scale;
    UpdateBounds(inst);
}

// Bounds of the instance from the box; the sphere goes around the box.
inline void RenderBounds::InitBounds(Instance* inst)
{
    AABB__Transform(&box, &inst->box, &inst->mtx);
    inst->center = AABB__GetCenter(&inst->box);
    inst->radius = (inst->center - inst->box.lo).Length();
}

// The bounds are large enough to be always visible.
inline RenderNode::RenderNode(const char* n)
{
    instance = (Instance*)MemAlloc(sizeof(Instance), 8);
    instanceInfo = (InstanceInfo*)MemAlloc(sizeof(InstanceInfo), 8);
    Vec3f& lo = box.lo;
    int end = 0;
    strncpy(name, n, sizeof(name) - 1);
    name[sizeof(name) - 1] = end;
    center.Set(0.0f, 0.0f, 0.0f);
    radius = 100000.0f;
    lo = center - radius;
    box.hi = center + radius;
    Instance__InitFromEffect(this, instance, instanceInfo, 1);
    instance->flags |= 0x1408;
    instance->state |= 1;
    instance->mtx.SetIdentity();
    Instance__InitBounds(instance);
    SceneMgr__AttachInstance(instance, 0, 0);
}
inline RenderNode::~RenderNode()
{
    SceneMgr__DetachInstance(instance, 0);
    MemFree(instance);
    MemFree(instanceInfo);
}

// Sets the bounds of an instance from its effect, or from the box of its nearest model.
extern "C" inline void Instance__InitBounds(Instance* self)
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

#endif
