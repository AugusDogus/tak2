// Which actors a save game keeps, and the three save files on the memory card.
#define OWNS_80073EAC
#include "game/functions.h"
#include "game/actor.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/entity.h"
#include "game/save.h"
#include "game/simple.h"
#include "game/world.h"

extern "C" {
extern const char* lbl_8039AA8C[];      // "Tak2a.sav", "Tak2b.sav", "Tak2c.sav"
int SaveGame__GetSlotBlocks(SaveGame* self, int slot);
}

enum { kNumSaveSlots = 3 };

// How the save game treats an actor, also SavedActor::kind.
enum ActorSaveKind {
    kSavePickup = 0,
    kSaveAvatar = 1,
    kSaveMissile = 2,
    kSaveSimple = 3,
    kSaveGyreCatapult = 4,      // the catapults of Gyre Mountain, not saved
    kSaveNothing = 5
};

// The class itself, not one derived from it.
static inline int IsExactly(U32 type, const TypeId* id)
{
    int result = 0;
    if ((type & id->mask) == id->value) result = (type & id->childMask) == 0;
    return result;
}

static inline int IsUnsavedClass(U32 type)
{
    if (IsExactly(type, kClass_Zipline)) return 1;
    if (IsExactly(type, kClass_Trampoline)) return 1;
    if (IsExactly(type, kClass_PowerCannon)) return 1;
    if (IsExactly(type, kClass_Rope)) return 1;
    if (IsExactly(type, kClass_ShatterPieces)) return 1;
    if (IsExactly(type, kClass_Plant)) return 1;
    return 0;
}

// The ActorSaveKind of an actor.
extern "C" int SaveGame__GetActorSaveKind(CActor* actor)
{
    if (IsType(actor, kClass_Pickup)) return kSavePickup;
    if (IsType(actor, kClass_Avatar)) return kSaveAvatar;
    if (IsType(actor, kClass_Missile)) return kSaveMissile;
    if (IsExactly(actor->type.value, kClass_Catapult) && gWorld->GetLevel() == LEVEL_ST2RAA) return kSaveGyreCatapult;

    if (IsExactly(actor->type.value, kClass_Simple) ||
        IsExactly(actor->type.value, kClass_Floater) ||
        IsExactly(actor->type.value, kClass_Device) ||
        IsExactly(actor->type.value, kClass_Mover) ||
        IsExactly(actor->type.value, kClass_Fighter) ||
        IsExactly(actor->type.value, kClass_Teeter) ||
        IsExactly(actor->type.value, kClass_Exploder) ||
        IsExactly(actor->type.value, kClass_TriggerBox) ||
        IsExactly(actor->type.value, kClass_Enemy) ||
        IsExactly(actor->type.value, kClass_PowerCannon)) return kSaveSimple;
    // The test changes nothing: every other class gets the same answer.
    int kind = kSaveNothing;
    if (IsUnsavedClass(actor->type.value)) kind = kSaveNothing;
    return kind;
}

// Whether a saved script variable that points to the actor becomes null, because the actor may be gone after loading.
extern "C" int SaveGame__IsActorNotRestored(CActor* actor)
{
    int kind = SaveGame__GetActorSaveKind(actor);
    if (kind == kSaveNothing || kind == kSaveMissile || kind == kSaveGyreCatapult) return 1;
    if (kind != kSaveSimple) {
        if (kind != kSavePickup) return 0;
    }
    switch (((CSimple*)actor)->actorType) {
    case ACTOR_BEES:
    case ACTOR_RIFT_PIECE:
    case ACTOR_STINK:
        return 1;
    }
    return 0;
}

// Size of the save data on the card in bytes.
extern "C" int SaveGame__GetCardDataSize(SaveGame*)
{
    return SaveFile::kCardDataSize;
}

// The phases in which the actor exists, one bit each.
extern "C" int SaveGame__GetActorPhases(SaveGame*, CSimple* actor)
{
    int phases = 0;
    S32* enabled = actor->phaseEnabled;
    for (int i = 0; i < 3; i++)
        if (*enabled++) phases |= (U8)(1 << i);
    return phases;
}

// Makes the file of a slot the current one.
extern "C" void SaveGame__SelectSlot(SaveGame* self, int slot)
{
    SaveGame__SelectOrAddStorageFile(self, lbl_8039AA8C[slot]);
}

