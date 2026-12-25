// The "Audio Setting" screen, opened from the main menu and from the pause menu: stereo or mono, the two volumes, rumble.
#define OWNS_8004A4E4
#include "game/functions.h"
#include "game/avatar.h"        // not used, but Setup only comes out right with its constants
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/sound.h"
#include "game/world.h"

// While the screen is open, AudioOptionsMenu::oldMode and oldRumble hold the settings that the player changes;
// mode and rumble keep those from when it was opened.

// Ids of the entries.
enum AudioOption {
    kOutputMode = 0x102,
    kSoundVolume = 0x103,
    kMusicVolume = 0x104,
    kRumble1 = 0x105,
    kDefaults = 0x106,
    kRumble2 = 0x107
};
const int kDone = 0x80000001;

// Images of shell\gadgets.dbl.
enum GadgetImage {
    kImageFrame = 9,
    kImageMove = 0x12,
    kImageSelect = 0x17,
    kImageCancel = 0x18,
    kImageRumbleLabelOn = 0x1F,
    kImageRumbleLabelOff = 0x20,
    kImageRumbleBoxOn = 0x21,
    kImageRumbleBoxOff = 0x22,
    kImageTitle = 0x23,
    kImageBarOff = 0x24,
    kImageBarOn = 0x25,
    kImageStereoOn = 0x26,
    kImageStereoOff = 0x27,
    kImageMonoOn = 0x28,
    kImageMonoOff = 0x29
};

enum { kFrameLayer = 20000, kGadgetLayer = 0x6000 };

// Setup only comes out right with this as a function.
static inline int IsSetupState(const GameSetup* setup, int state) { return setup->state == state; }

// Whether there is a rumble setting for the second player too: in the mini games for two, and in the main menu.
#define SHOWS_TWO_PLAYERS() \
    (((gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME) && gGame->twoPlayers) || IsSetupState(gWorld->setup, SETUP_MAIN_MENU))

static inline int CountPlayers() {
    int n;
    if (SHOWS_TWO_PLAYERS()) n = 2;
    else n = 1;
    return n;
}

// Lit steps of a volume bar.
static inline int VolumeSteps(float volume) { return (int)(volume * 10.0f + 0.5f); }
// A volume rounded to a step of its bar.
#define ROUND_VOLUME(volume) ((float)(int)((volume) * 10.0f + 0.5f) * 0.1f)

