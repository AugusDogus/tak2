// The display of the Dinky games: the list of its elements, and the count down, menu, timers, scores, laps and messages in it.
#include "game/functions.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

enum { kMaxElements = 10 };
enum { kMsgDinkyMenuClosed = 0x80126, kMsgTimeLimitOver = 0x800CE };

extern "C" {
extern GP(void) gDinkyHudTextures;                // texture database of the display
// vtables
extern void* const DinkyHudElement__vtable[];      // DinkyHudElement
extern void* const DinkyCountDown__vtable[];      // DinkyCountDown
extern void* const DinkyStartUpMenu__vtable[];      // DinkyStartUpMenu
extern void* const DinkyTimeLimit__vtable[];      // DinkyTimeLimit
extern void* const DinkyTime__vtable[];      // DinkyTime
extern void* const DinkyMessage__vtable[];      // DinkyMessage
extern void* const DinkyScoreWithIcon__vtable[];      // DinkyScoreWithIcon
extern void* const DinkyScore__vtable[];      // DinkyScore
extern void* const DinkyLap__vtable[];      // DinkyLap
extern void* const DinkyGoingWrongWay__vtable[];      // DinkyGoingWrongWay
}

DinkyHudElement* gDinkyHudElements[10] = { 0 };
S32 gDinkyStartUpMenuShown = 0;
S32 gDinkyModalShown = 0;
extern "C" U32 kPlayerColors[3];
U32 kPlayerColors[3] = { 0xFF7F00FF, 0x00FF00FF, 0xFFFFFFFF };  // of the two players and of a tie, RGBA

void CloseStartUpMenu() asm("DinkyMenu__Close");
void SelectTextures(int textures) asm("EffectHandle__SelectTextureSet");

// The parts of constructors and destructors that the compiler writes. The constructors that use them set the members of the
// base classes before the vtable.
struct ElementHead {
    S32 modal, slot, finished;
    void* const* vtable;
};
static inline void SetVtable(DinkyHudElement* self, void* const* vtable) { ((ElementHead*)self)->vtable = vtable; }
static inline void DestroyElement(DinkyHudElement* self, int flags)
{
    SetVtable(self, DinkyHudElement__vtable);
    if (flags & 1) operator delete(self);
}

// Runs the elements, only the modal ones while there are any, and deletes the finished ones.
extern "C" void DinkyHud__Update()
{
    for (int i = 0; i < kMaxElements; i++) {
        DinkyHudElement* element = gDinkyHudElements[i];
        if (element) {
            if (!gDinkyModalShown) element->Update();
            else if (element->modal) element->Update();
            if (element->finished) DinkyHud__Remove(element->slot);
        }
    }
}

// Puts an element into the first free place of the list. A modal one pauses the game.
extern "C" void DinkyHud__Add(DinkyHudElement* element)
{
    for (int i = 0; i < kMaxElements; i++) {
        if (gDinkyHudElements[i] == 0) {
            gDinkyHudElements[i] = element;
            element->slot = i;
            if (element->modal) {
                gDinkyModalShown = 1;
                CWorld__SetPaused(gWorld, 1, 0, 0);
            }
            break;
        }
    }
}

// Deletes an element. The game goes on after the last modal one.
extern "C" void DinkyHud__Remove(int slot)
{
    DinkyHudElement* element = gDinkyHudElements[slot];
    int wasModal = element->modal;
    delete element;
    gDinkyHudElements[slot] = 0;
    int anyModal = 0;
    for (int i = 0; i < kMaxElements; i++) {
        DinkyHudElement* other = gDinkyHudElements[i];
        if (other && other->modal) anyModal = 1;
    }
    if (!anyModal) {
        gDinkyModalShown = anyModal;
        if (wasModal) CWorld__SetPaused(gWorld, 0, 0, 1);
    } else
        gDinkyModalShown = 1;
}

// Deletes all elements.
extern "C" void DinkyHud__Clear()
{
    int none = 0;
    for (int i = 0; i < kMaxElements; i++) {
        DinkyHudElement* element = gDinkyHudElements[i];
        if (element) {
            delete element;
            gDinkyHudElements[i] = (DinkyHudElement*)none;
        }
    }
}

