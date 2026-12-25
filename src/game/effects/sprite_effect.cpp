// SpriteEffect: three layers of sprites on the surface of a water pool, with the settings of a file watere%d.var.
#include "game/functions.h"
#include "game/effect.h"
#include "game/tuning.h"
#include "game/variables.h"
#include "game/water.h"

// Settings of a SpriteEffect, file watere%d.var. The names in the file are "Sprite0_TextureIndex" and so on.
class SpriteEffectVars : public TuningTable {
public:
    SpriteEffectSettings values;// 0x24

    SpriteEffectSettings* Settings() { return &values; }

    // slot 0 is the destructor that the compiler makes
    virtual void HandleEvent(int id, void* data, CActor* sender);       // slot 1
    virtual void Register();                                            // slot 2
    virtual int GetDataSize();                                          // slot 3
};
SIZE_CHECK(SpriteEffectVars, 0x114);

// The settings with this name; they are created and loaded if there are none yet.
static inline SpriteEffectVars* FindSettings(TuningTableList* tables, const char* name, const char* extension)
{
    SpriteEffectVars* table = (SpriteEffectVars*)TuningTableList__FindByName(tables, name, sizeof(SpriteEffectSettings));
    if (!table) {
        table = new SpriteEffectVars;
        TuningTable__Load(table, name, extension);
        TuningTableList__Add(tables, table);
    }
    return table;
}

// The last argument is not used: the extension of the file is always "var".
SpriteEffect::SpriteEffect(const char* name, const char*) { settings = FindSettings(gTuning, name, "var")->Settings(); }

SpriteEffect::~SpriteEffect() {}

extern "C" {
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
            WaterRipple* ripple = WaterRipple__ctor((WaterRipple*)operator new(sizeof(WaterRipple)), (U16)self->settings->layers[l].TextureIndex, &at,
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
    static char text[100];
    sprintf(text, "Sprite%d_%s", layer, name);
    return text;
}
}

inline void SpriteEffectVars::Register()
{
#define NAME(field) SpriteEffectVars__LayerFieldName(field, i)
    for (int i = 0; i < 3; i++) {
        DataVarInt(this, &values.layers[i].TextureIndex, NAME("TextureIndex"), 0, 1, 10, -1);
        DataVarInt(this, &values.layers[i].Count, NAME("Count"), 0, 1, 10, -1);
        TuningTable__AddFloat(this, &values.layers[i].RandRadius, NAME("RandRadius"), 0.0f, 0.0f, 3.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].Duration, NAME("Duration"), 1.0f, 0.0f, 2.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].ScaleAttackTime, NAME("ScaleAttackTime"), 0.0f, 0.0f, 1.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].ScaleSustainTime, NAME("ScaleSustainTime"), 1.0f, 0.0f, 1.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].InitialScale, NAME("InitialScale"), 0.0f, 0.0f, 0.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].SustainScale, NAME("SustainScale"), 0.0f, 0.0f, 1.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].FinalScale, NAME("FinalScale"), 0.0f, 0.0f, 0.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].AlphaAttackTime, NAME("AlphaAttackTime"), 0.0f, 0.0f, 1.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].AlphaSustainTime, NAME("AlphaSustainTime"), 1.0f, 0.0f, 1.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].InitialAlpha, NAME("InitialAlpha"), 1.0f, 0.0f, 1.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].SustainAlpha, NAME("SustainAlpha"), 1.0f, 0.0f, 1.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].FinalAlpha, NAME("FinalAlpha"), 1.0f, 0.0f, 1.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].VelAdj, NAME("VelAdj"), 0.0f, -1.0f, 1.0f, -1);
        DataVarInt(this, &values.layers[i].AlphaBlendFunc, NAME("AlphaBlendFunc"), 1, 10, 1, -1);
        TuningTable__AddFloat(this, &values.layers[i].InitialRotation, NAME("InitialRotation"), 0.0f, -180.0f, 180.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].InitialRotationRandomness, NAME("InitialRotationRandomness"), 180.0f, 0.0f, 180.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].RotationSpeed, NAME("RotationSpeed"), 0.0f, -720.0f, 720.0f, -1);
        TuningTable__AddFloat(this, &values.layers[i].RotationSpeedRandomness, NAME("RotationSpeedRandomness"), 0.0f, 0.0f, 720.0f, -1);
    }
#undef NAME
}

inline void SpriteEffectVars::HandleEvent(int id, void* data, CActor* sender) {}

inline int SpriteEffectVars::GetDataSize() { return sizeof(values); }
