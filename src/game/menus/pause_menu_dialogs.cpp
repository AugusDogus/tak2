// The pause menu of a level: its input, message boxes, entries, layout, the warp dialog and the hint box.
#define OWNS_8005B448
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/vtab.h"
#include "game/world.h"

// Ids of the entries of the pause menu and of the answers to its questions.
enum PauseMenuCommand {
    kContinue = 0x100,
    kAskEndGame = 0x101,            // "Quit" of a story level
    kEndGame = 0x102,
    kRefuseEndGame = 0x103,
    kAskQuitDinky = 0x104,
    kBackToMainMenu = 0x105,
    kRefuseQuit = 0x106,
    kHidePauseList = 0x107,
    kSaveGame = 0x108,
    kOptions = 0x10D,
    kAskQuit = 0x110,
    kQuit = 0x111,
    kAskRestartLevel = 0x112,
    kRestartLevel = 0x113,
    kRefuseRestart = 0x114,
    kAskRestartBossFight = 0x115,
    kControlInfo = 0x116,
    kCloseMessageBox = 0x127,       // "Continue" of the message box
    kContinueWithoutSave = 0x128,   // of the memory card screens
    kShowLoadMenu = 0x129,
    kRestartBossFight = 0x12A,
    kEndGameNow = 0x152,
    kJujuPotions = 0x169,
    kContinueFromCard = 0x16A,      // like kContinueWithoutSave, also sets lbl_80404E84
    kRestartDinkyGame = 0x16B,
    kEndDinkyGame = 0x16C,
    kLeaveTemple = 0x16D,
    kCloseChoice = 0x16E,
    kAskRestartTemple = 0x17C,
    kRefuseRestartTemple = 0x17D,
    kAskRestartDinkyGame = 0x17E,
    kRestartTemple = 0x181
};

// What the message box shows, in its dialog id.
enum MessageBoxId {
    kDeviceErrorBox = -1234,        // the disc cannot be read
    kAutosaveBox = -5677,           // the memory card was removed
    kInputOffBox = -5678            // turns off the pad functions MenuInput__UpPressed to MenuInput__Key14Pressed
};

// Images in shell\gadgets.dbl.
enum GadgetImage {
    kGadgetPanel = 9,
    kGadgetStick = 0x12,
    kGadgetY = 0x16,
    kGadgetSelect = 0x17,           // A
    kGadgetBack = 0x18,             // B
    kGadgetX = 0x19,
    kGadgetPaused = 0x2A            // the title "Paused"
};

// Bit in the value of a "warp" record: the destination can be chosen.
const int kWarpUnlocked = 2;

// InputDevice with the argument that slot 10 gets here; the function does nothing.
struct RumbleSwitch {
    char data[0xE8];
    VS8(slot0) VS2(slot8)
    virtual void AllowRumble(int on);
};

extern "C" {
extern S32 lbl_804055C8;            // error of the disc drive, 0 for none
extern S32 lbl_80405C50;            // mode of gTime when the device error box was opened
extern S32 lbl_8039A58C[8];         // the last buttons pressed in the pause menu, a ring
extern S32 lbl_8039A56C[8];         // the cheat: B X Y Y B X Y Y
extern S32 lbl_80404F50;            // number of entries written to lbl_8039A58C
extern S32 lbl_80404E84;
extern S32 lbl_80404E94;            // the card was just formatted: the menus cannot be left
void PauseMenu__ResultCallback(int id, void* menu);
void PauseMenu__SetupWarpDialog(PauseMenu* menu, PersistentEntry* here);
void GoToWarp(PersistentData* data, int level, const char* key, int value) asm("PersistentData__WarpTo");
const char* GetWarpName(PersistentData* data, PersistentEntry* warp, int isHere) asm("PersistentData__GetWarpTitle");
PersistentEntry* FindEntry(PersistentData* data, const char* name, const char* key, int level, int value, int match) asm("PersistentData__FindFirst");
PersistentEntry* FindNextEntry(PersistentData* data, const char* name, const char* key, int level, int value, int match, PersistentEntry* after) asm("PersistentData__FindNext");
}

// The word behind MenuList::SetCallbackArg tells what the message box is open for; the callback does not get it.
static inline int GetBoxId(MenuList& box) { return (int)box.callbackArg; }
static inline void SetBoxId(MenuList& box, int id) { box.callbackArg = (void*)id; }

static inline int IsMixing(AlchemyCardMenu* menu) { return menu->mixing; }

static inline InputDevice* GetConnectedDevice(int player) { return gInput->HasDevice(player) ? gInput->GetPlayerDevice(player) : 0; }

// Adds a set of buttons to the ring; when the last eight match the cheat, unk_0104 of the game is toggled.
static inline void RecordCheat(int buttons) {
    lbl_8039A58C[lbl_80404F50 % 8] = buttons;
    lbl_80404F50++;
    for (int k = 0; k <= 7; k++) {
        if (!(lbl_8039A56C[k] & lbl_8039A58C[(k + lbl_80404F50) % 8])) break;
        if (k == 7) gGame->unk_0104 ^= 1;
    }
}

// A direction of the alchemy screen: acts when it is pressed, after a second, and then every 0.15 s
// while it is held and `condition` is true.
#define REPEAT_DIRECTION(pressed, held, Action, timer, condition) \
    if (pressed(i)) {                                             \
        alchemy.Action();                                         \
        timer = 1.0f;                                             \
    } else if (timer > 0.0f) {                                    \
        if ((condition) && held((void*)i)) {                      \
            timer -= gTime.delta * 0.001f;                        \
            if (timer <= 0.0f) {                                  \
                alchemy.Action();                                 \
                timer = 0.15f;                                    \
            }                                                     \
        } else {                                                  \
            timer = 0.0f;                                         \
        }                                                         \
    }

