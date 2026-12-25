#ifndef GAME_LEVEL_SCRIPT_H
#define GAME_LEVEL_SCRIPT_H
#include "game/check.h"
#include "game/events.h"
#include "game/script.h"

// Runs the script of a level (from the string "Level script"). Handles the events of EVENT_TO_LEVEL.
class LevelScript : public EventHandler {
public:
    ts_Actor script;              // 0x1C, its thread 1 receives the events, thread 3 runs every frame

    LevelScript(const char* levelPath);                           // 0x800994A0
    virtual ~LevelScript();                                       // slot 0, 0x8009956C
    virtual void HandleEvent(int id, void* data, CActor* sender); // slot 1, 0x8009962C
    virtual int GetSaveSize();                                    // slot 2, 0x8009966C
    virtual void SaveState(char* data, int save);                 // slot 3, 0x800996AC, reads the data back when save is 0
};
SIZE_CHECK(LevelScript, 0x1E8);
OFFSET_CHECK(LevelScript, script, 0x1C);

#endif
