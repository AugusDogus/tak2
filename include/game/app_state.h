#ifndef GAME_APP_STATE_H
#define GAME_APP_STATE_H
#include "port/types.h"
#include "game/check.h"

// A part of the program that runs until it is done: the title, the memory card check or a level (descriptive name).
class AppState {
public:
    // vtable pointer at 0x00

    AppState() {}
    virtual ~AppState() {}              // slot 0, 0x80181250
    virtual int Init() = 0;           // slot 1, 0 if it cannot start
    virtual int Update() = 0;         // slot 2, one frame, 0 when done
    virtual int Exit() = 0;           // slot 3, returns the mode for SetMode
};
SIZE_CHECK(AppState, 0x4);

#endif
