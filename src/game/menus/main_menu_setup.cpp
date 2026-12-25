// The main menu: its background and entries on every screen, the way back, and the sound tests of "Art and Music".
#define OWNS_8003D960
#include "game/functions.h"
#include "game/engine.h"
#include "game/gfx.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/sound.h"
#include "game/world.h"

// Values of CGameMgr::menuScreen.
enum MainMenuScreen {
    kScreenMain = 0,
    kScreenExtras = 1,
    kScreenPreviews = 2,
    kScreenStory = 3,               // first of the 8 pages with the cutscenes of Tak 2
    kScreenOtherCutscenes = 0xB,    // first of the 2 pages with the other cutscenes
    kScreenArtAndMusic = 0xD
};

// Ids of the entries.
enum MainMenuCommand {
    kNewAdventure = 0x100,
    kLoadGame = 0x101,
    kOptions = 0x10D,
    kPreviewHomeVideo = 0x122,
    kPreviewAvatar = 0x123,
    kPreviewFairlyOddParents = 0x124,
    kPreviewJimmyNeutron = 0x125,
    kPreviewSpongeBobMovie = 0x126,
    kExtras = 0x12D,
    kConceptArt = 0x12E,
    kCredits = 0x135,
    kOnePlayerGame = 0x15B,
    kTwoPlayerGame = 0x15C,
    kDinkyGames = 0x15D,
    kPreviews = 0x170,
    kStory = 0x171,
    kOtherCutscenes = 0x172,
    kArtAndMusic = 0x173,
    kMoreGoodies = 0x174,           // next page of the story
    kStoryMovie = 0x175,
    kOtherMovie = 0x176,
    kPlayMusic = 0x177,
    kPlaySounds1 = 0x178,
    kPlaySounds2 = 0x179,
    kLockedFeature = 0x17A,
    kSuitPictures = 0x17B
};

// Images of the background.
enum MainMenuBackground {
    kImageMainLeft = 0,
    kImageMainRight = 1,
    kImagePanel = 2,
    kImageExtrasTop = 9,            // above the list
    kImageExtrasLeft = 0xA,
    kImageExtrasRight = 0xB,
    kImageCursor = 0xC              // up to 0x24: frames of its animation
};

// Images of the button hints in shell\gadgets.dbl.
enum GadgetImage {
    kGadgetMove = 0x12,
    kGadgetSelect = 0x17,
    kGadgetCancel = 0x18
};

// A piece of music or a sound of the "Art and Music" screen.
struct SoundTest {
    const char* title;
    const char* sound;
};

extern "C" {
extern SoundTest lbl_80390F8C[33];              // "Tak 2 Music"
extern SoundTest lbl_80391094[7];               // "Tak 2 Sound Effects 1"
extern SoundTest lbl_803910CC[6];               // "Tak 2 Sound Effects 2"
extern S32 lbl_80405C38;                        // an entry was chosen and waits for the delay
extern F32 lbl_80405C34;                        // seconds until the chosen entry acts

void MainMenu__Setup(MainMenu* self);
}

// Macros, since the arguments and the result of an inline function would be evaluated too early.
#define IS_LOCKED(key) (!CPersistentData__GetInt((char*)&gGame->persistentData, key) && !gGame->unlockExtras)

// An entry that can be chosen once the key is in the persistent data.
#define ADD_LOCKABLE(key, label, id)                                    \
    if (IS_LOCKED(key)) self->AddItem("Locked Feature", kLockedFeature); \
    else self->AddItem(label, id)

