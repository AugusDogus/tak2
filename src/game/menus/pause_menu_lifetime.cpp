// PauseMenu, the screen of a level: construction, destruction, and the title screen inside it.
#include "game/functions.h"
#include "game/heap.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

PauseMenu::PauseMenu() {
    notSetUp = 1;
    titleScreen = 0;
    warps = 0;
    repeatUp = 0.0f;
    repeatDown = 0.0f;
    repeatRight = 0.0f;
    repeatLeft = 0.0f;
    inputLock = -1;
}

PauseMenu::~PauseMenu() {
    PauseMenu::Shutdown();
    if (warps) MemFree(warps);
}

void PauseMenu::Shutdown() {
    CloseTitleScreen();
    ReleaseTextures();
    OnShutdown();
    pauseList.ClearItems();
}

// Creates the title screen in the main menu level.
void PauseMenu::OpenTitleScreen() {
    if (gWorld->setup->level == LEVEL_INTRO) titleScreen = new TitleScreen;
    if (titleScreen) titleScreen->Setup();
    AddChild(titleScreen);
}

void PauseMenu::CloseTitleScreen() {
    delete titleScreen;
    titleScreen = 0;
}

void PauseMenu::CloseContinueBox() { continueBox.Transition(0.2f, 0); }
