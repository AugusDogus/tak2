// The texture stage cache: the last value of every slot of the eight texture stages, like the render state cache.
#include "game/functions.h"
#include "game/gfx.h"

enum { kTextureStage_Unknown6 = 6 };     // slot whose value is only stored

S32 gTextureStageCount = 0;                    // number of texture stages
S32 gCurrentTextureStage = 0;                  // current texture stage
TextureStageState gTextureStageCache[8][kTextureStage_Count];
static S32 gUnusedStageData[4];                // no code uses it: the type is a guess

// Sets the number of stages and their defaults.
extern "C" void TextureStageState__Init()
{
    gTextureStageCount = 8;
    TextureStageState__MarkAllDirty();
    TextureStageState__ResetAll();
}

// Number of texture stages.
extern "C" int TextureStageState__GetStageCount() { return gTextureStageCount; }

// Current texture stage.
extern "C" int TextureStageState__GetCurrentStage() { return gCurrentTextureStage; }

// Sets a slot (TextureStageSlot) unless it is locked or already has the value. The stage becomes the current one.
extern "C" void TextureStageState__Change(int stage, int slot, int value)
{
    TextureStageState* state = &gTextureStageCache[stage][slot];
    if (state->locked) return;
    if (state->value == value && !state->dirty) return;
    if (gRenderStatesDeferred) RenderState__Flush();
    if (stage != gCurrentTextureStage) TextureStageState__SetCurrent(stage);
    switch (slot) {
    case kTextureStage_Enabled: TextureStageState__SetEnabled(stage, value); break;
    case kTextureStage_Texture: TextureStageState__SetTexture(stage, value); break;
    case kTextureStage_TevMode: TextureStageState__SetTevMode(stage, value); break;
    case kTextureStage_WrapS: TextureStageState__SetWrapS(stage, value); break;
    case kTextureStage_WrapT: TextureStageState__SetWrapT(stage, value); break;
    case kTextureStage_Filter: TextureStageState__SetFilter(stage, value); break;
    case kTextureStage_Unknown6: TextureStageState__SetSlot6(stage, value); break;
    }
}

// Sets all slots of a stage but the last. Another texture has its own wrap modes and filter, so these are set again.
extern "C" void TextureStageState__SetupStage(int stage, int enabled, int texture, int tevMode, int wrapS, int wrapT, int filter)
{
    if (stage >= TextureStageState__GetStageCount()) return;
    TextureStageState__Change(stage, kTextureStage_Enabled, enabled);
    if (texture != TextureStageState__Get(stage, kTextureStage_Texture)) {
        TextureStageState__MarkDirty(stage, kTextureStage_WrapS);
        TextureStageState__MarkDirty(stage, kTextureStage_WrapT);
        TextureStageState__MarkDirty(stage, kTextureStage_Filter);
    }
    TextureStageState__Change(stage, kTextureStage_Texture, texture);
    TextureStageState__Change(stage, kTextureStage_WrapS, wrapS);
    TextureStageState__Change(stage, kTextureStage_WrapT, wrapT);
    TextureStageState__Change(stage, kTextureStage_TevMode, tevMode);
    TextureStageState__Change(stage, kTextureStage_Filter, filter);
}

// Makes a stage the current one.
extern "C" void TextureStageState__SelectStage(int stage)
{
    if (stage != gCurrentTextureStage) TextureStageState__SetCurrent(stage);
}

// Makes the next change of a slot count even if the value is the same. Locked slots are left alone.
extern "C" void TextureStageState__MarkDirty(int stage, int slot)
{
    TextureStageState* state = &gTextureStageCache[stage][slot];
    if (!state->locked) state->dirty = 1;
}

// Marks all slots of all stages dirty.
extern "C" void TextureStageState__MarkAllDirty()
{
    for (int stage = 0; stage < TextureStageState__GetStageCount(); stage++)
        for (int slot = 0; slot < kTextureStage_Count; slot++) TextureStageState__MarkDirty(stage, slot);
}

// Switches all stages off.
extern "C" void TextureStageState__ResetAll()
{
    for (int stage = 0; stage < TextureStageState__GetStageCount(); stage++) {
        TextureStageState__SetupStage(stage, 0, 0, 0, 0, 0, 0);
        TextureStageState__Change(stage, kTextureStage_Unknown6, 0);
    }
}

// Value of a slot.
extern "C" int TextureStageState__Get(int stage, int slot)
{
    TextureStageState* state = &gTextureStageCache[stage][slot];
    return state->value;
}

// Stores the value of a slot in the cache.
extern "C" void TextureStageState__Store(int stage, int slot, int value)
{
    TextureStageState* state = &gTextureStageCache[stage][slot];
    state->value = value;
    state->dirty = 0;
    RenderState__OnChanged();
}

// Locks a slot: changes are ignored until it is unlocked.
extern "C" void TextureStageState__Lock(int stage, int slot) { gTextureStageCache[stage][slot].locked = 1; }

// Unlocks a slot.
extern "C" void TextureStageState__Unlock(int stage, int slot) { gTextureStageCache[stage][slot].locked = 0; }

// Unlocks all slots of all stages.
extern "C" void TextureStageState__UnlockAll()
{
    for (int stage = 0; stage < TextureStageState__GetStageCount(); stage++)
        for (int slot = 0; slot < kTextureStage_Count; slot++) TextureStageState__Unlock(stage, slot);
}
