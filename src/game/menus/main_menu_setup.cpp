// The main menu: its background and entries on every screen, the way back, and the sound tests of "Art and Music".
#include "game/functions.h"
#include "game/engine.h"
#include "game/gfx.h"
#include "game/level.h"
#include "game/main_menu.h"
#include "game/sound.h"
#include "game/world.h"

// Images of the background.
enum MainMenuBackground {
    kImageMainLeft = 0,
    kImageMainRight = 1,
    kImagePanel = 2,
    kImageExtrasTop = 9,            // above the list
    kImageExtrasLeft = 0xA,
    kImageExtrasRight = 0xB,
    kImageCursor = 0xC,             // frames of its animation
    kImageCursorLast = 0x25
};

// Macros, since the arguments and the result of an inline function would be evaluated too early.
#define IS_LOCKED(key) (!CPersistentData__GetInt(&gGame->persistentData, key) && !gGame->unlockExtras)

// An entry that can be chosen once the key is in the persistent data.
#define ADD_LOCKABLE(key, label, id)                                    \
    if (IS_LOCKED(key)) self->AddItem("Locked Feature", kLockedFeature); \
    else self->AddItem(label, id)

// MainMenu::Setup: builds the screen gGame->menuScreen.
extern "C" void MainMenu__Setup(MainMenu* self) {
    float half = 0.5f;
    gMainMenuChoicePending = 0;
    gMainMenuChoiceDelay = half;
    float centerX = GetScreenWidthF() * half;
    float centerY = GetScreenHeightF() * half;
    self->list.SetSize(centerX, centerY);
    self->list.SetPivot(half, half);
    self->list.SetScreenPos(half, half);
    self->DeleteItems();
    if (gGame->menuScreen == kScreenMain) {
        self->extrasTop.Clear();
        self->extrasTopBar.Clear();
        self->backgroundLeft.Init(self->GetTextures(), kImageMainLeft, 0, 1, 1);
        float imageHeight = self->backgroundLeft.GetHeight();
        float imageWidth = self->backgroundLeft.GetWidth();
        float scaleY = GetScreenHeightF() / imageHeight;
        float scaleX = GetScreenWidthF() * half / imageWidth;
        float leftWidth = GetScreenWidthF() * half;
        self->backgroundLeft.SetSize(leftWidth, GetScreenHeightF());
        self->backgroundRight.Init(self->GetTextures(), kImageMainRight, 0, 1, 1);
        float rightWidth = GetScreenWidthF() * half;
        self->backgroundRight.SetSize(rightWidth, GetScreenHeightF());
        self->backgroundRight.SetPos(GetScreenWidthF() * half, 0.0f);
        self->panel.Init(self->GetTextures(), kImagePanel, 0, 1, 1);
        self->panel.SetLayer(0x3000);
        self->panel.SetPivot(half, half);
        float panelX = GetScreenWidthF() * half + 3.0f;
        self->panel.SetPos(panelX, GetScreenHeightF() * half - 18.0f);
        self->panel.SetScale(0.9f, 0.9f);
        self->cursor.Init(self->GetTextures(), kImageCursor, 0, 1, 1);
        self->cursor.SetLayer(0x3000);
        self->cursor.SetPivot(half, half);
        float cursorX = GetScreenWidthF() * half + 6.0f;
        self->cursor.SetPos(cursorX, GetScreenHeightF() * half - 30.0f);
        float cursorWidth = self->cursor.GetWidth() * scaleX;
        self->cursor.SetWidth(cursorWidth + cursorWidth);
        float cursorHeight = self->cursor.GetHeight() / scaleY;
        self->cursor.SetHeight(cursorHeight + cursorHeight);
        if (!self->cursor.anims) self->cursor.EnsureAnimSet(0);
        self->cursor.anims->image.ClearKeys();
        self->cursor.anims->image.SetKey(0.0f, (float)kImageCursor);
        self->cursor.anims->image.SetKey(2.0f, (float)kImageCursorLast);
        self->cursor.anims->image.Restart(1);
        self->cursor.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        self->backgroundLeft.Draw();
        self->backgroundRight.Draw();
        self->panel.Draw();
        self->cursor.Draw();
        self->backgroundLeft.ShowSelf();
        self->backgroundRight.ShowSelf();
        self->panel.ShowSelf();
        self->cursor.ShowSelf();
    } else {
        self->panel.Clear();
        self->cursor.Clear();
        self->backgroundLeft.Init(self->GetTextures(), kImageExtrasLeft, 0, 1, 1);
        self->backgroundLeft.GetHeight();
        self->backgroundLeft.GetWidth();
        GetScreenHeightF();
        GetScreenWidthF();
        float leftWidth = GetScreenWidthF() * half;
        self->backgroundLeft.SetSize(leftWidth, GetScreenHeightF());
        self->backgroundRight.Init(self->GetTextures(), kImageExtrasRight, 0, 1, 1);
        float rightWidth = GetScreenWidthF() * half;
        self->backgroundRight.SetSize(rightWidth, GetScreenHeightF());
        self->backgroundRight.SetPos(GetScreenWidthF() * half, 0.0f);
        self->extrasTop.Init(self->GetTextures(), kImageExtrasTop, 0, 1, 1);
        self->extrasTop.SetLayer(0x3000);
        self->extrasTop.SetPivot(half, half);
        float topX = GetScreenWidthF() * 0.61f;
        self->extrasTop.SetPos(topX, GetScreenHeightF() * 0.18f);
        self->extrasTop.UseImageSize();
        self->extrasTopBar.Init(self->GetTextures(), kNoImage, 0, 1, 1);
        self->extrasTopBar.SetLayer(-1);
        self->extrasTopBar.SetPivot(half, half);
        self->extrasTopBar.SetColor(0.1396f, 0.2336f, 0.2948f, 0.7f);
        float barX = GetScreenWidthF() * 0.61f;
        self->extrasTopBar.SetPos(barX, GetScreenHeightF() * 0.17f);
        float barWidth = GetScreenWidthF() * 0.8f;
        self->extrasTopBar.SetSize(barWidth, GetScreenHeightF() * 0.12f);
        self->backgroundLeft.Draw();
        self->backgroundRight.Draw();
        self->extrasTop.Draw();
        self->extrasTopBar.Draw();
        self->backgroundLeft.ShowSelf();
        self->backgroundRight.ShowSelf();
        self->extrasTop.ShowSelf();
        self->extrasTopBar.ShowSelf();
    }
    gLevelRequest.previous = -1;
    gLevelRequest.next = -1;
    const char* newAdventure = "New Adventure";
    const char* dinkyGames;             // only set for the first screen
    if (gGame->menuScreen == kScreenMain) {
        gLevelRequest.dinkyLevel = LEVEL_D_TMPL;
        dinkyGames = "Dinky Games";
    }
    switch (gGame->menuScreen) {
    case kScreenMain:
    default:
        self->AddItem(newAdventure, kNewAdventure);
        self->AddItem("Load Game", kLoadGame);
        self->AddItem("Options", kOptions);
        self->AddItem(dinkyGames, kDinkyGames);
        self->AddItem("Extras", kExtras);
        break;
    case kScreenExtras:
        if (gGame->choosingPlayers) {          // on the way to a Dinky game
            self->AddItem("One Player Game", kOnePlayerGame);
            self->AddItem("Two Player Game", kTwoPlayerGame);
        } else {
            self->AddItem("Previews", kPreviews);
            self->AddItem("Tak 2 Story", kStory);
            self->AddItem("Other Cutscenes", kOtherCutscenes);
            self->AddItem("Art and Music", kArtAndMusic);
            self->AddItem("Credits", kCredits);
        }
        break;
    case kScreenPreviews:
        self->AddItem("The Fairly OddParents: Shadow Showdown", kPreviewFairlyOddParents);
        self->AddItem("Jimmy Neutron: Attack of the Twonkies", kPreviewJimmyNeutron);
        self->AddItem("The SpongeBob SquarePants Movie", kPreviewSpongeBobMovie);
        self->AddItem("The SpongeBob SquarePants Home Video", kPreviewHomeVideo);
        self->AddItem("Avatar Trailer", kPreviewAvatar);
        break;
    case kScreenStory:
        ADD_LOCKABLE("XMenu_Tak2Opening", "Wake up Tak!", kStoryMovie);
        ADD_LOCKABLE("MeetsDJ", "The Dream Juju", kStoryMovie);
        ADD_LOCKABLE("tak_depart", "The Quest Begins", kStoryMovie);
        ADD_LOCKABLE("belly1", "I want some candy!", kStoryMovie);
        self->AddItem("More Goodies", kMoreGoodies);
        break;
    case kScreenStory + 1:
        ADD_LOCKABLE("belly2", "Grape\x85 creamy center", kStoryMovie);
        ADD_LOCKABLE("CutsBrdg", "Go easy on the Lok", kStoryMovie);
        ADD_LOCKABLE("MndRBol", "He's reading my mind!", kStoryMovie);
        ADD_LOCKABLE("MndRGiv", "I've got the three stones", kStoryMovie);
        self->AddItem("More Goodies", kMoreGoodies);
        break;
    case kScreenStory + 2:
        ADD_LOCKABLE("Chasm", "A long way to the bottom..", kStoryMovie);
        ADD_LOCKABLE("Prison", "Lok in the Box", kStoryMovie);
        ADD_LOCKABLE("Torment", "Party Poopers!", kStoryMovie);
        ADD_LOCKABLE("DJJJoins", "Ow Ow Ow", kStoryMovie);
        self->AddItem("More Goodies", kMoreGoodies);
        break;
    case kScreenStory + 3:
        ADD_LOCKABLE("WizOfOz", "Sleep\x85 Sleeeep", kStoryMovie);
        ADD_LOCKABLE("Wake", "Babbling Blockheads", kStoryMovie);
        ADD_LOCKABLE("PLArrive", "Power Parasites", kStoryMovie);
        ADD_LOCKABLE("Brother", "Can it, JB!", kStoryMovie);
        self->AddItem("More Goodies", kMoreGoodies);
        break;
    case kScreenStory + 4:
        ADD_LOCKABLE("Princess", "Hey you, I need some help!", kStoryMovie);
        ADD_LOCKABLE("Breaks", "Actually, I Stink!", kStoryMovie);
        ADD_LOCKABLE("MJujuInt", "Moon Juju!", kStoryMovie);
        ADD_LOCKABLE("Giant", "Why, hello Moe!", kStoryMovie);
        self->AddItem("More Goodies", kMoreGoodies);
        break;
    case kScreenStory + 5:
        ADD_LOCKABLE("Mnwhile1", "Let's party on...", kStoryMovie);
        ADD_LOCKABLE("Trans1", "Bear! Squirrel!", kStoryMovie);
        ADD_LOCKABLE("Mnwhile2", "I am the Greatest!", kStoryMovie);
        ADD_LOCKABLE("Trans2", "Who's the boar now?", kStoryMovie);
        self->AddItem("More Goodies", kMoreGoodies);
        break;
    case kScreenStory + 6:
        ADD_LOCKABLE("PNFight", "Pins is a Poopy Head!", kStoryMovie);
        ADD_LOCKABLE("TakLate", "Prince Lok is here!", kStoryMovie);
        ADD_LOCKABLE("Fluffy", "You and what army?", kStoryMovie);
        ADD_LOCKABLE("StilAlv1", "You did it!", kStoryMovie);
        self->AddItem("More Goodies", kMoreGoodies);
        break;
    case kScreenStory + 7:
        ADD_LOCKABLE("PreMonst", "But I just defeated you!", kStoryMovie);
        ADD_LOCKABLE("StilAlv2", "Tak's greatest fear", kStoryMovie);
        ADD_LOCKABLE("tak2_end", "Is it over?", kStoryMovie);
        break;
    case kScreenOtherCutscenes:
        self->AddItem("Tak 1 Synopsis", kOtherMovie);
        ADD_LOCKABLE("XMenu_Tak1Intro", "Tak 1 Intro", kOtherMovie);
        ADD_LOCKABLE("XMenu_Tak1GameCinematic", "Tak 1 Resurrections Revenge", kOtherMovie);
        ADD_LOCKABLE("XMenu_Commercials", "Tak 2 E3 Commercial", kOtherMovie);
        break;
    case kScreenOtherCutscenes + 1:     // no entry leads here
        if (IS_LOCKED("XMenu_Commercials")) {
            self->AddItem("Locked Feature", kLockedFeature);
            self->AddItem("Locked Feature", kLockedFeature);
            self->AddItem("Locked Feature", kLockedFeature);
            self->AddItem("Locked Feature", kLockedFeature);
        } else {
            self->AddItem("Tak2 Commercial2?\?\?", kOtherMovie);
            self->AddItem("Tak2 Commercial3?\?\?", kOtherMovie);
            self->AddItem("Tak2 Commercial4?\?\?", kOtherMovie);
            self->AddItem("Tak2 Commercial5?\?\?", kOtherMovie);
        }
        break;
    case kScreenArtAndMusic:
        ADD_LOCKABLE("XMenu_ConceptArt", "Concept Artwork", kConceptArt);
        ADD_LOCKABLE("XMenu_TakSuitPics", "Suit Pictures", kSuitPictures);
        ADD_LOCKABLE("XMenu_Music", "Tak 2 Music", kPlayMusic);
        ADD_LOCKABLE("XMenu_SFX1", "Tak 2 Sound Effects 1", kPlaySounds1);
        ADD_LOCKABLE("XMenu_SFX2", "Tak 2 Sound Effects 2", kPlaySounds2);
        break;
    }
    self->LayoutItems();
    self->Show();
    self->inputDelay = 3;
    void* gadgets = (void*)dblLoad("shell\\gadgets.dbl", 0, 0);
    self->hints.ClearTree();
    self->hints.Init(self->GetTextures(), kNoImage, 0, 1, 1);
    self->hints.SetSize(GetScreenWidthF(), 100.0f);
    self->hints.SetPivot(0.5f, 0.5f);
    float hintsX = GetScreenWidthF() * 0.5f;
    self->hints.SetPos(hintsX, GetScreenHeightF() - 50.0f);
    self->hints.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    self->hints.SetHint(0, "Move", gadgets, kGadgetStick);
    self->hints.SetHint(1, "Select", gadgets, kGadgetSelect);
    if (gGame->menuScreen == kScreenMain) {
        self->hints.SetStacked(0);
        self->hints.SetHintOffset(0, -60.0f, 0.0f);
        self->hints.SetHintOffset(1, 60.0f, 0.0f);
    } else {
        self->hints.SetHint(2, "Cancel", gadgets, kGadgetBack);
        self->hints.SetStacked(1);
        for (int i = 0; i < 3; i++) {
            float x = GetScreenWidthF() * (i * 0.35f + 0.1f);
            if (i == 0) self->hints.SetHintOffset(0, x, 26.0f);
            else self->hints.SetHintOffset(i, x, 20.0f);
        }
    }
    self->hints.SetLabelStyles(32.0f, -4.0f, 0.5f);
    self->hints.SetHintScale(0, 0.8f, 0.8f);
    self->hints.SetLabelStyle(0, 40.0f, -4.0f, 0.5f);
    self->SelectionChanged();
}