#ifdef WHOLE_UNIT
// Not in retail: its linker dropped what nothing calls, but kept the constants. The code is a guess.
void DinkyHud__Dropped(F32* out) { out[0] = 1.0f; out[1] = 2.0f; }
#endif

DinkyCountDown::DinkyCountDown(int seconds, int isModal)
{
    finished = 0;
    modal = 0;
    running = 1;
    time = (float)seconds;
    time += 0.99f;
    SelectTextures((int)gDinkyHudTextures);
    digit = new MenuItem;
    digit->Init(gDinkyHudTextures, 0x19, 0, 1, 1);
    digit->SetPivot(0.5f, 0.5f);
    digit->SetScreenPos(0.5f, 0.5f);
    digit->SetLayer(0x2002);
    digit->SetScale(1.0f, 1.0f);
    digit->Hide();
    digit->Draw();
    modal = isModal;
    DinkyHud__Add(this);
}

extern "C" void DinkyCountDown__dtor(DinkyCountDown* self, int flags)
{
    SetVtable(self, DinkyCountDown__vtable);
    self->digit->Hide();
    self->digit->Draw();
    delete self->digit;
    self->digit = 0;
    DestroyElement(self, flags);
}

// The images 0x19 to 0x16 are 3, 2, 1 and "go". It waits while the start-up menu is up and, if it is not modal, while the
// game is paused.
void DinkyCountDown::Update()
{
    if (gDinkyStartUpMenuShown) return;
    if ((int)time < -1) {
        finished = 1;
        return;
    }
    if (gWorld->paused && !modal) return;
    if ((int)time == 3) digit->SetImage(0x19, 0, 1, 1);
    if ((int)time == 2) digit->SetImage(0x18, 0, 1, 1);
    if ((int)time == 1) digit->SetImage(0x17, 0, 1, 1);
    if ((int)time == 0) digit->SetImage(0x16, 0, 1, 1);
    digit->Show();
    digit->Draw();
    if (running) time -= (float)gTime.delta * 0.001f;
    if ((int)time < 0) time = -2.0f;
}

DinkyStartUpMenu::DinkyStartUpMenu(int menuId, int isModal)
{
    modal = 0;
    finished = 0;
    gDinkyStartUpMenuShown = 1;
    modal = isModal;
    menu = menuId;
    DinkyMenu__ShowNextPage(menuId);
    DinkyHud__Add(this);
}

extern "C" void DinkyStartUpMenu__dtor(DinkyStartUpMenu* self, int flags)
{
    SetVtable(self, DinkyStartUpMenu__vtable);
    gDinkyStartUpMenuShown = 0;
    CloseStartUpMenu();
    DestroyElement(self, flags);
}

// A, B, X or Y of any player goes to the next page of the menu; after the last one the menu ends and an event is sent.
void DinkyStartUpMenu::Update()
{
    for (int i = 0; i < (int)gWorld->setup->numPlayers; i++) {
        InputDevice* pad = gInput->GetPlayerDevice(i);
        if (pad->IsPressed(PADKEY_A) || pad->IsPressed(PADKEY_B) || pad->IsPressed(PADKEY_X) || pad->IsPressed(PADKEY_Y)) {
            if (gWorld->hud->messageOpen == 0 && DinkyMenu__ShowNextPage(menu) == 0) {
                finished = 1;
                CEventDispatcher__SendToAll(&gEvents, kMsgDinkyMenuClosed, 0, 0);
            }
        }
    }
}

// At the top of the screen, in the middle or on the right.
extern "C" DinkyTimeLimit* DinkyTimeLimit__ctor(DinkyTimeLimit* self, int seconds, int centered)
{
    self->finished = 0;
    self->modal = 0;
    self->running = 1;
    SetVtable(self, DinkyTimeLimit__vtable);
    self->text = new TextItem;
    self->text->SetShadow(1, 0xff, 2, 2);
    self->text->SetColorRGBA8(0xff, 0x20, 0x20, 0xff);
    self->text->SetScale(1.0f, 1.0f);
    self->text->SetPivot(0.5f, 0.5f);
    if (centered) self->text->SetPos(320.0f, 40.0f);
    else self->text->SetPos(550.0f, 40.0f);
    self->text->Hide();
    self->time = (float)seconds + 1.0f;
    self->nextTick = 6.0f;
    self->pulseTime = 0.0f;
    self->scale = 1.0f;
    self->modal = 0;
    self->bellPlayed = 0;
    DinkyHud__Add(self);
    return self;
}

