// The Dinky Temple, where the mini games are chosen: what is unlocked, the state of the choice and the input.
#include "game/functions.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/script.h"
#include "game/world.h"

// Row of the table of selectable characters.
struct DinkyCharacter {
    S32 model;                      // index in gPlayerModelNames
    S32 unk_04, unk_08;
};

extern "C" {
extern DinkyCharacter gDinkyCharacters[DinkyTemple::kNumCharacters];
extern const char* gPlayerModelNames[];  // names of the player models: "dave", "dave2", "jb", "lok", ...
}

// Bits of the persistent value "dinky_1" to "dinky_18", one for each mini game.
enum DinkyUnlockBits {
    DINKY_ONE_PLAYER = 1,
    DINKY_TWO_PLAYERS = 2
};

// Value of the script variable currentSelection while the characters are chosen, the only step with input from both players.
const int kSelectCharacters = 3;

#define DELETE_ITEM(item) if (item) { delete (item); (item) = 0; }

static inline void SendToLevel(int event, int data) {
    CEventDispatcher__Send(&gEvents, EVENT_TO_LEVEL | event, (void*)data, 0, 0);
}

extern "C" {
// Whether a mini game can be played, and in which of the two modes. The pointers may be null.
int DinkyTemple__IsLevelUnlocked(int level, S32* onePlayer, S32* twoPlayers) {
    if (gLevels[level].flags & LEVEL_ALWAYS_UNLOCKED) {
        if (onePlayer) *onePlayer = 1;
        if (twoPlayers) *twoPlayers = 1;
        return 1;
    }
    char name[32];
    sprintf(name, "dinky_%d", level - (LEVEL_D_PHNX - 1));
    U32 unlocked = CPersistentData__GetInt(&gGame->persistentData, name);
    if (gLevels[level].flags & LEVEL_TWO_PLAYERS) unlocked &= ~DINKY_ONE_PLAYER;
    else if (!(gLevels[level].flags & LEVEL_ONE_OR_TWO_PLAYERS)) unlocked &= ~DINKY_TWO_PLAYERS;
    if (onePlayer) *onePlayer = unlocked & 1;
    if (twoPlayers) *twoPlayers = (unlocked >> 1) & 1;
    return unlocked != 0;
}

// Unlocks a mini game for one player, or for two.
void DinkyTemple__UnlockLevel(int level, int onePlayer) {
    char name[32];
    sprintf(name, "dinky_%d", level - (LEVEL_D_PHNX - 1));
    U32 unlocked = CPersistentData__GetInt(&gGame->persistentData, name);
    if (onePlayer) unlocked |= DINKY_ONE_PLAYER;
    else unlocked |= DINKY_TWO_PLAYERS;
    CPersistentData__SetInt(&gGame->persistentData, name, unlocked);
}

// Whether a character can be chosen; 0, 3 and 4 always can.
int DinkyTemple__IsCharacterUnlocked(int character) {
    if (character == 0 || character == 3 || character == 4) return 1;
    char name[32];
    sprintf(name, "dinkyChar_%s", gPlayerModelNames[gDinkyCharacters[character].model]);
    return CPersistentData__GetInt(&gGame->persistentData, name) != 0;
}

void DinkyTemple__UnlockCharacter(int character) {
    char name[32];
    sprintf(name, "dinkyChar_%s", gPlayerModelNames[gDinkyCharacters[character].model]);
    CPersistentData__SetInt(&gGame->persistentData, name, 1);
}

// The player model of a character.
int DinkyTemple__GetCharacterModel(int character) { return gDinkyCharacters[character].model; }
}

DinkyTemple::DinkyTemple() {}

DinkyTemple::~DinkyTemple() {}

// Reads which characters and mini games are unlocked and moves the cursor to the first game.
void DinkyTemple::RefreshUnlocked() {
    for (int i = 0; i < kNumCharacters; i++) {
        if (DinkyTemple__IsCharacterUnlocked(i) || gGame->unlockCharacters) unlocked[i] = 1;
        else unlocked[i] = 0;
    }
    numLevels = 0;
    for (int level = LEVEL_D_PHNX; level <= LEVEL_D_FLEA; level++) {
        if (DinkyTemple__IsLevelUnlocked(level, 0, 0) || gGame->unlockDinkyGames) {
            levels[numLevels++] = level;
            cursor = 0;
            gGame->dinkyLevel = levels[cursor];
        }
    }
}

void DinkyTemple::Reset() {
    gMainMenuChoicePending = 0;
    gMainMenuChoiceDelay = 0.5f;
    numRounds = 3;
    numWins[0] = 0;
    numWins[1] = 0;
    lastWinner = 0;
    roundPlay = 1;
    gGame->twoPlayers = 0;
    cursor = 0;
    numRounds = 5;
    gGame->dinkyLevel = levels[cursor];
    characters[0] = 0;
    gGame->characters[0] = 0;
    characters[1] = 4;
    gGame->characters[1] = 5;
    currentRound = 0;
    controlsLocked = 1;
    idleTime = 0.0f;
    RefreshUnlocked();
}

int DinkyTemple::GetNumLevels() { return kNumLevels; }

