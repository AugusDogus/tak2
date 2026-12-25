// Script natives of the Dinky Temple, where the mini games, the players and the number of rounds are chosen.
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/script.h"
#include "game/text.h"
#include "game/vtab.h"
#include "game/world.h"

// The pictures of the mini games, by level from LEVEL_D_PHNX.
static const char* gameTextureNames[18] = {
    "arena1", "arena2", "arena3", "arena4", "arena5", "arena6", "arena7", "arena8", "arena9", "arena10", "arena11",
    "arena12", "arena13", "arena14", "arena15", "arena16", "arena17", "arena18"
};

static inline TextItem* Text(MenuItem* item) { return (TextItem*)item; }

// TextItem::SetTextStyle with the fifth argument that the callers pass and the function does not use.
struct StyledText : MenuItem {
    VS8(slot1) VS8(slot2)
    virtual void SetTextStyle(float height, float spacing, float justify, float wrapWidth, float unused);
};
static inline StyledText* Styled(MenuItem* item) { return (StyledText*)item; }

extern "C" {
// Pushes the name of the picture of an entry in the list of mini games.
void DinkyTemple__GetGameTextureName(ts_Actor* ts, int thread) {
    int i = ts_PopInt(ts, thread);
    ScriptPushPointer(ts, thread, gameTextureNames[gGame->dinkyTemple->levels[i] - LEVEL_D_PHNX], 0, 0);
}

void DinkyTemple__GetFreePlay(ts_Actor* ts, int thread) {
    if (gGame->dinkyTemple->roundPlay) ts_PushInt(ts, thread, 0);
    else ts_PushInt(ts, thread, 1);
}

// The argument is 1 for free play, anything else for the Dinky challenge.
void DinkyTemple__SetRoundPlay(ts_Actor* ts, int thread) {
    if (ts_PopInt(ts, thread) == 1) gGame->dinkyTemple->roundPlay = 0;
    else gGame->dinkyTemple->roundPlay = 1;
}

void DinkyTemple__GetNumberOfRounds(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, gGame->dinkyTemple->numRounds); }

void DinkyTemple__SetNumberOfRounds(ts_Actor* ts, int thread) { gGame->dinkyTemple->numRounds = ts_PopInt(ts, thread); }

void DinkyTemple__StartDinkyGame() {
    int character = DinkyTemple__GetCharacterModel(gGame->dinkyTemple->characters[0]);
    CGameMgr* game = gGame;
    game->characters[0] = character;
    if (game->twoPlayers) gGame->characters[1] = DinkyTemple__GetCharacterModel(game->dinkyTemple->characters[1]);
    gGame->dinkyTemple->StartGame();
}

void DinkyTemple__InitializeMiniGame() { gGame->dinkyTemple->Reset(); }

void DinkyTemple__LeaveDinkyTemple() {
    CWorld* world = gWorld;
    gGame->menuDevice = 0;
    world->hud->OpenMessage("Leave the Temple", "Do you want to leave the Temple?", "Leave", "Stay", 0x16D, 0x16E,
                            (PauseMenu::ResultFunction)PauseMenu__ResultCallback, 0, 0);
}

void DinkyTemple__PromptForReset() {
    CGameMgr* game = gGame;
    game->menuDevice = 0;
    if (game->dinkyTemple->roundPlay)
        gWorld->hud->OpenMessage("Restart the Temple",
                                 "Do you want to restart the temple?  All current Dinky Game settings will be lost.",
                                 "Restart Temple", "Return to Challenge", 0x181, 0x17D,
                                 (PauseMenu::ResultFunction)PauseMenu__ResultCallback, 0, 0);
    else
        gWorld->hud->OpenMessage("Restart the Temple",
                                 "Do you want to restart the temple?  All current Dinky Game settings will be lost.",
                                 "Restart Temple", "Return to Free Mode", 0x181, 0x17D,
                                 (PauseMenu::ResultFunction)PauseMenu__ResultCallback, 0, 0);
}

// Not the number but whether there are two players; the same for the next function.
void DinkyTemple__SetNumberOfPlayers(ts_Actor* ts, int thread) { gGame->twoPlayers = ts_PopInt(ts, thread) != 0; }

void DinkyTemple__GetNumberOfPlayers(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, gGame->twoPlayers); }