// Shows or removes the box for a stream or disc error, then hands the buttons of every player to
// whatever is open: the alchemy screen, the pause menu, the title screen, a message or the warp dialog.
void PauseMenu::PollInput() {
    int musicError = StreamQueue__GetStreamError((char*)&gSound->music);
    int dialogError = StreamQueue__GetStreamError((char*)&gSound->dialog);
    int discError = lbl_804055C8;
    RumbleSwitch* rumble = (RumbleSwitch*)gInput->GetPlayerDevice(0);
    if (musicError || dialogError || discError) {
        if (!messageBox.IsOpen()) {
            messageBox.Init(textures, kGadgetPanel, 0, 1, 1);
            messageBox.SetScreenPos(0.5f, 0.5f);
            messageBox.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
            float w = GetScreenWidthF() * 0.7f;
            messageBox.SetSize(w, GetScreenHeightF() * 0.575f);
            messageBox.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
            messageBox.SetMessageStyle(32.0f, -4.0f, 0.5f);
            messageBox.message.SetWrapWidth(messageBox.GetWidth() - 40.0f);
            messageBox.SetMessageShadow(1, 0xFF, 2, 2);
            messageBox.Open(0.0f, 0);
            messageBox.SetIdleAnimation(1);
            messageBox.SetLayer(0xFE00);
            SetBoxId(messageBox, kDeviceErrorBox);
            messageBox.Draw();
            lbl_80405C50 = gTime.mode;
            if (lbl_80405C50) CWorld__SetPaused(gWorld, 1, 0, 0);
            rumble->AllowRumble(0);
        }
        if (musicError) messageBox.SetMessage(GetDiscErrorText(musicError));
        else if (dialogError) messageBox.SetMessage(GetDiscErrorText(dialogError));
        else if (discError) messageBox.SetMessage(GetDiscErrorText(discError));
    } else if (messageBox.IsOpen() && GetBoxId(messageBox) == kDeviceErrorBox) {
        messageBox.Transition(0.0f, 0);
        rumble->AllowRumble(1);
        if (lbl_80405C50) CWorld__SetPaused(gWorld, 0, 0, 0);
    }
    if (messageBox.IsOpen() && GetBoxId(messageBox) == kInputOffBox) MenuInput__SetEnabled(0);
    else MenuInput__SetEnabled(1);

    // A black picture behind the error box.
    if (messageBox.IsOpen() && GetBoxId(messageBox) == kDeviceErrorBox) {
        if (!unk_6CD6C.props.textures) {
            unk_6CD6C.Init(textures, kNoImage, 0, 1, 1);
            float w = GetScreenWidthF();
            unk_6CD6C.SetSize(w, GetScreenHeightF());
            unk_6CD6C.SetColor(0.0f, 0.0f, 0.0f, 1.0f);
            unk_6CD6C.SetLayer(messageBox.props.layer - 1);
            unk_6CD6C.Draw();
        }
    } else if (unk_6CD6C.props.textures) {
        unk_6CD6C.Clear();
    }

    GetScreenHeightF();
    F32 x, y;
    healthFrame.GetPos(&x, &y);
    healthFill.GetPos(&x, &y);
    healthIcon.GetPos(&x, &y);

    int numPolled = 1;
    if ((gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME) && gWorld->setup->level != LEVEL_D_TMPL && gGame->twoPlayers) numPolled = 2;
    int numPlayers = 1;
    if ((gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME) && gGame->twoPlayers) numPlayers = 2;
    if (unk_8AE00 != -1) numPolled = 0;
    for (int i = 0; i < numPolled; i++) {
        InputDevice* pad = GetConnectedDevice(i);
        if (!pad) continue;
        int start = MenuInput__StartPressed(i);
        MenuInput__Key14Pressed(i);
        if (!(gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME) && pad->IsPressed(15) && gWorld->setup->state == SETUP_LEVEL && !messageOpen) {
            if (!resultsDone) holdTime = 3.0f;
            PauseMenu_v120();
        }
        // With two players only the one who opened the menu can use it.
        if (alchemy.IsOpen() && (numPlayers != 2 || gGame->menuDevice == i)) {
            if (pad->IsPressed(PADKEY_Y)) {
                if (alchemy.UpdateMessage()) {
                    CWorld__ShowAlchemyCards(gWorld, 0);
                    Audio__Pause(gSound, 0);
                    gWorld->hud->messageOpen = 1;
                    gWorld->hud->OpenPauseList();
                } else {
                    alchemy.OnBack();
                }
            } else {
                REPEAT_DIRECTION(MenuInput__UpPressed, MenuInput__UpHeld, OnUp, repeatUp, IsMixing(&alchemy))
                REPEAT_DIRECTION(MenuInput__DownPressed, MenuInput__DownHeld, OnDown, repeatDown, IsMixing(&alchemy))
                REPEAT_DIRECTION(MenuInput__LeftPressed, MenuInput__LeftHeld, OnLeft, repeatLeft, !IsMixing(&alchemy))
                REPEAT_DIRECTION(MenuInput__RightPressed, MenuInput__RightHeld, OnRight, repeatRight, !IsMixing(&alchemy))
                if (pad->IsPressed(PADKEY_A)) alchemy.OnSelect();
                if (pad->IsPressed(PADKEY_X)) alchemy.OnHelp();
            }
        }
        if (start && gWorld->setup->state == SETUP_LEVEL && !messageOpen && !lbl_804050E8 && gWorld->setup->level != LEVEL_D_TMPL &&
            !Fade__IsActive(0) && !Fade__IsFadedOut(0)) {
            fn_8003CD24(0);
            if (pauseList.IsOpen()) {
                messageOpen = 0;
                CWorld__SetPaused(gWorld, 0, 0, 1);
            } else if (!messageOpen) {
                if (!(gGame->cutscenePlayer->flags & 0x8000)) {
                    BuildPauseMenu();
                    CWorld__SetPaused(gWorld, 1, 1, 1);
                }
            } else if (optionsList.IsOpen()) {
                optionsList.Choose(optionsList.GetSelectedId());
            }
        } else if (pauseList.IsOpen() || optionsList.IsOpen()) {
            MenuList* list = &pauseList;
            if (optionsList.IsOpen()) list = &optionsList;
            if (numPlayers == 2 && gGame->menuDevice != i) continue;
            if (start && pauseList.IsOpen()) {
                messageOpen = 0;
                gGame->menuDevice = -1;
                CWorld__SetPaused(gWorld, 0, 0, 1);
                for (unsigned j = 0; j < gWorld->setup->numPlayers; j++) Controller__ClearPresses(gInput->GetPlayerDevice(j));
            } else if (MenuInput__CancelPressed(i)) {
                list->OnCancel();
            }
            if (MenuInput__UpPressed(i)) {
                Sfx__Play2D("menu_up", 1.0f, 0, 2.0f);
                list->OnUp();
            }
            if (MenuInput__DownPressed(i)) {
                Sfx__Play2D("menu_down", 1.0f, 0, 0.0f);
                list->OnDown();
            }
            if (MenuInput__LeftPressed(i)) list->OnLeft();
            if (MenuInput__RightPressed(i)) list->OnRight();
            if (pauseList.IsOpen() && gWorld->setup->state == SETUP_LEVEL && gTime.mode == Clock::kPaused) {
                int buttons = 0;
                if (pad->IsPressed(PADKEY_UP)) buttons = 1;
                if (pad->IsPressed(PADKEY_DOWN)) buttons |= 2;
                if (pad->IsPressed(PADKEY_LEFT)) buttons |= 4;
                if (pad->IsPressed(PADKEY_RIGHT)) buttons |= 8;
                if (pad->IsPressed(PADKEY_Y)) buttons |= 0x10;
                if (pad->IsPressed(PADKEY_A)) buttons |= 0x20;
                if (pad->IsPressed(PADKEY_B)) buttons |= 0x40;
                if (pad->IsPressed(PADKEY_X)) buttons |= 0x80;
                if (pad->IsPressed(14)) buttons |= 0x100;
                if (pad->IsPressed(PADKEY_START)) buttons |= 0x200;
                if (buttons) RecordCheat(buttons);
            }
            MenuInput__Key14Pressed(i);
            if (MenuInput__SelectPressed(i)) list->OnSelect();
        } else if (shopList.isOpen) {
            if (MenuInput__SelectPressed(i)) {
                CloseShopList();
                CWorld__SetPaused(gWorld, 0, 0, 1);
            }
        } else if (titleScreen) {
            if (MenuInput__UpPressed(i)) titleScreen->MenuPage_v116();
            if (MenuInput__DownPressed(i)) titleScreen->MenuPage_v117();
            if (MenuInput__LeftPressed(i)) titleScreen->MenuPage_v118();
            if (MenuInput__RightPressed(i)) titleScreen->MenuPage_v119();
            if (MenuInput__SelectPressed(i)) titleScreen->MenuPage_v120();
            if (MenuInput__CancelPressed(i)) titleScreen->MenuPage_v121();
            if (MenuInput__StartPressed(i)) titleScreen->MenuPage_v122();
            if (MenuInput__Key14Pressed(i)) titleScreen->MenuPage_v123();
        } else if (messageBox.IsOpen() && GetBoxId(messageBox) == kAutosaveBox) {
            MenuList* list = &messageBox;
            if (MenuInput__SelectPressed(i)) list->OnSelect();
        } else if (warpDialog.isOpen) {
            if (MenuInput__SelectPressed(i)) {
                if (warps) GoToWarp(&gGame->persistentData, ((PersistentEntry**)warps)[warpIndex]->level, ((PersistentEntry**)warps)[warpIndex]->key, kWarpUnlocked);
                CloseWarpDialog();
            } else if (MenuInput__UpPressed(i) || MenuInput__LeftPressed(i)) {
                warpIndex--;
                if (warpIndex < 0) warpIndex = warpCount - 1;
                PauseMenu__SetupWarpDialog(this, (PersistentEntry*)warpHere);
            } else if (MenuInput__DownPressed(i) || MenuInput__RightPressed(i)) {
                warpIndex++;
                if (warpIndex >= warpCount) warpIndex = 0;
                PauseMenu__SetupWarpDialog(this, (PersistentEntry*)warpHere);
            } else if (MenuInput__CancelPressed(i)) {
                warpHeld = 1;
            } else if (warpHeld && !MenuInput__CancelHeld(i)) {
                // B closes the dialog when it is released.
                CloseWarpDialog();
            }
        }
    }
}

