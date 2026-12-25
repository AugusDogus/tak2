// SpriteEffect: three layers of sprites on the surface of a water pool, with the settings of a file watere%d.var.
#define OWNS_8030531C
#include "game/functions.h"
#include "game/effect.h"
#include "game/variables.h"
#include "game/water.h"

extern "C" {
extern char lbl_803E0290[];             // the text that SpriteEffectVars__LayerFieldName returns

// Constructor of WaterRipple. The times are seconds, the angles degrees; growTime, shrinkTime and so on are lengths.
WaterRipple* NewRipple(void* memory, int texture, const Vec3f* pos, float life, float angle, float angleVar, float spin,
                       float spinVar, float growTime, float sustainTime, float size0, U32 blendMode, float size1, float size2,
                       float fadeInTime, float alphaSustainTime, float alpha0, float alpha1, float alpha2) asm("WaterRipple__ctor");
}

// The settings with this name; they are created and loaded if there are none yet.
static inline SpriteEffectVars* FindSettings(TuningTableList* tables, const char* name, const char* extension)
{
    SpriteEffectVars* table = (SpriteEffectVars*)TuningTable__FindByName(tables, name, sizeof(SpriteEffectSettings));
    if (!table) {
        table = new SpriteEffectVars;
        TuningTable__Load(table, name, extension);
        TuningTableList__Add(tables, table);
    }
    return table;
}

extern "C" {
// Constructor
SpriteEffect* SpriteEffect__ctor(SpriteEffect* self, const char* name)
{
    self->settings = FindSettings(gTuning, name, "var")->Settings();
    return self;
}

// Destructor
void SpriteEffect__dtor(SpriteEffect* self, int flags)
{
    if (flags & 1) delete self;
}

// Starts the sprites of all layers in a water pool: at pos, moved at random within RandRadius and by dir * VelAdj.
void SpriteEffect__Spawn(SpriteEffect* self, int poolIndex, Vec3f* pos, Vec3f* dir)
{
    WaterPool* pool = gSplashes->pools.At(poolIndex);
    for (int l = 0; l <= 2; l++) {
        if (self->settings->layers[l].Count == 0) continue;
        for (int i = 0; i < self->settings->layers[l].Count; i++) {
            float dx = Random__Float();
            float dz = Random__Float();
            dx -= 0.5f;
            dz -= 0.5f;
            dx *= self->settings->layers[l].RandRadius * 2.0f;
            dz *= self->settings->layers[l].RandRadius * 2.0f;
            if (rand() & 0x1000) dx = -dx;
            if (rand() & 0x1000) dz = -dz;
            dir->Length();      // not used
            Vec3f move = *dir * self->settings->layers[l].VelAdj;
            Vec3f at = *pos;
            const Vec3f& m = move;
            at.x = at.x + dx + m.x;
            at.z = at.z + dz + m.z;
            WaterRipple* ripple = NewRipple(operator new(sizeof(WaterRipple)), (U16)self->settings->layers[l].TextureIndex, &at,
                self->settings->layers[l].Duration,
                self->settings->layers[l].InitialRotation, self->settings->layers[l].InitialRotationRandomness,
                self->settings->layers[l].RotationSpeed, self->settings->layers[l].RotationSpeedRandomness,
                self->settings->layers[l].ScaleAttackTime * self->settings->layers[l].Duration,
                self->settings->layers[l].ScaleSustainTime * self->settings->layers[l].Duration,
                self->settings->layers[l].InitialScale, self->settings->layers[l].AlphaBlendFunc,
                self->settings->layers[l].SustainScale, self->settings->layers[l].FinalScale,
                self->settings->layers[l].AlphaAttackTime * self->settings->layers[l].Duration,
                self->settings->layers[l].AlphaSustainTime * self->settings->layers[l].Duration,
                self->settings->layers[l].InitialAlpha, self->settings->layers[l].SustainAlpha,
                self->settings->layers[l].FinalAlpha);
            WaterPool__AddRipple(pool, ripple);
        }
    }
}

// Name of a setting of one layer. The text is valid until the next call.
char* SpriteEffectVars__LayerFieldName(const char* name, int layer)
{
    sprintf(lbl_803E0290, "Sprite%d_%s", layer, name);
    return lbl_803E0290;
}
}
