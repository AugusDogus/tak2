// Sets up an Instance for a model, for a set of levels of detail or for a RenderEffect, and takes it down again.
#include "game/functions.h"
#include "game/light.h"
#include "game/model.h"
#include "game/texture.h"

// Type of the records of a model that hold the texture id of an animation instead of a pointer.
enum { kRecordTextureAnim = 1 };

extern "C" {
// With `clear` the instance and its info are zeroed first. Always 1.
int Instance__InitFromModel(const ModelRef* ref, Instance* inst, InstanceInfo* info, int clear) {
    Model* model;
    if (clear) {
        memset(inst, 0, sizeof(Instance));
        memset(info, 0, sizeof(InstanceInfo));
    }
    inst->info = info;
    inst->flags = 0;
    if (ref->lods) {
        inst->lods = ref->lods;
        inst->flags = kInstanceLods;
    } else {
        inst->model = ref->model;
    }
    inst->fadeDistance = 0.0f;
    inst->info->unk_00 = 0;
    inst->alpha = 1.0f;
    model = inst->GetModel(0.0f);
    if (model->flags & kModelTransparent) inst->flags |= kInstanceTransparent;
    strncpy(inst->info->name, model->name, sizeof(inst->info->name));
    RenderInstance__AllocInstanceData(inst);
    inst->info->linked = 0;
    inst->info->actor = 0;
    for (int i = 0; i < 2; i++) inst->info->unk_04[i] = 0;
    inst->mtx.SetIdentity();
    model = Instance__GetModelAtLevel(inst, 0);
    inst->Bounds() = model->Bounds();
    inst->box = model->box;
    inst->textureAnim = 0;
    if (model->textures) {
        int record = (int)Database__FindRecord(model, kRecordTextureAnim, 0, 0, 0, 0, 0, 0);
        if (record) {
            U16 id = record;
            TextureAnimFile* file;
            for (file = model->textures->anims.head; file; file = file->next) {
                if (file->target.id == id) break;
            }
            if (file) {
                inst->textureAnim = (TextureAnim*)TextureAnim__Create(model->textures, file, 0, 0x7FFF);
                if (inst->textureAnim) {
                    inst->textureAnim->timeLeft = 0;
                    int frameTime = file->frameTime;
                    inst->textureAnim->frameTime = frameTime;
                }
            }
        }
    }
    inst->lights = new LightSet;
    // For a set of levels of detail this reads the flags out of the LodSet.
    if (inst->model->flags & kModelLit) {
        inst->lightMask |= kLightMask_Lit | kLightMask_Ambient | kLightMask_Directional;
        inst->lightScale = 1.0f;
    }
    return 1;
}

// The same for an instance that draws an effect.
int Instance__InitFromEffect(RenderEffect* effect, Instance* inst, InstanceInfo* info, int clear) {
    if (clear) {
        memset(inst, 0, sizeof(Instance));
        memset(info, 0, sizeof(InstanceInfo));
    }
    inst->flags = 0;
    inst->state |= kInstanceEffect;
    inst->info = info;
    inst->effect = effect;
    inst->info->unk_00 = 0;
    inst->alpha = 1.0f;
    inst->flags |= kInstanceTransparent;
    effect->GetName(inst);
    RenderInstance__AllocInstanceData(inst);
    inst->info->linked = 0;
    inst->info->actor = 0;
    for (int i = 0; i < 2; i++) inst->info->unk_04[i] = 0;
    inst->mtx.SetIdentity();
    effect->InitBounds(inst);
    return 1;
}

// Frees what the instance owns, not the instance itself.
int Instance__Release(Instance* inst) {
    RenderInstance__FreeSkeleton(inst);
    RenderInstance__ReleaseRuntimeData(inst);
    return 1;
}

// Dropped by the linker of the original, which kept its constants. The code is a guess, and so is the name.
void Instance__DroppedSetFadeDistance(Instance* inst, float distance) {
    if (distance < 0.0f) distance = 0.0f;
    if (distance > 2000.0f) distance = 2000.0f;
    inst->fadeDistance = distance;
}
}
