#ifndef GAME_TUNING_H
#define GAME_TUNING_H
// Tuning tables of the game. The class names are descriptive, the fields have the names used in the files.
#include "game/check.h"
#include "game/devices.h"
#include "game/effect.h"
#include "game/variables.h"

// Sections PinzTVillageAI and NeedlzTVillageAI have the same values.
struct TVillageParameters {
    F32 RotateSpeed;
    F32 GetAmmoRunSpeed;
    F32 AmmoPickupDistSquared;
    S32 AmmoRefuel;
    F32 AttackRunSpeed;       // 0x10
    F32 AttackTimeout;
    F32 AttackThrowDist;
    F32 AttackThrowVel;
    F32 WeGotHitTimeout;      // 0x20
    F32 HeadSizeSpringK;
    F32 HeadSizeDampen;
    S32 HitsUntilDeath;
};
class PinzTVillageVars : public TuningTable {
public:
    TVillageParameters values; // 0x24

    virtual ~PinzTVillageVars();                                    // slot 0, 0x8002EBC4
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x8002F008
    virtual void Register();                                        // slot 2, 0x8002EBE4
    virtual int GetDataSize();                                      // slot 3, 0x8002F00C
};
class NeedlzTVillageVars : public TuningTable {
public:
    TVillageParameters values; // 0x24

    virtual ~NeedlzTVillageVars();                                  // slot 0, 0x8002EDE0
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x8002EFFC
    virtual void Register();                                        // slot 2, 0x8002EE00
    virtual int GetDataSize();                                      // slot 3, 0x8002F000
};
SIZE_CHECK(PinzTVillageVars, 0x54);
SIZE_CHECK(NeedlzTVillageVars, 0x54);

// Section RiverRunWoodies.
class RiverRunWoodyVars : public TuningTable {
public:
    RiverRunWoodyTuning values;   // 0x24

    virtual ~RiverRunWoodyVars();                                   // slot 0, 0x801849CC
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x80184DF0
    virtual void Register();                                        // slot 2, 0x801849EC
    virtual int GetDataSize();                                      // slot 3, 0x80184DF4
};
SIZE_CHECK(RiverRunWoodyVars, 0x68);

// Aim of a trampoline.
class TrampolineTargetVars : public TuningTable {
public:
    TrampolineTarget values;      // 0x24

    virtual ~TrampolineTargetVars();                                // slot 0, 0x801846D4
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x80184DFC
    virtual void Register();                                        // slot 2, 0x801848C4
    virtual int GetDataSize();                                      // slot 3, 0x80184E00
};
SIZE_CHECK(TrampolineTargetVars, 0x40);

// Spring of a trampoline.
class TrampolineVars : public TuningTable {
public:
    TrampolineTuning values;      // 0x24

    virtual ~TrampolineVars();                                      // slot 0, 0x801846B4
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x801846F4, updates the computed values
    virtual void Register();                                        // slot 2, 0x80184728
    virtual int GetDataSize();                                      // slot 3, 0x80184E08
};
SIZE_CHECK(TrampolineVars, 0x50);

class NapalmBlobVars : public TuningTable {
public:
    NapalmBlobSettings values;    // 0x24

    NapalmBlobSettings* Settings() { return &values; }

    virtual ~NapalmBlobVars();                                      // slot 0, 0x801843A4
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x80184E10
    virtual void Register();                                        // slot 2, 0x801843C4
    virtual int GetDataSize();                                      // slot 3, 0x80184E14
};
SIZE_CHECK(NapalmBlobVars, 0x40);

// In the file the names of the values are "Sprite%d_" and the field name.
class SpriteEffectVars : public TuningTable {
public:
    SpriteEffectSettings values;// 0x24

    SpriteEffectSettings* Settings() { return &values; }

    virtual ~SpriteEffectVars();                                    // slot 0, 0x80308B70
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x8030909C
    virtual void Register();                                        // slot 2, 0x80308B90
    virtual int GetDataSize();                                      // slot 3, 0x803090A0
};
SIZE_CHECK(SpriteEffectVars, 0x114);

#endif
