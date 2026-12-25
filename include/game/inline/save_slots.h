#ifndef GAME_INLINE_SAVE_SLOTS_H
#define GAME_INLINE_SAVE_SLOTS_H
// Which save slots are valid. The functions that the files call stand before those that do the work, which retail therefore calls.
#include "game/functions.h"
#include "game/save.h"

#ifdef UNIT_COPIES
extern "C" {
inline void SaveGame__MarkSlotInvalid(SaveGame* self, int slot) { self->MarkSlotInvalid(slot); }
inline void SaveGame__SetAnyValid(SaveGame* self, int anyValid) { self->SetAnyValid(anyValid); }
inline void SaveGame__SetSlotError(SaveGame* self, int slot, int error) { self->SetSlotError(slot, error); }
}
inline void SaveGame::MarkSlotInvalid(int slot) { SetSlotError(slot, 1); }
inline void SaveGame::SetAnyValid(int valid) { anyValid = valid; }
inline void SaveGame::SetSlotError(int slot, int error) { slotErrors[slot] = error; }
#endif

#endif
