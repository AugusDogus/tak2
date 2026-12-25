// CWorld: what happens at the end of a level, the ways back to the main menu, and the start of a new game.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

extern "C" {
extern AvatarInventory gAvatarInventories[2];                 // per player
}

// Forgets the time without input and starts loading a level.
static inline void StartLevel(CWorld* self, CGameMgr* game, int level)
{
    float zero = 0.0f;
    game->moviePlaying = 0;
    game->idleTime = zero;
    gSkipTitleOnce = 0;
    CWorld__ChangeLevel(self, level, 0);
}

// Called after a save record was applied; does nothing.
extern "C" void CWorld__OnSaveApplied(CWorld* self) {}

// Applies the save record if the level was started from a saved game.
extern "C" void CWorld__ApplyPendingSave(CWorld* self)
{
    LevelRequest* request = &gLevelRequest;
    if (request->restore) {
        SaveGame__ApplyRecord(gGame->saveGame);
        request->restore = 0;
    }
}

// Ends the world and goes on with the requested level.
extern "C" void CWorld__FinishForLoadedGame(CWorld* self)
{
    self->setup->state = SETUP_LEVEL;
    self->quit = 1;
    self->done = 1;
}

// Opens the menu that loads a game.
extern "C" void CWorld__OpenLoadMenu(CWorld* self)
{
    Sfx__Play2DDefault("menu_fade", 0);
    self->loadMenu->Setup();
    self->loadMenu->StartFirstAction();
}

// Leaves the level. A Dinky game returns to the Dinky Temple unless CGameMgr::choosingPlayers is set. All others, and the temple itself,
// return to the title screen, or with gSkipTitle to the main menu.
extern "C" void CWorld__QuitLevel(CWorld* self)
{
    if (!(gLevels[self->setup->level].flags & LEVEL_DINKY_GAME)) {
        LevelRequest* request = &gLevelRequest;
        request->previous = request->level;
    } else
        gLevelRequest.previous = -1;
    if (gSkipTitle) self->setup->state = SETUP_MAIN_MENU;
    else self->setup->state = SETUP_TITLE;
    GameSetup* setup = self->setup;
    CGameMgr* game = gGame;
    int level = setup->level;
    if ((gLevels[level].flags & LEVEL_DINKY_GAME) && game->choosingPlayers == 0 && level != LEVEL_D_TMPL) {
        setup->state = SETUP_LEVEL;
        gLevelRequest.level = LEVEL_D_TMPL;
        CGameMgr__ResetCharacters(game);
        StartLevel(self, gGame, LEVEL_D_TMPL);
    } else {
        CGameMgr__OnQuitToTitle(game);
        game = gGame;
        game->choosingPlayers = 0;
        gLevelRequest.level = LEVEL_INTRO;
        CGameMgr__ResetCharacters(game);
        StartLevel(self, gGame, LEVEL_INTRO);
    }
}

// Goes to the main menu, past the title screen.
extern "C" void CWorld__GoToMainMenu(CWorld* self)
{
    LevelRequest* request = &gLevelRequest;
    request->previous = request->level;
    self->setup->state = SETUP_MAIN_MENU;
    request->level = LEVEL_INTRO;
    CGameMgr* game = gGame;
    game->idleTime = 0.0f;
    game->moviePlaying = 0;
    gSkipTitleOnce = 0;
    CWorld__ChangeLevel(self, request->level, 0);
}

// Opens the menu that saves the game.
extern "C" void CWorld__OpenSaveMenu(CWorld* self)
{
    Sfx__Play2DDefault("menu_fade", 0);
    self->autosaving = 0;
    self->saveMenu->Setup();
    self->saveMenu->StartFirstAction();
}

// Begins a new game: clears the persistent data, the inventories of the players and the save records.
extern "C" void CWorld__NewGame(CWorld* self, int startLevel)
{
    CGameMgr* game = gGame;
    self->setup->state = SETUP_LEVEL;
    PersistentData__Clear(&game->persistentData);
    for (int i = 0; i < 2; i++) AvatarInventory__Reset(&gAvatarInventories[i]);
    SaveGame__Reset(gGame->saveGame);
    if (startLevel) CWorld__ChangeLevel(self, gLevelRequest.level, 0);
}

// Creates the textures that the frame buffer is copied to: one of 128 x 128 for each player, none of the other two kinds.
extern "C" void CWorld__CreateRenderTargets(CWorld* self)
{
    TextureMgr__SetRenderTargetDesc(0, self->setup->numPlayers, 0, 128, 128, 0, 0, 0);
    TextureMgr__SetRenderTargetDesc(1, 0, 0, 0, 0, 0, 0, 0);
    TextureMgr__SetRenderTargetDesc(2, 0, 0, 0, 0, 0, 0, 0);
    TextureMgr__ApplyRenderTargetDescs();
}

// Called when the world is destroyed; does nothing.
extern "C" void CWorld__OnDestroy(CWorld* self) {}
