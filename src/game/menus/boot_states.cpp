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

void TitleState__StartBlack(TitleState* self);
int TitleState__UpdateBlack(TitleState* self, float dt);
void TitleState__StartCopyright(TitleState* self);
int TitleState__UpdateCopyright(TitleState* self, float dt);
int TitleState__UpdateDone(TitleState* self, float dt);
void TitleState__StartDone(TitleState* self);
int TitleState__UpdateStep4(TitleState* self, float dt);
int TitleState__UpdateStep5(TitleState* self, float dt);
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
    MenuItem__DrawQueued();
    RenderSettings__SetClearScreen(1);
    Render__DrawFrame();
    Render__DrawFrame();
    RenderSettings__SetClearScreen(0);
}

TitleState::TitleState(CGameMgr* game, GameSetup* setup) : game(game), setup(setup)
{
    lbl_803C64DC[0] = 0;
}

// The destructor of TitleState. It is written out because ~AppState is inlined here.
extern "C" void TitleState__dtor(TitleState* self, int flags)
{
    OFF(char*, self, 0) = lbl_80370760;
    ((TitleItems*)self)->~TitleItems();
    OFF(char*, self, 0) = lbl_80373740;
    if (flags & 1) operator delete(self);
}

// Loads the font and shows the copyright text, only the first time.
int TitleState::Init()
{
    DefaultFont__Load("fonts\\karavan");
    sprites = 0;
    clearColor[0] = 0;
    clearColor[1] = 0;
    clearColor[2] = 0;
    clearColor[3] = 0xFF;
    Color color = *(Color*)clearColor;
    Gfx__SetClearColor(&color);
    Gfx__SetClearColorEnabled(1);
    if (!lbl_80404EE4 && !lbl_80404EE8) {
        SetMenuScreenSize(640.0f, 480.0f);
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
            TitleState__StartCopyright(this);
        } else {
            step = TITLE_DONE;
            TitleState__StartDone(this);
        }
    } else {
        step = TITLE_DONE;
        TitleState__StartDone(this);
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
extern "C" void TitleState__StartBlack(TitleState* self)
{
    self->step = TITLE_BLACK;
    ShowBlackBackground(self);
    self->timeLeft = 30.0f;
}

// Update of TITLE_BLACK.
extern "C" int TitleState__UpdateBlack(TitleState* self, float dt)
{
    self->text.ClearText();
    self->step = TITLE_DONE;
    return 1;
}

// Starts TITLE_COPYRIGHT.
extern "C" void TitleState__StartCopyright(TitleState* self)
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
extern "C" int TitleState__UpdateCopyright(TitleState* self, float dt)
{
    if (self->timeLeft > 0.0f) {
        self->timeLeft -= dt;
        if (self->timeLeft > 0.0f) return 1;
    }
    self->step = TITLE_BLACK;
    self->text.ClearText();
    TitleState__StartBlack(self);
    return 1;
}

// Update of TITLE_DONE.
extern "C" int TitleState__UpdateDone(TitleState* self, float dt) { return 0; }

// Starts TITLE_DONE.
extern "C" void TitleState__StartDone(TitleState* self) {}

extern "C" int TitleState__UpdateStep4(TitleState* self, float dt)
{
    self->step = TITLE_STEP_5;
    return 0;
}

extern "C" int TitleState__UpdateStep5(TitleState* self, float dt) { return 1; }

// The result is not set for an unknown step.
int TitleState::Update()
{
    float dt = gTime.dt;
    int running;
    switch (step) {
    case TITLE_BLACK: running = TitleState__UpdateBlack(this, dt); break;
    case TITLE_COPYRIGHT: running = TitleState__UpdateCopyright(this, dt); break;
    case TITLE_STEP_4: running = TitleState__UpdateStep4(this, dt); break;
    case TITLE_DONE: running = TitleState__UpdateDone(this, dt); break;
    case TITLE_STEP_5: running = TitleState__UpdateStep5(this, dt); break;
    }
    DrawScreen(dt);
    return running;
}

// A second TitleState runs after the one with the copyright text, then the memory card is checked.
int TitleState::Exit()
{
    DefaultFont__Release();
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
extern "C" void CardCheckState__dtor(CardCheckState* self, int flags)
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
    Gfx__SetClearColor(&color);
    Gfx__SetClearColorEnabled(1);
    DefaultFont__Load("fonts\\karavan");
    menu.Setup();
    menu.StartFirstAction();
    return 1;
}

int CardCheckState::Update()
{
    Clock* clock = &gTime;
    float dt = clock->dt;
    if (!lbl_80404EE4 && !lbl_80404EE8) {
        Task__UpdateAll(clock->mode == Clock::kPaused, (float)clock->delta * 0.001f, dt);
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
    DefaultFont__Release();
    gRequestedLevel[0] = LEVEL_INTRO;
    Audio__StopAll(gSound, 1);
    return CGameMgr::kIntroMovies;
}

extern "C" void fn_8003CD24(int value) { lbl_80404E80 = value; }

// Called every frame while menus are shown, does nothing.
extern "C" void fn_8003CD2C() {}

extern "C" void MenuInput__SetEnabled(int value) { lbl_80404E98 = value; }