// Builds the screen from the current settings and opens it.
void AudioOptionsMenu::Setup() {
    int level = gWorld->setup->level;
    int output = Audio__GetOutputMode(gSound);
    switch (output) {
    case 0: oldMode = 0; break;
    case 1: oldMode = 1; break;
    }
    for (int i = 0; i < 2; i++) oldRumble[i] = gGame->setup.rumble[i];

    LoadTextures("shell\\gadgets.dbl");
    float width = GetScreenWidthF() * 0.7f;
    float height;
    if (SHOWS_TWO_PLAYERS()) height = GetScreenHeightF() * 0.82f;
    else height = GetScreenHeightF() * 0.62f;
    Init(GetTextures(), kImageFrame, 0, 1, 1);
    SetScreenPos(0.5f, 0.5f);
    SetSize(width, height);
    SetColor(1.0f, 1.0f, 1.0f, 0.0f);
    SetMargins(0.0f, 0.0f, 0.0f, 40.0f);
    SetTitleStyle(50.0f, 0.0f, 0.5f);
    backFrame.SetColor(1.0f, 1.0f, 1.0f, 1.0f);

    list.Reset();
    list.SetEntryStyle(32.0f, -4.0f, 0.0f);
    list.SetEntryShadow(1, 0xFF, 2, 2);
    list.SetEntryPivot(1.0f);
    list.SetEntryColor(0.87f, 0.66f, 0.24f, 1.0f);
    list.SetSelectedColor(0.643f, 0.651f, 0.929f, 1.0f);
    list.SetSelectedScale(1.1f, 1.1f);
    list.AddItem("Audio Setting", kOutputMode);
    list.AddItem("Sound Volume", kSoundVolume);
    list.AddItem("Music Volume", kMusicVolume);
    list.AddItem("Player 1 Rumble Feature", kRumble1);
    if (SHOWS_TWO_PLAYERS()) list.AddItem("Player 2 Rumble Feature", kRumble2);
    list.AddItem("Default", kDefaults);
    list.AddItem("Done", kDone);
    float listWidth = GetWidth() * 0.4f;
    list.SetSize(listWidth, GetHeight() - frame.title.lineHeight - marginBottom);
    list.SetMargins(4.0f, 4.0f, 4.0f, 4.0f);
    float listX = list.GetWidth() * 0.73f;
    list.SetPos(listX, list.GetHeight() * 0.5f + frame.title.lineHeight);

    hints.SetHint(0, "Move", GetTextures(), kImageMove);
    hints.SetHint(1, "Select", GetTextures(), kImageSelect);
    hints.SetHint(2, "Cancel", GetTextures(), kImageCancel);
    hints.SetLabelStyles(32.0f, -4.0f, 0.0f);
    hints.SetScale(1.0f, 1.0f);
    hints.SetStacked(1);
    hints.SetHintOffset(0, 0.0f, 3.0f);
    hints.SetHintOffset(1, 145.0f, 3.0f);
    hints.SetHintOffset(2, 280.0f, 3.0f);

    float top;
    if (SHOWS_TWO_PLAYERS()) top = 36.0f;
    else top = 0.0f;
    float one = 1.0f;
    GetWidth();                     // the three sizes are not used
    list.GetWidth();
    list.GetHeight();
    title.Init(GetTextures(), kImageTitle, 0, 1, 1);
    title.SetScale(0.8f, 0.8f);
    title.SetPos(title.GetWidth() * 0.5f - 10.0f, 0.0f);
    title.SetColor(one, one, one, one);
    title.SetLayer(kGadgetLayer);

    mode = Audio__GetOutputMode(gSound);
    if (mode == 1) {
        stereo.Init(GetTextures(), kImageStereoOn, 0, 1, 1);
        mono.Init(GetTextures(), kImageMonoOff, 0, 1, 1);
    } else {
        stereo.Init(GetTextures(), kImageStereoOff, 0, 1, 1);
        mono.Init(GetTextures(), kImageMonoOn, 0, 1, 1);
    }
    stereo.SetOffset(240.0f, top + 57.0f);
    stereo.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    stereo.SetLayer(kGadgetLayer);
    mono.SetOffset(330.0f, top + 57.0f);
    mono.UseImageSize();
    mono.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    mono.SetLayer(kGadgetLayer);

    GameSetup* setup = &gGame->setup;
    soundVolume = oldSoundVolume = setup->sfxVolume;
    musicVolume = oldMusicVolume = setup->musicVolume;
    for (int i = 0; i < kBars; i++) {
        soundOn[i].Init(GetTextures(), kImageBarOn, 0, 1, 1);
        soundOff[i].Init(GetTextures(), kImageBarOff, 0, 1, 1);
        musicOn[i].Init(GetTextures(), kImageBarOn, 0, 1, 1);
        musicOff[i].Init(GetTextures(), kImageBarOff, 0, 1, 1);
    }
    LayoutBars();

    int players = SHOWS_TWO_PLAYERS() ? 2 : 1;
    for (int j = 0; j < players; j++) {
        rumble[j] = gGame->setup.rumble[j];
        if (rumble[j]) {
            rumbleBoxes[j].Init(GetTextures(), kImageRumbleBoxOn, 0, 1, 1);
            rumbleLabels[j].Init(GetTextures(), kImageRumbleLabelOn, 0, 1, 1);
        } else {
            rumbleBoxes[j].Init(GetTextures(), kImageRumbleBoxOff, 0, 1, 1);
            rumbleLabels[j].Init(GetTextures(), kImageRumbleLabelOff, 0, 1, 1);
        }
        float y = (float)j * 40.0f + 158.0f + top - (float)j * 5.0f;
        rumbleBoxes[j].SetOffset(240.0f, y);
        rumbleLabels[j].SetOffset(330.0f, y);
        rumbleBoxes[j].UseImageSize();
        rumbleBoxes[j].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        rumbleBoxes[j].SetLayer(kGadgetLayer);
        rumbleLabels[j].UseImageSize();
        rumbleLabels[j].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        rumbleLabels[j].SetLayer(kGadgetLayer);
    }

    frame.SetLayer(kFrameLayer);
    StreamQueue__SetPaused(&gSound->music, 0);
    const char* track = gLevels[level].music;
    if (strlen(track)) gSound->music.Queue(track, 1, 4.0f, 0.0f);
    gSound->music.cycle = 0;
    Open(0.75f, 0);
    SetIdleAnimation(1);
}