extern "C" {
// Whether a player pressed Y. A player without a controller first gets a free one on which something is pressed.
int DinkyTemple__CheckButtonY() {
    if (gWorld->hud->inputLock != -1) return 0;
    for (int i = 0; i < gGame->twoPlayers + 1; i++) {
        if (!gInput->HasDevice(i)) {
            int found = 0;
            for (unsigned j = 0; j < gInput->GetNumDevices(); j++) {
                if (!gInput->IsDeviceAssigned(j)) {
                    InputDevice* device = gInput->GetDevice(j);
                    if (device->IsConnected() && InputDevice__HasAnyInput(device)) {
                        gInput->AssignDevice(i, j);
                        found = 1;
                        CWorld__InitControllers(gWorld);
                        break;
                    }
                }
            }
            if (!found) continue;
        }
        InputDevice* device = gInput->GetPlayerDevice(i);
        if (device && device->IsPressed(PADKEY_Y)) return 1;
    }
    return 0;
}

// Always 0, so Update never closes the message as if A had been pressed.
int DinkyTemple__CheckButtonA() { return 0; }
}

// Hands the button presses of the players to the functions below, unless a message is open or the controls are locked.
// Event 0x145 is sent after 30 seconds without input.
void DinkyTemple::Update() {
    int selection = ts_GetVarInt(&gWorld->script->script, TS_THREAD_AI, "currentSelection");
    if (gWorld->hud->templeMessageOpen) {
        if (DinkyTemple__CheckButtonA()) {
            MenuPanel__Transition(&gWorld->hud->messageBox, 0.2f, 0);
            CWorld__SetPaused(gWorld, 0, 0, 1);
            gWorld->hud->templeMessageOpen = 0;
            OnButtonA(0);
        }
        if (DinkyTemple__CheckButtonY()) {
            MenuPanel__Transition(&gWorld->hud->messageBox, 0.2f, 0);
            CWorld__SetPaused(gWorld, 0, 0, 1);
            gWorld->hud->templeMessageOpen = 0;
            gGame->twoPlayers = 0;
            SendToLevel(0x157, 0);
        }
        return;
    }
    if (gWorld->hud->messageOpen || gWorld->hud->messageAnswered) {
        if (gWorld->hud->messageAnswered) gWorld->hud->messageAnswered = 0;
        return;
    }
    if (controlsLocked) return;
    if (gWorld->hud->inputLock != -1) return;
    for (int i = 0; i < gGame->twoPlayers + 1; i++) {
        if (!gInput->HasDevice(i)) {
            if (selection != kSelectCharacters) continue;
            int found = 0;
            for (unsigned j = 0; j < gInput->GetNumDevices(); j++) {
                if (!gInput->IsDeviceAssigned(j)) {
                    InputDevice* device = gInput->GetDevice(j);
                    if (device->IsConnected() && InputDevice__HasAnyInput(device)) {
                        gInput->AssignDevice(i, j);
                        found = 1;
                        CWorld__InitControllers(gWorld);
                        if (i == 1) gInput->GetPlayerDevice(1)->rumbleOn = gGame->setup.rumble[1];
                        break;
                    }
                }
            }
            if (!found) continue;
        }
        InputDevice* device = gInput->GetPlayerDevice(i);
        if (!device) continue;
        if (i == 1 && selection != kSelectCharacters) continue;
        float dt = (float)gTime.delta * 0.001f;
        if (!InputDevice__HasAnyInput(device)) idleTime += dt;
        else idleTime = 0.0f;
        if (idleTime > 30.0f) {
            SendToLevel(0x145, i);
            idleTime = 0.0f;
        }
        if (MenuInput__LeftPressed(i)) OnLeft(i);
        else if (MenuInput__RightPressed(i)) OnRight(i);
        else if (device->IsPressed(PADKEY_Y)) OnButtonY(i);
        else if (device->IsPressed(PADKEY_A)) OnButtonA(i);
        else if (device->IsPressed(PADKEY_X)) OnButtonX(i);
    }
}

void DinkyTemple::DestroyText() {
    DELETE_ITEM(gGame->dinkyTemple->gameName);
    DELETE_ITEM(gGame->dinkyTemple->lockedTexts[0]);
    DELETE_ITEM(gGame->dinkyTemple->lockedTexts[1]);
    DELETE_ITEM(gGame->dinkyTemple->modeTexts[0]);
    DELETE_ITEM(gGame->dinkyTemple->modeTexts[1]);
    DELETE_ITEM(gGame->dinkyTemple->exitIcon);
    DELETE_ITEM(gGame->dinkyTemple->nextIcon);
    DELETE_ITEM(gGame->dinkyTemple->helpIcon);
    DELETE_ITEM(gGame->dinkyTemple->exitText);
    DELETE_ITEM(gGame->dinkyTemple->nextText);
    DELETE_ITEM(gGame->dinkyTemple->helpText);
}

// Back to the main menu.
void DinkyTemple::Leave() {
    gGame->menuDevice = -1;
    gLevelRequest.level = LEVEL_INTRO;
    gLevelRequest.previous = gLevelRequest.next = -1;
    gGame->characters[0] = 0;
    gWorld->setup->state = SETUP_RETURN_TO_MENU;
    CWorld__ChangeLevel(gWorld, gLevelRequest.level, 0);
}

// Starts the chosen mini game.
void DinkyTemple::StartGame() {
    gGame->menuScreen = 0;
    gGame->templeEnterWay = 0;
    gWorld->setup->state = SETUP_LEVEL;
    CWorld__ChangeLevel(gWorld, gRequestedLevel[0] = gGame->dinkyLevel, 0);
    controlsLocked = 1;
}

void DinkyTemple::OnLeft(int device) { SendToLevel(0x108, device); }

void DinkyTemple::OnRight(int device) { SendToLevel(0x109, device); }

void DinkyTemple::OnButtonA(int device) { SendToLevel(0x104, device); }

void DinkyTemple::OnButtonY(int device) { SendToLevel(0x105, device); }

void DinkyTemple::OnButtonX(int device) { SendToLevel(0x144, device); }

#undef DELETE_ITEM
