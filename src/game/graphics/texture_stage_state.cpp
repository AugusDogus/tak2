// The texture stage cache: the last value of every slot of the eight texture stages, like the render state cache.
#define OWNS_802B18E0
#include "game/functions.h"
#include "game/gfx.h"

enum { kTextureStage_Unknown6 = 6 };     // only stored

extern "C" {
extern S32 lbl_80405854;                 // number of texture stages

void fn_802B1C94();
void fn_802B20BC();
int fn_802B2174();
void TextureStageState__Change(int stage, int slot, int value);
void TextureStageState__MarkDirty(int stage, int slot);
void fn_802B23FC();
void TextureStageState__ResetAll();
int fn_802B24C4(int stage, int slot);
void fn_802B2548(int stage, int slot);
}

// Sets the number of stages and their defaults.
extern "C" void fn_802B2148()
{
    lbl_80405854 = 8;
    fn_802B23FC();
    TextureStageState__ResetAll();
}

// Number of texture stages.
extern "C" int fn_802B2174() { return lbl_80405854; }

// Current texture stage.
extern "C" int fn_802B217C() { return lbl_80405858; }

// Sets a slot (TextureStageSlot) unless it is locked or already has the value. The stage becomes the current one.
extern "C" void TextureStageState__Change(int stage, int slot, int value)
{
    TextureStageState* state = &lbl_803DABB8[stage][slot];
    if (state->locked) return;
    if (state->value == value && !state->dirty) return;
    if (lbl_80405848) fn_802B1C94();
    if (stage != lbl_80405858) fn_802C0A90(stage);
    switch (slot) {
    case kTextureStage_Enabled: fn_802C0A98(stage, value); break;
    case kTextureStage_Texture: fn_802C0AC0(stage, value); break;
    case kTextureStage_TevMode: fn_802C0B04(stage, value); break;
    case kTextureStage_WrapS: fn_802C0B2C(stage, value); break;
    case kTextureStage_WrapT: fn_802C0B54(stage, value); break;
    case kTextureStage_Filter: fn_802C0B7C(stage, value); break;
    case kTextureStage_Unknown6: fn_802C0BA4(stage, value); break;
    }
}

// Sets all slots of a stage but the last. Another texture has its own wrap modes and filter, so these are set again.
extern "C" void TextureStageState__SetupStage(int stage, int enabled, int texture, int tevMode, int wrapS, int wrapT, int filter)
{
    if (stage >= fn_802B2174()) return;
    TextureStageState__Change(stage, kTextureStage_Enabled, enabled);
    if (texture != fn_802B24C4(stage, kTextureStage_Texture)) {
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
extern "C" void fn_802B23A0(int stage)
{
    if (stage != lbl_80405858) fn_802C0A90(stage);
}

// Makes the next change of a slot count even if the value is the same. Locked slots are left alone.
extern "C" void TextureStageState__MarkDirty(int stage, int slot)
{
    TextureStageState* state = &lbl_803DABB8[stage][slot];
    if (!state->locked) state->dirty = 1;
}

// Marks all slots of all stages dirty.
extern "C" void fn_802B23FC()
{
    for (int stage = 0; stage < fn_802B2174(); stage++)
        for (int slot = 0; slot < kTextureStage_Count; slot++) TextureStageState__MarkDirty(stage, slot);
}

// Switches all stages off.
extern "C" void TextureStageState__ResetAll()
{
    for (int stage = 0; stage < fn_802B2174(); stage++) {
        TextureStageState__SetupStage(stage, 0, 0, 0, 0, 0, 0);
        TextureStageState__Change(stage, kTextureStage_Unknown6, 0);
    }
}

// Value of a slot.
extern "C" int fn_802B24C4(int stage, int slot)
{
    TextureStageState* state = &lbl_803DABB8[stage][slot];
    return state->value;
}

// Stores the value of a slot in the cache.
extern "C" void fn_802B24E0(int stage, int slot, int value)
{
    TextureStageState* state = &lbl_803DABB8[stage][slot];
    state->value = value;
    state->dirty = 0;
    fn_802B20BC();
}

// Locks a slot: changes are ignored until it is unlocked.
extern "C" void fn_802B2524(int stage, int slot) { lbl_803DABB8[stage][slot].locked = 1; }

// Unlocks a slot.
extern "C" void fn_802B2548(int stage, int slot) { lbl_803DABB8[stage][slot].locked = 0; }

// Unlocks all slots of all stages.
extern "C" void fn_802B256C()
{
    for (int stage = 0; stage < fn_802B2174(); stage++)
        for (int slot = 0; slot < kTextureStage_Count; slot++) fn_802B2548(stage, slot);
}
