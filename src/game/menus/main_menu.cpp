// The main menu: moving through the entries, what each entry does, their layout and highlight.
#include "game/functions.h"
#include "game/engine.h"
#include "game/gfx.h"
#include "game/level.h"
#include "game/main_menu.h"
#include "game/sound.h"
#include "game/world.h"

// Images of the entries of the first screen.
enum MainMenuImage {
    kImageBottom = 3,
    kImageBottomSelected = 4,
    kImageSide = 5,
    kImageSideSelected = 6,
    kImageTop = 7,
    kImageTopSelected = 8,
    kImageGlow = 0x26,              // frames of the glow beside a selected entry
    kImageGlowLast = 0x39
};

// Entry 0 is at the top left, the others follow clockwise: down goes 0 -> 4, 1 -> 2 -> 3, 4 -> 3.
void MainMenu::OnDown() {
    MainMenuItem* item = list.GetSelected();
    if (gGame->menuScreen == kScreenMain) {
        int moved = 0;
        switch (list.GetItemIndex(item)) {
        case 0:
            moved = 1;
            list.MarkUnchanged();
            list.SelectLast();
            break;
        case 1:
        case 2:
            moved = 1;
            list.SelectNext();
            break;
        case 3:
            break;
        case 4:
            moved = 1;
            list.SelectPrev();
            break;
        default:
            break;
        }
        if (moved) {
            Sfx__Play2D("menu_down", 1.0f, 0, 0.0f);
            SelectionChanged();
        }
    } else {
        list.OnDown();
        SelectionChanged();
    }
}