extern "C" void DinkyTimeLimit__dtor(DinkyTimeLimit* self, int flags)
{
    SetVtable(self, DinkyTimeLimit__vtable);
    self->text->SetText(0);
    self->text->Hide();
    self->text->Draw();
    delete self->text;
    self->text = 0;
    DestroyElement(self, flags);
}

// The last five seconds tick and make the text jump, a bell rings when the display reaches 0. The message goes out a second
// later, because the constructor adds one.
void DinkyTimeLimit::Update()
{
    char buf[0x40];
    float rest = time;
    int minutes = (int)(rest * (1.0f / 60.0f));
    rest -= (float)(minutes * 60);
    int seconds = (int)rest;
    if (!(time >= nextTick) && !(time <= 1.5)) {
        Sfx__Play2D("Timer", 1.0f, 0, 0.0f);
        nextTick -= 1.0f;
        pulseTime = 0.5f;
    }
    if (!bellPlayed && !(time >= 1.0f)) {
        Sfx__Play2D("Bell", 1.0f, 0, 0.0f);
        bellPlayed = 1;
    }
    if (!(pulseTime <= 0.0f)) {
        pulseTime -= gTime.dt;
        text->SetScale(scale, scale + pulseTime * 2.0f);
    } else {
        text->SetScale(scale, scale);
    }
    sprintf(buf, "%s %02d:%02d", "Time:", minutes, seconds);
    text->SetText(buf);
    text->Show();
    text->Draw();
    if (!(time <= 0.0f) && running) {
        time -= gTime.dt;
        if (!(time > 0.0f)) CEventDispatcher__Send(&gEvents, kMsgTimeLimitOver, 0, 0, 0);
    }
}

// At the top of the screen, in the middle or on the right.
extern "C" DinkyTime* DinkyTime__ctor(DinkyTime* self, int centered)
{
    self->finished = 0;
    self->modal = 0;
    self->running = 1;
    SetVtable(self, DinkyTime__vtable);
    self->text = new TextItem;
    self->text->SetShadow(1, 0xff, 2, 2);
    self->text->SetColorRGBA8(0xff, 0xff, 0x20, 0xff);
    self->text->SetScale(1.0f, 1.0f);
    self->text->SetPivot(0.5f, 0.5f);
    if (centered) self->text->SetPos(320.0f, 40.0f);
    else self->text->SetPos(550.0f, 40.0f);
    self->text->Hide();
    self->modal = 0;
    self->time = 0.0f;
    DinkyHud__Add(self);
    return self;
}

extern "C" void DinkyTime__dtor(DinkyTime* self, int flags)
{
    SetVtable(self, DinkyTime__vtable);
    self->text->SetText(0);
    self->text->Hide();
    self->text->Draw();
    delete self->text;
    self->text = 0;
    DestroyElement(self, flags);
}

void DinkyTime::Update()
{
    char buf[0x40];
    float t = time;
    int minutes = (int)(t * (1.0f / 60.0f));
    int seconds = (int)(t - (float)(minutes * 60));
    sprintf(buf, "%s %02d:%02d", "Time:", minutes, seconds);
    text->SetText(buf);
    text->Show();
    text->Draw();
    if (running) time = time + gTime.dt;
}

DinkyMessage::DinkyMessage(const char* message, int x, int y, int color, float scale, float seconds)
{
    time = seconds;
    finished = 0;
    modal = 0;
    text = new TextItem;
    text->SetShadow(1, 0xff, 2, 2);
    text->SetColorPacked(color);
    text->SetScale(scale, scale);
    text->SetPivot(0.5f, 0.5f);
    text->SetPos((float)x, (float)y);
    text->SetText(message);
    text->Draw();
    DinkyHud__Add(this);
}

extern "C" void DinkyMessage__dtor(DinkyMessage* self, int flags)
{
    SetVtable(self, DinkyMessage__vtable);
    delete self->text;
    DestroyElement(self, flags);
}