void DinkyTemple__ChracterUnlocked(ts_Actor* ts, int thread) {
    int unlocked = DinkyTemple__IsCharacterUnlocked(ts_PopInt(ts, thread));
    if (gGame->unlockCharacters) unlocked = 1;
    ts_PushInt(ts, thread, unlocked);
}

void DinkyTemple__GetCharacterNumber(ts_Actor* ts, int thread) {
    int character;
    if (ts_PopInt(ts, thread) == 0) character = gGame->dinkyTemple->characters[0];
    else character = gGame->dinkyTemple->characters[1];
    ts_PushInt(ts, thread, character);
}

// Character 0 for the first player, 4 for the second.
void DinkyTemple__SetDefaultPlayer() {
    gGame->dinkyTemple->characters[0] = 0;
    int character = DinkyTemple__GetCharacterModel(0);
    CGameMgr* game = gGame;
    game->characters[0] = character;
    game->dinkyTemple->characters[1] = 4;
    gGame->characters[1] = DinkyTemple__GetCharacterModel(4);
}

// Moves the choice of a player to the next unlocked character, in the order
// 0 3 4 5 6 7 2 1 for a positive direction. With two players the choice of the other one is skipped too.
void DinkyTemple__SelectNextCharacter(ts_Actor* ts, int thread) {
    int direction = ts_PopInt(ts, thread);
    int player = ts_PopInt(ts, thread);
    int twoPlayers = gGame->twoPlayers;
    int character;
    if (player == 0) character = gGame->dinkyTemple->characters[0];
    else character = gGame->dinkyTemple->characters[1];
    CGameMgr* game = gGame;
    int taken;
    do {
        switch (character) {
        case 0: character = 1; if (direction > 0) character = 3; break;
        case 2: character = 7; if (direction > 0) character = 1; break;
        case 1: character = 2; if (direction > 0) character = 0; break;
        case 3: character = 0; if (direction > 0) character = 4; break;
        case 4: character = 3; if (direction > 0) character = 5; break;
        case 5: character = 4; if (direction > 0) character = 6; break;
        case 6: character = 5; if (direction > 0) character = 7; break;
        case 7: character = 6; if (direction > 0) character = 2; break;
        default: break;
        }
        if (character > 7) character = 0;
        if (character < 0) character = 7;
        if (!twoPlayers) {
            taken = game->dinkyTemple->unlocked[character] ^ 1;
        } else {
            DinkyTemple* temple = game->dinkyTemple;
            taken = 0;
            if (!temple->unlocked[character] || (player == 0 && character == temple->characters[1]) ||
                (player == 1 && character == temple->characters[0]))
                taken = 1;
        }
    } while (taken);
    if (player == 0) {
        gGame->dinkyTemple->characters[0] = character;
        gGame->characters[0] = DinkyTemple__GetCharacterModel(character);
    } else {
        gGame->dinkyTemple->characters[1] = character;
        gGame->characters[1] = DinkyTemple__GetCharacterModel(character);
    }
    ts_PushInt(ts, thread, character);
}

// Moves the cursor in the list of mini games by a step, over those that do not fit the number of players.
void DinkyTemple__SelectNextWorld(ts_Actor* ts, int thread) {
    int step = ts_PopInt(ts, thread);
    int i = gGame->dinkyTemple->cursor;
    CGameMgr* game;
    do {
        i += step;
        if (i < 0) i = gGame->dinkyTemple->numLevels - 1;
        game = gGame;
        DinkyTemple* temple = game->dinkyTemple;
        if (i > temple->numLevels - 1) i = 0;
        game->dinkyLevel = temple->levels[i];
    } while (!game->twoPlayers ? (gLevels[game->dinkyLevel].flags & LEVEL_TWO_PLAYERS)
                               : !(gLevels[game->dinkyLevel].flags & LEVEL_TWO_PLAYERS) &&
                                     !(gLevels[game->dinkyLevel].flags & LEVEL_ONE_OR_TWO_PLAYERS));
    gGame->dinkyTemple->cursor = i;
    ts_PushInt(ts, thread, i);
}

void DinkyTemple__LockControls(ts_Actor* ts, int thread) {
    int locked = ts_PopInt(ts, thread);
    gGame->dinkyTemple->controlsLocked = locked != 0;
}