// Reads all slots and notes which are valid. CARD_OK if there is a valid one, CARD_NO_FILE if there is no file.
extern "C" int SaveGame__ScanStorageSlots(SaveGame* self)
{
    int found = 0;
    int i;
    self->numValidSlots = 0;
    SaveGame__SetAnyValid(self, 0);
    for (i = 0; i < kNumSaveSlots; i++) SaveGame__MarkSlotInvalid(self, i);
    for (i = 0; i < kNumSaveSlots; i++) {
        SaveGame__SelectSlot(self, i);
        int result = SaveGame__CheckCardFile(self);
        if (result == CARD_OK) {
            self->slotErrors[i] = result;
            if (!found) {
                self->slot = i;
                self->anyValid = 1;
            }
            self->numValidSlots++;
            found = 1;
        } else {
            self->slot = i;
            if (result != CARD_NO_FILE) return result;
        }
    }
    return found ? CARD_OK : CARD_NO_FILE;
}

// Whether the game may be saved now: not in a cutscene or boss fight, nor while Tak is dead, busy or without control.
extern "C" int SaveGame__CanSaveNow(SaveGame*)
{
    int mounted = 0;
    int dead = 0;
    int interacting = 0;
    CAvatar* avatar = gWorld->GetPlayer(0);
    if (avatar) {
        dead = avatar->healthState > 2;
        mounted = avatar->mode == AVATAR_MODE_MOUNT;
        interacting = avatar->mode == AVATAR_MODE_INTERACT;
    }
    CGameMgr* game = gGame;
    CutscenePlayer* cutscene = game->cutscenePlayer;
    if (cutscene->IsRunning()) return 0;
    int letterbox = 1;
    if (!cutscene->bottomBar) letterbox = 0;
    if (letterbox) return 0;
    if (CPersistentData__GetInt((char*)&game->persistentData, "bossFightRunning")) return 0;
    if (CPersistentData__GetInt((char*)&gGame->persistentData, "savegameDisabled")) return 0;
    if (interacting) return 0;
    if (dead) return 0;
    if (mounted && gGame->setup.level != LEVEL_ST1N4) return 0;
    if (avatar) {
        if (!CAvatar__IsControlEnabled((char*)avatar)) return 0;
        if (avatar->mode == AVATAR_MODE_ROAM && AvatarModeRoam__GetStateId(avatar->modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_CARRY) return 0;
    }
    return DinkyMenu__IsOpen() == 0;      // no hint or item list on the screen
}

// Looks for a slot that a save fits into: CARD_OK, CARD_NO_SPACE if the first slot has no room, else the last error.
extern "C" int SaveGame__CheckSpaceInAnySlot(SaveGame* self)
{
    int tried = 0;
    char* fileName = self->fileName;
    int result;
    U32 blocks;
    for (int i = 0; i < kNumSaveSlots; i++) {
        SaveGame__SelectSlot(self, i);
        gMemoryCard->SetFileName(self->fileName);
        blocks = SaveGame__GetSlotBlocks(self, i);
        int blockSize = gMemoryCard->GetBlockSize();
        result = gMemoryCard->CheckSpace(blocks * blockSize, &blocks);
        if (result == CARD_NO_SPACE && !tried) {
            self->fileName = fileName;
            return CARD_NO_SPACE;
        }
        tried = 1;
        if (result == CARD_OK) {
            self->fileName = fileName;
            return CARD_OK;
        }
    }
    self->fileName = fileName;
    return result;
}

// Whether a save fits into this slot, a CardResult.
extern "C" int SaveGame__CheckSpaceInSlot(SaveGame* self, int slot)
{
    char* fileName = self->fileName;
    SaveGame__SelectSlot(self, slot);
    gMemoryCard->SetFileName(self->fileName);
    U32 blocks = SaveGame__GetSlotBlocks(self, slot);
    int blockSize = gMemoryCard->GetBlockSize();
    int result = gMemoryCard->CheckSpace(blocks * blockSize, &blocks);
    if (result == CARD_OK) {
        self->fileName = fileName;
        return CARD_OK;
    }
    self->fileName = fileName;
    return result;
}

// The last slot with a valid save, or -1.
extern "C" int SaveGame__FindLastValidSlot(SaveGame* self)
{
    signed char found = -1;
    for (int i = 0; i < kNumSaveSlots; i++) {
        SaveGame__SelectSlot(self, i);
        if (SaveGame__CheckCardFile(self) == CARD_OK) found = i;
    }
    return found;
}

// Debug output about an actor that is created or removed by a restore.
extern "C" void SaveGame__PrintActor(SaveGame*, const char* message, CActor* actor)
{
    if (IsType(actor, kClass_Simple))
        DebugPrintf("%s %s - id = %08x\n", message, ((CSimple*)actor)->name, actor->saveKey);
    else
        DebugPrintf("%s - id = %08x\n", message, actor->saveKey);
}

// Number of card blocks that the file of a slot takes.
extern "C" int SaveGame__GetSlotBlocks(SaveGame* self, int slot)
{
    int size = SaveGame__GetCardDataSize(self);
    return gMemoryCard->GetFileBlocks(slot, size);
}