void MainMenu::RefreshTexture() {
    MainMenuBase::RefreshTexture();
    cursor.Draw();
    panel.Draw();
}

// Goes back one screen. The first pages of the story and of the other cutscenes, and "Art and Music", lead back to the extras.
void MainMenu::OnCancel() {
    if (gGame->menuScreen <= kScreenMain) return;
    int state = gWorld->setup->state;
    if (state == SETUP_LEVEL || state == SETUP_TITLE) return;
    Hide();
    if (gGame->menuScreen == kScreenStory) gGame->menuScreen = kScreenPreviews;
    if (gGame->menuScreen == kScreenOtherCutscenes || gGame->menuScreen == kScreenArtAndMusic)
        gGame->menuScreen = kScreenPreviews;
    gGame->choosingPlayers = 0;
    gGame->menuScreen--;
    gWorld->mainMenu->Setup();
}

#define IS_MENU_OPEN() (gWorld->setup->state != SETUP_TITLE && gWorld->setup->state != SETUP_LEVEL)

// Puts the middle of the label over the icon.
static inline void CenterLabel(MainMenuItem* item) {
    float x = item->label.GetTextWidth() * -0.5f;
    item->label.SetPos(x, item->icon.GetHeight() * 0.34f);
}

// On the first screen: to the next entry on the right. On "Art and Music": the next sound of the entry.
void MainMenu::OnRight() {
    MainMenuItem* selected = list.GetSelected();
    if (gGame->menuScreen == kScreenMain) {
        int moved = 0;
        switch (list.GetItemIndex(selected)) {
        case 0:
        case 1:
            moved = 1;
            list.SelectNext();
            break;
        case 2:
        case 3:
        case 4:
            moved = 1;
            list.SelectPrev();
            break;
        }
        if (moved) {
            Sfx__Play2D("menu_up", 1.0f, 0, 0.0f);
            SelectionChanged();
        }
    }
    MainMenuItem* item = list.GetSelected();
    if (item == list.GetItem(2) && gGame->menuScreen == kScreenArtAndMusic) {
        if (IS_LOCKED("XMenu_Music")) {
            Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            if (IS_MENU_OPEN()) Sfx__Play2D("menu_right", 1.0f, 0, 0.0f);
            gLevelRequest.soundTests[0]++;
            if (gLevelRequest.soundTests[0] > kNumMusicTests - 1) gLevelRequest.soundTests[0] = -1;
            list.OnRight();
            if (item) {
                if (gLevelRequest.soundTests[0] == -1) item->label.SetText("Tak 2 Music");
                else item->label.SetText(kMusicTests[gLevelRequest.soundTests[0]].title);
                CenterLabel(item);
            }
            SelectionChanged();
        }
    }
    if (item == list.GetItem(3) && gGame->menuScreen == kScreenArtAndMusic) {
        if (IS_LOCKED("XMenu_SFX1")) {
            Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            if (IS_MENU_OPEN()) Sfx__Play2D("menu_right", 1.0f, 0, 0.0f);
            gLevelRequest.soundTests[1]++;
            if (gLevelRequest.soundTests[1] > kNumSoundTests1 - 1) gLevelRequest.soundTests[1] = -1;
            list.OnRight();
            if (item) {
                if (gLevelRequest.soundTests[1] == -1) item->label.SetText("Tak 2 Sound Effects 1");
                else item->label.SetText(kSoundTests1[gLevelRequest.soundTests[1]].title);
                CenterLabel(item);
            }
            SelectionChanged();
        }
    }
    if (item == list.GetItem(4) && gGame->menuScreen == kScreenArtAndMusic) {
        if (IS_LOCKED("XMenu_SFX2")) {
            Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            if (IS_MENU_OPEN()) Sfx__Play2D("menu_right", 1.0f, 0, 0.0f);
            gLevelRequest.soundTests[2]++;
            if (gLevelRequest.soundTests[2] > kNumSoundTests2 - 1) gLevelRequest.soundTests[2] = -1;
            list.OnRight();
            if (item) {
                if (gLevelRequest.soundTests[2] == -1) item->label.SetText("Tak 2 Sound Effects 2");
                else item->label.SetText(kSoundTests2[gLevelRequest.soundTests[2]].title);
                CenterLabel(item);
            }
            SelectionChanged();
        }
    }
}