// Places the two volume bars. Every step has a lit and an unlit image, and the one that fits the volume is shown.
void AudioOptionsMenu::LayoutBars() {
    float top;
    if (SHOWS_TWO_PLAYERS()) top = 36.0f;
    else top = 0.0f;
    for (int i = 0; i < kBars; i++) {
        soundOn[i].SetImage(kImageBarOn, 0, 1, 1);
        soundOn[i].UseImageSize();
        soundOn[i].SetOffset(soundOn[i].GetWidth() * (float)i + 240.0f, top + 100.0f);
        soundOff[i].SetOffset(soundOff[i].GetWidth() * (float)i + 240.0f, top + 100.0f);
        musicOn[i].SetOffset(musicOn[i].GetWidth() * (float)i + 240.0f, top + 130.0f);
        musicOff[i].SetOffset(musicOff[i].GetWidth() * (float)i + 240.0f, top + 130.0f);

        soundOn[i].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        soundOn[i].SetLayer(kGadgetLayer);
        soundOn[i].HideSelf();
        soundOff[i].SetImage(kImageBarOff, 0, 1, 1);
        soundOff[i].UseImageSize();
        soundOff[i].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        soundOff[i].SetLayer(kGadgetLayer);
        soundOff[i].HideSelf();
        if (i < VolumeSteps(soundVolume) && soundVolume > 0.0f) soundOn[i].ShowSelf();
        else soundOff[i].ShowSelf();

        musicOn[i].SetImage(kImageBarOn, 0, 1, 1);
        musicOn[i].UseImageSize();
        musicOn[i].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        musicOn[i].SetLayer(kGadgetLayer);
        musicOn[i].HideSelf();
        musicOff[i].SetImage(kImageBarOff, 0, 1, 1);
        musicOff[i].UseImageSize();
        musicOff[i].SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        musicOff[i].SetLayer(kGadgetLayer);
        musicOff[i].HideSelf();
        if (i < VolumeSteps(musicVolume) && musicVolume > 0.0f) musicOn[i].ShowSelf();
        else musicOff[i].ShowSelf();
    }
}

// In a mini game for two only the player who opened the menu can use it.
void AudioOptionsMenu::PollInput() {
    if (!IsOpen()) return;
    int pads = 1;
    int level = gWorld->setup->level;
    if ((gLevels[level].flags & LEVEL_DINKY_GAME) && level != LEVEL_D_TMPL && gGame->twoPlayers) pads = 2;
    int players = 1;
    if ((gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME) && gGame->twoPlayers) players = 2;
    for (int i = 0; i < pads; i++) {
        if (players == 2 && gGame->menuDevice != i) continue;
        InputDevice* device = gInput->HasDevice(i) ? gInput->GetPlayerDevice(i) : 0;
        if (!device) continue;
        if (MenuInput__UpPressed(i)) {
            Sfx__Play2D("menu_up", 1.0f, 0, 2.0f);
            OnUp();
        }
        if (MenuInput__DownPressed(i)) {
            Sfx__Play2D("menu_down", 1.0f, 0, 0.0f);
            OnDown();
        }
        if (MenuInput__LeftPressed(i)) OnLeft();
        if (MenuInput__RightPressed(i)) OnRight();
        if (MenuInput__CancelPressed(i)) OnCancel();
        if (MenuInput__SelectPressed(i)) OnSelect();
    }
}