// Opens a box with a title, a text and two entries. f gets the id of the chosen entry and arg.
void PauseMenu::OpenMessage(const char* title, const char* text, const char* item1, const char* item2, int id1, int id2, ResultFunction f, void* arg, int selectFirst) {
    optionsList.ClearItems();
    optionsList.SetTitle(title);
    optionsList.SetMessage(text);
    optionsList.AddItem(item1, id1);
    optionsList.AddItem(item2, id2);
    optionsList.SelectItem(id2);
    optionsList.Open(0.75f, 0);
    optionsList.SetCancelId(id2);
    if (selectFirst) optionsList.SelectItem(id1);
    else optionsList.SelectItem(id2);
    optionsList.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
    optionsList.SetMessageStyle(30.0f, -4.0f, 0.5f);
    optionsList.message.SetWrapWidth(optionsList.GetWidth() - 40.0f);
    messageOpen = 1;
    if (!arg) arg = this;
    optionsList.SetCallback(f, (int)arg);
}

// Opens a box with a title and two entries, and stops the game.
void PauseMenu::OpenChoice(const char* title, const char* item1, const char* item2, int id1, int id2, ResultFunction f, void* arg) {
    optionsList.ClearItems();
    optionsList.SetMessage("");
    optionsList.SetTitle(title);
    optionsList.AddItem(item1, id1);
    optionsList.AddItem(item2, id2);
    optionsList.SelectItem(id1);
    optionsList.Open(0.75f, 0);
    optionsList.SetCancelId(id2);
    messageOpen = 1;
    gTime.SetMode(Clock::kPaused);
    gWorld->currentGameSpeed = 0.0f;
    gWorld->gameSpeed = 0.0f;
    for (unsigned i = 0; i < gWorld->setup->numPlayers; i++) gInput->GetPlayerDevice(i)->StopRumble(1);
    CWorld__SetPlayerControl(gWorld, 0);
    if (!arg) arg = this;
    optionsList.SetCallback(f, (int)arg);
}