// Shows the hint of a step of the selection. The plus sign becomes the picture of a button.
void DinkyTemple__ShowSelectionDescription(ts_Actor* ts, int thread) {
    switch (ts_PopInt(ts, thread)) {
    case 0:
    default: PauseMenu__OpenHintBox(gWorld->hud, "Select the number of players"); break;
    case 1: PauseMenu__OpenHintBox(gWorld->hud, "Select Dinky challenge or free play"); break;
    case 2: PauseMenu__OpenHintBox(gWorld->hud, "Select the number of wins to the top"); break;
    case 3: PauseMenu__OpenHintBox(gWorld->hud, "Select your character"); break;
    case 4:
        if (gGame->dinkyTemple->roundPlay) PauseMenu__OpenHintBox(gWorld->hud, "Press    +    to begin round");
        else PauseMenu__OpenHintBox(gWorld->hud, "Select your mini-game.  Press    +    to begin game");
        break;
    case 5: PauseMenu__OpenHintBox(gWorld->hud, "You LOST!!!! Press    +    to restart."); break;
    case 6: PauseMenu__OpenHintBox(gWorld->hud, "You WIN!!!! Press    +    to restart."); break;
    case 7: PauseMenu__OpenHintBox(gWorld->hud, "Player 1 wins.Press    +    to restart."); break;
    case 8: PauseMenu__OpenHintBox(gWorld->hud, "Player 2 wins.Press    +    to restart."); break;
    }
}

void DinkyTemple__HideSelectionDescription() { gWorld->hud->CloseHintBox(); }

void DinkyTemple__ShowSelectedMiniGameName() {
    TextItem* name = Text(gGame->dinkyTemple->gameName);
    if (name) {
        name->SetText(gLevels[gGame->dinkyLevel].title);
        gGame->dinkyTemple->gameName->Show();
        gGame->dinkyTemple->gameName->Draw();
    }
}

void DinkyTemple__HideSelectedMiniGameName() {
    MenuItem* name = gGame->dinkyTemple->gameName;
    if (name) {
        name->Hide();
        gGame->dinkyTemple->gameName->Draw();
    }
}

// The argument of these two is the player.
void DinkyTemple__ShowPlayerLockedText(ts_Actor* ts, int thread) {
    if (!ts_PopInt(ts, thread)) {
        if (gGame->dinkyTemple->lockedTexts[0]) {
            gGame->dinkyTemple->lockedTexts[0]->Show();
            gGame->dinkyTemple->lockedTexts[0]->Draw();
        }
    } else {
        if (gGame->dinkyTemple->lockedTexts[1]) {
            gGame->dinkyTemple->lockedTexts[1]->Show();
            gGame->dinkyTemple->lockedTexts[1]->Draw();
        }
    }
}

void DinkyTemple__HidePlayerLockedText(ts_Actor* ts, int thread) {
    if (!ts_PopInt(ts, thread)) {
        if (gGame->dinkyTemple->lockedTexts[0]) {
            gGame->dinkyTemple->lockedTexts[0]->Hide();
            gGame->dinkyTemple->lockedTexts[0]->Draw();
        }
    } else {
        if (gGame->dinkyTemple->lockedTexts[1]) {
            gGame->dinkyTemple->lockedTexts[1]->Hide();
            gGame->dinkyTemple->lockedTexts[1]->Draw();
        }
    }
}

// Fills and shows the captions of the buttons. The first argument is what the back button does (0 previous option,
// 1 leave, 2 restart), the second is 0 for the next option and otherwise for the start of the game.
void DinkyTemple__ShowBackAndAdvance(ts_Actor* ts, int thread) {
    int back = ts_PopInt(ts, thread);
    int advance = ts_PopInt(ts, thread);
    DinkyTemple* temple = gGame->dinkyTemple;
    TextItem* backText = Text(temple->exitText);
    if (backText && temple->nextText) {
        switch (back) {
        case 0:
        default: backText->SetText("Previous Option"); break;
        case 1: backText->SetText("Exit Dinky Temple"); break;
        case 2: backText->SetText("Restart the Temple"); break;
        }
        if (advance == 0) Text(gGame->dinkyTemple->nextText)->SetText("Next Option");
        else Text(gGame->dinkyTemple->nextText)->SetText("Start Dinky Game");
        gGame->dinkyTemple->exitText->Show();
        gGame->dinkyTemple->exitText->Draw();
        gGame->dinkyTemple->nextText->Show();
        gGame->dinkyTemple->nextText->Draw();
        gGame->dinkyTemple->exitIcon->Show();
        gGame->dinkyTemple->exitIcon->Draw();
        gGame->dinkyTemple->nextIcon->Show();
        gGame->dinkyTemple->nextIcon->Draw();
    }
}

