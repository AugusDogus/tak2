#ifndef GAME_INLINE_TRAMPOLINE_VARS_H
#define GAME_INLINE_TRAMPOLINE_VARS_H
// Tuning tables of the trampolines. In the unit game they stand in devices/trampoline.cpp: the place decides the order of their
// functions and vtables.
#include "game/devices.h"
#include "game/tuning.h"

// Spring of a trampoline.
class TrampolineVars : public TuningTable {
public:
    TrampolineTuning values;      // 0x24

    // slot 0, 0x801846B4: the destructor of the compiler
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x801846F4, updates the computed values
    virtual void Register();                                        // slot 2, 0x80184728
    virtual int GetDataSize() { return sizeof(values); }            // slot 3, 0x80184E08
};
SIZE_CHECK(TrampolineVars, 0x50);

// Aim of a trampoline.
class TrampolineTargetVars : public TuningTable {
public:
    TrampolineTarget values;      // 0x24

    // slot 0, 0x801846D4: the destructor of the compiler
    virtual void HandleEvent(int id, void* data, CActor* sender) {} // slot 1, 0x80184DFC
    virtual void Register();                                        // slot 2, 0x801848C4
    virtual int GetDataSize() { return sizeof(values); }            // slot 3, 0x80184E00
};
SIZE_CHECK(TrampolineTargetVars, 0x40);

#endif
