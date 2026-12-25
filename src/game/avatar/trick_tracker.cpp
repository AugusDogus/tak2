// The trick tracker of the snowboard ride: the rotation of the rider in the air, the history of the buttons, the tricks that they start,
// and what happens to the score when the board lands.
#define OWNS_80176290
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/text.h"
#include "math/geom.h"
#include "math/quat.h"

// BoardTrick::kind
enum TrickKind {
    TRICK_GRAB = 0,                     // started by a sequence of buttons in the air, lasts as long as the held ones
    TRICK_ROLL = 1,                     // 1 to 3: turned by a stick axis, about the channel kind - 1
    TRICK_SPIN = 2,
    TRICK_FLIP = 3,
    TRICK_4 = 4,                        // starts like a grab
    TRICK_RAIL = 5                      // slide on a rail
};

// TrickKey::state. A key of a trick can match a button that is held or already released.
enum TrickKeyState {
    KEY_NONE = 0,                       // end of the list
    KEY_DOWN = 1,                       // in the history: held
    KEY_DOWN_OR_RELEASED = 2,
    KEY_HOLD = 3,                       // the trick ends when it is released
    KEY_RELEASED = 4
};
enum {
    NO_BUTTON = 20,                     // rows of AvatarInputMap::handlers are 0 to 18
    HISTORY_SIZE = 32
};

struct TrickKey {
    S32 button;
    S32 state;
};

// A trick, in the tables 0x803A367C and 0x803A369C.
struct BoardTrick {
    char name[20];
    S32 kind;                           // 0x14, TrickKind
    S32 axis;                           // 0x18, 0 stick x, 1 stick y
    TrickKey keys[8];                   // 0x1C
    S32 startAnimation;                 // 0x5C
    S32 unk_60;
    S32 endAnimation;                   // 0x64, -1 for none
    S32 points;                         // 0x68
    F32 unk_6C;
    GP(BoardTrick) next;                // 0x70
};
SIZE_CHECK(BoardTrick, 0x74);

// A part of the time in the air: the trick that was held and how far the rider turned.
struct TrickHold {
    GP(BoardTrick) trick;               // null: only turning
    F32 time;
    Vec3f from;                         // 0x08, degrees
    Vec3f to;                           // 0x14
    S32 feathers;                       // 0x20, AvatarTrickTracker::unk_4C at the start
    GP(TrickHold) next;                 // 0x24
};
SIZE_CHECK(TrickHold, 0x28);

// AvatarTrickTracker with the angles as arrays: 0 roll, 1 spin, 2 flip, in degrees.
struct TrickChannels {
    S32 state;
    GP(void) rail;
    F32 angle[3];                       // 0x08, AvatarTrickTracker::angles
    F32 goal[3];                        // 0x14, unk_14: `angle` follows it
    char unk_20[0x148];
    F32 lastTurn[3];                    // 0x168, angles at which the last half turn was reported
};

// What a step of the tracker reports to the ride.
struct TrickResult {
    U32 flags;
    S32 animation;                      // to start, 0 for none
    S32 score;                          // of the tricks that were landed
    F32 bounce;                         // 0x0C, of a crash: 0 upright, 4 upside down
    S32 feathers;                       // 0x10
};

// AvatarTrickTracker::state
enum RailState {
    RAIL_NONE = 0,
    RAIL_WANTED = 1,                    // the buttons are held, a rail is searched
    RAIL_RIDING = 2,
    RAIL_LEAVING = 3
};

enum { ANIM_CRASH = 0x1006 };

// Which tricks AvatarTrickTracker__UpdateTricks may start.
enum {
    TRICKS_IN_AIR = 6,
    TRICKS_ON_GROUND = 7                // only TRICK_RAIL
};

