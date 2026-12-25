#ifndef GAME_DINKY_HUD_H
#define GAME_DINKY_HUD_H
// The display of the Dinky games: meters, scores, times and the menu before a game.
#include "game/menu.h"
#ifndef TAK2_HOST

// Meter of one side in the fights of the Dinky games.
struct DinkMeter {
    F32 x, y;                               // 0x00, on a screen of 512 x 448
    F32 width, height;                      // 0x08
    F32 u0, u1;                             // 0x10
    S32 flip;                               // 0x18
    F32 shown;                              // 0x1C, moves towards value
    F32 value;                              // 0x20, 0 to 1
    EffectHandle* fill;                     // 0x24
    EffectHandle* frame;                    // 0x28
    EffectHandle* icon;                     // 0x2C
    TextItem label;                         // 0x30
};
SIZE_CHECK(DinkMeter, 0x21C);

// The meters behind the script functions DinkMeters__*.
struct DinkMeters {
    void* textures;                         // 0x000, texture database
    DinkMeter meters[3];                    // 0x004
    EffectHandle* cells[2][4];              // 0x658, cells below the meters of the players
    TextItem title;                         // 0x678
    TextItem subtitle;                      // 0x864
    S32 cellCounts[2];                      // 0xA50
    S32 cellKinds[2];                       // 0xA58, image of the cells

    DinkMeters();                                       // 0x800F04F4
    ~DinkMeters();                                      // 0x800F09C4
};
SIZE_CHECK(DinkMeters, 0xA60);
OFFSET_CHECK(DinkMeters, title, 0x678);

// Element of the display of the Dinky games, in the list gDinkyHudElements (descriptive name).
struct DinkyHudElement {
    S32 modal;                              // 0x0, stops the game
    S32 slot;                               // 0x4, index in the list
    S32 finished;                           // 0x8, the list deletes the element
    // vtable pointer at 0xC, vtable 0x8036A328

    DinkyHudElement() { finished = 0; modal = 0; }
    virtual ~DinkyHudElement() {}                       // slot 0, 0x80183224
    virtual void Update() = 0;                          // slot 1
};
SIZE_CHECK(DinkyHudElement, 0x10);

// Base of the elements with a running time (descriptive name).
struct DinkyTimer : DinkyHudElement {
    S32 running;                            // 0x10

    DinkyTimer() { running = 1; }
    virtual void Start() { running = 1; }               // slot 2, 0x80183258
    virtual void Stop() { running = 0; }                // slot 3, 0x80183264
    virtual float GetTime() = 0;                        // slot 4
};
SIZE_CHECK(DinkyTimer, 0x14);

// 3, 2, 1, go.
struct DinkyCountDown : DinkyTimer {        // vtable 0x8036A2F0
    F32 time;                               // 0x14, seconds left
    MenuItem* digit;                        // 0x18

    DinkyCountDown(int seconds, int modal);             // 0x800EE08C
    virtual ~DinkyCountDown();                          // slot 0, 0x800EE22C
    virtual void Update();                              // slot 1, 0x800EE2E8
    virtual float GetTime();                            // slot 4, 0x80183270
};
SIZE_CHECK(DinkyCountDown, 0x1C);
#ifdef UNIT_COPIES       // see game/unit.h
inline float DinkyCountDown::GetTime() { return time; }
#endif

// Menu before a Dinky game; its items are in the DinkyMenu.
struct DinkyStartUpMenu : DinkyHudElement {     // vtable 0x8036A2D0
    S32 menu;                               // 0x10, which one

    DinkyStartUpMenu(int menu, int modal);              // 0x800EE504
    virtual ~DinkyStartUpMenu();                        // slot 0, 0x800EE568
    virtual void Update();                              // slot 1, 0x800EE5C8
};
SIZE_CHECK(DinkyStartUpMenu, 0x14);

// Time limit, ticks in the last five seconds and sends message 0x800CE at the end.
struct DinkyTimeLimit : DinkyTimer {        // vtable 0x8036A298
    F32 time;                               // 0x14, seconds left
    F32 nextTick;                           // 0x18
    TextItem* text;                         // 0x1C
    S32 bellPlayed;                         // 0x20
    F32 pulseTime;                          // 0x24
    F32 scale;                              // 0x28

    DinkyTimeLimit(int seconds, int centered);          // 0x800EE720
    virtual ~DinkyTimeLimit();                          // slot 0, 0x800EE90C
    virtual void Update();                              // slot 1, 0x800EE9E8
    virtual float GetTime();                            // slot 4, 0x80183278
};
SIZE_CHECK(DinkyTimeLimit, 0x2C);
#ifdef UNIT_COPIES       // see game/unit.h
inline float DinkyTimeLimit::GetTime() { return time; }
#endif

// Time since the start.
struct DinkyTime : DinkyTimer {             // vtable 0x8036A260
    F32 time;                               // 0x14
    TextItem* text;                         // 0x18

    DinkyTime(int centered);                            // 0x800EEC68
    virtual ~DinkyTime();                               // slot 0, 0x800EEE08
    virtual void Update();                              // slot 1, 0x800EEEE4
    virtual float GetTime();                            // slot 4, 0x80183280
};
SIZE_CHECK(DinkyTime, 0x1C);
#ifdef UNIT_COPIES       // see game/unit.h
inline float DinkyTime::GetTime() { return time; }
#endif

// Text that is hidden after some time.
struct DinkyMessage : DinkyHudElement {     // vtable 0x8036A240
    TextItem* text;                         // 0x10
    F32 time;                               // 0x14, seconds left