void PauseMenu::OpenPauseList() {
    lbl_80404E94 = 0;
    pauseList.SetIdleAnimation(1);
    pauseList.Open(0.0f, 0);
    Sfx__Play2D("menu_entry", 1.0f, 0, 0.0f);
}

void PauseMenu::ClosePauseList() {
    pauseList.Transition(0.2f, 0);
}

void PauseMenu::CloseMessage() {
    optionsList.Transition(0.2f, 0);
    messageAnswered = 1;
    messageOpen = 0;
}

// Callback of the lists: arg is the pause menu.
extern "C" void PauseMenu__ResultCallback(int id, void* menu) {
    if (menu) ((PauseMenu*)menu)->OnResult(id);
}

// Lets the game run again and forgets the buttons that are held.
#define RESUME_GAME()                                                  \
    CWorld__SetPaused(gWorld, 0, 0, 1);                                      \
    for (i = 0; i < gWorld->setup->numPlayers; i++) Controller__ClearPresses(gInput->GetPlayerDevice(i));

// Does what an entry of the pause menu or an answer to one of its questions stands for.
void PauseMenu::OnResult(int id) {
    CAvatar* player;
    unsigned i;
    switch (id) {
    case kContinueWithoutSave:
        optionsList.Transition(0.2f, 0);
        gGame->setup.unk_24 = 2;
        CWorld__LeaveLevel_800680E4(gWorld, -1, 0);
        break;
    case kContinueFromCard:
        lbl_80404E84 = 1;
        optionsList.Transition(0.2f, 0);
        gGame->setup.unk_24 = 2;
        CWorld__LeaveLevel_800680E4(gWorld, -1, 0);
        break;
    case kShowLoadMenu:
        optionsList.Transition(0.2f, 0);
        gGame->menuScreen = 0;
        gGame->moviePlaying = 1;
        gWorld->inGame = 1;
        CWorld__OpenLoadMenu(gWorld);
        break;
    case kAskRestartDinkyGame:
        messageOpen = 1;
        pauseList.Transition(0.2f, 0);
        OpenChoice("Restart Game?", "Restart Game", "Cancel", kRestartDinkyGame, kRefuseQuit, PauseMenu__ResultCallback, this);
        optionsList.SelectItem(kRefuseQuit);
        Sfx__Play2D("menu_entry", 1.0f, 0, 0.0f);
        break;
    case kRestartDinkyGame:
        CEventDispatcher__SendToAll(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | 0x14E, 0, this);
        gGame->menuDevice = -1;
        levelEnded = 0;
        player = gWorld->GetPlayer(0);
        CAvatar__ClearSafePlaces((char*)player);
        CWorld__RespawnPlayer(gWorld, 0);
        CAvatar__SetHealth(player, 1.0f);
        if (gGame->twoPlayers) {
            CAvatar* player2 = gWorld->GetPlayer(1);
            CAvatar__ClearSafePlaces((char*)player2);
            CWorld__RespawnPlayer(gWorld, 1);
            CAvatar__SetHealth(player2, 1.0f);
        }
        CloseMessage();
        gGame->unk_00CC = 0;
        pauseList.Transition(0.2f, 0);
        messageOpen = 0;
        RESUME_GAME();
        break;
    case kEndDinkyGame:
        optionsList.Transition(0.2f, 0);
        gGame->unk_00CC = 0;
        CWorld__LeaveLevel_80070AF0(gWorld);
        break;
    case kCloseChoice:
    case kRefuseRestartTemple:
        optionsList.Transition(0.2f, 0);
        messageOpen = 0;
        messageAnswered = 1;
        break;
    case kLeaveTemple:
        optionsList.Transition(0.2f, 0);
        gGame->dinkyTemple->DestroyText();
        gGame->dinkyTemple->Leave();
        break;
    case kAskRestartTemple:
        optionsList.Transition(0.2f, 0);
        if (gGame->dinkyTemple->roundPlay)
            OpenMessage("Restart the Temple", "Do you want to restart the temple?  All current Dinky Game settings will be lost.", "Restart Temple", "Return to Challenge", kRestartTemple, kRefuseRestartTemple, PauseMenu__ResultCallback, this, 0);
        else
            OpenMessage("Restart the Temple", "Do you want to restart the temple?  All current Dinky Game settings will be lost.", "Restart Temple", "Return to Free Mode", kRestartTemple, kRefuseRestartTemple, PauseMenu__ResultCallback, this, 0);
        break;
    case kRestartTemple:
        optionsList.Transition(0.2f, 0);
        messageOpen = 0;
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | 0x15C, 0, 0, 0);
        break;
    case kContinue:
        pauseList.Transition(0.2f, 0);
        messageOpen = 0;
        gGame->menuDevice = -1;
        RESUME_GAME();
        break;
    case kCloseMessageBox:
        messageBox.Transition(0.2f, 0);
        messageOpen = 0;
        RESUME_GAME();
        break;
    case kAskQuit:
        messageOpen = 1;
        pauseList.Transition(0.2f, 0);
        OpenChoice("Quit?", "Yes", "No", kQuit, kRefuseQuit, PauseMenu__ResultCallback, this);
        optionsList.SelectItem(kRefuseQuit);
        Sfx__Play2D("menu_entry", 1.0f, 0, 0.0f);
        break;
    case kAskRestartLevel:
        pauseList.Transition(0.2f, 0);
        messageOpen = 1;
        OpenChoice("Restart Level?", "Yes", "No", kRestartLevel, kRefuseRestart, PauseMenu__ResultCallback, this);
        optionsList.SelectItem(kRefuseRestart);
        Sfx__Play2D("menu_entry", 1.0f, 0, 0.0f);
        break;
    case kAskQuitDinky:
        pauseList.Transition(0.2f, 0);
        messageOpen = 1;
        if ((gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME) && gWorld->setup->level != LEVEL_D_TMPL &&
            gGame->dinkyTemple->roundPlay && !gGame->twoPlayers)
            OpenChoice("Quit the Challenge?", "Yes", "No", kEndGame, kRefuseQuit, PauseMenu__ResultCallback, this);
        else
            OpenChoice("Quit?", "Yes", "No", kEndGame, kRefuseQuit, PauseMenu__ResultCallback, this);
        optionsList.SelectItem(kRefuseQuit);
        Sfx__Play2D("menu_entry", 1.0f, 0, 0.0f);
        break;
    case kAskEndGame:
        pauseList.Transition(0.2f, 0);
        messageOpen = 1;
        OpenChoice("End Game?", "Yes", "No", kEndGame, kRefuseEndGame, PauseMenu__ResultCallback, this);
        optionsList.SelectItem(kRefuseEndGame);
        break;
    case kEndGameNow:
        messageOpen = 0;
        levelEnded = 0;
        gGame->menuScreen = 0;
        CPersistentData__SetInt(&gGame->persistentData, "bossFightRunning", 0);
        CWorld__LeaveLevel_80070AF0(gWorld);
        StreamQueue__FadeOut(&gSound->dialog, 0.0f);
        StreamQueue__Kill(&gSound->dialog);
        CloseMessage();
        break;
    case kRefuseEndGame:
    case kRefuseQuit:
    case kRefuseRestart:
    case kCancelMenuId:
        if (!pauseList.IsOpen()) {
            pauseList.Open(0.75f, 0);
            CloseMessage();
            messageOpen = 1;
        }
        break;
    case kEndGame:
        messageOpen = 0;
        levelEnded = 0;
        gGame->menuScreen = 0;
        gGame->menuDevice = -1;
        CPersistentData__SetInt(&gGame->persistentData, "bossFightRunning", 0);
        CWorld__LeaveLevel_80070AF0(gWorld);
        StreamQueue__FadeOut(&gSound->dialog, 0.0f);
        StreamQueue__Kill(&gSound->dialog);
        CloseMessage();
        break;
    case kQuit:
        levelEnded = 0;
        if (messageOpen) messageOpen = 0;
        CWorld__LeaveLevel_80070AF0(gWorld);
        CloseMessage();
        break;
    case kBackToMainMenu:
        levelEnded = 0;
        messageOpen = 0;
        gGame->menuScreen = 0;
        CWorld__GoToMainMenu(gWorld);
        CloseMessage();
        break;
    case kSaveGame:
        messageOpen = 1;
        pauseList.Transition(0.2f, 0);
        CWorld__OpenSaveMenu(gWorld);
        break;
    case kHidePauseList:
        messageOpen = 1;
        pauseList.Transition(0.2f, 0);
        break;
    case kOptions:
        messageOpen = 1;
        pauseList.Transition(0.2f, 0);
        gGame->unk_00EC = 0;
        audioOptions.Setup();
        Sfx__Play2D("menu_entry", 1.0f, 0, 0.0f);
        break;
    case kControlInfo:
        messageOpen = 1;
        pauseList.Transition(0.2f, 0);
        controlInfo.Setup();
        Sfx__Play2D("menu_entry", 1.0f, 0, 0.0f);
        break;
    case kJujuPotions:
        pauseList.Transition(0.2f, 0);
        CWorld__ShowAlchemyCards(gWorld, 1);
        break;
    case kAskRestartBossFight:
        pauseList.Transition(0.2f, 0);
        messageOpen = 1;
        OpenChoice("Restart Boss Fight?", "Yes", "No", kRestartBossFight, kRefuseRestart, PauseMenu__ResultCallback, this);
        optionsList.SelectItem(kRefuseRestart);
        break;
    case kRestartBossFight:
        levelEnded = 0;
        CEventDispatcher__Send((char*)&gEvents, 0xFFFF0000 | 0x8C, 0, this, 0);
        player = gWorld->GetPlayer(0);
        player->headScaleRest = 1.0f;
        BoneChainSet__ActivateAll((char*)player->chains);
        pauseList.Transition(0.2f, 0);
        CloseMessage();
        messageOpen = 0;
        RESUME_GAME();
        break;
    case kRestartLevel:
        // The river levels go back to the checkpoint without loading.
        if (gWorld->setup->level == LEVEL_ST1RR1 || gWorld->setup->level == LEVEL_ST1RR2 || gWorld->setup->level == LEVEL_ST2RR3) {
            CEventDispatcher__Send((char*)&gEvents, 0xFFFF0000 | 0x8C, 0, this, 0);
            levelEnded = 0;
            player = gWorld->GetPlayer(0);
            CAvatar__ClearSafePlaces((char*)player);
            CWorld__RespawnPlayer(gWorld, 0);
            SaveGame__RespawnActors((char*)gGame->saveGame);
            player->deathDelay = 0.0f;
            CAvatar__SetHealth(player, 1.0f);
            CloseMessage();
            pauseList.Transition(0.2f, 0);
            messageOpen = 0;
            RESUME_GAME();
        } else {
            messageOpen = 0;
            CWorld* world = (CWorld*)CWorld__GetInstance();
            CWorld__EndLevel((char*)world, 3, 0, 0, 0, 0);
            CloseMessage();
            CWorld__LeaveLevel_800680E4(world, world->setup->level, -1);
        }
        break;
    }
}