extern "C" {
extern F32 lbl_80406F8C;                // 180 / pi
extern S32 lbl_803A36BC[];              // buttons of the tricks, ends with NO_BUTTON
// Written at each landing and not read.
extern S32 lbl_80405194;                // the board was upright
extern Vec3f lbl_803C6490;              // direction down the slope
extern Vec3f lbl_803C649C;              // up vector of the board
extern Vec3f lbl_803C64A8;              // right vector of the board
// Bits of TrickResult::flags
extern U32 kTrickRollLeft asm("lbl_8040516C");
extern U32 kTrickSpinLeft asm("lbl_80405170");
extern U32 kTrickFlipLeft asm("lbl_80405174");
extern U32 kTrickRollRight asm("lbl_80405178");
extern U32 kTrickSpinRight asm("lbl_8040517C");
extern U32 kTrickFlipRight asm("lbl_80405180");
extern U32 kTrickAnimation asm("lbl_80405184");
extern U32 kTrickCrash asm("lbl_80405188");
extern U32 kTrickHalfTurn asm("lbl_8040518C");
extern U32 kTrickLanded asm("lbl_80405190");

void AvatarTrickTracker__Clear(AvatarTrickTracker* self);
void AvatarTrickTracker__Reset(AvatarTrickTracker* self, AvatarInput* input);
void AvatarTrickTracker__RecordAngles(AvatarTrickTracker* self);
void AvatarTrickTracker__ClearTricks(AvatarTrickTracker* self);
void AvatarTrickTracker__EndTrick(AvatarTrickTracker* self, float dt, AvatarInput* input, int finish);
void AvatarTrickTracker__DropTrick(AvatarTrickTracker* self, float dt, AvatarInput* input);
void AvatarTrickTracker__AddHoldTime(AvatarTrickTracker* self, float dt);
TrickHold* AvatarTrickTracker__LastHold(AvatarTrickTracker* self);
void AvatarTrickTracker__ResetHistory(AvatarTrickTracker* self, AvatarInput* input);
int AvatarTrickTracker__UpdateTricks(AvatarTrickTracker* self, TrickResult* out, float dt, AvatarInput* input, BoardTrick* tricks, int which);

int IsHeld(AvatarInput* input, int button) asm("AvatarInput__IsHeld");
int IsPressed(AvatarInput* input, int button) asm("AvatarInput__IsPressed");
int IsReleased(AvatarInput* input, int button) asm("AvatarInput__IsReleased");
void GetStick(AvatarInput* input, F32* x, F32* y) asm("AvatarInput__GetStick");
int CountScore(AvatarTrickTracker* self, int landed, int final, TrickResult* out) asm("AvatarTrickTracker__ScoreCombo");
// The compiler would expand memset.
void* ClearMemory(void* p, int value, U32 size) asm("memset");
}

// The typed parts of the tracker.
static inline BoardTrick* Current(AvatarTrickTracker* self) { return (BoardTrick*)self->combo; }
static inline BoardTrick* Tricks(AvatarTrickTracker* self) { return (BoardTrick*)self->combos; }
static inline TrickHold* Holds(AvatarTrickTracker* self) { return (TrickHold*)self->holds; }
static inline TrickChannels* Channels(AvatarTrickTracker* self) { return (TrickChannels*)self; }

static inline void SetFrom(TrickHold* hold, AvatarTrickTracker* self)
{
    hold->from.x = self->unk_14.x;
    hold->from.y = self->unk_14.y;
    hold->from.z = self->unk_14.z;
}
static inline void SetTo(TrickHold* hold, AvatarTrickTracker* self)
{
    hold->to.x = self->unk_14.x;
    hold->to.y = self->unk_14.y;
    hold->to.z = self->unk_14.z;
}

static inline float WrapDegrees(float a) { return WrapPi(a * lbl_80406F88) * lbl_80406F8C; }

// Adds a pressed button to the history.
static inline void AddPress(AvatarTrickTracker* self, int button)
{
    self->keys[self->nextKey][0] = button;
    self->keys[self->nextKey][1] = KEY_DOWN;
    if (++self->nextKey > HISTORY_SIZE - 1) self->nextKey = 0;
}
// Marks the last press of a button as released.
static inline void AddRelease(AvatarTrickTracker* self, int button)
{
    for (int i = self->nextKey - 1; i >= self->nextKey - HISTORY_SIZE; i--) {
        int k = i;
        if (k < 0) k += HISTORY_SIZE;
        if (self->keys[k][0] == button && self->keys[k][1] == KEY_DOWN) {
            self->keys[k][1] = KEY_RELEASED;
            break;
        }
        if (self->keys[k][0] == NO_BUTTON) break;
    }
}

static inline void SetRailState(AvatarTrickTracker* self, int state)
{
    self->rail = 0;
    self->state = state;
}