    DinkyMessage(const char* text, int x, int y, int color, float scale, float time);   // 0x800EF000
    virtual ~DinkyMessage();                            // slot 0, 0x800EF1A8
    virtual void Update();                              // slot 1, 0x800EF224
};
SIZE_CHECK(DinkyMessage, 0x18);

// "Score: 3 / 10"
struct DinkyScore : DinkyHudElement {       // vtable 0x8036A220
    TextItem* text;                         // 0x10
    S32 player;                             // 0x14
    S32 goal;                               // 0x18, not shown with two players
    F32 pulseTime;                          // 0x1C, after the score changed
    F32 value;                              // 0x20
    F32 scale;                              // 0x24
    U32 color;                              // 0x28

    DinkyScore(int player, int x, int y, float scale, U32 color, int goal);     // 0x800EF94C
    virtual ~DinkyScore();                              // slot 0, 0x800EFBA0
    virtual void Update();                              // slot 1, 0x800EFC1C
};
SIZE_CHECK(DinkyScore, 0x2C);

// Score with the picture of the player.
struct DinkyScoreWithIcon : DinkyHudElement {   // vtable 0x8036A1F8
    void* textures;                         // 0x10, texture database
    S32 x, y;                               // 0x14
    MenuItem* icon;                         // 0x1C
    TextItem* text;                         // 0x20
    S32 player;                             // 0x24
    F32 pulseTime;                          // 0x28, after the score changed
    F32 value;                              // 0x2C
    F32 scale;                              // 0x30
    U32 color;                              // 0x34

    DinkyScoreWithIcon(int player, int x, int y, float scale, U32 color);       // 0x800EF2BC
    virtual ~DinkyScoreWithIcon();                      // slot 0, 0x800EF4DC
    virtual void Update();                              // slot 1, 0x800EF74C
    virtual void MakeIcon(int player);                  // slot 2, 0x800EF590
};
SIZE_CHECK(DinkyScoreWithIcon, 0x38);

// Lap counter, the script sets the text.
struct DinkyLap : DinkyHudElement {         // vtable 0x8036A1D8
    TextItem* text;                         // 0x10
    S32 numLaps;                            // 0x14

    DinkyLap(int x, int y, int color, U32 numLaps, float scale);     // 0x800EFE64
    virtual ~DinkyLap();                                // slot 0, 0x800F0014
    virtual void Update();                              // slot 1, 0x800F0120
};
SIZE_CHECK(DinkyLap, 0x18);

// "Wrong Way"
struct DinkyGoingWrongWay : DinkyHudElement {   // vtable 0x8036A1B8
    TextItem* text;                         // 0x10
    F32 wrongTime;                          // 0x14, the text is shown after a second

    DinkyGoingWrongWay(int x, int y, int color, float scale);   // 0x800F0158
    virtual ~DinkyGoingWrongWay();                      // slot 0, 0x800F0324
    virtual void Update();                              // slot 1, 0x800F04BC
};
SIZE_CHECK(DinkyGoingWrongWay, 0x18);

// Screen quad with its place, in units of the screen.
struct DinkyQuad {
    F32 x, y, width, height;
    EffectHandle* quad;                     // 0x10
};
SIZE_CHECK(DinkyQuad, 0x14);

// Bar across the screen that shows how far the players are.
struct DinkyProgressMeters {
    DinkyQuad markers[2];                   // 0x00, one per player
    DinkyQuad bar;                          // 0x28
    DinkyQuad caps[2];                      // 0x3C
    F32 progress[2];                        // 0x64
    // vtable pointer at 0x6C, vtable 0x8036A198

    DinkyProgressMeters();                              // 0x800F1964
    virtual ~DinkyProgressMeters();                     // slot 0, 0x800F1D3C
    virtual void Update();                              // slot 1, 0x800F1DCC
};
SIZE_CHECK(DinkyProgressMeters, 0x70);

// Bar between the two halves of a split screen.
struct DinkySplitScreenBorder {
    DinkyQuad bar;                          // 0x00
    // vtable pointer at 0x14, vtable 0x8036A170

    DinkySplitScreenBorder();                           // 0x800F3078
    virtual ~DinkySplitScreenBorder();                  // slot 0, 0x800F326C
    virtual void Update();                              // slot 1, 0x800F32C4, hidden while a modal element is up
    virtual void Hide();                                // slot 2, 0x800F3308
};
SIZE_CHECK(DinkySplitScreenBorder, 0x18);

// Label of a button on the picture of the controller in a DinkyMenu.
struct DinkyMenuEntry {
    S32 used;
    const char* text;
    TextItem* item;
};

// Texts and sprites of the menu before a Dinky game, one per menu number (descriptive name).
struct DinkyMenu {
    DinkyMenuEntry entries[13];             // 0x00
    const char* hint;                       // 0x9C, the goal with one player
    const char* hint2;                      // 0xA0, the goal against an opponent
    const char* line1;                      // 0xA4, what the good and the bad power up do
    const char* line2;                      // 0xA8
    MenuItem* icon1;                        // 0xAC
    MenuItem* icon2;                        // 0xB0
    TextItem* hintText;                     // 0xB4
    MenuItem* controller;                   // 0xB8, picture of the controller
    MenuItem* back;                         // 0xBC
    TextItem* text1;                        // 0xC0
    TextItem* text2;                        // 0xC4
};
SIZE_CHECK(DinkyMenu, 0xC8);

extern "C" {
extern DinkyHudElement* gDinkyHudElements[10];
extern S32 gDinkyStartUpMenuShown;                    // a DinkyStartUpMenu is up
extern S32 gDinkyModalShown;                    // a modal element is up
extern F32 gDinkyScores[2];                 // scores by player
}

#endif
#endif
