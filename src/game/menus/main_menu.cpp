// The main menu: moving through the entries, what each entry does, their layout and highlight.
#define OWNS_8004159C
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
    kScreenStory = 3,               // first of the pages with the cutscenes of Tak 2
    kScreenOtherCutscenes = 0xB,
    kScreenArtAndMusic = 0xD
};

// Ids of the entries.
enum MainMenuCommand {
    kNewAdventure = 0x100,
    kLoadGame = 0x101,
    kOptions = 0x10D,
    kStartNextLevel = 0x110,
    kPreviewHomeVideo = 0x122,
    kPreviewAvatar = 0x123,
    kPreviewFairlyOddParents = 0x124,
    kPreviewJimmyNeutron = 0x125,
    kPreviewSpongeBobMovie = 0x126,
    kExtras = 0x12D,
    kConceptArt = 0x12E,
    kIntroMovie = 0x130,
    kCredits = 0x135,
    kMagazineDemo = 0x151,
    kQuit = 0x152,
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
    kSuitPictures = 0x17B,
    kStartLevel1 = 0x223,
    kStartLevel2 = 0x224,
    kSpotMovie = 0x225,
    kStartLevel0 = 0x226
};

// Images of the entries of the first screen.
enum MainMenuImage {
    kImageBottom = 3,
    kImageBottomSelected = 4,
    kImageSide = 5,
    kImageSideSelected = 6,
    kImageTop = 7,
    kImageTopSelected = 8,
    kImageGlow = 0x26               // up to 0x39: frames of the glow beside a selected entry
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
extern const char* lbl_8039117C[8][4];          // movies of the story pages
extern const char* lbl_803911FC[2][4];          // movies of the pages with the other cutscenes
extern float lbl_8039121C[8];                   // x offset of the glow, per entry
extern float lbl_8039123C[8];                   // y offset of the icon and the glow
extern float lbl_8039125C[8];                   // x offset of the icon
extern S32 lbl_80405C38;                        // an entry was chosen and waits for the delay
extern F32 lbl_80405C34;                        // seconds until the chosen entry acts
}