void DinkyTemple__ShowHelp() {
    gGame->dinkyTemple->helpIcon->Show();
    gGame->dinkyTemple->helpIcon->Draw();
    gGame->dinkyTemple->helpText->Show();
    gGame->dinkyTemple->helpText->Draw();
}

void DinkyTemple__HideHelp() {
    gGame->dinkyTemple->helpIcon->Hide();
    gGame->dinkyTemple->helpIcon->Draw();
    gGame->dinkyTemple->helpText->Hide();
    gGame->dinkyTemple->helpText->Draw();
}

// The argument of these two is 0 for "Free Play", otherwise "Dinky Challenge" is meant.
void DinkyTemple__ShowFreeAndRoundText(ts_Actor* ts, int thread) {
    if (!ts_PopInt(ts, thread)) {
        if (gGame->dinkyTemple->modeTexts[0]) {
            gGame->dinkyTemple->modeTexts[0]->Show();
            gGame->dinkyTemple->modeTexts[0]->Draw();
        }
    } else {
        if (gGame->dinkyTemple->modeTexts[1]) {
            gGame->dinkyTemple->modeTexts[1]->Show();
            gGame->dinkyTemple->modeTexts[1]->Draw();
        }
    }
}

void DinkyTemple__HideFreeAndRoundText(ts_Actor* ts, int thread) {
    if (!ts_PopInt(ts, thread)) {
        if (gGame->dinkyTemple->modeTexts[0]) {
            gGame->dinkyTemple->modeTexts[0]->Hide();
            gGame->dinkyTemple->modeTexts[0]->Draw();
        }
    } else {
        if (gGame->dinkyTemple->modeTexts[1]) {
            gGame->dinkyTemple->modeTexts[1]->Hide();
            gGame->dinkyTemple->modeTexts[1]->Draw();
        }
    }
}

void DinkyTemple__IncrementNumberofWins(ts_Actor* ts, int thread) {
    if (ts_PopInt(ts, thread) == 0) gGame->dinkyTemple->numWins[0]++;
    else gGame->dinkyTemple->numWins[1]++;
}

void DinkyTemple__SetLastPlayerToWin(ts_Actor* ts, int thread) { gGame->dinkyTemple->lastWinner = ts_PopInt(ts, thread); }

void DinkyTemple__GetLastPlayerToWin(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, gGame->dinkyTemple->lastWinner); }

void DinkyTemple__GetTempleEnterWay(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, gGame->templeEnterWay); }

void DinkyTemple__SetTempleEnterWay(ts_Actor* ts, int thread) { gGame->templeEnterWay = ts_PopInt(ts, thread) != 0; }

// Chooses a random mini game that fits the number of players and pushes its place in the list.
void DinkyTemple__RandomizeDinkyGame(ts_Actor* ts, int thread) {
    int i;
    CGameMgr* game;
    do {
        i = Rand__RangeInt(&gRandomSeed, 0, gGame->dinkyTemple->numLevels - 1);
        game = gGame;
        game->dinkyLevel = game->dinkyTemple->levels[i];
    } while (!game->twoPlayers ? (gLevels[game->dinkyLevel].flags & LEVEL_TWO_PLAYERS)
                               : !(gLevels[game->dinkyLevel].flags & LEVEL_TWO_PLAYERS) &&
                                     !(gLevels[game->dinkyLevel].flags & LEVEL_ONE_OR_TWO_PLAYERS));
    gGame->dinkyTemple->cursor = i;
    ts_PushInt(ts, thread, i);
}

void DinkyTemple__GetNumberOfWins(ts_Actor* ts, int thread) {
    DinkyTemple* temple = gGame->dinkyTemple;
    int second = temple->numWins[1];
    ts_PushInt(ts, thread, temple->numWins[0]);
    ts_PushInt(ts, thread, second);
}

void DinkyTemple__ResetNumberOfWins() {
    CGameMgr* game = gGame;
    game->dinkyTemple->numWins[0] = 0;
    game->dinkyTemple->numWins[1] = 0;
}

