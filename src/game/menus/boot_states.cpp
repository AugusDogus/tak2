// What runs before the main menu: the copyright text and the check of the memory card.
#define OWNS_8003A0A0
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/offset.h"
#include "game/sound.h"
#include "game/world.h"

// TitleState::step
enum TitleStep {
    TITLE_BLACK = 0,
    TITLE_COPYRIGHT = 1,
    TITLE_DONE = 2,
    TITLE_STEP_4 = 4,               // never set
    TITLE_STEP_5 = 5
};

// LevelRequest::level after the copyright text, no row of gLevels.
const int kLevelTitleShown = 74;

extern "C" {
extern char lbl_80373740[];             // vtable of AppState
extern char lbl_80370760[];             // vtable of TitleState
extern char lbl_80370730[];             // vtable of CardCheckState
extern S32 lbl_803C64DC[];
extern S32 lbl_80404E80, lbl_80404E98;
extern S32 lbl_80404EE4, lbl_80404EE8;  // if one of them is set, the title and the card check are skipped

void fn_8003C64C(TitleState* self);
int fn_8003C758(TitleState* self, float dt);
void fn_8003C794(TitleState* self);
int fn_8003C8D8(TitleState* self, float dt);
int fn_8003C944(TitleState* self, float dt);
void fn_8003C94C(TitleState* self);
int fn_8003C950(TitleState* self, float dt);
int fn_8003C960(TitleState* self, float dt);
void fn_8003CD2C();
}

// Same layout as TitleState, to destroy its items.
struct TitleItems {
    char unk_000[0x18];
    TextItem text;
    MenuItem background;
    MenuItem unk_3A0;
    MenuItem unk_53C[3];
    MenuItem unk_A10;
    MenuItem unk_BAC;
    MenuItem unk_D48;

    ~TitleItems() {}
};

static inline void DrawScreen(float dt)
{
    UiAnimator__UpdateAll(dt);
    fn_802D2420();
    fn_80299120(1);
    fn_80299188();
    fn_80299188();
    fn_80299120(0);
}

TitleState::TitleState(CGameMgr* game, GameSetup* setup) : game(game), setup(setup)
{
    lbl_803C64DC[0] = 0;
}

// The destructor of TitleState. It is written out because ~AppState is inlined here.
extern "C" void fn_8003C384(TitleState* self, int flags)
{
    OFF(char*, self, 0) = lbl_80370760;
    ((TitleItems*)self)->~TitleItems();
    OFF(char*, self, 0) = lbl_80373740;
    if (flags & 1) operator delete(self);
}

// Loads the font and shows the copyright text, only the first time.
int TitleState::Init()
{
    fn_802C78D8("fonts\\karavan");
    sprites = 0;
    clearColor[0] = 0;
    clearColor[1] = 0;
    clearColor[2] = 0;
    clearColor[3] = 0xFF;
    Color color = *(Color*)clearColor;
    fn_802B3F84(&color);
    fn_802B3F94(1);
    if (!lbl_80404EE4 && !lbl_80404EE8) {
        fn_802D237C(640.0f, 480.0f);
        text.SetPivot(0.5f, 0.5f);
        text.SetScreenPos(0.5f, 0.5f);
        text.SetWrapWidth(GetScreenWidthF() * 0.8f);
        text.SetText(" ");
        text.SetLineHeight(31.0f);
        text.SetSpacing(-4.0f);
        text.SetLineGap(-8.0f);
        text.SetJustify(0.5f);
        text.SetLayer(5);
        text.Draw();
        gTime.Reset(17);
        if (gRequestedLevel[0] == -1) {
            fn_8003C794(this);
        } else {
            step = TITLE_DONE;
            fn_8003C94C(this);
        }
    } else {
        step = TITLE_DONE;
        fn_8003C94C(this);
    }
    return 1;
}

static inline void ShowBlackBackground(TitleState* self)
{
    self->background.SetTexture(self->sprites, kNoImage, 0, 1, 1);
    self->background.SetCornerColorRGBA8(0, 0, 0, 0, 0xFF);
    self->background.SetCornerColorRGBA8(1, 0, 0, 0, 0xFF);
    self->background.SetCornerColorRGBA8(2, 0, 0, 0, 0xFF);
    self->background.SetCornerColorRGBA8(3, 0, 0, 0, 0xFF);
    self->background.SetPos(0.0f, 0.0f);
    self->background.SetWidth(GetScreenWidthF());
    self->background.SetHeight(GetScreenHeightF());
    self->background.Draw();
    self->background.ShowSelf();
}

// Starts TITLE_BLACK: only the background. The time is not used.
extern "C" void fn_8003C64C(TitleState* self)
{
    self->step = TITLE_BLACK;
    ShowBlackBackground(self);
    self->timeLeft = 30.0f;
}

// Update of TITLE_BLACK.
extern "C" int fn_8003C758(TitleState* self, float dt)
{
    self->text.ClearText();
    self->step = TITLE_DONE;
    return 1;
}

