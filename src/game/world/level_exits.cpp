// CWorld: what happens at the end of a level, the ways back to the main menu, and the start of a new game.
#define OWNS_80070A14
#include "game/functions.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

extern "C" {
extern S32 lbl_80404EE4;
extern S32 lbl_80404EE8;
extern ControllerMap lbl_803C57EC[2];

void fn_80070EFC(SaveGame* self);
void fn_8007233C(SaveGame* self);
}

// Forgets the time without input and starts loading a level.
static inline void StartLevel(CWorld* self, CGameMgr* game, int level)
{
    float zero = 0.0f;
    game->moviePlaying = 0;
    game->idleTime = zero;
    lbl_80404EE4 = 0;
    fn_800680E4(self, level, 0);
}

// Called after a save record was applied; does nothing.
extern "C" void fn_80070A14(CWorld* self) {}

// Applies the save record if the level was started from a saved game.
extern "C" void fn_80070A18(CWorld* self)
{
    LevelRequest* request = &lbl_803C64B4;
    if (request->restore) {
        fn_8007233C(gGame->saveGame);
        request->restore = 0;
    }
}

// Ends the world and goes on with the requested level.
extern "C" void fn_80070A64(CWorld* self)
{
    self->setup->state = SETUP_LEVEL;
    self->quit = 1;
    self->done = 1;
}

// Opens the menu that loads a game.
extern "C" void fn_80070A80(CWorld* self)
{
    fn_801C0974("menu_fade", 0);
    self->loadMenu->Setup();
    self->loadMenu->StartFirstAction();
}

// Leaves the level. A Dinky game returns to the Dinky Temple unless CGameMgr::unk_00C8 is set, all others to the main menu.
extern "C" void fn_80070AF0(CWorld* self)
{
    if (!(gLevels[self->setup->level].flags & LEVEL_DINKY_GAME)) {
        LevelRequest* request = &lbl_803C64B4;
        request->previous = request->level;
    } else
        lbl_803C64B4.previous = -1;
    if (lbl_80404EE8) self->setup->state = SETUP_MAIN_MENU;
    else self->setup->state = SETUP_TITLE;
    GameSetup* setup = self->setup;
    CGameMgr* game = gGame;
    int level = setup->level;
    if ((gLevels[level].flags & LEVEL_DINKY_GAME) && game->unk_00C8 == 0 && level != LEVEL_D_TMPL) {
        setup->state = SETUP_LEVEL;
        gRequestedLevel[0] = LEVEL_D_TMPL;
        fn_80052B68((char*)game);
        StartLevel(self, gGame, LEVEL_D_TMPL);
    } else {
        fn_80053EC8((char*)game);
        game = gGame;
        game->unk_00C8 = 0;
        gRequestedLevel[0] = LEVEL_INTRO;
        fn_80052B68((char*)game);
        StartLevel(self, gGame, LEVEL_INTRO);
    }
}

// Goes to the main menu, past the title screen.
extern "C" void fn_80070C48(CWorld* self)
{
    LevelRequest* request = &lbl_803C64B4;
    request->previous = request->level;
    self->setup->state = SETUP_MAIN_MENU;
    request->level = LEVEL_INTRO;
    CGameMgr* game = gGame;
    game->idleTime = 0.0f;
    game->moviePlaying = 0;
    lbl_80404EE4 = 0;
    fn_800680E4(self, request->level, 0);
}

// Opens the menu that saves the game.
extern "C" void fn_80070CB4(CWorld* self)
{
    fn_801C0974("menu_fade", 0);
    self->saveMenuShown = 0;
    self->saveMenu->Setup();
    self->saveMenu->StartFirstAction();
}

// Begins a new game: clears the persistent data, the controller maps and the save records.
extern "C" void fn_80070D2C(CWorld* self, int startLevel)
{
    CGameMgr* game = gGame;
    self->setup->state = SETUP_LEVEL;
    fn_80054A40((char*)&game->persistentData);
    for (int i = 0; i < 2; i++) fn_8011A7C4((char*)&lbl_803C57EC[i]);
    fn_80070EFC(gGame->saveGame);
    if (startLevel) fn_800680E4(self, gRequestedLevel[0], 0);
}

// Creates the textures that the frame buffer is copied to: one of 128 x 128 for each player, none of the other two kinds.
extern "C" void fn_80070DB8(CWorld* self)
{
    fn_802B89D8(0, self->setup->numPlayers, 0, 128, 128, 0, 0, 0);
    fn_802B89D8(1, 0, 0, 0, 0, 0, 0, 0);
    fn_802B89D8(2, 0, 0, 0, 0, 0, 0, 0);
    fn_802B8B18();
}

// Called when the world is destroyed; does nothing.
extern "C" void fn_80070E48(CWorld* self) {}
