#ifndef GAME_TUNING_H
#define GAME_TUNING_H
// Tuning tables of the game. The class names are descriptive, the fields have the names used in the files.
#include "game/check.h"
#include "game/devices.h"
#include "game/effect.h"
#include "game/variables.h"

// A table with the values of type T, which has a specialisation of Register. FindByName takes a table of the same name and size.
template <class T> class TuningTableOf : public TuningTable {
public:
    T values;                 // 0x24

    virtual void HandleEvent(int id, void* data, CActor* sender) {}
    virtual void Register();
    virtual int GetDataSize() { return sizeof(T); }
};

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