void PauseMenu::PauseMenu_v108() {}

void PauseMenu::PauseMenu_v109() {}

void PauseMenu::LoadTextures() {
    PauseMenu_v107();
    textures = (void*)dblLoad("shell\\gadgets.dbl", 0, 0);
    hudTextures = (void*)dblLoad("fluff\\inventoryicons_gcn.dbl", 0, 0);
}

void PauseMenu::PauseMenu_v107() {}

// Sets up the pause menu, or the menu at the end of the level, and the box for its questions.
// During a boss fight the menu is higher.
void PauseMenu::BuildPauseMenu() {
    pauseList.ClearItems();
    AddChild(&pauseList);
    const char* title;
    if (levelEnded) title = "End of Level";
    else title = "Paused";
    float extraHeight = 0.0f;
    if (CPersistentData__GetInt((char*)&gGame->persistentData, "bossFightRunning")) extraHeight = 91.0f;
    pauseList.Init(textures, kGadgetPanel, 0, 1, 1);
    pauseList.SetScreenPos(0.5f, 0.5f);
    pauseList.SetSize(330.0f, extraHeight + 260.0f);
    pauseList.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    pauseList.SetLayer(0x7000);
    pauseList.frame.AddChild(&banner);
    if (levelEnded) {
        pauseList.SetTitle(title);
        pauseList.SetTitleStyle(75.0f, -4.0f, 0.5f);
        pauseList.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
        banner.Init(textures, kNoImage, 0, 1, 1);
        banner.HideSelf();
    } else {
        banner.Init(textures, kGadgetPaused, 0, 1, 1);
        banner.SetScale(0.8f, 0.8f);
        banner.SetPos(banner.GetWidth() * 0.25f, 10.0f);
        pauseList.SetTitleStyle(60.0f, -4.0f, 0.5f);
        banner.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        banner.SetLayer(0x6000);
        pauseList.SetTitleColor(0.0f, 0.0f, 0.0f, 0.0f);
    }
    pauseList.frame.SetColor(0.7f, 1.0f, 0.7f, 1.0f);
    pauseList.backFrame.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    pauseList.SetIdleAnimation(1);
    pauseList.SetEntryStyle(32.0f, -4.0f, 0.0f);
    pauseList.SetEntryColor(0.87f, 0.66f, 0.24f, 1.0f);
    pauseList.SetSelectedColor(0.91f, 0.79f, 0.55f, 1.0f);
    if (gWorld->setup->level <= LEVEL_PNRIFT3) {
        pauseList.SetSize(pauseList.props.width, pauseList.props.height + 32.0f);
        if (!levelEnded) pauseList.AddItem("Continue", kContinue);
        pauseList.AddItem("Quit", kAskEndGame);
        if (SaveGame__CanSaveNow((int)gGame->saveGame)) {
            GameSetup* setup = gWorld->setup;
            if (!(gLevels[setup->level].flags & LEVEL_DINKY_GAME) && setup->level != LEVEL_FINAL) pauseList.AddItem("Save Game", kSaveGame);
        }
        pauseList.AddItem("Control Information", kControlInfo);
        pauseList.AddItem("Options", kOptions);
        pauseList.AddItem("Juju Potions", kJujuPotions);
    }
    pauseList.ShowHighlight(1);
    pauseList.SetEntriesOffset(12.0f);
    pauseList.SetTreeColor(1.0f, 1.0f, 1.0f, 0.0f);
    pauseList.SetCallback(PauseMenu__ResultCallback, (int)this);
    pauseList.SetMargins(8.0f, 8.0f, 0.0f, 48.0f);
    pauseList.hints.SetLabelStyles(32.0f, -4.0f, 0.5f);
    pauseList.hints.SetHint(0, "Move", textures, kGadgetStick);
    pauseList.hints.SetHint(1, "Select", textures, kGadgetSelect);
    pauseList.hints.SetScale(1.0f, 1.1f);

    AddChild(&optionsList);
    optionsList.SetIdleAnimation(1);
    optionsList.Init(textures, kGadgetPanel, 0, 1, 1);
    float w = GetScreenWidthF() * 0.7f;
    optionsList.SetSize(w, GetScreenHeightF() * 0.62f);
    optionsList.SetScreenPos(0.5f, 0.5f);
    optionsList.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    optionsList.SetLayer(0x7000);
    optionsList.frame.title.SetSpacing(-4.0f);
    optionsList.frame.title.SetColor(0.82f, 0.48f, 0.14f, 1.0f);
    optionsList.backFrame.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    optionsList.ShowHighlight(1);
    optionsList.SetEntryStyle(60.0f, -4.0f, 0.0f);
    optionsList.SetEntryColor(0.87f, 0.66f, 0.24f, 1.0f);
    optionsList.SetSelectedColor(0.91f, 0.79f, 0.55f, 1.0f);
    optionsList.SetCallback(PauseMenu__ResultCallback, (int)this);
    optionsList.SetTreeColor(1.0f, 1.0f, 1.0f, 0.0f);
    optionsList.SetMargins(8.0f, 8.0f, 0.0f, 48.0f);
    optionsList.hints.SetLabelStyles(32.0f, -4.0f, 0.5f);
    optionsList.hints.SetHint(0, "Move", textures, kGadgetStick);
    optionsList.hints.SetHint(1, "Select", textures, kGadgetSelect);
    optionsList.hints.SetHint(2, "Back", textures, kGadgetBack);
    optionsList.hints.SetScale(1.0f, 1.1f);
    optionsList.hints.SetStacked(1);
    optionsList.hints.SetHintOffset(0, 35.0f, 3.0f);
    optionsList.hints.SetHintOffset(1, 185.0f, 3.0f);
    optionsList.hints.SetHintOffset(2, 325.0f, 3.0f);
    AddChild(&audioOptions);
    AddChild(&controlInfo);
}