// Starts TITLE_COPYRIGHT.
extern "C" void fn_8003C794(TitleState* self)
{
    self->step = TITLE_COPYRIGHT;
    ShowBlackBackground(self);
    self->text.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    self->text.SetText(
        "\251 2004 Avalanche Software LC.  Developed by Avalanche Software.  Avalanche Software and "
        "its logo are trademarks of Avalanche Software LC.  \251 2004 Viacom International Inc.  "
        "All Rights Reserved.  Nickelodeon, Tak 2:  The Staff of Dreams and all related titles, logos "
        "and characters are trademarks of Viacom International Inc.  Uses Bink Video.  Copyright "
        "\251 1997-2004 by RAD Game Tools, Inc.  Exclusively published and licensed by THQ Inc.  "
        "THQ and the THQ logo are trademarks and/or registered trademarks of THQ Inc.  All rights "
        "reserved.  All other trademarks, logos and copyrights are the property of their respective "
        "owners. \n\n\nLICENSED BY NINTENDO");
    self->text.Draw();
    self->timeLeft = 5.5f;
}

// Update of TITLE_COPYRIGHT.
extern "C" int fn_8003C8D8(TitleState* self, float dt)
{
    if (self->timeLeft > 0.0f) {
        self->timeLeft -= dt;
        if (self->timeLeft > 0.0f) return 1;
    }
    self->step = TITLE_BLACK;
    self->text.ClearText();
    fn_8003C64C(self);
    return 1;
}

// Update of TITLE_DONE.
extern "C" int fn_8003C944(TitleState* self, float dt) { return 0; }

// Starts TITLE_DONE.
extern "C" void fn_8003C94C(TitleState* self) {}

extern "C" int fn_8003C950(TitleState* self, float dt)
{
    self->step = TITLE_STEP_5;
    return 0;
}

extern "C" int fn_8003C960(TitleState* self, float dt) { return 1; }

// The result is not set for an unknown step.
int TitleState::Update()
{
    float dt = gTime.dt;
    int running;
    switch (step) {
    case TITLE_BLACK: running = fn_8003C758(this, dt); break;
    case TITLE_COPYRIGHT: running = fn_8003C8D8(this, dt); break;
    case TITLE_STEP_4: running = fn_8003C950(this, dt); break;
    case TITLE_DONE: running = fn_8003C944(this, dt); break;
    case TITLE_STEP_5: running = fn_8003C960(this, dt); break;
    }
    DrawScreen(dt);
    return running;
}

// A second TitleState runs after the one with the copyright text, then the memory card is checked.
int TitleState::Exit()
{
    fn_802C7904();
    LevelRequest* request = &lbl_803C64B4;
    if (request->level == -1) {
        request->level = kLevelTitleShown;
        return CGameMgr::kTitle;
    }
    if (request->level == kLevelTitleShown) {
        gGame->setup.unk_24 = 1;
        return CGameMgr::kCardCheck;
    }
    return CGameMgr::kLevel;
}

CardCheckState::CardCheckState(CGameMgr* game, GameSetup* setup) : game(game), setup(setup) {}

// The destructor of CardCheckState. It is written out because ~AppState is inlined here.
extern "C" void fn_8003CB08(CardCheckState* self, int flags)
{
    MemoryCardBootCheck* menu = &self->menu;
    OFF(char*, self, 0) = lbl_80370730;
    menu->title.TextItem::~TextItem();
    menu->background.MenuItem::~MenuItem();
    menu->MemoryCardMenu::~MemoryCardMenu();
    OFF(char*, self, 0) = lbl_80373740;
    if (flags & 1) operator delete(self);
}

int CardCheckState::Init()
{
    clearColor[2] = clearColor[1] = clearColor[0] = 0;
    clearColor[3] = 0xFF;
    Color color = *(Color*)clearColor;
    fn_802B3F84(&color);
    fn_802B3F94(1);
    fn_802C78D8("fonts\\karavan");
    menu.Setup();
    menu.StartFirstAction();
    return 1;
}

int CardCheckState::Update()
{
    Clock* clock = &gTime;
    float dt = clock->dt;
    if (!lbl_80404EE4 && !lbl_80404EE8) {
        fn_801BC2BC(clock->mode == Clock::kPaused, (float)clock->delta * 0.001f, dt);
        menu.Draw();
        fn_8003CD2C();
        DrawScreen(dt);
        return menu.done == 0;
    }
    return 0;
}

// Goes on with the main menu.
int CardCheckState::Exit()
{
    fn_802C7904();
    gRequestedLevel[0] = LEVEL_INTRO;
    fn_8025B694(gSound, 1);
    return CGameMgr::kIntroMovies;
}

extern "C" void fn_8003CD24(int value) { lbl_80404E80 = value; }

// Called every frame while menus are shown, does nothing.
extern "C" void fn_8003CD2C() {}

extern "C" void fn_8003CD30(int value) { lbl_80404E98 = value; }