// How far the best player is in a challenge of 3, 5 or 7 rounds: 2 when the challenge is won, 1 shortly before, else 0.
void DinkyTemple__GetRoundsTarget(ts_Actor* ts, int thread) {
    int target = 0;
    DinkyTemple* temple = gGame->dinkyTemple;
    int first = temple->numWins[0];
    int second = temple->numWins[1];
    switch (temple->numRounds) {
    case 3:
        if (first > 0 || second > 0) target = 1;
        if (first > 1 || second > 1) target = 2;
        break;
    case 5:
        if (first > 2 || second > 2) target = 1;
        if (first > 3 || second > 3) target = 2;
        break;
    case 7:
        if (first > 2 || second > 2) target = 1;
        if (first > 4 || second > 4) target = 2;
        break;
    }
    ts_PushInt(ts, thread, target);
}

void DinkyTemple__GetCurrentRound(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, gGame->dinkyTemple->currentRound); }

void DinkyTemple__SetCurrentRound(ts_Actor* ts, int thread) { gGame->dinkyTemple->currentRound = ts_PopInt(ts, thread); }

void DinkyTemple__CheckForUnlockedGamesandCharacters() { gGame->dinkyTemple->RefreshUnlocked(); }

void DinkyTemple__Play2DSound(ts_Actor* ts, int thread) {
    int owned;
    Sfx__Play2D(ts_PopString(ts, thread, &owned), 1.0f, 0, 0.0f);
}

// The name is used after it has been freed.
void DinkyTemple__Play3DSound(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    Vec3f pos(x, y, z);
    if (owned && name) delete[] name;
    Sfx__Play3DAtPos(name, &pos, 0);
}