// Changes the colour over the screen in the given time (seconds).
void PauseMenu::FadeTint(float time, float r, float g, float b, float a) {
    tint.EnsureAnimSet(0);
    tint.anims->color.r.SetSmooth(1);
    tint.anims->color.r.SetKey(0.0f, tint.props.color.r);
    tint.anims->color.r.SetKey(time, r);
    tint.anims->color.r.Restart(0);
    tint.anims->color.g.SetSmooth(1);
    tint.anims->color.g.SetKey(0.0f, tint.props.color.g);
    tint.anims->color.g.SetKey(time, g);
    tint.anims->color.g.Restart(0);
    tint.anims->color.b.SetSmooth(1);
    tint.anims->color.b.SetKey(0.0f, tint.props.color.b);
    tint.anims->color.b.SetKey(time, b);
    tint.anims->color.b.Restart(0);
    tint.anims->color.a.SetSmooth(1);
    tint.anims->color.a.SetKey(0.0f, tint.props.color.a);
    tint.anims->color.a.SetKey(time, a);
    tint.anims->color.a.Restart(0);
}

// Fills the warp dialog: where the player is, the chosen destination, and the buttons.
extern "C" void PauseMenu__SetupWarpDialog(PauseMenu* menu, PersistentEntry* here) {
    menu->warpDialog.Init(gWorld->hud->textures, kGadgetPanel, 0, 1, 1);
    menu->warpDialog.SetPivot(0.5f, 0.5f);
    menu->warpDialog.SetScreenPos(0.5f, 0.5f);
    menu->warpDialog.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    menu->warpDialog.SetTitleStyle(56.0f, -4.0f, 0.5f);
    menu->warpDialog.SetTitleShadow(1, 0xFF, 2, 2);
    menu->warpDialog.SetTitle("Warp?");
    PersistentEntry* destination = 0;
    if (menu->warpCount) destination = ((PersistentEntry**)menu->warps)[menu->warpIndex];
    char text[200];                 // not used
    const char* hereName = GetWarpName(&gGame->persistentData, here, 1);
    sprintf(text, "You are here:\n%s\nWarp destination:\n%s\n ", hereName, GetWarpName(&gGame->persistentData, destination, 0));
    menu->warpDialog.texts[0].SetOffset(0.0f, -50.0f);
    menu->warpDialog.SetText(0, "You are here:");
    menu->warpDialog.SetTextStyle(0, 30.0f, -4.0f);
    menu->warpDialog.SetTextColor(0, 1.0f, 1.0f, 1.0f, 1.0f);
    menu->warpDialog.texts[1].SetOffset(0.0f, -20.0f);
    menu->warpDialog.SetText(1, GetWarpName(&gGame->persistentData, here, 1));
    menu->warpDialog.SetTextStyle(1, 30.0f, -4.0f);
    menu->warpDialog.SetTextColor(1, 1.0f, 0.75f, 0.3f, 1.0f);
    menu->warpDialog.texts[2].SetOffset(0.0f, 10.0f);
    menu->warpDialog.SetText(2, "Warp destination:");
    menu->warpDialog.SetTextStyle(2, 30.0f, -4.0f);
    menu->warpDialog.SetTextColor(2, 1.0f, 1.0f, 1.0f, 1.0f);
    menu->warpDialog.texts[3].SetOffset(0.0f, 40.0f);
    menu->warpDialog.SetText(3, GetWarpName(&gGame->persistentData, destination, 0));
    menu->warpDialog.SetTextStyle(3, 30.0f, -4.0f);
    menu->warpDialog.SetTextColor(3, 1.0f, 0.75f, 0.3f, 1.0f);
    if (menu->warpCount > 1) menu->warpDialog.buttons[0].SetHint("Next", gWorld->hud->textures, kGadgetStick, kGadgetStick);
    menu->warpDialog.buttons[1].SetHint(!destination ? "OK" : "Warp", gWorld->hud->textures, kGadgetSelect, kGadgetSelect);
    menu->warpDialog.buttons[2].SetHint("Cancel", gWorld->hud->textures, kGadgetBack, kGadgetBack);
    menu->warpDialog.buttons[0].SetOffset(65.0f, 240.0f);
    if (menu->warpCount <= 1) {
        menu->warpDialog.buttons[1].SetOffset(110.0f, 234.0f);
        menu->warpDialog.buttons[2].SetOffset(200.0f, 234.0f);
    } else {
        menu->warpDialog.buttons[1].SetOffset(155.0f, 234.0f);
        menu->warpDialog.buttons[2].SetOffset(245.0f, 234.0f);
    }
    menu->warpDialog.buttons[0].icon.SetSize(50.0f, 50.0f);
    menu->warpDialog.buttons[1].icon.SetSize(30.0f, 30.0f);
    menu->warpDialog.buttons[2].icon.SetSize(30.0f, 30.0f);
    menu->warpDialog.buttons[0].SetScale(0.8f, 0.8f);
    menu->warpDialog.buttons[1].SetScale(0.8f, 0.8f);
    menu->warpDialog.buttons[2].SetScale(0.8f, 0.8f);
}