// A message made with a negative time stays.
void DinkyMessage::Update()
{
    if (time > 0.0f) {
        time -= gTime.dt;
        if (!(time > 0.0f)) {
            text->Hide();
            text->Draw();
            finished = 1;
        }
    }
}

// The score stands 37 to the right of (x, y), where MakeIcon puts the picture. The caller sets the textures and calls it.
DinkyScoreWithIcon::DinkyScoreWithIcon(int playerIndex, int left, int top, float textScale, U32 textColor)
{
    char buf[0x20];
    finished = 0;
    modal = 0;
    sprintf(buf, "%d", (int)gDinkyScores[playerIndex]);
    modal = 0;
    text = new TextItem;
    text->SetShadow(1, 0xff, 2, 2);
    text->SetColorPacked(textColor);
    text->SetScale(textScale, textScale);
    text->SetPivot(0.5f, 0.5f);
    text->SetPos((float)left + 32.0f + 5.0f, (float)top);
    text->SetText(buf);
    text->Draw();
    x = left;
    y = top;
    player = playerIndex;
    DinkyHud__Add(this);
    pulseTime = 0.0f;
    value = gDinkyScores[player];
    color = textColor;
    scale = textScale;
}

extern "C" void DinkyScoreWithIcon__dtor(DinkyScoreWithIcon* self, int flags)
{
    SetVtable(self, DinkyScoreWithIcon__vtable);
    if (self->text) {
        delete self->text;
        self->text = 0;
    }
    if (self->icon) {
        delete self->icon;
        self->icon = 0;
    }
    DestroyElement(self, flags);
}

// The picture is that of the player's character. In Chicken Tennis both players have the same one.
void DinkyScoreWithIcon::MakeIcon(int playerIndex)
{
    SelectTextures((int)textures);
    icon = new MenuItem;
    if (gWorld->setup->level == LEVEL_D_TENNIS) icon->Init(textures, 0x10, 0, 1, 1);
    else icon->Init(textures, DinkMeters__GetPortraitImage(playerIndex), 0, 1, 1);
    icon->SetPivot(0.5f, 0.5f);
    icon->SetPos((float)x, (float)y);
    icon->SetLayer(0x2002);
    icon->SetScale(1.0f, 1.0f);
    icon->Draw();
}

// For half a second after a change of the score the text is taller and brighter.
void DinkyScoreWithIcon::Update()
{
    char buf[0x20];
    if (value != gDinkyScores[player]) {
        pulseTime = 0.5f;
        value = gDinkyScores[player];
    }
    sprintf(buf, "%d", (int)gDinkyScores[player]);
    if (!(pulseTime <= 0.0f)) {
        pulseTime -= gTime.dt;
        float pulse = pulseTime * 2.0f;
        float height = scale + pulse;
        U32 white = (U32)(pulse * 255.0f);
        U32 r = (color >> 24) + white >> 1;
        U32 g = (color >> 16 & 0xff) + white >> 1;
        U32 b = (color >> 8) + white >> 1;
        text->SetColorPacked(r << 24 | g << 16 | b << 8 | (0xff - white));
        text->SetScale(scale, height);
    } else {
        text->SetColorPacked(color);
        text->SetScale(scale, scale);
    }
    text->SetText(buf);
    text->Draw();
}

extern "C" DinkyScore* DinkyScore__ctor(DinkyScore* self, int playerIndex, int x, int y, float textScale, U32 textColor, int goalScore)
{
    char buf[0x20];
    self->finished = 0;
    self->modal = 0;
    SetVtable(self, DinkyScore__vtable);
    if ((int)gWorld->setup->numPlayers > 1) sprintf(buf, "Score: %d", (int)gDinkyScores[playerIndex]);
    else sprintf(buf, "Score: %d / %d", (int)gDinkyScores[playerIndex], goalScore);
    self->modal = 0;
    self->text = new TextItem;
    self->text->SetShadow(1, 0xff, 2, 2);
    self->text->SetColorPacked(textColor);
    self->text->SetScale(textScale, textScale);
    self->text->SetPivot(0.0f, 0.5f);
    self->text->SetPos((float)x, (float)y);
    self->text->SetText(buf);
    self->text->Draw();
    DinkyHud__Add(self);
    self->player = playerIndex;
    self->goal = goalScore;
    self->pulseTime = 0.0f;
    self->value = gDinkyScores[playerIndex];
    self->color = textColor;
    self->scale = textScale;
    return self;
}