// Creates the texts and button pictures of the temple, all hidden.
void DinkyTemple__InitializeText() {
    gGame->dinkyTemple->gameName = new TextItem;
    gGame->dinkyTemple->gameName->SetShadow(1, 0xFF, 2, 2);
    gGame->dinkyTemple->gameName->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    Styled(gGame->dinkyTemple->gameName)->SetTextStyle(40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    gGame->dinkyTemple->gameName->SetPivot(0.5f, 0.5f);
    gGame->dinkyTemple->gameName->SetPos(320.0f, 240.0f);
    gGame->dinkyTemple->gameName->Hide();

    gGame->dinkyTemple->lockedTexts[0] = new TextItem;
    gGame->dinkyTemple->lockedTexts[0]->SetShadow(1, 0xFF, 2, 2);
    gGame->dinkyTemple->lockedTexts[0]->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    Styled(gGame->dinkyTemple->lockedTexts[0])->SetTextStyle(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    gGame->dinkyTemple->lockedTexts[0]->SetPivot(0.5f, 0.5f);
    gGame->dinkyTemple->lockedTexts[0]->SetPos(160.0f, 325.0f);
    Text(gGame->dinkyTemple->lockedTexts[0])->SetText("Player Picked");
    gGame->dinkyTemple->lockedTexts[0]->Hide();

    gGame->dinkyTemple->lockedTexts[1] = new TextItem;
    gGame->dinkyTemple->lockedTexts[1]->SetShadow(1, 0xFF, 2, 2);
    gGame->dinkyTemple->lockedTexts[1]->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    Styled(gGame->dinkyTemple->lockedTexts[1])->SetTextStyle(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    gGame->dinkyTemple->lockedTexts[1]->SetPivot(0.5f, 0.5f);
    gGame->dinkyTemple->lockedTexts[1]->SetPos(480.0f, 325.0f);
    Text(gGame->dinkyTemple->lockedTexts[1])->SetText("Player Picked");
    gGame->dinkyTemple->lockedTexts[1]->Hide();

    gGame->dinkyTemple->modeTexts[0] = new TextItem;
    gGame->dinkyTemple->modeTexts[0]->SetShadow(1, 0xFF, 2, 2);
    gGame->dinkyTemple->modeTexts[0]->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    Styled(gGame->dinkyTemple->modeTexts[0])->SetTextStyle(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    gGame->dinkyTemple->modeTexts[0]->SetPivot(0.5f, 0.5f);
    gGame->dinkyTemple->modeTexts[0]->SetPos(480.0f, 200.0f);
    Text(gGame->dinkyTemple->modeTexts[0])->SetText("Free Play");
    gGame->dinkyTemple->modeTexts[0]->Hide();

    gGame->dinkyTemple->modeTexts[1] = new TextItem;
    gGame->dinkyTemple->modeTexts[1]->SetShadow(1, 0xFF, 2, 2);
    gGame->dinkyTemple->modeTexts[1]->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    Styled(gGame->dinkyTemple->modeTexts[1])->SetTextStyle(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    gGame->dinkyTemple->modeTexts[1]->SetPivot(0.5f, 0.5f);
    gGame->dinkyTemple->modeTexts[1]->SetPos(160.0f, 200.0f);
    Text(gGame->dinkyTemple->modeTexts[1])->SetText("Dinky Challenge");
    gGame->dinkyTemple->modeTexts[1]->Hide();

    gGame->dinkyTemple->exitIcon = new MenuItem;
    gGame->dinkyTemple->exitIcon->Init(gWorld->hud->textures, 0x16, 0, 1, 1);
    gGame->dinkyTemple->exitIcon->UseImageSize();
    gGame->dinkyTemple->exitIcon->SetPivot(0.0f, 0.0f);
    gGame->dinkyTemple->exitIcon->SetPos(410.0f, 37.0f);
    gGame->dinkyTemple->exitIcon->SetLayer(0x1000);
    gGame->dinkyTemple->exitIcon->Hide();
    gGame->dinkyTemple->exitIcon->Draw();

    gGame->dinkyTemple->exitText = new TextItem;
    gGame->dinkyTemple->exitText->SetShadow(1, 0xFF, 2, 2);
    gGame->dinkyTemple->exitText->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    Styled(gGame->dinkyTemple->exitText)->SetTextStyle(24.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    gGame->dinkyTemple->exitText->SetPivot(0.0f, 0.0f);
    gGame->dinkyTemple->exitText->SetPos(450.0f, 40.0f);
    Text(gGame->dinkyTemple->exitText)->SetText("Exit Dinky Temple");
    gGame->dinkyTemple->exitText->Hide();

    gGame->dinkyTemple->nextIcon = new MenuItem;
    gGame->dinkyTemple->nextIcon->Init(gWorld->hud->textures, 0x17, 0, 1, 1);
    gGame->dinkyTemple->nextIcon->UseImageSize();
    gGame->dinkyTemple->nextIcon->SetPivot(0.0f, 0.0f);
    gGame->dinkyTemple->nextIcon->SetPos(410.0f, 72.0f);
    gGame->dinkyTemple->nextIcon->SetLayer(0x1000);
    gGame->dinkyTemple->nextIcon->Hide();
    gGame->dinkyTemple->nextIcon->Draw();

    gGame->dinkyTemple->nextText = new TextItem;
    gGame->dinkyTemple->nextText->SetShadow(1, 0xFF, 2, 2);
    gGame->dinkyTemple->nextText->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    Styled(gGame->dinkyTemple->nextText)->SetTextStyle(24.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    gGame->dinkyTemple->nextText->SetPivot(0.0f, 0.0f);
    gGame->dinkyTemple->nextText->SetPos(450.0f, 75.0f);
    Text(gGame->dinkyTemple->nextText)->SetText("Next Option");
    gGame->dinkyTemple->nextText->Hide();

    gGame->dinkyTemple->helpIcon = new MenuItem;
    gGame->dinkyTemple->helpIcon->Init(gWorld->hud->textures, 0x19, 0, 1, 1);
    gGame->dinkyTemple->helpIcon->UseImageSize();
    gGame->dinkyTemple->helpIcon->SetPivot(0.0f, 0.0f);
    gGame->dinkyTemple->helpIcon->SetPos(410.0f, 107.0f);
    gGame->dinkyTemple->helpIcon->SetLayer(0x1000);
    gGame->dinkyTemple->helpIcon->Hide();
    gGame->dinkyTemple->helpIcon->Draw();

    gGame->dinkyTemple->helpText = new TextItem;
    gGame->dinkyTemple->helpText->SetShadow(1, 0xFF, 2, 2);
    gGame->dinkyTemple->helpText->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    Styled(gGame->dinkyTemple->helpText)->SetTextStyle(24.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    gGame->dinkyTemple->helpText->SetPivot(0.0f, 0.0f);
    gGame->dinkyTemple->helpText->SetPos(450.0f, 110.0f);
    Text(gGame->dinkyTemple->helpText)->SetText("Help");
    gGame->dinkyTemple->helpText->Hide();
}

void DinkyTemple__DestroyText() { gGame->dinkyTemple->DestroyText(); }

// Always true in this version.
void DinkyTemple__CheckForTwoControllers(ts_Actor* ts, int thread) {
    ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, 1);
}
}