// Opens the warp dialog with the destinations that are unlocked, without the shrine the player is at,
// and stops the game.
extern "C" void PauseMenu__OpenWarpDialog(PauseMenu* menu, CActor* shrine) {
    menu->warpHere = 0;
    if (shrine) menu->warpHere = (S32)FindEntry(&gGame->persistentData, "warp", shrine->ts->info->name, gWorld->setup->level, 0, MATCH_NAME | MATCH_KEY | MATCH_LEVEL);
    menu->warpCount = 0;
    PersistentEntry* e;
    for (e = FindEntry(&gGame->persistentData, "warp", "", 0, 0, MATCH_NAME); e; e = FindNextEntry(&gGame->persistentData, "warp", "", 0, 0, MATCH_NAME, e)) {
        if (e != (PersistentEntry*)menu->warpHere && (e->value & kWarpUnlocked)) menu->warpCount++;
    }
    if (menu->warpCount) {
        menu->warps = (void**)MemAlloc(menu->warpCount * 4, 8);
        if (!menu->warps) return;
        menu->warpCount = 0;
        menu->warpIndex = 0;
        for (e = FindEntry(&gGame->persistentData, "warp", "", 0, 0, MATCH_NAME); e; e = FindNextEntry(&gGame->persistentData, "warp", "", 0, 0, MATCH_NAME, e)) {
            if (e != (PersistentEntry*)menu->warpHere && (e->value & kWarpUnlocked)) {
                if (e == (PersistentEntry*)gGame->persistentData.unk_0004) menu->warpIndex = menu->warpCount;
                menu->warps[menu->warpCount++] = e;
            }
        }
    }
    PauseMenu__SetupWarpDialog(menu, (PersistentEntry*)menu->warpHere);
    menu->warpDialog.SetIdleAnimation(1);
    menu->warpDialog.Open(0.0f, 0);
    menu->messageOpen = 1;
    gTime.SetMode(Clock::kPaused);
    gWorld->currentGameSpeed = 0.0f;
    gWorld->gameSpeed = 0.0f;
    for (int i = 0; i < (int)gWorld->setup->numPlayers; i++) {
        gInput->GetPlayerDevice(i)->StopRumble(1);
        CAvatar__EnableControl(gWorld->GetPlayer(i), 0);
    }
    menu->warpHeld = 0;
    gGame->hints.hints[3].delay = 4.0f;
}

