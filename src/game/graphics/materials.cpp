// Materials of a database file: loading the table, texture ids of the layers, and how the layers are combined and split into passes.
#define OWNS_802B81D8
#include "game/functions.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/texture.h"

// Values of MaterialStage::tevMode. "Below" is the colour of the layer before, or the vertex colour for the first one.
enum TevMode {
    kTev_Decal = 1,             // over the colour below, by the alpha of the texture
    kTev_Replace = 2,
    kTev_Modulate = 3,          // times the colour below
    kTev_BlendKonst = 4,        // over the colour below, by a constant alpha
    kTev_ReplaceKonst = 5       // replaces the colour, the alpha is constant
};

enum {
    kStage_Multiply = 1,        // multiplied with the layers below
    kStage_Unk04 = 4,           // tested here, but both ways lead to the same
    kStage_Unk80 = 0x80         // set here, no reader known
};

extern "C" {
TextureSet* GetNewestTextureSet() asm("TextureMgr__GetCurrentSet");

void MaterialDef__SetupStages(Material* material, int resolveTextures);
void MaterialDef__SetupStagesKeepBlend(Material* material);
void MaterialDef__ResolveStageTextures(Material* material);

// Loader of the chunks of type 0x67, a table of materials. They use the textures of the set that was loaded last.
int Database__LoadChunk103(DatabaseTable* table, DatabaseChunk* chunk, void** out, void** size)
{
    Database__FixupPointerArray(table);
    for (unsigned short i = 0; i < table->count; i++) MaterialDef__SetupStages((Material*)dblGetItem(table, i), 1);
    lbl_803DAE68.unk_40 = (int)table;
    TextureSet* set = GetNewestTextureSet();
    if (set) set->unk_48 = (int)table;
    chunk->flags &= ~kChunkDiscard;
    *out = table;
    *size = (void*)chunk->size;
    return 1;
}

// Makes a material table the current one.
void TextureMgr__SetMaterialTable(DatabaseTable* table) { lbl_803DAE68.unk_40 = (int)table; }

// Remembers the current material table and texture set; called when the database of a world is loaded.
void TextureMgr__RememberLevelSets()
{
    TextureSet* set = GetNewestTextureSet();
    TextureMgr* mgr = &lbl_803DAE68;
    int materials = mgr->unk_40;
    mgr->unk_48 = set;
    mgr->unk_44 = materials;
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
        stage->flags |= kStage_Unk80;
        if (stage->flags & kMaterialStage_Environment) {
            if (firstPass || !passStart) stage->tevMode = kTev_BlendKonst;
            else stage->tevMode = kTev_ReplaceKonst;
        } else if (stage->flags & kStage_Multiply) {
            if (firstPass && passStart) stage->tevMode = kTev_Modulate;
            else if (!firstPass && passStart) {
                stage->tevMode = kTev_Replace;
                stage->blendMode = kBlend_Multiply;
            } else stage->tevMode = kTev_Modulate;
        } else {
            if (firstPass && passStart) {
                if (stage->flags & kStage_Unk04) stage->tevMode = kTev_Modulate;
                else stage->tevMode = kTev_Modulate;
            } else if (firstPass && !passStart) stage->tevMode = kTev_Decal;
            else if (!firstPass && passStart) stage->tevMode = kTev_Replace;
            else stage->tevMode = kTev_Decal;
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
// unless it is multiplied, or blended by alpha and also has kStage_Multiply or is an environment map.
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
                if (second->flags & (kStage_Multiply | kMaterialStage_Environment)) break;
            default:
                passSize = 1;
                break;
            }
        }
        if (passSize > 1) material->stages[0].flags |= kStage_Unk80;
    }
    MaterialStage* stage = material->stages;
    for (int i = 0; i < material->count; i++, stage++) {
        if (i == 0) {
            switch (stage->flags & (kStage_Multiply | kMaterialStage_Environment)) {
            case 0: stage->tevMode = kTev_Modulate; break;
            case kStage_Multiply: stage->tevMode = kTev_Modulate; break;
            case kMaterialStage_Environment: stage->tevMode = kTev_BlendKonst; break;
            default: stage->tevMode = kTev_Modulate; break;
            }
        } else if (inPass == 0) {
            switch (stage->flags & (kStage_Multiply | kMaterialStage_Environment)) {
            case 0: stage->tevMode = kTev_Modulate; break;
            case kStage_Multiply: stage->tevMode = kTev_Replace; break;
            case kMaterialStage_Environment: stage->tevMode = kTev_ReplaceKonst; break;
            default: stage->tevMode = kTev_Modulate; break;
            }
        } else {
            switch (stage->flags & (kStage_Multiply | kMaterialStage_Environment)) {
            case 0: stage->tevMode = kTev_Modulate; break;
            case kStage_Multiply: stage->tevMode = kTev_Modulate; break;
            case kMaterialStage_Environment: stage->tevMode = kTev_BlendKonst; break;
            default: stage->tevMode = kTev_Modulate; break;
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
            stage->texture = lbl_803DAE68.defaultTexture;
        else
            stage->texture = TextureSet__GetTexture(GetNewestTextureSet(), (S16)stage->texture);
    }
}
}