void MainMenu::OnUp() {
    MainMenuItem* item = list.GetSelected();
    if (gGame->menuScreen == kScreenMain) {
        int moved = 0;
        switch (list.GetItemIndex(item)) {
        case 0:
            moved = 1;
            list.SelectNext();
            break;
        case 1:
        case 2:
        case 3:
            moved = 1;
            list.SelectPrev();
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
    } else {
        list.OnUp();
        SelectionChanged();
    }
}

void MainMenu::ChooseItem(int id) { Choose(id); }

static inline int IsSet(const char* name) {
    return CPersistentData__GetInt(&gGame->persistentData, name);
}

// Whether one of these story values is in the persistent data. By their names they are the earlier ones.
int MainMenu::HasEarlyStoryValue() {
    if (IsSet("srbf_beg")) return 1;
    if (IsSet("hubdink")) return 1;
    if (IsSet("UndDoor")) return 1;
    if (IsSet("pulfingr")) return 1;
    if (IsSet("chknboth")) return 1;
    return 0;
}

// The same for the later ones, up to "Final".
int MainMenu::HasLateStoryValue() {
    if (IsSet("deadburi")) return 1;
    if (IsSet("sprtwrld")) return 1;
    if (IsSet("coconut")) return 1;
    if (IsSet("gtsnwbrd")) return 1;
    if (IsSet("tlocapr")) return 1;
    if (IsSet("Final")) return 1;
    return 0;
}

// Movies of the story pages
static const char* kStoryMovies[8][4] = {
    { "Tak2_Intro", "MeetsDJ", "tak_depart", "belly1" },
    { "belly2", "CutsBrdg", "MndRBol", "MndRGiv" },
    { "Chasm", "Prison", "Torment", "DJJJoins" },
    { "WizOfOz", "Wake", "PLArrive", "Brother" },
    { "Princess", "Breaks", "MJujuInt", "Giant" },
    { "Mnwhile1", "Trans1", "Mnwhile2", "Trans2" },
    { "PNFight", "TakLate", "Fluffy", "StilAlv1" },
    { "PreMonst", "StilAlv2", "tak2_end", "" },
};

// Movies of the pages with the other cutscenes
static const char* kOtherMovies[2][4] = {
    { "Tak2_Syn", "Intro", "LokRes", "E3_SPOT" },
    { "REPLACEME", "REPLACEME", "REPLACEME", "REPLACEME" },
};

// Per entry
static F32 kMainMenuGlowX[8] = { -87.0f, -120.0f, -137.0f, -141.0f, -137.0f, 0.0f, 0.0f, 0.0f };
static F32 kMainMenuIconY[8] = { 0.0f, 0.0f, 2.0f, 6.0f, 13.0f, 0.0f, 0.0f, 0.0f };      // of the glow as well
static F32 kMainMenuIconX[8] = { 17.0f, -5.0f, -15.0f, -15.0f, -18.0f, 0.0f, 0.0f, 0.0f };

// Returns when the movie is over; then the music of the menu starts again.
void MainMenu::PlayMovie(const char* name) {
    gGame->moviePlaying = 1;
    Hide();
    StreamQueue__Kill(&gSound->music);
    Audio__Pause(gSound, 1);
    FmvQueue* movies = FmvQueue__Construct((FmvQueue*)::operator new(sizeof(FmvQueue)));
    int done = 0;
    FmvQueue__AddMovie(movies, name, 1);
    FmvQueue__Open(movies, GetDiscErrorText);
    while (!done && FmvQueue__PlayNext(movies, &done))
        ;
    FmvQueue__Close(movies);
    if (movies) FmvQueue__Destroy(movies, 3);
    gGame->moviePlaying = 0;
    const char* track = gLevels[LEVEL_INTRO].music;
    if (strlen(track)) gSound->music.Queue(track, 1, 4.0f, 0.0f);
    gSound->music.cycle = 0;
    gGame->idleTime = 0.0f;
    CWorld__SetupMainMenu(gWorld);
    Audio__Resume(gSound, 1);
}

static inline int IsDinkyGame(int level) { return level >= LEVEL_D_PHNX && level <= LEVEL_D_TMPL; }

// Does what the entry with this id stands for.
void MainMenu::Choose(int id) {
    MainMenuItem* item = list.GetSelected();
    switch (id) {
    case kStartNextLevel:
        gGame->menuScreen = kScreenMain;
        gLevelRequest.level = gLevelRequest.next;
        gWorld->setup->state = SETUP_LEVEL;
        CWorld__ChangeLevel(gWorld, gLevelRequest.level, 0);
        Hide();
        break;
    case kNewAdventure:
    case kStartLevel1:
    case kStartLevel2:
    case kStartLevel0:
        if (id != kNewAdventure) {
            if (id == kStartLevel1) gLevelRequest.next = LEVEL_ST1D1;
            if (id == kStartLevel2) gLevelRequest.next = LEVEL_ST1RR1;
            if (id == kStartLevel0) gLevelRequest.next = LEVEL_ST1N1;
        }
        if (gLevelRequest.next == -1) {
            gGame->menuScreen = kScreenMain;
            gGame->moviePlaying = 1;
            gWorld->isNewAdventure = 1;
            CWorld__OpenLoadMenu(gWorld);
        } else if (IsDinkyGame(gLevelRequest.next)) {
            Hide();
            gLevelRequest.level = gLevelRequest.next;
            gGame->menuScreen = kScreenStory + 4;
            gWorld->mainMenu->Setup();
        } else {
            gGame->menuScreen = kScreenMain;
            gLevelRequest.level = gLevelRequest.next;
            gWorld->setup->state = SETUP_LEVEL;
            CWorld__ChangeLevel(gWorld, gLevelRequest.level, 0);
        }
        if (!IsDinkyGame(gLevelRequest.level)) Hide();
        break;
    case kDinkyGames:
        Hide();
        if (gLevelRequest.dinkyLevel == LEVEL_D_TMPL) {
            gGame->menuDevice = -1;
            gGame->templeEnterWay = 1;
            gGame->choosingPlayers = 0;
            gLevelRequest.level = LEVEL_D_TMPL;
            gWorld->setup->state = SETUP_LEVEL;
            CWorld__ChangeLevel(gWorld, gLevelRequest.level, 0);
        } else {
            gGame->choosingPlayers = 1;
            int askPlayers = (gLevels[gLevelRequest.dinkyLevel].flags >> 6) & 1;     // bit LEVEL_ONE_OR_TWO_PLAYERS
            if (askPlayers) {
                gGame->menuScreen = kScreenExtras;
                gWorld->mainMenu->Setup();
            } else {
                gGame->dinkyTemple->Reset();
                gGame->menuScreen = kScreenMain;
                gWorld->setup->state = SETUP_LEVEL;
                CWorld__ChangeLevel(gWorld, gLevelRequest.dinkyLevel, 0);
            }
        }
        break;
    case kLoadGame:
        gGame->menuScreen = kScreenMain;
        gGame->moviePlaying = 1;
        gWorld->isNewAdventure = 0;
        CWorld__OpenLoadMenu(gWorld);
        Hide();
        break;
    case kExtras:
        Hide();
        gGame->menuScreen = kScreenExtras;
        gWorld->mainMenu->Setup();
        break;
    case kQuit:
        Hide();
        gWorld->done = 1;
        break;
    case kOptions:
        Hide();
        gGame->optionsFromMainMenu = 1;
        gWorld->hud->audioOptions.Setup();
        Sfx__Play2D("menu_entry", 1.0f, 0, 0.0f);
        break;
    case kSpotMovie:
        gGame->menuScreen = kScreenMain;
        PlayMovie("E3_Spot");
        break;
    case kPreviewHomeVideo:
        gGame->menuScreen = kScreenPreviews;
        PlayMovie("SBSP_HomeVideo");
        break;
    case kPreviewFairlyOddParents:
        gGame->menuScreen = kScreenPreviews;
        PlayMovie("FOP_GCN");
        break;
    case kPreviewJimmyNeutron:
        gGame->menuScreen = kScreenPreviews;
        PlayMovie("Jimmy_GBA");
        break;
    case kPreviewSpongeBobMovie:
        gGame->menuScreen = kScreenPreviews;
        PlayMovie("SBSP_GCN");
        break;
    case kPreviewAvatar:
        gGame->menuScreen = kScreenPreviews;
        PlayMovie("Avatar_Trailer");
        break;
    case kCredits:
        PlayMovie("Tak2GCcredits");
        break;
    case kIntroMovie:
        gGame->menuScreen = kScreenPreviews;
        PlayMovie("Tak2Intro");
        break;
    case kMagazineDemo:
        gGame->menuScreen = kScreenExtras;
        PlayMovie("SonyMagDemo");
        break;
    case kMoreGoodies:
        Hide();
        gGame->menuScreen++;
        gWorld->mainMenu->Setup();
        break;
    case kPreviews:
        Hide();
        gGame->menuScreen = kScreenPreviews;
        gWorld->mainMenu->Setup();
        break;
    case kStory:
        Hide();
        gGame->menuScreen = kScreenStory;
        gWorld->mainMenu->Setup();
        break;
    case kOtherCutscenes:
        Hide();
        gGame->menuScreen = kScreenOtherCutscenes;
        gWorld->mainMenu->Setup();
        break;
    case kArtAndMusic:
        Hide();
        gGame->menuScreen = kScreenArtAndMusic;
        gWorld->mainMenu->Setup();
        gLevelRequest.soundTests[0] = -1;
        gLevelRequest.soundTests[1] = -1;
        gLevelRequest.soundTests[2] = -1;
        break;
    case kConceptArt:
        PlayMovie("Tak2unlockableart");
        break;
    case kSuitPictures:
        PlayMovie("Animal_Spirits");
        break;
    case kStoryMovie:
        PlayMovie(kStoryMovies[gGame->menuScreen - kScreenStory][list.GetItemIndex(item)]);
        break;
    case kOtherMovie:
        PlayMovie(kOtherMovies[gGame->menuScreen - kScreenOtherCutscenes][list.GetItemIndex(item)]);
        break;
    case kPlayMusic:
        if (gLevelRequest.soundTests[0] == -1) {
            Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            StreamQueue__FadeOut(&gSound->music, 1.0f);
            gSound->music.cycle = 0;
            gSound->music.delayFrames = 3;
            StreamQueue__SetVolume(&gSound->music, gGame->setup.musicVolume);
            StreamQueue__ClearPending(&gSound->music);
            gSound->music.Queue(kMusicTests[gLevelRequest.soundTests[0]].sound, 1, 4.0f, 0.0f);
        }
        break;
    case kPlaySounds1:
        if (gLevelRequest.soundTests[1] == -1) Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        else Sfx__Play2D(kSoundTests1[gLevelRequest.soundTests[1]].sound, 1.0f, 0, 0.0f);
        break;
    case kPlaySounds2:
        if (gLevelRequest.soundTests[2] == -1) Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        else Sfx__Play2D(kSoundTests2[gLevelRequest.soundTests[2]].sound, 1.0f, 0, 0.0f);
        break;
    case kLockedFeature:
        break;
    case kOnePlayerGame:
        gGame->menuScreen = kScreenMain;
        gGame->dinkyTemple->Reset();
        gGame->twoPlayers = 0;
        gWorld->setup->state = SETUP_LEVEL;
        CWorld__ChangeLevel(gWorld, gLevelRequest.dinkyLevel, 0);
        break;
    case kTwoPlayerGame:
        gGame->menuScreen = kScreenMain;
        gGame->dinkyTemple->Reset();
        gGame->twoPlayers = 1;
        gWorld->setup->state = SETUP_LEVEL;
        CWorld__ChangeLevel(gWorld, gLevelRequest.dinkyLevel, 0);
        break;
    }
}

// Counts the delay down on every call and lets the entry act when it is over. The two entries
// of "Art and Music" that play sound effects make no sound of their own.
void MainMenu::OnSelect() {
    MainMenuItem* item = list.GetSelected();
    float dt = (float)gTime.delta * 0.001f;
    if (item && !gMainMenuChoicePending && (gGame->menuScreen != kScreenArtAndMusic || list.GetItemIndex(item) <= 2))
        Sfx__Play2D("menu_select", 1.0f, 0, 0.0f);
    if (gMainMenuChoiceDelay > 0.0f) {
        gMainMenuChoicePending = 1;
        gMainMenuChoiceDelay -= dt;
    } else {
        gMainMenuChoicePending = 0;
        Choose(list.GetSelectedId());
    }
}

static inline float Rotation(const MenuItem& item) { return item.props.rotation; }

// Leaves the rotation animator of the panel without keys.
static inline void ClearPanelTurn(MainMenu* menu) {
    if (!menu->panel.anims) menu->panel.EnsureAnimSet(0);
    menu->panel.anims->rotation.ClearKeys();
}

// On the first screen the panel in the middle turns to the selected entry within half a second.
void MainMenu::OnItemSelected() {
    MainMenuBase::OnItemSelected();
    MainMenuItem* item = list.GetSelected();
    if (!item) return;
    if (gGame->menuScreen > kScreenMain) {
        if (!item->glow.anims) item->glow.EnsureAnimSet(0);
        item->glow.anims->image.ClearKeys();
        item->glow.anims->image.SetKey(0.0f, (float)kImageGlow);
        item->glow.anims->image.SetKey(2.0f, (float)kImageGlowLast);
        item->glow.anims->image.Restart(1);
        item->glow.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        item->icon.SetImage(kNoImage, 0, 1, 1);
        item->icon.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        item->icon.SetCornerColor(0, 0.306f, 0.486f, 0.627f, 0.6f);
        item->icon.SetCornerColor(1, 0.306f, 0.486f, 0.627f, 0.6f);
        item->icon.SetCornerColor(2, 0.11f, 0.22f, 0.416f, 0.6f);
        item->icon.SetCornerColor(3, 0.11f, 0.22f, 0.416f, 0.6f);
        item->label.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        item->label.EnableShadow();
        return;
    }
    switch (list.GetItemIndex(item)) {
    case 0:
    default:
        item->icon.SetImage(kImageTopSelected, 0, 1, 1);
        ClearPanelTurn(this);
        if (cursor.props.rotation < 168.0f) panel.anims->rotation.SetKey(0.0f, 66.0f);
        else panel.anims->rotation.SetKey(0.0f, -95.0f);
        panel.anims->rotation.SetKey(0.5f, -2.0f);
        panel.anims->rotation.Restart(0);
        cursor.SetPos(GetScreenWidthF() * 0.5f + 6.0f, GetScreenHeightF() * 0.5f - 30.0f);
        cursor.SetRotation(0.0f);
        break;
    case 1:
        item->icon.SetImage(kImageTopSelected, 0, 1, 1);
        ClearPanelTurn(this);
        panel.anims->rotation.SetKey(0.0f, Rotation(cursor));
        panel.anims->rotation.SetKey(0.5f, 66.0f);
        panel.anims->rotation.Restart(0);
        cursor.SetRotation(75.0f);
        cursor.SetPos(GetScreenWidthF() * 0.5f + 8.0f, GetScreenHeightF() * 0.5f - 25.0f);
        break;
    case 2:
        item->icon.SetImage(kImageSideSelected, 0, 1, 1);
        ClearPanelTurn(this);
        panel.anims->rotation.SetKey(0.0f, Rotation(cursor));
        panel.anims->rotation.SetKey(0.5f, 157.0f);
        panel.anims->rotation.Restart(0);
        cursor.SetRotation(167.0f);
        cursor.SetPos(GetScreenWidthF() * 0.5f + 14.0f, GetScreenHeightF() * 0.5f - 12.0f);
        break;
    case 3:
        item->icon.SetImage(kImageBottomSelected, 0, 1, 1);
        ClearPanelTurn(this);
        panel.anims->rotation.SetKey(0.0f, Rotation(cursor));
        panel.anims->rotation.SetKey(0.5f, 212.0f);
        panel.anims->rotation.Restart(0);
        cursor.SetRotation(222.0f);
        cursor.SetPos(GetScreenWidthF() * 0.5f + 6.0f, GetScreenHeightF() * 0.5f - 22.0f);
        break;
    case 4:
        item->icon.SetImage(kImageSideSelected, 0, 1, 1);
        ClearPanelTurn(this);
        if (cursor.props.rotation < 168.0f) panel.anims->rotation.SetKey(0.0f, 358.0f);
        else panel.anims->rotation.SetKey(0.0f, 212.0f);
        panel.anims->rotation.SetKey(0.5f, 265.0f);
        panel.anims->rotation.Restart(0);
        cursor.SetRotation(272.0f);
        cursor.SetPos(GetScreenWidthF() * 0.5f - 6.0f, GetScreenHeightF() * 0.5f - 24.0f);
        break;
    }
    item->label.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
}

void MainMenu::OnItemDeselected() {
    MainMenuBase::OnItemDeselected();
    MainMenuItem* item = list.GetPrevious();
    if (!item) return;
    if (gGame->menuScreen > kScreenMain) {
        item->icon.SetImage(kNoImage, 0, 1, 1);
        item->glow.anims->StopAll();
        item->icon.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
        item->glow.SetColor(1.0f, 1.0f, 1.0f, 0.3f);
        item->glow.SetImage(kImageGlow, 0, 1, 1);
        item->label.SetColor(0.643f, 0.651f, 0.929f, 1.0f);
        item->label.DisableShadow();
        return;
    }
    switch (list.GetItemIndex(item)) {
    case 0:
    default:
        item->icon.SetImage(kImageTop, 0, 1, 1);
        break;
    case 1:
        item->icon.SetImage(kImageTop, 0, 1, 1);
        break;
    case 2:
        item->icon.SetImage(kImageSide, 0, 1, 1);
        break;
    case 3:
        item->icon.SetImage(kImageBottom, 0, 1, 1);
        break;
    case 4:
        item->icon.SetImage(kImageSide, 0, 1, 1);
        break;
    }
    item->label.SetColor(0.643f, 0.651f, 0.929f, 1.0f);
    item->label.SetCornerColor(0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->label.SetCornerColor(1, 1.0f, 1.0f, 1.0f, 1.0f);
    item->label.SetCornerColor(2, 1.0f, 1.0f, 1.0f, 1.0f);
    item->label.SetCornerColor(3, 1.0f, 1.0f, 1.0f, 1.0f);
}

void MainMenu::AfterItemDeselected() {}

// The first screen has five entries around the panel, every other one a list of lines.
void MainMenu::LayoutItems() {
    int i = 0;
    int count = list.CountChildren();
    MainMenuItem* item = list.GetItem(0);
    for (; i < count; i++) {
        if (item) {
            if (gGame->menuScreen > kScreenMain) {
                item->icon.Init(GetTextures(), kNoImage, 0, 1, 1);
                item->icon.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
                item->icon.SetWidth(GetScreenWidthF() * 0.9f);
                item->icon.SetHeight(35.0f);
                item->icon.SetOffset(kMainMenuIconX[i] + -116.0f, kMainMenuIconY[i]);
                float x = 40.0f;
                float y = i * 53.0f + 8.0f;
                item->place.SetPos(x, y);
                CTextItem__SetTextStyle(&item->label, 30.0f, -4.0f, 0.0f, 0.0f, 0.0f);
                item->label.SetPos(item->label.GetTextWidth() * -0.5f, item->icon.GetHeight() * 0.34f);
                item->label.SetOffset(276.0f - kMainMenuIconX[i], 5.0f);
                item->label.SetColor(0.643f, 0.651f, 0.929f, 1.0f);
                item->label.SetMaxSize(1000.0f, 100.0f);
                item->label.DisableShadow();
                item->glow.Init(GetTextures(), kImageGlow, 0, 1, 1);
                item->glow.SetPivot(0.5f, 0.5f);
                item->glow.UseImageSize();
                item->glow.SetLayer(0x3000);
                item->glow.SetPos(x, y);
                item->glow.SetScale(0.8f, 0.8f);
                item->glow.SetOffset(kMainMenuGlowX[i], kMainMenuIconY[i] + 18.0f);
                item->glow.SetUVRect(0.0f, 0.0f, 1.0f, 1.0f);
                item->glow.SetColor(1.0f, 1.0f, 1.0f, 0.5f);
            } else {
                switch (i) {
                case 0:
                default:
                    item->icon.Init(GetTextures(), kImageTop, 0, 1, 1);
                    item->place.SetPos(-185.0f, -82.0f);
                    item->label.SetOffset(55.0f, 31.0f);
                    break;
                case 1:
                    item->icon.Init(GetTextures(), kImageTop, 0, 1, 1);
                    item->icon.SetUVRect(1.0f, 0.0f, 0.0f, 1.0f);
                    item->place.SetPos(211.0f, -82.0f);
                    item->label.SetOffset(70.0f, 31.0f);
                    break;
                case 2:
                    item->icon.Init(GetTextures(), kImageSide, 0, 1, 1);
                    item->icon.SetUVRect(1.0f, 0.0f, 0.0f, 1.0f);
                    item->place.SetPos(236.0f, 180.0f);
                    item->label.SetOffset(85.0f, 31.0f);
                    break;
                case 3:
                    item->icon.Init(GetTextures(), kImageBottom, 0, 1, 1);
                    item->place.SetPos(24.0f, 260.0f);
                    item->label.SetOffset(68.0f, 26.0f);
                    break;
                case 4:
                    item->icon.Init(GetTextures(), kImageSide, 0, 1, 1);
                    item->place.SetPos(-210.0f, 180.0f);
                    item->label.SetOffset(110.0f, 31.0f);
                    break;
                }
                item->icon.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
                item->icon.SetWidth(item->icon.GetWidth() * 1.2f);
                CTextItem__SetTextStyle(&item->label, 34.5f, -4.0f, 0.0f, 0.0f, 0.0f);
                item->label.SetColor(0.643f, 0.651f, 0.929f, 1.0f);
                item->label.SetMaxSize(208.0f, 100.0f);
                item->label.SetShadow(1, 0xFF, 2, 2);
            }
            item->label.SetPivot(0.0f, 0.5f);
            item = item->GetNextItem();
        }
    }
}