void AudioOptionsMenu::ToggleStereo() {
    if ((oldMode ^= 1) != 0) {
        Audio__SetOutputMode(gSound, 1);
        stereo.SetImage(kImageStereoOn, 0, 1, 1);
        mono.SetImage(kImageMonoOff, 0, 1, 1);
    } else {
        Audio__SetOutputMode(gSound, 0);
        stereo.SetImage(kImageStereoOff, 0, 1, 1);
        mono.SetImage(kImageMonoOn, 0, 1, 1);
    }
}

// Switching it on lets the controller rumble for half a second.
void AudioOptionsMenu::ToggleRumble(int player) {
    int on = oldRumble[player] ^= 1;
    if (on) {
        if (gInput->HasDevice(player)) {
            gInput->GetPlayerDevice(player)->rumbleOn = 1;
            gInput->GetPlayerDevice(player)->StartRumbleFor(500, 200, 0);
        }
        rumbleBoxes[player].SetImage(kImageRumbleBoxOn, 0, 1, 1);
        rumbleLabels[player].SetImage(kImageRumbleLabelOn, 0, 1, 1);
    } else {
        if (gInput->HasDevice(player)) {
            gInput->GetPlayerDevice(player)->StopRumble(1);
            gInput->GetPlayerDevice(player)->rumbleOn = on;
        }
        rumbleBoxes[player].SetImage(kImageRumbleBoxOff, 0, 1, 1);
        rumbleLabels[player].SetImage(kImageRumbleLabelOff, 0, 1, 1);
    }
    gGame->setup.rumble[player] = oldRumble[player];
}

// The dialog follows the volume of the sounds.
void AudioOptionsMenu::Update() {
    if (!IsOpen()) return;
    PollInput();
    if (!IsOpen()) return;
    Audio__SetMasterSfxVolume(gSound, soundVolume);
    Audio__SetMasterMusicVolume(gSound, musicVolume);
    CSoundMgr* sound = gSound;
    Audio__SetMasterDialogVolume(sound, Audio__GetMasterSfxVolume(sound));
}

void AudioOptionsMenu::OnUp() { list.OnUp(); }

void AudioOptionsMenu::OnDown() { list.OnDown(); }

// Switches the selected setting on (stereo, rumble) or turns its volume down.
void AudioOptionsMenu::OnLeft() {
    switch (list.GetSelectedId()) {
    case kOutputMode:
        if (!oldMode) {
            ToggleStereo();
            Sfx__Play2D("menu_left", 1.0f, 0, 2.0f);
        }
        break;
    case kSoundVolume:
        if (soundVolume > 0.0f) {
            soundVolume -= 0.1f;
            soundVolume = ROUND_VOLUME(soundVolume);
            LayoutBars();
            Sfx__Play2D("menu_left", 1.0f, 0, 2.0f);
        }
        break;
    case kMusicVolume:
        if (musicVolume > 0.0f) {
            musicVolume -= 0.1f;
            musicVolume = ROUND_VOLUME(musicVolume);
            LayoutBars();
        }
        break;
    case kRumble1:
        if (!oldRumble[0]) {
            ToggleRumble(0);
            Sfx__Play2D("menu_left", 1.0f, 0, 2.0f);
        }
        break;
    case kRumble2:
        if (!oldRumble[1]) {
            ToggleRumble(1);
            Sfx__Play2D("menu_left", 1.0f, 0, 2.0f);
        }
        break;
    }
}

// Switches the selected setting off (mono, no rumble) or turns its volume up.
void AudioOptionsMenu::OnRight() {
    switch (list.GetSelectedId()) {
    case kOutputMode:
        if (oldMode) {
            ToggleStereo();
            Sfx__Play2D("menu_right", 1.0f, 0, 2.0f);
        }
        break;
    case kSoundVolume:
        soundVolume += 0.1f;
        soundVolume = ROUND_VOLUME(soundVolume);
        if (soundVolume > 1.0f) {
            soundVolume = 1.0f;
        } else {
            LayoutBars();
            Sfx__Play2D("menu_right", 1.0f, 0, 2.0f);
        }
        break;
    case kMusicVolume:
        musicVolume += 0.1f;
        musicVolume = ROUND_VOLUME(musicVolume);
        if (musicVolume > 1.0f) {
            musicVolume = 1.0f;
        } else {
            LayoutBars();
        }
        break;
    case kRumble1:
        if (oldRumble[0]) {
            ToggleRumble(0);
            Sfx__Play2D("menu_right", 1.0f, 0, 2.0f);
        }
        break;
    case kRumble2:
        if (oldRumble[1]) {
            ToggleRumble(1);
            Sfx__Play2D("menu_right", 1.0f, 0, 2.0f);
        }
        break;
    }
}