AvatarTrickTracker::AvatarTrickTracker(AvatarBoardState* o)
{
    owner = o;
    state = RAIL_NONE;
    rail = 0;
    combos = 0;
    text = 0;
    label = 0;
    combo = 0;
    holds = 0;
    speed = 1.0f;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    AvatarTrickTracker__Reset(this, 0);
}

extern "C" {
void AvatarTrickTracker__dtor(AvatarTrickTracker* self, int flags)
{
    AvatarTrickTracker__Clear(self);
    if (flags & 1) Heap_Delete(self);
}

// Clears the score.
void AvatarTrickTracker__ClearScore(AvatarTrickTracker* self)
{
    self->total = 0;
    self->record = 0;
    self->feathers = 0;
}

// Forgets the tricks and deletes the texts.
void AvatarTrickTracker__Clear(AvatarTrickTracker* self)
{
    AvatarTrickTracker__Reset(self, 0);
    AvatarTrickTracker__ClearTricks(self);
    if (self->text) {
        delete self->text;
        self->text = 0;
    }
    if (self->label) {
        delete self->label;
        self->label = 0;
    }
}

// Starts over: no rotation, no running trick, and a history with only the buttons that are held now.
void AvatarTrickTracker__Reset(AvatarTrickTracker* self, AvatarInput* input)
{
    if (Holds(self)) {
        TrickHold* hold = Holds(self);
        while (hold) {
            TrickHold* next = hold->next;
            delete hold;
            hold = next;
        }
        self->holds = 0;
    }
    AvatarTrickTracker__ResetHistory(self, input);
    self->unk_14.x = 0.0f;
    self->unk_14.y = 0.0f;
    self->unk_14.z = 0.0f;
    self->speed = 1.0f;
    self->state = RAIL_NONE;
    self->rail = 0;
    if (self->combo) AvatarTrickTracker__DropTrick(self, 0.0f, input);
    Quat__SetIdentity((Quat*)self->unk_38);
    self->unk_168 = 0.0f;
    self->unk_16C = 0.0f;
    self->unk_170 = 0.0f;
}

// Records the rotation in the last hold. While no trick is held, the start of the hold moves along.
void AvatarTrickTracker__RecordAngles(AvatarTrickTracker* self)
{
    TrickHold* hold = AvatarTrickTracker__LastHold(self);
    if (!hold) {
        hold = (TrickHold*)operator new(sizeof(TrickHold));
        ClearMemory(hold, 0, sizeof(TrickHold));
        self->holds = hold;
        hold->feathers = self->unk_4C;
        SetFrom(hold, self);
        SetTo(hold, self);
    }
    if (hold->trick) {
        SetTo(hold, self);
    } else {
        SetFrom(hold, self);
        SetTo(hold, self);
    }
}

// Turns the goal of a channel (0 roll, 1 spin, 2 flip) by an amount in degrees.
void AvatarTrickTracker__Turn(AvatarTrickTracker* self, float amount, int channel)
{
    Channels(self)->goal[channel] = amount * self->speed + Channels(self)->goal[channel];
    AvatarTrickTracker__RecordAngles(self);
}

// Sets the goal of a channel.
void AvatarTrickTracker__SetGoalAngle(AvatarTrickTracker* self, int channel, float angle)
{
    Channels(self)->goal[channel] = angle;
    AvatarTrickTracker__RecordAngles(self);
}

// Turns the goal of a channel to an angle the short way, so that whole turns are kept.
void AvatarTrickTracker__TurnTo(AvatarTrickTracker* self, int channel, float angle)
{
    Channels(self)->goal[channel] += WrapPi((angle - Channels(self)->goal[channel]) * lbl_80406F88) * lbl_80406F8C;
    AvatarTrickTracker__RecordAngles(self);
}

// Sets the angle of a channel at once.
void AvatarTrickTracker__SetAngle(AvatarTrickTracker* self, float angle, int channel) { Channels(self)->angle[channel] = angle; }

// Hides or shows the texts.
void AvatarTrickTracker__HideTexts(AvatarTrickTracker* self, int hide)
{
    TextItem* item = self->text;
    if (item) {
        if (hide) item->HideSelf();
        else item->ShowSelf();
        self->text->Draw();
    }
    item = self->label;
    if (item) {
        if (hide) item->HideSelf();
        else item->ShowSelf();
        self->label->Draw();
    }
}

// Moves the angles towards their goals, at most 300 degrees per second. wrap: the short way round.
void AvatarTrickTracker__UpdateAngles(AvatarTrickTracker* self, int wrap, float dt)
{
    float step = dt * 300.0f;
    float d = 0.0f;
    for (int i = 0; i <= 2; i++) {
        if (wrap) {
            float from = WrapDegrees(Channels(self)->angle[i]);
            d = WrapDegrees(WrapDegrees(Channels(self)->goal[i]) - from);
        } else {
            d = Channels(self)->goal[i] - Channels(self)->angle[i];
        }
        if (d >= -step && d <= step) Channels(self)->angle[i] = Channels(self)->goal[i];
        else if (d < 0.0f) Channels(self)->angle[i] -= step;
        else if (d > 0.0f) Channels(self)->angle[i] += step;
    }
}

// Adds a trick in front of the list. The search for its first button has no effect.
void AvatarTrickTracker__AddTrick(AvatarTrickTracker* self, BoardTrick* trick)
{
    trick->unk_6C = 1.0f;
    if (trick->kind == TRICK_GRAB) {
        int first = -1;
        int i;
        for (i = 0; i <= 7; i++) {
            TrickKey* key = &trick->keys[i];
            if (key->state == KEY_DOWN || key->state == KEY_HOLD || (key->state == KEY_NONE && key->button != NO_BUTTON)) {
                first = i;
                break;
            }
        }
        if (first != -1)
            for (i = first; i <= 7; i++) {
            }
    }
    trick->next = Tricks(self);
    self->combos = trick;
}

void AvatarTrickTracker__ClearTricks(AvatarTrickTracker* self) { self->combos = 0; }

// Adds the tricks of a table that ends with a null.
void AvatarTrickTracker__AddTricks(AvatarTrickTracker* self, BoardTrick** tricks)
{
    while (*tricks) {
        AvatarTrickTracker__AddTrick(self, *tricks);
        tricks++;
    }
}

// Starts a trick, in a new hold if the last one already has a trick.
void AvatarTrickTracker__StartTrick(AvatarTrickTracker* self, BoardTrick* trick)
{
    self->combo = trick;
    TrickHold* hold = AvatarTrickTracker__LastHold(self);
    if (!hold || hold->trick) {
        hold = (TrickHold*)operator new(sizeof(TrickHold));
        ClearMemory(hold, 0, sizeof(TrickHold));
        if (!self->holds) self->holds = hold;
        AvatarTrickTracker__LastHold(self)->next = hold;
        hold->feathers = self->unk_4C;
        SetFrom(hold, self);
        SetTo(hold, self);
    }
    hold->trick = trick;
    hold->time = 0.0f;
    hold->next = 0;
}

// Ends the running trick. finish: it counts, with the last step of time; otherwise its hold is deleted.
void AvatarTrickTracker__EndTrick(AvatarTrickTracker* self, float dt, AvatarInput* input, int finish)
{
    if (finish) {
        AvatarTrickTracker__AddHoldTime(self, dt);
    } else if (Holds(self)) {
        TrickHold* last = Holds(self);
        while (last->next) last = last->next;
        TrickHold* before = Holds(self);
        if (before)
            while (before->next && before->next != last) before = before->next;
        if (before == last) before = 0;
        if (Holds(self) == last) self->holds = 0;
        else before->next = 0;
        delete last;
    }
    self->combo = 0;
    self->state = RAIL_NONE;
    self->rail = 0;
    AvatarTrickTracker__ResetHistory(self, input);
}

// Crash: starts over, and the text turns red.
void AvatarTrickTracker__Fail(AvatarTrickTracker* self)
{
    AvatarTrickTracker__Reset(self, 0);
    self->enabled = 0;
    TextItem* item = self->text;
    if (item) {
        item->SetColorRGBA8(0xff, 0x20, 0x20, 0xff);
        self->text->Draw();
    }
}

// Drops the running trick.
void AvatarTrickTracker__DropTrick(AvatarTrickTracker* self, float dt, AvatarInput* input) { AvatarTrickTracker__EndTrick(self, dt, input, 0); }

// Adds time to the last hold.
void AvatarTrickTracker__AddHoldTime(AvatarTrickTracker* self, float dt)
{
    TrickHold* hold = AvatarTrickTracker__LastHold(self);
    if (hold) {
        hold->time = hold->time + dt;
        SetTo(hold, self);
    }
}

// The last hold, null if there is none.
TrickHold* AvatarTrickTracker__LastHold(AvatarTrickTracker* self)
{
    TrickHold* hold = Holds(self);
    if (hold)
        while (hold->next) hold = hold->next;
    return hold;
}

// Do the last buttons fit a trick? The keys of the trick are searched in the newest part of the history: first in the presses that
// are still held, then in the released ones before them. A button that is not part of the trick ends the search. Every key up to
// NO_BUTTON or up to the first one with KEY_NONE is needed. The third loop has no effect.
int AvatarTrickTracker__MatchesHistory(AvatarTrickTracker* self, BoardTrick* trick, AvatarInput* input)
{
    S32 found[8];
    int i;
    for (i = 0; i <= 7; i++) {
        if (trick->keys[i].button == NO_BUTTON) break;
        found[i] = 0;
        if (trick->keys[i].state == KEY_NONE) {
            i++;
            break;
        }
    }
    for (; i <= 7; i++) found[i] = 1;
    for (i = 0; i <= 7; i++) {
        if (trick->keys[i].state == KEY_DOWN || trick->keys[i].state == KEY_DOWN_OR_RELEASED || trick->keys[i].state == KEY_HOLD ||
            (trick->keys[i].state == KEY_NONE && trick->keys[i].button != NO_BUTTON)) break;
    }
    int released = 0;
    int k;
    for (i = self->nextKey - 1; i >= self->nextKey - HISTORY_SIZE; i--) {
        k = i;
        if (k < 0) k += HISTORY_SIZE;
        int state = self->keys[k][1];
        if (state == KEY_NONE) break;
        if (state == KEY_DOWN || state == KEY_HOLD) {
            int any = 0;
            for (int m = 0; m < 8; m++) {
                if (trick->keys[m].button == self->keys[k][0] && (U32)trick->keys[m].state <= KEY_HOLD) {
                    found[m] = 1;
                    any = 1;
                }
            }
            if (!any) break;
        } else if (state == KEY_RELEASED) {
            released = 1;
            break;
        }
    }
    if (released) {
        for (; i >= self->nextKey - HISTORY_SIZE; i--) {
            k = i;
            if (k < 0) k += HISTORY_SIZE;
            if (self->keys[k][1] == KEY_RELEASED) {
                int any = 0;
                for (int m = 0; m < 8; m++) {
                    if (trick->keys[m].button == self->keys[k][0] &&
                        (trick->keys[m].state == KEY_RELEASED || trick->keys[m].state == KEY_DOWN_OR_RELEASED)) {
                        found[m] = 1;
                        any = 1;
                    }
                }
                if (!any) break;
            } else break;
        }
    }
    for (int m = 0; m < 8; m++)
        if (!found[m]) return 0;
    return 1;
}

// Empties the history, then adds the buttons that are held.
void AvatarTrickTracker__ResetHistory(AvatarTrickTracker* self, AvatarInput* input)
{
    for (int i = 0; i < HISTORY_SIZE; i++) {
        self->keys[i][0] = NO_BUTTON;
        self->keys[i][1] = KEY_NONE;
    }
    self->nextKey = 0;
    if (!input) return;
    for (int i = 0; lbl_803A36BC[i] != NO_BUTTON; i++) {
        int button = lbl_803A36BC[i];
        if (IsHeld(input, button)) AddPress(self, button);
    }
}

// Adds what the buttons did in this frame to the history.
void AvatarTrickTracker__UpdateHistory(AvatarTrickTracker* self, AvatarInput* input)
{
    for (int i = 0; lbl_803A36BC[i] != NO_BUTTON; i++) {
        int button = lbl_803A36BC[i];
        if (IsPressed(input, button)) AddPress(self, button);
        if (IsReleased(input, button)) AddRelease(self, button);
    }
}

// Are the KEY_HOLD buttons of the running trick held? The last parameter is not used.
int AvatarTrickTracker__IsTrickHeld(AvatarTrickTracker* self, AvatarInput* input, BoardTrick* trick)
{
    int held = 1;
    for (int i = 0; i <= 7; i++) {
        int state = Current(self)->keys[i].state;
        if (state == KEY_NONE) break;
        if (state == KEY_HOLD && !IsHeld(input, Current(self)->keys[i].button)) {
            held = 0;
            break;
        }
    }
    return held;
}

// Position of the main stick on an axis: 0 x, 1 y, others 0.
float AvatarInput__GetStickAxis(AvatarInput* input, int axis)
{
    float value = 0.0f;
    F32 x, y;
    GetStick(input, &x, &y);
    switch (axis) {
    case 0: value = x; break;
    case 1: value = y; break;
    case 2:
    default: break;
    }
    return value;
}

// Goes on with the running trick or ends it, then searches the list for tricks that start. In the air grabs are started and the
// stick turns the rider, beyond a dead zone of 0.3. A rail trick starts whenever no trick runs. Declared int, but returns nothing.
int AvatarTrickTracker__UpdateTricks(AvatarTrickTracker* self, TrickResult* out, float dt, AvatarInput* input, BoardTrick* trick, int which)
{
    out->flags = 0;
    int canStart = 1;
    int canTurn = 1;
    if (Current(self) && Current(self)->kind == TRICK_GRAB) {
        if (AvatarTrickTracker__IsTrickHeld(self, input, Current(self))) {
            AvatarTrickTracker__AddHoldTime(self, dt);
        } else {
            if (Current(self)->endAnimation != -1) {
                canStart = 0;
                out->flags |= kTrickAnimation;
                out->animation = Current(self)->endAnimation;
            }
            AvatarTrickTracker__EndTrick(self, dt, input, 1);
        }
    } else {
        AvatarTrickTracker__UpdateHistory(self, input);
    }
    if (Current(self) && Current(self)->kind == TRICK_RAIL) {
        if (self->state == RAIL_NONE) {
            AvatarTrickTracker__DropTrick(self, dt, input);
        } else {
            if (self->state == RAIL_RIDING) {
                canTurn = 0;
                AvatarTrickTracker__AddHoldTime(self, dt);
            }
            if (self->state == RAIL_WANTED) {
                if (!AvatarTrickTracker__IsTrickHeld(self, input, Current(self)) && !self->rail) AvatarTrickTracker__DropTrick(self, dt, input);
            }
        }
    }
    if (self->state == RAIL_LEAVING) AvatarTrickTracker__EndTrick(self, dt, input, 1);
    for (; trick; trick = trick->next) {
        if (which == TRICKS_IN_AIR) {
            if ((trick->kind == TRICK_GRAB || trick->kind == TRICK_4) && !Current(self) && canStart) {
                if (AvatarTrickTracker__MatchesHistory(self, trick, input)) {
                    AvatarTrickTracker__StartTrick(self, trick);
                    out->flags |= kTrickAnimation;
                    out->animation = trick->startAnimation;
                }
            } else if (trick->kind == TRICK_ROLL && canTurn) {
                float stick = AvatarInput__GetStickAxis(input, trick->axis);
                if (stick < -0.3f) out->flags |= kTrickRollLeft;
                else if (stick > 0.3f) out->flags |= kTrickRollRight;
            } else if (trick->kind == TRICK_SPIN && canTurn) {
                float stick = AvatarInput__GetStickAxis(input, trick->axis);
                if (stick < -0.3f) out->flags |= kTrickSpinLeft;
                else if (stick > 0.3f) out->flags |= kTrickSpinRight;
            } else if (trick->kind == TRICK_FLIP && canTurn) {
                float stick = AvatarInput__GetStickAxis(input, trick->axis);
                if (stick < -0.3f) out->flags |= kTrickFlipLeft;
                else if (stick > 0.3f) out->flags |= kTrickFlipRight;
            }
        }
        if (trick->kind == TRICK_RAIL && !Current(self)) {
            if (AvatarTrickTracker__MatchesHistory(self, trick, input)) {
                AvatarTrickTracker__StartTrick(self, trick);
                SetRailState(self, RAIL_WANTED);
            }
        }
    }
}

// Step in the air: shows the score so far, handles the tricks and reports every 170 degrees of rotation.
void AvatarTrickTracker__UpdateInAir(AvatarTrickTracker* self, float dt, TrickResult* out, AvatarInput* input)
{
    memset(out, 0, sizeof(TrickResult));
    if (self->enabled) {
        if (self->state == RAIL_RIDING || (Current(self) && Current(self)->kind != TRICK_RAIL) || self->holds)
            CountScore(self, 1, 0, out);
        AvatarTrickTracker__UpdateTricks(self, out, dt, input, Tricks(self), TRICKS_IN_AIR);
    }
    for (int i = 0; i < 3; i++) {
        if (!(Abs(Channels(self)->angle[i] - Channels(self)->lastTurn[i]) < 170.0f)) {
            Channels(self)->lastTurn[i] = Channels(self)->angle[i];
            out->flags |= kTrickHalfTurn;
        }
    }
}

// Step on the ground: only a rail trick can start, and only if the rider is turned by no more than 90 degrees. The texts are deleted
// after 5 seconds. The vectors are not used.
void AvatarTrickTracker__UpdateOnGround(AvatarTrickTracker* self, float dt, TrickResult* out, AvatarInput* input, Vec3f* pos, Vec3f* boardUp,
    Vec3f* boardRight, Vec3f* normal)
{
    int onRail = 0;
    memset(out, 0, sizeof(TrickResult));
    if (self->enabled) {
        if (Current(self)) {
            if (self->state == RAIL_RIDING || Current(self)->kind != TRICK_RAIL) CountScore(self, 1, 0, out);
            if (Current(self) && Current(self)->kind == TRICK_RAIL) onRail = 1;
        }
        if ((!self->holds && Abs(self->unk_14.x) <= 90.0f && Abs(self->unk_14.y) <= 90.0f && Abs(self->unk_14.z) <= 90.0f) || onRail)
            AvatarTrickTracker__UpdateTricks(self, out, dt, input, Tricks(self), TRICKS_ON_GROUND);
    }
    self->labelTime += dt;
    if (self->labelTime > 5.0f) {
        delete self->text;
        delete self->label;
        self->labelTime = 0.0f;
        self->text = 0;
        self->label = 0;
    }
}

// The board lands: ends the running trick and counts the score if the board is upright, less than 90 degrees from the normal of
// the ground, and `crash` is not set. Otherwise the result is a crash. Nothing happens if a rail was found.
void AvatarTrickTracker__Land(AvatarTrickTracker* self, float dt, TrickResult* out, AvatarInput* input, Vec3f* pos, Vec3f* boardUp,
    Vec3f* boardRight, Vec3f* normal, int crash)
{
    memset(out, 0, sizeof(TrickResult));
    if (Current(self)) {
        if (Current(self)->kind == TRICK_RAIL && self->rail) return;
        int dropped = 0;
        if (Current(self)->kind == TRICK_RAIL) {
            TrickHold* hold = AvatarTrickTracker__LastHold(self);
            if (!hold || hold->time == 0.0f) {
                AvatarTrickTracker__DropTrick(self, dt, input);
                dropped = 1;
            }
        }
        if (!dropped) AvatarTrickTracker__EndTrick(self, dt, input, 1);
    }
    Vec3f downhill;
    Vec3f up(0.0f, 1.0f, 0.0f);
    downhill = Cross(*normal, Cross(*normal, up));
    NormFast(downhill);
    lbl_803C6490 = downhill;
    lbl_803C649C = *boardUp;
    lbl_803C64A8 = *boardRight;
    int landed = Dot(*boardUp, *normal) >= cosf(lbl_80406F88 * 90.0f);
    if (crash) landed = 0;
    lbl_80405194 = landed;
    if (self->holds) out->score = CountScore(self, landed, 1, out);
    if (landed) {
        if (out->score > 0) out->flags |= kTrickLanded;
    } else {
        out->score = 0;
        out->flags |= kTrickAnimation;
        out->flags |= kTrickCrash;
        float d = Dot(*boardUp, *normal);
        out->animation = ANIM_CRASH;
        out->bounce = (d - 1.0f) * -2.0f;
    }
    AvatarTrickTracker__SetGoalAngle(self, 2, 0.0f);
    AvatarTrickTracker__SetAngle(self, 0.0f, 2);
    AvatarTrickTracker__Reset(self, input);
}
}