void PauseMenu::CloseWarpDialog() {
    warpDialog.Transition(0.2f, 0);
    messageOpen = 0;
    // As a for loop the first turn would not load gWorld again.
    int i = 0;
    if (i < (int)gWorld->setup->numPlayers) do {
        CAvatar__EnableControl(gWorld->GetPlayer(i), 1);
        Controller__ClearPresses(gInput->GetPlayerDevice(i));
    } while (++i < (int)gWorld->setup->numPlayers);
    if (warps) {
        MemFree(warps);
        warps = 0;
    }
    gTime.SetMode(Clock::kNormal);
    gWorld->currentGameSpeed = 1.0f;
    gWorld->gameSpeed = 1.0f;
}

// Shows a hint at the bottom of the screen. Up to four characters of ^ * + @ { } [ ] stand for pad
// buttons: the picture of the button is put on the place of the character.
extern "C" void PauseMenu__OpenHintBox(PauseMenu* menu, const char* text) {
    enum { kMaxIcons = 4 };
    MenuListEntry* entries[kMaxIcons];
    int images[kMaxIcons];
    const char* places[kMaxIcons];
    char before[100];
    int i;
    menu->hintBox.Init(0, kNoImage, 0, 1, 1);
    menu->hintBox.SetPivot(0.5f, 0.5f);
    menu->hintBox.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    float w = GetScreenWidthF();
    menu->hintBox.SetSize(w, GetScreenHeightF());
    menu->hintBox.SetMessage(text);
    menu->hintBox.SetMessageStyle(30.0f, -4.0f, 0.5f);
    menu->hintBox.SetMessageColor(1.0f, 1.0f, 1.0f, 1.0f);
    // A dark bar behind the text.
    menu->hintBox.message.AddChild(&menu->hintBox.unk_A8C4);
    menu->hintBox.unk_A8C4.Init(menu->textures, kNoImage, 0, 1, 1);
    menu->hintBox.unk_A8C4.SetPivot(0.5f, 0.35f);
    w = GetScreenWidthF();
    menu->hintBox.unk_A8C4.SetSize(w, GetScreenHeightF() * 0.2f);
    menu->hintBox.unk_A8C4.SetPos(0.0f, 0.0f);
    menu->hintBox.unk_A8C4.SetLayer(-150);
    menu->hintBox.unk_A8C4.SetColor(0.0f, 0.0f, 0.0f, 0.6f);
    for (i = 0; i < kMaxIcons; i++) {
        entries[i] = menu->hintBox.FindItem(i);
        if (!entries[i]) {
            menu->hintBox.AddItem("", i);
            entries[i] = menu->hintBox.FindItem(i);
        }
    }
    menu->hintBox.SetScreenPos(0.5f, 1.0f);
    int n = 0;
    for (const char* p = text; *p && n < kMaxIcons; p++) {
        switch ((signed char)*p) {
        case '^': images[n] = kGadgetY; places[n] = p; n++; break;
        case '*': images[n] = kGadgetBack; places[n] = p; n++; break;
        case '+': images[n] = kGadgetSelect; places[n] = p; n++; break;
        case '@': images[n] = kGadgetX; places[n] = p; n++; break;
        case '{': images[n] = 0x1A; places[n] = p; n++; break;
        case '}': images[n] = 0x1B; places[n] = p; n++; break;
        case '[':
        case ']': images[n] = 0x1C; places[n] = p; n++; break;
        }
    }
    for (i = 0; i < kMaxIcons; i++) {
        if (i >= n || images[i] == -1) {
            menu->hintBox.SetItemIcons(i, 0, 0, -1);
            continue;
        }
        // The width of the text before the character gives its place on the line.
        strcpy(before, text);
        before[places[i] - text] = 0;
        menu->hintBox.SetMessage(before);
        float widthBefore = menu->hintBox.message.GetTextWidth();
        menu->hintBox.SetMessage(text);
        float width = menu->hintBox.message.GetTextWidth();
        float x = GetScreenWidthF() * 0.5f - width * 0.5f;
        x += widthBefore;
        switch (images[i]) {
        case kGadgetY: case kGadgetSelect: case kGadgetBack: case 0x1A: case 0x1B: case 0x1C: x += 5.0f; break;
        case kGadgetX: x += 10.0f; break;
        }
        float y = -198.0f - (float)i * 28.0f;
        switch (images[i]) {
        case 0x1A: case 0x1B: y += 2.0f; break;
        }
        menu->hintBox.SetItemIcons(i, gWorld->hud->textures, images[i], -1);
        entries[i]->icons[0].SetOffset(x - GetScreenWidthF() * 0.5f, y);
    }
    menu->hintBox.Open(0.0f, 1);
}

void PauseMenu::CloseHintBox() {
    hintBox.Transition(0.0f, 0);
}