// The same to the left.
void MainMenu::OnLeft() {
    MainMenuItem* selected = list.GetSelected();
    if (gGame->menuScreen == kScreenMain) {
        int moved = 0;
        switch (list.GetItemIndex(selected)) {
        case 0:
            moved = 1;
            list.MarkUnchanged();
            list.SelectLast();
            break;
        case 1:
            moved = 1;
            list.SelectPrev();
            break;
        case 2:
        case 3:
            moved = 1;
            list.SelectNext();
            break;
        case 4:
            moved = 1;
            list.MarkUnchanged();
            list.SelectFirst();
            break;
        }
        if (moved) {
            Sfx__Play2D("menu_up", 1.0f, 0, 0.0f);
            SelectionChanged();
        }
    }
    MainMenuItem* item = list.GetSelected();
    if (item == list.GetItem(2) && gGame->menuScreen == kScreenArtAndMusic) {
        if (IS_LOCKED("XMenu_Music")) {
            Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            if (IS_MENU_OPEN()) Sfx__Play2D("menu_left", 1.0f, 0, 0.0f);
            gLevelRequest.soundTests[0]--;
            if (gLevelRequest.soundTests[0] < -1) gLevelRequest.soundTests[0] = kNumMusicTests - 1;
            list.OnLeft();
            if (item) {
                if (gLevelRequest.soundTests[0] == -1) item->label.SetText("Tak 2 Music");
                else item->label.SetText(kMusicTests[gLevelRequest.soundTests[0]].title);
                CenterLabel(item);
            }
            SelectionChanged();
        }
    }
    if (item == list.GetItem(3) && gGame->menuScreen == kScreenArtAndMusic) {
        if (IS_LOCKED("XMenu_SFX1")) {
            Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            if (IS_MENU_OPEN()) Sfx__Play2D("menu_left", 1.0f, 0, 0.0f);
            gLevelRequest.soundTests[1]--;
            if (gLevelRequest.soundTests[1] < -1) gLevelRequest.soundTests[1] = kNumSoundTests1 - 1;
            list.OnLeft();
            if (item) {
                if (gLevelRequest.soundTests[1] == -1) item->label.SetText("Tak 2 Sound Effects 1");
                else item->label.SetText(kSoundTests1[gLevelRequest.soundTests[1]].title);
                CenterLabel(item);
            }
            SelectionChanged();
        }
    }
    if (item == list.GetItem(4) && gGame->menuScreen == kScreenArtAndMusic) {
        if (IS_LOCKED("XMenu_SFX2")) {
            Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            if (IS_MENU_OPEN()) Sfx__Play2D("menu_left", 1.0f, 0, 0.0f);
            gLevelRequest.soundTests[2]--;
            if (gLevelRequest.soundTests[2] < -1) gLevelRequest.soundTests[2] = kNumSoundTests2 - 1;
            list.OnLeft();
            if (item) {
                if (gLevelRequest.soundTests[2] == -1) item->label.SetText("Tak 2 Sound Effects 2");
                else item->label.SetText(kSoundTests2[gLevelRequest.soundTests[2]].title);
                CenterLabel(item);
            }
            SelectionChanged();
        }
    }
}
