// The texture stage cache: the last value of every slot of the eight texture stages, like the render state cache.
#define OWNS_802B18E0
#include "game/functions.h"
#include "game/gfx.h"

enum { kTextureStage_Unknown6 = 6 };     // only stored

extern "C" {
extern S32 lbl_80405854;                 // number of texture stages

void RenderState__Flush();
void fn_802B20BC();
int TextureStageState__GetStageCount();
void TextureStageState__Change(int stage, int slot, int value);
void TextureStageState__MarkDirty(int stage, int slot);
void TextureStageState__MarkAllDirty();
void TextureStageState__ResetAll();
int TextureStageState__Get(int stage, int slot);
void TextureStageState__Unlock(int stage, int slot);
}

// Sets the number of stages and their defaults.
extern "C" void TextureStageState__Init()
{
    lbl_80405854 = 8;
    TextureStageState__MarkAllDirty();
    TextureStageState__ResetAll();
}

// Number of texture stages.
extern "C" int TextureStageState__GetStageCount() { return lbl_80405854; }

// Current texture stage.
extern "C" int TextureStageState__GetCurrentStage() { return lbl_80405858; }

// Sets a slot (TextureStageSlot) unless it is locked or already has the value. The stage becomes the current one.
extern "C" void TextureStageState__Change(int stage, int slot, int value)
{
    TextureStageState* state = &lbl_803DABB8[stage][slot];
    if (state->locked) return;
    if (state->value == value && !state->dirty) return;
    if (lbl_80405848) RenderState__Flush();
    if (stage != lbl_80405858) TextureStageState__SetCurrent(stage);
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
    if (stage != lbl_80405858) TextureStageState__SetCurrent(stage);
}

// Makes the next change of a slot count even if the value is the same. Locked slots are left alone.
extern "C" void TextureStageState__MarkDirty(int stage, int slot)
{
    TextureStageState* state = &lbl_803DABB8[stage][slot];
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
    TextureStageState* state = &lbl_803DABB8[stage][slot];
    return state->value;
}

// Stores the value of a slot in the cache.
extern "C" void TextureStageState__Store(int stage, int slot, int value)
{
    TextureStageState* state = &lbl_803DABB8[stage][slot];
    state->value = value;
    state->dirty = 0;
    fn_802B20BC();
}

// Locks a slot: changes are ignored until it is unlocked.
extern "C" void TextureStageState__Lock(int stage, int slot) { lbl_803DABB8[stage][slot].locked = 1; }

// Unlocks a slot.
extern "C" void TextureStageState__Unlock(int stage, int slot) { lbl_803DABB8[stage][slot].locked = 0; }

// Unlocks all slots of all stages.
extern "C" void TextureStageState__UnlockAll()
{
    for (int stage = 0; stage < TextureStageState__GetStageCount(); stage++)
        for (int slot = 0; slot < kTextureStage_Count; slot++) TextureStageState__Unlock(stage, slot);
}