// Closes the screen and restores the settings from when it was opened. The game setup still gets the changed output mode.
void AudioOptionsMenu::OnCancel() {
    Audio__Pause(gSound, 0);
    Transition(0.2f, 0);
    Audio__SetMasterSfxVolume(gSound, oldSoundVolume);
    Audio__SetMasterMusicVolume(gSound, oldMusicVolume);
    CSoundMgr* sound = gSound;
    Audio__SetMasterDialogVolume(sound, Audio__GetMasterSfxVolume(sound));
    Audio__SetOutputMode(gSound, mode);
    GameSetup* setup = &gGame->setup;
    setup->stereo = oldMode;
    setup->sfxVolume = Audio__GetMasterSfxVolume(gSound);
    GameSetup* setup2 = &gGame->setup;
    setup2->musicVolume = Audio__GetMasterMusicVolume(gSound);
    int players = CountPlayers();
    for (int i = 0; i < players; i++) {
        if (gInput->HasDevice(i)) {
            gGame->setup.rumble[i] = rumble[i];
            gInput->GetPlayerDevice(i)->rumbleOn = rumble[i];
        }
    }
    if (gGame->unk_00EC) {              // opened from the main menu
        Audio__Resume(gSound, 1);
        gGame->menuScreen = 0;
        gWorld->mainMenu->Setup();
    } else {
        gWorld->hud->OpenPauseList();
    }
}

// "Default" resets everything, "Done" closes the screen and keeps the settings.
void AudioOptionsMenu::OnSelect() {
    switch (list.GetSelectedId()) {
    case kOutputMode:
    case kSoundVolume:
    case kMusicVolume:
    case kRumble1:
        break;
    case kDefaults: {
        musicVolume = soundVolume = 0.7f;
        oldMode = 1;
        Audio__SetOutputMode(gSound, 1);
        stereo.SetImage(kImageStereoOn, 0, 1, 1);
        mono.SetImage(kImageMonoOff, 0, 1, 1);
        CountPlayers();                 // not used: both players are reset
        for (int i = 0; i < 2; i++) {
            oldRumble[i] = 1;
            rumbleBoxes[i].SetImage(kImageRumbleBoxOn, 0, 1, 1);
            rumbleLabels[i].SetImage(kImageRumbleLabelOn, 0, 1, 1);
        }
        LayoutBars();
        break;
    }
    case kDone: {
        Transition(0.2f, 0);
        GameSetup* setup = &gGame->setup;
        setup->stereo = oldMode;
        setup->sfxVolume = Audio__GetMasterSfxVolume(gSound);
        GameSetup* setup2 = &gGame->setup;
        setup2->musicVolume = Audio__GetMasterMusicVolume(gSound);
        for (int i = 0; i < 2; i++) {
            if (gInput->HasDevice(i)) {
                gInput->GetPlayerDevice(i)->rumbleOn = oldRumble[i];
                gGame->setup.rumble[i] = oldRumble[i];
            }
        }
        if (gGame->unk_00EC) {          // opened from the main menu
            gGame->menuScreen = 0;
            Audio__Resume(gSound, 1);
            gWorld->mainMenu->Setup();
        } else {
            Audio__Pause(gSound, 0);
            StreamQueue__SetVolume(&gSound->music, gGame->setup.musicVolume * 0.25f);      // the music is quiet in the pause menu
            gWorld->hud->OpenPauseList();
        }
        break;
    }
    default:
        break;
    }
}