// MainMenu::Setup: builds the screen gGame->menuScreen.
extern "C" void MainMenu__Setup(MainMenu* self) {
    float half = 0.5f;
    lbl_80405C38 = 0;
    lbl_80405C34 = half;
    float centerX = GetScreenWidthF() * half;
    float centerY = GetScreenHeightF() * half;
    self->list.SetSize(centerX, centerY);
    self->list.SetPivot(half, half);
    self->list.SetScreenPos(half, half);
    self->DeleteItems();
    if (gGame->menuScreen == kScreenMain) {
        self->unk_349B8.Clear();
        self->unk_34B54.Clear();
        self->unk_344E4.Init(self->GetResource(), kImageMainLeft, 0, 1, 1);
        float imageHeight = self->unk_344E4.GetHeight();
        float imageWidth = self->unk_344E4.GetWidth();
        float scaleY = GetScreenHeightF() / imageHeight;
        float scaleX = GetScreenWidthF() * half / imageWidth;
        float leftWidth = GetScreenWidthF() * half;
        self->unk_344E4.SetSize(leftWidth, GetScreenHeightF());
        self->unk_34680.Init(self->GetResource(), kImageMainRight, 0, 1, 1);
        float rightWidth = GetScreenWidthF() * half;
        self->unk_34680.SetSize(rightWidth, GetScreenHeightF());
        self->unk_34680.SetPos(GetScreenWidthF() * half, 0.0f);
        self->panel.Init(self->GetResource(), kImagePanel, 0, 1, 1);
        self->panel.SetLayer(0x3000);
        self->panel.SetPivot(half, half);
        float panelX = GetScreenWidthF() * half + 3.0f;
        self->panel.SetPos(panelX, GetScreenHeightF() * half - 18.0f);
        self->panel.SetScale(0.9f, 0.9f);
        self->cursor.Init(self->GetResource(), kImageCursor, 0, 1, 1);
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
        self->cursor.anims->image.SetKey(0.0f, 12.0f);
        self->cursor.anims->image.SetKey(2.0f, 37.0f);
        self->cursor.anims->image.Restart(1);
        self->cursor.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        self->unk_344E4.Draw();
        self->unk_34680.Draw();
        self->panel.Draw();
        self->cursor.Draw();
        self->unk_344E4.ShowSelf();
        self->unk_34680.ShowSelf();
        self->panel.ShowSelf();
        self->cursor.ShowSelf();
    } else {
        self->panel.Clear();
        self->cursor.Clear();
        self->unk_344E4.Init(self->GetResource(), kImageExtrasLeft, 0, 1, 1);
        self->unk_344E4.GetHeight();
        self->unk_344E4.GetWidth();
        GetScreenHeightF();
        GetScreenWidthF();
        float leftWidth = GetScreenWidthF() * half;
        self->unk_344E4.SetSize(leftWidth, GetScreenHeightF());
        self->unk_34680.Init(self->GetResource(), kImageExtrasRight, 0, 1, 1);
        float rightWidth = GetScreenWidthF() * half;
        self->unk_34680.SetSize(rightWidth, GetScreenHeightF());
        self->unk_34680.SetPos(GetScreenWidthF() * half, 0.0f);
        self->unk_349B8.Init(self->GetResource(), kImageExtrasTop, 0, 1, 1);
        self->unk_349B8.SetLayer(0x3000);
        self->unk_349B8.SetPivot(half, half);
        float topX = GetScreenWidthF() * 0.61f;
        self->unk_349B8.SetPos(topX, GetScreenHeightF() * 0.18f);
        self->unk_349B8.UseImageSize();
        self->unk_34B54.Init(self->GetResource(), kNoImage, 0, 1, 1);
        self->unk_34B54.SetLayer(-1);
        self->unk_34B54.SetPivot(half, half);
        self->unk_34B54.SetColor(0.1396f, 0.2336f, 0.2948f, 0.7f);
        float barX = GetScreenWidthF() * 0.61f;
        self->unk_34B54.SetPos(barX, GetScreenHeightF() * 0.17f);
        float barWidth = GetScreenWidthF() * 0.8f;
        self->unk_34B54.SetSize(barWidth, GetScreenHeightF() * 0.12f);
        self->unk_344E4.Draw();
        self->unk_34680.Draw();
        self->unk_349B8.Draw();
        self->unk_34B54.Draw();
        self->unk_344E4.ShowSelf();
        self->unk_34680.ShowSelf();
        self->unk_349B8.ShowSelf();
        self->unk_34B54.ShowSelf();
    }
    lbl_803C64B4.previous = -1;
    lbl_803C64B4.next = -1;
    const char* newAdventure = "New Adventure";
    const char* dinkyGames;             // only set for the first screen
    if (gGame->menuScreen == kScreenMain) {
        lbl_803C64B4.unk_1C = LEVEL_D_TMPL;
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
        if (gGame->unk_00C8) {          // on the way to a Dinky game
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
    self->hints.Init(self->GetResource(), kNoImage, 0, 1, 1);
    self->hints.SetSize(GetScreenWidthF(), 100.0f);
    self->hints.SetPivot(0.5f, 0.5f);
    float hintsX = GetScreenWidthF() * 0.5f;
    self->hints.SetPos(hintsX, GetScreenHeightF() - 50.0f);
    self->hints.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    self->hints.SetHint(0, "Move", gadgets, kGadgetMove);
    self->hints.SetHint(1, "Select", gadgets, kGadgetSelect);
    if (gGame->menuScreen == kScreenMain) {
        self->hints.SetStacked(0);
        self->hints.SetHintOffset(0, -60.0f, 0.0f);
        self->hints.SetHintOffset(1, 60.0f, 0.0f);
    } else {
        self->hints.SetHint(2, "Cancel", gadgets, kGadgetCancel);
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
    gGame->unk_00C8 = 0;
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
            lbl_803C64B4.menuItems[0]++;
            if (lbl_803C64B4.menuItems[0] > 32) lbl_803C64B4.menuItems[0] = -1;
            list.OnRight();
            if (item) {
                if (lbl_803C64B4.menuItems[0] == -1) item->label.SetText("Tak 2 Music");
                else item->label.SetText(lbl_80390F8C[lbl_803C64B4.menuItems[0]].title);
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
            lbl_803C64B4.menuItems[1]++;
            if (lbl_803C64B4.menuItems[1] > 6) lbl_803C64B4.menuItems[1] = -1;
            list.OnRight();
            if (item) {
                if (lbl_803C64B4.menuItems[1] == -1) item->label.SetText("Tak 2 Sound Effects 1");
                else item->label.SetText(lbl_80391094[lbl_803C64B4.menuItems[1]].title);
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
            lbl_803C64B4.menuItems[2]++;
            if (lbl_803C64B4.menuItems[2] > 5) lbl_803C64B4.menuItems[2] = -1;
            list.OnRight();
            if (item) {
                if (lbl_803C64B4.menuItems[2] == -1) item->label.SetText("Tak 2 Sound Effects 2");
                else item->label.SetText(lbl_803910CC[lbl_803C64B4.menuItems[2]].title);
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
            lbl_803C64B4.menuItems[0]--;
            if (lbl_803C64B4.menuItems[0] < -1) lbl_803C64B4.menuItems[0] = 32;
            list.OnLeft();
            if (item) {
                if (lbl_803C64B4.menuItems[0] == -1) item->label.SetText("Tak 2 Music");
                else item->label.SetText(lbl_80390F8C[lbl_803C64B4.menuItems[0]].title);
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
            lbl_803C64B4.menuItems[1]--;
            if (lbl_803C64B4.menuItems[1] < -1) lbl_803C64B4.menuItems[1] = 6;
            list.OnLeft();
            if (item) {
                if (lbl_803C64B4.menuItems[1] == -1) item->label.SetText("Tak 2 Sound Effects 1");
                else item->label.SetText(lbl_80391094[lbl_803C64B4.menuItems[1]].title);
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
            lbl_803C64B4.menuItems[2]--;
            if (lbl_803C64B4.menuItems[2] < -1) lbl_803C64B4.menuItems[2] = 5;
            list.OnLeft();
            if (item) {
                if (lbl_803C64B4.menuItems[2] == -1) item->label.SetText("Tak 2 Sound Effects 2");
                else item->label.SetText(lbl_803910CC[lbl_803C64B4.menuItems[2]].title);
                CenterLabel(item);
            }
            SelectionChanged();
        }
    }
}
