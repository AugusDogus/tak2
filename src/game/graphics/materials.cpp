// Materials of a database file: loading the table, texture ids of the layers, and how the layers are combined and split into passes.
#include "game/functions.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/texture.h"

extern "C" {
// Whether the name of a texture is one of an environment map. Lost in the link, because nothing calls it: the names are retail's, the
// code is a guess.
int MaterialDef__Dropped1(const char* name)
{
    return !strcmp(name, "environ") || !strcmp(name, "env??") || !strcmp(name, "ref?");
}

// Loader of the chunks of type 0x67, a table of materials. They use the textures of the set that was loaded last.
int Database__LoadMaterials(DatabaseTable* table, DatabaseChunk* chunk, DatabaseTable** out, S32* size)
{
    Database__FixupPointerArray(table);
    for (unsigned short i = 0; i < table->count; i++) MaterialDef__SetupStages((Material*)dblGetItem(table, i), 1);
    gTextureMgr.materials = table;
    TextureSet* set = TextureMgr__GetCurrentSet();
    if (set) set->materials = table;
    chunk->flags &= ~kChunkDiscard;
    *out = table;
    *size = chunk->size;
    return 1;
}

// Makes a material table the current one.
void TextureMgr__SetMaterialTable(DatabaseTable* table) { gTextureMgr.materials = table; }

// Remembers the current material table and texture set; called when the database of a world is loaded.
void TextureMgr__RememberLevelSets()
{
    TextureSet* set = TextureMgr__GetCurrentSet();
    TextureMgr* mgr = &gTextureMgr;
    DatabaseTable* materials = mgr->materials;
    mgr->levelSet = set;
    mgr->levelMaterials = materials;
}

// Chooses how the layers of a material are combined. The first pass takes as many layers as there are texture stages, every
// further layer is a pass of its own. A material that comes with blend modes keeps them (MaterialDef__SetupStagesKeepBlend).
void MaterialDef__SetupStages(Material* material, int resolveTextures)
{
    if (resolveTextures) MaterialDef__ResolveStageTextures(material);
    if (!material->count) return;
    if (material->stages[0].blendMode) {
        MaterialDef__SetupStagesKeepBlend(material);
        return;
    }
    int passEnd = TextureStageState__GetStageCount();
    int firstPass = 1;
    int passStart = 1;
    MaterialStage* stage = material->stages;
    for (int i = 0; i < material->count; i++, stage++) {
        stage->blendMode = kBlend_Alpha;
        stage->flags |= kMaterialStage_Unk80;
        if (stage->flags & kMaterialStage_Environment) {
            if (firstPass || !passStart) stage->tevMode = kTevMode_Interpolate;
            else stage->tevMode = kTevMode_ConstantAlpha;
        } else if (stage->flags & kMaterialStage_Multiply) {
            if (firstPass && passStart) stage->tevMode = kTevMode_Modulate;
            else if (!firstPass && passStart) {
                stage->tevMode = kTevMode_Replace;
                stage->blendMode = kBlend_Multiply;
            } else stage->tevMode = kTevMode_Modulate;
        } else {
            if (firstPass && passStart) {
                if (stage->flags & kMaterialStage_Unk04) stage->tevMode = kTevMode_Modulate;
                else stage->tevMode = kTevMode_Modulate;
            } else if (firstPass && !passStart) stage->tevMode = kTevMode_Decal;
            else if (!firstPass && passStart) stage->tevMode = kTevMode_Replace;
            else stage->tevMode = kTevMode_Decal;
        }
        int next = i + 1;
        if (next == passEnd) {
            firstPass = 0;
            passStart = 1;
            passEnd = next + 1;
        } else {
            passStart = 0;
        }
    }
}

// The same for a material whose blend modes are given: only the TEV modes are chosen. The second layer needs a pass of its own
// unless it is multiplied, or blended by alpha and also has kMaterialStage_Multiply or is an environment map.
void MaterialDef__SetupStagesKeepBlend(Material* material)
{
    int passSize = Min(TextureStageState__GetStageCount(), material->count);
    int inPass = 0;
    if (passSize > 1) {
        if (material->count > 1) {
            MaterialStage* second = &material->stages[1];
            switch (second->blendMode) {
            case kBlend_Multiply:
                break;
            case kBlend_Alpha:
                if (second->flags & (kMaterialStage_Multiply | kMaterialStage_Environment)) break;
            default:
                passSize = 1;
                break;
            }
        }
        if (passSize > 1) material->stages[0].flags |= kMaterialStage_Unk80;
    }
    MaterialStage* stage = material->stages;
    for (int i = 0; i < material->count; i++, stage++) {
        if (i == 0) {
            switch (stage->flags & (kMaterialStage_Multiply | kMaterialStage_Environment)) {
            case 0: stage->tevMode = kTevMode_Modulate; break;
            case kMaterialStage_Multiply: stage->tevMode = kTevMode_Modulate; break;
            case kMaterialStage_Environment: stage->tevMode = kTevMode_Interpolate; break;
            default: stage->tevMode = kTevMode_Modulate; break;
            }
        } else if (inPass == 0) {
            switch (stage->flags & (kMaterialStage_Multiply | kMaterialStage_Environment)) {
            case 0: stage->tevMode = kTevMode_Modulate; break;
            case kMaterialStage_Multiply: stage->tevMode = kTevMode_Replace; break;
            case kMaterialStage_Environment: stage->tevMode = kTevMode_ConstantAlpha; break;
            default: stage->tevMode = kTevMode_Modulate; break;
            }
        } else {
            switch (stage->flags & (kMaterialStage_Multiply | kMaterialStage_Environment)) {
            case 0: stage->tevMode = kTevMode_Modulate; break;
            case kMaterialStage_Multiply: stage->tevMode = kTevMode_Modulate; break;
            case kMaterialStage_Environment: stage->tevMode = kTevMode_Interpolate; break;
            default: stage->tevMode = kTevMode_Modulate; break;
            }
        }
        inPass++;
        if (inPass == passSize) {
            inPass = 0;
            passSize = 1;
        }
    }
}

// Turns the texture indices of the layers into ids of the newest texture set.
void MaterialDef__ResolveStageTextures(Material* material)
{
    MaterialStage* stage = material->stages;
    for (int i = 0; i < material->count; i++, stage++) {
        if (stage->flags & kMaterialStage_DefaultTexture)
            stage->texture = gTextureMgr.defaultTexture;
        else
            stage->texture = TextureSet__GetTexture(TextureMgr__GetCurrentSet(), (S16)stage->texture);
    }
}
}