// Entry 0 is at the top left, the others follow clockwise: down goes 0 -> 4, 1 -> 2 -> 3, 4 -> 3.
void MainMenu::OnDown() {
    MainMenuItem* item = list.GetSelected();
    if (!gGame->menuScreen) {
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
    if (!gGame->menuScreen) {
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

void MainMenu::MainMenu_v37(int id) { Choose(id); }

static inline int IsSet(const char* name) {
    return CPersistentData__GetInt((char*)&gGame->persistentData, name);
}

// Whether one of the first group of these values is in the persistent data.
int MainMenu::MainMenu_v39() {
    if (IsSet("srbf_beg")) return 1;
    if (IsSet("hubdink")) return 1;
    if (IsSet("UndDoor")) return 1;
    if (IsSet("pulfingr")) return 1;
    if (IsSet("chknboth")) return 1;
    return 0;
}

// Whether one of the second group is.
int MainMenu::MainMenu_v40() {
    if (IsSet("deadburi")) return 1;
    if (IsSet("sprtwrld")) return 1;
    if (IsSet("coconut")) return 1;
    if (IsSet("gtsnwbrd")) return 1;
    if (IsSet("tlocapr")) return 1;
    if (IsSet("Final")) return 1;
    return 0;
}

// Returns when the movie is over; then the music of the menu starts again.
void MainMenu::PlayMovie(const char* name) {
    gGame->moviePlaying = 1;
    Hide();
    StreamQueue__Kill(&gSound->music);
    Audio__Pause(gSound, 1);
    void* movies = FmvQueue__Construct(::operator new(sizeof(FmvQueue)));
    int done = 0;
    FmvQueue__AddMovie(movies, name, 1);
    FmvQueue__Open(movies, (void*)GetDiscErrorText);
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
        lbl_803C64B4.level = lbl_803C64B4.next;
        gWorld->setup->state = SETUP_LEVEL;
        CWorld__LeaveLevel_800680E4(gWorld, lbl_803C64B4.level, 0);
        Hide();
        break;
    case kNewAdventure:
    case kStartLevel1:
    case kStartLevel2:
    case kStartLevel0:
        if (id != kNewAdventure) {
            if (id == kStartLevel1) lbl_803C64B4.next = LEVEL_ST1D1;
            if (id == kStartLevel2) lbl_803C64B4.next = LEVEL_ST1RR1;
            if (id == kStartLevel0) lbl_803C64B4.next = LEVEL_ST1N1;
        }
        if (lbl_803C64B4.next == -1) {
            gGame->menuScreen = kScreenMain;
            gGame->moviePlaying = 1;
            gWorld->inGame = 1;
            CWorld__OpenLoadMenu(gWorld);
        } else if (IsDinkyGame(lbl_803C64B4.next)) {
            Hide();
            lbl_803C64B4.level = lbl_803C64B4.next;
            gGame->menuScreen = 7;
            gWorld->mainMenu->Setup();
        } else {
            gGame->menuScreen = kScreenMain;
            lbl_803C64B4.level = lbl_803C64B4.next;
            gWorld->setup->state = SETUP_LEVEL;
            CWorld__LeaveLevel_800680E4(gWorld, lbl_803C64B4.level, 0);
        }
        if (!IsDinkyGame(lbl_803C64B4.level)) Hide();
        break;
    case kDinkyGames:
        Hide();
        if (lbl_803C64B4.unk_1C == LEVEL_D_TMPL) {
            gGame->menuDevice = -1;
            gGame->templeEnterWay = 1;
            gGame->unk_00C8 = 0;
            lbl_803C64B4.level = LEVEL_D_TMPL;
            gWorld->setup->state = SETUP_LEVEL;
            CWorld__LeaveLevel_800680E4(gWorld, lbl_803C64B4.level, 0);
        } else {
            gGame->unk_00C8 = 1;
            int askPlayers = (gLevels[lbl_803C64B4.unk_1C].flags >> 6) & 1;     // LEVEL_ONE_OR_TWO_PLAYERS
            if (askPlayers) {
                gGame->menuScreen = kScreenExtras;
                gWorld->mainMenu->Setup();
            } else {
                gGame->dinkyTemple->Reset();
                gGame->menuScreen = kScreenMain;
                gWorld->setup->state = SETUP_LEVEL;
                CWorld__LeaveLevel_800680E4(gWorld, lbl_803C64B4.unk_1C, 0);
            }
        }
        break;
    case kLoadGame:
        gGame->menuScreen = kScreenMain;
        gGame->moviePlaying = 1;
        gWorld->inGame = 0;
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
        gGame->unk_00EC = 1;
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
        lbl_803C64B4.menuItems[0] = -1;
        lbl_803C64B4.menuItems[1] = -1;
        lbl_803C64B4.menuItems[2] = -1;
        break;
    case kConceptArt:
        PlayMovie("Tak2unlockableart");
        break;
    case kSuitPictures:
        PlayMovie("Animal_Spirits");
        break;
    case kStoryMovie:
        PlayMovie(lbl_8039117C[gGame->menuScreen - kScreenStory][list.GetItemIndex(item)]);
        break;
    case kOtherMovie:
        PlayMovie(lbl_803911FC[gGame->menuScreen - kScreenOtherCutscenes][list.GetItemIndex(item)]);
        break;
    case kPlayMusic:
        if (lbl_803C64B4.menuItems[0] == -1) {
            Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            StreamQueue__FadeOut(&gSound->music, 1.0f);
            gSound->music.cycle = 0;
            gSound->music.delayFrames = 3;
            StreamQueue__SetVolume(&gSound->music, gGame->setup.musicVolume);
            StreamQueue__ClearPending(&gSound->music);
            gSound->music.Queue(lbl_80390F8C[lbl_803C64B4.menuItems[0]].sound, 1, 4.0f, 0.0f);
        }
        break;
    case kPlaySounds1:
        if (lbl_803C64B4.menuItems[1] == -1) Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        else Sfx__Play2D(lbl_80391094[lbl_803C64B4.menuItems[1]].sound, 1.0f, 0, 0.0f);
        break;
    case kPlaySounds2:
        if (lbl_803C64B4.menuItems[2] == -1) Sfx__Play2D("menu_error", 1.0f, 0, 2.0f);
        else Sfx__Play2D(lbl_803910CC[lbl_803C64B4.menuItems[2]].sound, 1.0f, 0, 0.0f);
        break;
    case kLockedFeature:
        break;
    case kOnePlayerGame:
        gGame->menuScreen = kScreenMain;
        gGame->dinkyTemple->Reset();
        gGame->twoPlayers = 0;
        gWorld->setup->state = SETUP_LEVEL;
        CWorld__LeaveLevel_800680E4(gWorld, lbl_803C64B4.unk_1C, 0);
        break;
    case kTwoPlayerGame:
        gGame->menuScreen = kScreenMain;
        gGame->dinkyTemple->Reset();
        gGame->twoPlayers = 1;
        gWorld->setup->state = SETUP_LEVEL;
        CWorld__LeaveLevel_800680E4(gWorld, lbl_803C64B4.unk_1C, 0);
        break;
    }
}

// Counts the delay down on every call and lets the entry act when it is over. The two entries
// of "Art and Music" that play sound effects make no sound of their own.
void MainMenu::OnSelect() {
    MainMenuItem* item = list.GetSelected();
    float dt = (float)gTime.delta * 0.001f;
    if (item && !lbl_80405C38 && (gGame->menuScreen != kScreenArtAndMusic || list.GetItemIndex(item) <= 2))
        Sfx__Play2D("menu_select", 1.0f, 0, 0.0f);
    if (lbl_80405C34 > 0.0f) {
        lbl_80405C38 = 1;
        lbl_80405C34 -= dt;
    } else {
        lbl_80405C38 = 0;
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
    if (gGame->menuScreen > 0) {
        if (!item->glow.anims) item->glow.EnsureAnimSet(0);
        item->glow.anims->image.ClearKeys();
        item->glow.anims->image.SetKey(0.0f, 38.0f);
        item->glow.anims->image.SetKey(2.0f, 57.0f);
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
    if (gGame->menuScreen > 0) {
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

void MainMenu::MainMenuBase_v36() {}

// The first screen has five entries around the panel, every other one a list of lines.
void MainMenu::LayoutItems() {
    int i = 0;
    int count = list.CountChildren();
    MainMenuItem* item = list.GetItem(0);
    for (; i < count; i++) {
        if (item) {
            if (gGame->menuScreen > 0) {
                item->icon.Init(GetResource(), kNoImage, 0, 1, 1);
                item->icon.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
                item->icon.SetWidth(GetScreenWidthF() * 0.9f);
                item->icon.SetHeight(35.0f);
                item->icon.SetOffset(lbl_8039125C[i] + -116.0f, lbl_8039123C[i]);
                float x = 40.0f;
                float y = i * 53.0f + 8.0f;
                item->unk_6C0.SetPos(x, y);
                CTextItem__SetTextStyle(&item->label, 30.0f, -4.0f, 0.0f, 0.0f, 0.0f);      // SetTextStyle
                item->label.SetPos(item->label.GetTextWidth() * -0.5f, item->icon.GetHeight() * 0.34f);
                item->label.SetOffset(276.0f - lbl_8039125C[i], 5.0f);
                item->label.SetColor(0.643f, 0.651f, 0.929f, 1.0f);
                item->label.SetMaxSize(1000.0f, 100.0f);
                item->label.DisableShadow();
                item->glow.Init(GetResource(), kImageGlow, 0, 1, 1);
                item->glow.SetPivot(0.5f, 0.5f);
                item->glow.UseImageSize();
                item->glow.SetLayer(0x3000);
                item->glow.SetPos(x, y);
                item->glow.SetScale(0.8f, 0.8f);
                item->glow.SetOffset(lbl_8039121C[i], lbl_8039123C[i] + 18.0f);
                item->glow.SetUVRect(0.0f, 0.0f, 1.0f, 1.0f);
                item->glow.SetColor(1.0f, 1.0f, 1.0f, 0.5f);
            } else {
                switch (i) {
                case 0:
                default:
                    item->icon.Init(GetResource(), kImageTop, 0, 1, 1);
                    item->unk_6C0.SetPos(-185.0f, -82.0f);
                    item->label.SetOffset(55.0f, 31.0f);
                    break;
                case 1:
                    item->icon.Init(GetResource(), kImageTop, 0, 1, 1);
                    item->icon.SetUVRect(1.0f, 0.0f, 0.0f, 1.0f);
                    item->unk_6C0.SetPos(211.0f, -82.0f);
                    item->label.SetOffset(70.0f, 31.0f);
                    break;
                case 2:
                    item->icon.Init(GetResource(), kImageSide, 0, 1, 1);
                    item->icon.SetUVRect(1.0f, 0.0f, 0.0f, 1.0f);
                    item->unk_6C0.SetPos(236.0f, 180.0f);
                    item->label.SetOffset(85.0f, 31.0f);
                    break;
                case 3:
                    item->icon.Init(GetResource(), kImageBottom, 0, 1, 1);
                    item->unk_6C0.SetPos(24.0f, 260.0f);
                    item->label.SetOffset(68.0f, 26.0f);
                    break;
                case 4:
                    item->icon.Init(GetResource(), kImageSide, 0, 1, 1);
                    item->unk_6C0.SetPos(-210.0f, 180.0f);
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