extern "C" void DinkyScore__dtor(DinkyScore* self, int flags)
{
    SetVtable(self, DinkyScore__vtable);
    delete self->text;
    DestroyElement(self, flags);
}

// As DinkyScoreWithIcon::Update.
void DinkyScore::Update()
{
    char buf[0x20];
    if (value != gDinkyScores[player]) {
        pulseTime = 0.5f;
        value = gDinkyScores[player];
    }
    if ((int)gWorld->setup->numPlayers > 1) sprintf(buf, "Score: %d", (int)gDinkyScores[player]);
    else sprintf(buf, "Score: %d / %d", (int)gDinkyScores[player], goal);
    if (!(pulseTime <= 0.0f)) {
        pulseTime -= gTime.dt;
        float pulse = pulseTime * 2.0f;
        float height = scale + pulse;
        U32 white = (U32)(pulse * 255.0f);
        U32 r = (color >> 24) + white >> 1;
        U32 g = (color >> 16 & 0xff) + white >> 1;
        U32 b = (color >> 8) + white >> 1;
        text->SetColorPacked(r << 24 | g << 16 | b << 8 | (0xff - white));
        text->SetScale(scale, height);
    } else {
        text->SetColorPacked(color);
        text->SetScale(scale, scale);
    }
    text->SetText(buf);
    text->Draw();
}

DinkyLap::DinkyLap(int x, int y, int color, U32 numLaps, float scale)
{
    finished = 0;
    modal = 0;
    text = new TextItem;
    text->SetShadow(1, 0xff, 2, 2);
    text->SetColorPacked(color);
    text->SetScale(scale, scale);
    text->SetPivot(0.0f, 0.5f);
    text->SetPos((float)x, (float)y);
    text->SetText("");
    text->Draw();
    DinkyHud__Add(this);
    this->numLaps = numLaps;
}

extern "C" void DinkyLap__dtor(DinkyLap* self, int flags)
{
    SetVtable(self, DinkyLap__vtable);
    delete self->text;
    DestroyElement(self, flags);
}

// Shows a lap, counted from 0.
extern "C" void DinkyLap__SetLap(DinkyLap* self, int lap)
{
    char buf[0x20];
    lap++;
    if (lap <= 0) lap = 1;
    int numLaps = self->numLaps;
    if (lap > numLaps) lap = numLaps;
    sprintf(buf, "Lap: %d / %d", lap, numLaps);
    self->text->SetText(buf);
    self->Update();
}

void DinkyLap::Update() { text->Draw(); }

DinkyGoingWrongWay::DinkyGoingWrongWay(int x, int y, int color, float scale)
{
    finished = 0;
    modal = 0;
    text = new TextItem;
    text->SetShadow(1, 0xff, 2, 2);
    text->SetColorPacked(color);
    text->SetScale(scale, scale);
    text->SetPivot(0.0f, 0.5f);
    text->SetPos((float)x, (float)y);
    text->SetText("Wrong Way");
    text->Hide();
    text->Draw();
    DinkyHud__Add(this);
    wrongTime = 0.0f;
}

extern "C" void DinkyGoingWrongWay__dtor(DinkyGoingWrongWay* self, int flags)
{
    SetVtable(self, DinkyGoingWrongWay__vtable);
    delete self->text;
    DestroyElement(self, flags);
}

// Shows the message after a second in the wrong direction, and hides it at the first step in the right one.
extern "C" void DinkyGoingWrongWay__SetWrongWay(DinkyGoingWrongWay* self, int wrongWay, float dt)
{
    if (wrongWay) {
        self->wrongTime = self->wrongTime + dt;
        if (!self->text->IsDrawable() && self->wrongTime > 1.0f) {
            self->text->Show();
            self->text->Draw();
        }
    } else {
        self->wrongTime = 0.0f;
        if (self->text->IsDrawable()) {
            self->text->Hide();
            self->text->Draw();
        }
    }
}

void DinkyGoingWrongWay::Update() { text->Draw(); }
