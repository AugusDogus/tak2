// The event target of the avatars, and the part of a save record that belongs to the level.
#include "game/functions.h"
#include "game/level_script.h"
#include "game/avatar.h"
#include "game/events.h"
#include "game/level.h"
#include "game/world.h"

// The receiver of the events for EVENT_TO_AVATARS: the actor if it is an avatar, else 0.
extern "C" EventHandler* CAvatar__AsEventHandler(CActor* actor) {
    if (IsType(actor, kClass_Avatar)) return (CAvatar*)actor;
    return 0;
}

// Size of the world's own part of the save record: it has none.
extern "C" int CWorld__GetOwnSaveSize(CWorld* self) { return 0; }

int CWorld::GetSaveSize() {
    int size = CWorld__GetOwnSaveSize(this);
    if (script) size += script->GetSaveSize();
    return size;
}

void CWorld::SaveState(char* data, int save) {
    if (script) script->SaveState(data + CWorld__GetOwnSaveSize(this), save);
    CWorld::GetSaveSize();
}
