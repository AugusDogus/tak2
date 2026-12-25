#ifndef GAME_MENU_H
#define GAME_MENU_H
// The menus of a level and the on-screen display.
#include "game/menu_panels.h"
#include "game/menu_screens.h"
#ifndef TAK2_HOST

struct TitleScreen;

// ---- Screens of a level ----

// Display with a two-part bar, hints, a window, sprites and texts; nothing creates it (descriptive name).
struct UnusedStatusScreen : MenuItem {
    ButtonHintBar hints;                    // 0x019C
    WindowFrame frame;                      // 0x423C
    MenuItem barLeft, barRight;             // 0x6FAC
    // Single members: the destructor has no loop for them
    MenuItem sprite2, sprite3, sprite4, sprite5, sprite6, sprite7, sprite8, sprite9, sprite10, sprite11, sprite12, sprite13;
    MenuItem sprite14, sprite15;
    TextItem text0, text1, text2, text3, text4, text5, text6, text7, text8, text9, text10;     // 0x896C
    // vtable 0x803703F8

    virtual void Reset();                               // slot 5, 0x8017D588
    virtual void DrawSelf();                            // slot 7, 0x8017D638
    virtual void OnInit();                        // slot 94, 0x8017D840
};
SIZE_CHECK(UnusedStatusScreen, 0x9E90);
OFFSET_CHECK(UnusedStatusScreen, barLeft, 0x6FAC);
OFFSET_CHECK(UnusedStatusScreen, text0, 0x896C);

// MenuList with a vtable of its own but no new functions (descriptive name).
struct PauseMenuList : MenuList {           // vtable 0x8036FEC8
};
SIZE_CHECK(PauseMenuList, 0xAB0C);

// Alchemy screen: mixes potions from recipe cards or by hand (descriptive name).
struct AlchemyCardMenu : MenuItem {
    S32 isOpen;                             // 0x019C
    S32 levelId;                            // 0x01A0, -1: not a story level
    S32 selection;                          // 0x01A4, 0 is the universal card
    S32 card;                               // 0x01A8, index in the card table, -1: none
    S32 cardCount;                          // 0x01AC
    S32 shownCount;                         // 0x01B0
    S32 mixing;                             // 0x01B4, amounts are being chosen for the universal card
    S32 amounts[3];                         // 0x01B8
    S32 ingredient;                         // 0x01C4, the one whose amount changes
    MenuItem ownedIcon0;                    // 0x01C8, what the player has
    TextItem ownedCount0;                   // 0x0364
    MenuItem ownedIcon1;                    // 0x0550
    TextItem ownedCount1;                   // 0x06EC
    MenuItem ownedIcon2;                    // 0x08D8
    TextItem ownedCount2;                   // 0x0A74
    MenuItem neededIcon0;                   // 0x0C60, what the card needs, mixing: amounts[2]
    TextItem neededCount0;                  // 0x0DFC
    MenuItem neededIcon1;                   // 0x0FE8, mixing: amounts[1]
    TextItem neededCount1;                  // 0x1184
    MenuItem neededIcon2;                   // 0x1370, mixing: amounts[0]
    TextItem neededCount2;                  // 0x150C
    TextItem cardName;                      // 0x16F8
    TextItem cardDescription;               // 0x18E4
    TextItem prevLabel;                     // 0x1AD0
    TextItem nextLabel;                     // 0x1CBC
    MenuItem selectIcon;                    // 0x1EA8
    TextItem selectLabel;                   // 0x2044, "Use" or "Mix"
    MenuItem backIcon;                      // 0x2230
    TextItem backLabel;                     // 0x23CC, "Back" or "Exit Card"
    MenuItem helpIcon;                      // 0x25B8
    TextItem helpLabel;                     // 0x2754
    MenuItem background[4];                 // 0x2940
    MenuItem cardPicture;                   // 0x2FB0, behind the name, needed ingredients and description
    MenuItem prevArrow;                     // 0x314C
    MenuItem nextArrow;                     // 0x32E8
    MenuItem blankItem;                     // 0x3484, shown with a card, but it never gets an image
    MenuItem upArrow, downArrow;            // 0x3620, at the chosen ingredient
    MenuItem leftArrow, rightArrow;         // 0x3958
    TextItem mixedText;                     // 0x3C90, shown for a card that has been mixed
    S32 messageShown;                       // 0x3E7C
    S32 helpShown;                          // 0x3E80
    F32 messageTime;                        // 0x3E84
    MenuItem messageBack;                   // 0x3E88
    TextItem message;                       // 0x4024
    S32 hidHint;                            // 0x4210, Open hid the hint box of the pause menu
    void* textures;                         // 0x4214, texture database
    // vtable 0x8036FAE0

    AlchemyCardMenu();                                  // 0x80060B00
    void LayoutEntry(MenuItem* icon, int image, float size, float x, float y, TextItem* label, float a, float b, float labelX, float justify);    // 0x800612EC
    void NumberCards();                                 // 0x80061500
    void FindSelectedCard();                            // 0x80061614
    void UpdateMixedCards();                            // 0x8006172C
    int DismissMessage();                                // 0x80062A14
    void Refresh();                                     // 0x80062AE8
    void PrevIngredient();                              // 0x800632B4
    void NextIngredient();                              // 0x80063320
    int GetOwnedCount(int ingredient);                  // 0x8006339C
    int CanMix(int card);                               // 0x80063A14
    void Mix(int card, int sound);                      // 0x80063B5C
    void MixSelectedCard();                             // 0x80063D84
    void MixAmounts();                                  // 0x80063E74
    void ShowMessage(const char* format, const char* arg);      // 0x80063FCC
    void CloseMessage(int sound);                       // 0x80064074
    void CountMessageDown(float dt);                    // 0x800640E8
    virtual ~AlchemyCardMenu();                         // slot 0, 0x80060E74
    virtual void Reset();                               // slot 5, 0x800611D8, empty
    virtual void Setup();                               // slot 101, 0x80061884
    virtual void Open();                                // slot 102, 0x800611DC
    virtual void Close();                               // slot 103, 0x80061280
    virtual int IsOpen();                               // slot 104, 0x80063098
    virtual void RemoveChildren();                      // slot 105, 0x80061088
    virtual void LoadTextures(const char* name);        // slot 106, 0x800630A0
    virtual void ReleaseTextures();                     // slot 107, 0x800630F8
    virtual int GetTextures();                 // slot 108, 0x80063104, returns 0
    virtual void OnUp();                                // slot 109, 0x8006340C
    virtual void OnDown();                              // slot 110, 0x80063500
    virtual void OnLeft();                              // slot 111, 0x800635DC
    virtual void OnRight();                             // slot 112, 0x80063650
    virtual void OnButtonB();                           // slot 113, 0x800636C4, empty; the other three buttons follow
    virtual void OnBack();                              // slot 114, 0x800636C8
    virtual void OnSelect();                            // slot 115, 0x80063924
    virtual void OnHelp();                              // slot 116, 0x800637C0
    virtual void PrevCard();                            // slot 117, 0x8006310C
    virtual void NextCard();                            // slot 118, 0x800631E0
    virtual void UnusedHandlerA();                      // slot 119, 0x8006338C, empty
    virtual void UnusedHandlerB();                      // slot 120, 0x80063390, empty
    virtual void UnusedHandlerC();                      // slot 121, 0x80063394, empty
    virtual void UnusedHandlerD();                      // slot 122, 0x80063398, empty
};
SIZE_CHECK(AlchemyCardMenu, 0x4218);
OFFSET_CHECK(AlchemyCardMenu, ownedIcon0, 0x1C8);
OFFSET_CHECK(AlchemyCardMenu, cardName, 0x16F8);
OFFSET_CHECK(AlchemyCardMenu, background, 0x2940);
OFFSET_CHECK(AlchemyCardMenu, messageBack, 0x3E88);

// Developer display: frame rate, player position, camera, heap, a log and a debug menu (descriptive name).
struct DebugOverlay : MenuScreen {
    enum { kStatLines = 6, kLogLines = 8 };

    Font font;                              // 0x019C
    TextItem fpsText;                       // 0x41D8
    TextItem posText;                       // 0x43C4
    TextItem velocityText;                  // 0x45B0
    DebugMenu menu;                         // 0x479C
    TextItem cutsceneText;                  // 0x4C40
    TextItem cameraText;                    // 0x4E2C
    TextItem statLines[kStatLines];         // 0x5018
    TextItem logLines[kLogLines];           // 0x5BA0
    S32 logStart;                           // 0x6B00, index of the line at the top, always 0
    S32 showAll, showFps, showPos, showCamera;          // 0x6B04
    TextRowTree rows;                       // 0x6B14
    S32 ready;                              // 0x810C
    S32 frame0Shown;                        // 0x8110, outlines near the edge of the screen
    MenuItem frame0[4];
    S32 frame1Shown;                        // 0x8784
    MenuItem frame1[4];
    S32 frame2Shown;                        // 0x8DF8
    MenuItem frame2[4];
    S32 frame3Shown;                        // 0x946C
    MenuItem frame3[4];
    // vtable 0x8036F760

    void LayoutFrame(MenuItem* edges, float left, float right, float top, float bottom, float r, float g, float b);     // 0x80058ED0
    void ShowFrame(int on, MenuItem* edges, S32* shown);        // 0x8005A134
    void ShowFrame0(int on);                            // 0x8005A1B4
    void ShowFrame1(int on);                            // 0x8005A1E0
    void ShowFrame2(int on);                            // 0x8005A20C
    void ShowFrame3(int on);                            // 0x8005A238
    virtual ~DebugOverlay();                            // slot 0, 0x80058C80
    virtual void Draw();                                // slot 6, 0x80059524
    virtual void Setup();                               // slot 101, 0x80059174
    virtual void SetLogLine(int i, const char* text);   // slot 102, 0x80059DA0
    virtual void ToggleAll();                   // slot 103, 0x80059DE8, calls ShowAll
    virtual void ShowAll(int on);                       // slot 104, 0x80059E68
    virtual void ToggleFps();                           // slot 105, 0x80059FD0
    virtual void ShowFps(int on);                       // slot 106, 0x8005A038
    virtual void TogglePos();                           // slot 107, 0x8005A074
    virtual void ShowPos(int on);                       // slot 108, 0x8005A0DC
    virtual void ShowCamera(int on);                    // slot 109, 0x801821C8
};
OFFSET_CHECK(DebugOverlay, menu, 0x479C);
OFFSET_CHECK(DebugOverlay, logStart, 0x6B00);
OFFSET_CHECK(DebugOverlay, rows, 0x6B14);
OFFSET_CHECK(DebugOverlay, frame0Shown, 0x8110);
OFFSET_CHECK(DebugOverlay, frame3Shown, 0x946C);
SIZE_CHECK(DebugOverlay, 0x9AE0);
#ifdef UNIT_COPIES       // see game/unit.h
// The camera line can only be shown after Setup.
inline void DebugOverlay::ShowCamera(int on)
{
    if (on && ready) cameraText.ShowSelf();
    else cameraText.HideSelf();
    showCamera = on && ready;
}
#endif

// The screen of a level: pause menu, message boxes, health display, warp dialog, hints (descriptive name).
struct PauseMenu : MenuScreen {
    typedef void (*ResultFunction)(int id, void* arg);

    void* textures;                         // 0x0019C, texture database of the menus
    S32 unk_1A0[2];
    void* hudTextures;                      // 0x001A8, texture database of the display
    MenuItem tint;                          // 0x001AC, over the whole screen
    ItemSelector unusedSelector;            // 0x00348; what is named unused is at most added as a child or given animators, never filled
    MenuList continueBox;                   // 0x06DA4, a message with "Continue", which nothing opens
    PauseMenuList pauseList;                // 0x118B0
    MenuItem banner;                        // 0x1C3BC
    PauseMenuList optionsList;              // 0x1C558
    F32 holdTime;                           // 0x27064
    MenuItem healthFrame;                   // 0x27068
    MenuItem healthFill;                    // 0x27204
    MenuItem healthIcon;                    // 0x273A0
    S32 helpIconShown;                      // 0x2753C
    MenuItem helpIcon;                      // 0x27540
    F32 helpIconTime;                       // 0x276DC, from which the icon rumbles again
    AlchemyCardMenu alchemy;                // 0x276E0
    MessagePanel unusedPanel;               // 0x2B8F8
    AudioOptionsMenu audioOptions;          // 0x31CA4
    ControlInfoMenu controlInfo;            // 0x4BE8C
    MenuList messageBox;                    // 0x61F28
    MenuItem unusedItem0;                   // 0x6CA34
    MenuItem unusedItem1;                   // 0x6CBD0
    MenuItem errorBackdrop;                 // 0x6CD6C, black screen behind the message about a disc error
    TitleScreen* titleScreen;               // 0x6CF08, only in LEVEL_INTRO
    S32 unk_6CF0C;
    S32 pausedWithMenu;                     // 0x6CF10, the game is paused and the pause menu is open; never read
    S32 statusShown;                        // 0x6CF14, health and item are shown until holdTime is over
    S32 statusExpired;                      // 0x6CF18, holdTime is over: the next item icon is not shown
    S32 levelEnded;                         // 0x6CF1C, the pause menu is the menu at the end of the level
    S32 notSetUp;                           // 0x6CF20, 1 until Setup; never read
    S32 warpCancelHeld;                     // 0x6CF24, B went down in the warp dialog, which closes when it is let go
    S32 messageOpen;                        // 0x6CF28, a menu or a message is open: the avatar gets no input and START does not pause
    S32 messageAnswered;                    // 0x6CF2C
    S32 templeMessageOpen;                  // 0x6CF30, messageBox shows a message of the Dinky Temple, which Y closes; nothing sets it
    S32 ignoreSelect;                       // 0x6CF34, the next press of the select button is ignored; nothing sets it
    TextItem levelTitle;                    // 0x6CF38, shown when the level starts
    TextItem objectiveText;                 // 0x6D124, "Objective Completed"
    TextItem bonusText;                     // 0x6D310, "Bonus Feature Unlocked"
    TextItem unusedText;                    // 0x6D4FC
    TextPanel warpDialog;                   // 0x6D6E8
    PersistentEntry** warps;                // 0x757C8, "warp" records of the unlocked destinations, owned
    S32 warpCount;                          // 0x757CC
    S32 warpIndex;                          // 0x757D0, the chosen one
    PersistentEntry* warpHere;              // 0x757D4, record of the shrine at which the dialog was opened, or null
    MenuList hintBox;                       // 0x757D8
    MenuList unusedList;                    // 0x802E4
    F32 repeatUp, repeatDown, repeatRight, repeatLeft;  // 0x8ADF0, timers of the held stick
    S32 inputLock;                          // 0x8AE00, always -1; with another value the menus take no input
    // vtable 0x8036F350

    PauseMenu();                                        // 0x80058290
    void SetupWarpDialog(PersistentEntry* here);        // 0x8005E49C
    void OpenWarpDialog(CActor* shrine);                // 0x8005EA18, null: not at a shrine
    void CloseWarpDialog();                             // 0x8005ED7C
    void OpenHintBox(const char* text);                 // 0x8005EF08
    void CloseHintBox();                                // 0x8005F40C
    virtual ~PauseMenu();                               // slot 0, 0x80058400
    virtual void Draw();                                // slot 6, 0x80058C14
    virtual void Setup();                               // slot 101, 0x80058818
    virtual void FadeTint(float time, float r, float g, float b, float a);      // slot 102, 0x8005E308
    virtual void Shutdown();                            // slot 103, 0x80058670
    virtual void OpenTitleScreen();                     // slot 104, 0x800586EC
    virtual void CloseTitleScreen();                    // slot 105, 0x80058790
    virtual void LoadTextures();                        // slot 106, 0x8005DB10
    virtual void ReleaseTextures();                      // slot 107, 0x8005DB80, empty
    virtual void OnSetup();                             // slot 108, 0x8005DB08, empty, start of Setup
    virtual void OnShutdown();                          // slot 109, 0x8005DB0C, empty, called by Shutdown
    virtual void BuildPauseMenu();                      // slot 110, 0x8005DB84
    virtual void OpenChoice(const char* title, const char* item1, const char* item2, int id1, int id2, ResultFunction f, void* arg);        // slot 111, 0x8005C8B0, null arg: this screen
    virtual void OpenMessage(const char* title, const char* text, const char* item1, const char* item2, int id1, int id2, ResultFunction f, void* arg, int selectFirst);    // slot 112, 0x8005C738
    virtual void CloseMessage();                        // slot 113, 0x8005CB90
    virtual void PollInput();                           // slot 114, 0x8005B448
    virtual void ShowAutosaveDisabled();                // slot 115, 0x8005B1D4
    virtual void CloseContinueBox();                    // slot 116, 0x800587E8
    virtual void OpenPauseList();                       // slot 117, 0x8005CAEC
    virtual void ClosePauseList();                      // slot 118, 0x8005CB5C
    virtual void UpdateStatusDisplay();                       // slot 119, 0x8005A264
    virtual void UpdateStatusUnlessCutscene();                      // slot 120, 0x8005AEAC, calls UpdateStatusDisplay
    virtual void HideStatusDisplay();                        // slot 121, 0x8005AEF8
    virtual void ShowHealth(int force);                 // slot 122, 0x8005A4CC
    virtual void ShowHelpIcon();                          // slot 123, 0x8005AC80
    virtual void HideHelpIcon();                          // slot 124, 0x8005AE7C
    virtual void ShowObjectiveCompleted();              // slot 125, 0x8005AF44
    virtual void ShowBonusUnlocked();                   // slot 126, 0x8005B08C
    virtual void OnResult(int id);                      // slot 127, 0x8005CC24, entry of any of the lists
};
SIZE_CHECK(PauseMenu, 0x8AE04);
OFFSET_CHECK(PauseMenu, continueBox, 0x6DA4);
OFFSET_CHECK(PauseMenu, optionsList, 0x1C558);
OFFSET_CHECK(PauseMenu, alchemy, 0x276E0);
OFFSET_CHECK(PauseMenu, audioOptions, 0x31CA4);
OFFSET_CHECK(PauseMenu, messageBox, 0x61F28);
OFFSET_CHECK(PauseMenu, titleScreen, 0x6CF08);
OFFSET_CHECK(PauseMenu, messageOpen, 0x6CF28);
OFFSET_CHECK(PauseMenu, warps, 0x757C8);
OFFSET_CHECK(PauseMenu, repeatUp, 0x8ADF0);

// Page of the on-screen display: a message, a meter, three icons with counts and a caption (descriptive name).
struct MenuPage : MenuItem {
    TextItem message;                       // 0x019C
    MenuItem meterFrame;                    // 0x0388
    MenuItem meterBar;                      // 0x0524
    MenuItem meterIcon;                     // 0x06C0
    MenuItem icon0, icon1, icon2;           // 0x085C
    TextItem count0, count1, count2;        // 0x0D30
    TextItem caption;                       // 0x12F4
    MenuPage* nextPage;                     // 0x14E0, list gMenuPages
    void* textures;                         // 0x14E4, texture database
    // vtable 0x8036EF50

    MenuPage();                                         // 0x8005F8B4
    virtual ~MenuPage();                                // slot 0, 0x8005F980
    virtual void Setup();                               // slot 101, 0x8005FAE0
    virtual void Shutdown();                       // slot 102, 0x8005FC1C, calls ReleaseTextures
    virtual int LoadTextures(const char* name);         // slot 103, 0x8005FEB0
    virtual void ReleaseTextures();                     // slot 104, 0x8005FF18
    virtual void* GetTextures();                        // slot 105, 0x8005FF5C
    virtual void SetIcon(int i, int image, int count);  // slot 106, 0x8005FF64
    virtual void SetIconCount(int i, int count);        // slot 107, 0x80060048
    virtual void SetupMeter(int image);                 // slot 108, 0x800600E8
    virtual void SetMeterIcon(int image);               // slot 109, 0x800602C0
    virtual void SetMeter(float v);                     // slot 110, 0x8006037C, 0 to 1
    virtual void SetupIcon(int n, int image);           // slot 111, 0x80060478, n is 1 to 3
    virtual void SetupCaption();                        // slot 112, 0x800606D0
    virtual void ShowCaption(const char* text, float time, float r, float g, float b, float a);         // slot 113, 0x800607A0
    virtual void MakeOpaque();                          // slot 114, 0x800609F8
    virtual void MakeTransparent();                     // slot 115, 0x80060A08
    virtual void OnUp();                       // slot 116, 0x80060A18, empty
    virtual void OnDown();                       // slot 117, 0x80060A1C, empty
    virtual void OnLeft();                       // slot 118, 0x80060A20, empty
    virtual void OnRight();                       // slot 119, 0x80060A24, empty
    virtual void OnSelect();                       // slot 120, 0x80060A28, empty
    virtual void OnCancel();                       // slot 121, 0x80060A2C, empty
    virtual void OnStart();                       // slot 122, 0x80060A30, empty
    virtual void OnSelectKey();                       // slot 123, 0x80060A34, empty
    virtual void ShowMessage(const char* text, float x, float y);       // slot 124, 0x8005FC50
    virtual void HideMessage();                         // slot 125, 0x8005FE2C, fades out
};
OFFSET_CHECK(MenuPage, icon0, 0x85C);
OFFSET_CHECK(MenuPage, caption, 0x12F4);
OFFSET_CHECK(MenuPage, textures, 0x14E4);

// Title screen with the "Press START" text (descriptive name).
struct TitleScreen : MenuPage {
    S32 unk_14E8;
    F32 hideTime;                           // 0x14EC, until the logo is gone after START, -1: not running
    MenuItem logo;                          // 0x14F0
    TextItem pressStart;                    // 0x168C
    // vtable 0x8036EB30

    virtual void Clear();                               // slot 3, 0x8005F878
    virtual void Update();                              // slot 99, 0x8005F7C0
    virtual void Setup();                               // slot 101, 0x8005F440
    virtual void OnUp();                       // slot 116, 0x8005F89C, empty
    virtual void OnDown();                       // slot 117, 0x8005F8A0, empty
    virtual void OnSelect();                       // slot 120, 0x8005F8A4, empty
    virtual void OnCancel();                       // slot 121, 0x8005F8A8, empty
    virtual void OnStateChanged();                    // slot 126, 0x8005F700, HideTitle after START, otherwise opens the main menu
    virtual void EnableClearColor();                    // slot 127, 0x8005F79C
    virtual void ShowTitle();                           // slot 128, 0x8005F4BC, loads shell\titlescr.dbl
    virtual void HideTitle();                           // slot 129, 0x8005F654
};
SIZE_CHECK(TitleScreen, 0x1878);
OFFSET_CHECK(TitleScreen, logo, 0x14F0);

// ---- On-screen display ----

// What places the quads of a HudMeter.
struct HudMeterLayout {
    F32 x, y;                               // 0x00, on a screen of 512 x 448
    F32 width, height;                      // 0x08
    F32 u0, u1;                             // 0x10, part of the texture that the fill uses
    F32 scaleX, scaleY;                     // 0x18
    S32 flip;                               // 0x20
    F32 shown;                              // 0x24, moves towards HudMeter::value
};
SIZE_CHECK(HudMeterLayout, 0x28);

// Health bar of an enemy, made by the script function Hud__InitializeEnemyHealthBar (descriptive name).
struct HudMeter {
    void* textures;                         // 0x00, texture database worlds\d_phnx\meters.dbl
    HudMeterLayout layout;                  // 0x04
    F32 value;                              // 0x2C, 0 to 1
    EffectHandle* fill;                     // 0x30
    EffectHandle* frame;                    // 0x34
    EffectHandle* marker;                   // 0x38

    HudMeter();                                         // 0x80064140
    ~HudMeter();                                        // 0x800641B4
    void Setup(int markerImage, float x, float y, float scaleX, float scaleY);  // 0x800644B4
    void Update();                                      // 0x8006462C
};
SIZE_CHECK(HudMeter, 0x3C);

// Adrenaline meter of a player on the board (descriptive name).
struct HudSpriteSet {
    MenuItem* sprites[6];

    HudSpriteSet()
    {
        sprites[0] = 0;
        sprites[1] = 0;
        sprites[2] = 0;
        sprites[3] = 0;
        sprites[4] = 0;
        sprites[5] = 0;
    }
};

// Bar of a player: frame and fill (descriptive name).
struct HudBar {
    MenuItem* frame;
    MenuItem* fill;

    HudBar()
    {
        frame = 0;
        fill = 0;
    }
};

// Gauge of a player that blinks while it is low (descriptive name).
struct HudGauge {
    MenuItem* sprites[2];                   // 0x00
    F32 height;                             // 0x08
    S32 unk_0C;
    S32 on;                                 // 0x10
    S32 used;                               // 0x14, the sprites exist
    S32 hiddenForLoading;                   // 0x18, made while the loading screen was up, shown after it
    S32 visible;                            // 0x1C
    F32 blinkTime;                          // 0x20
};
SIZE_CHECK(HudGauge, 0x24);

// Icon of the animal guise, shown while there is enough juju for its attack (descriptive name).
struct HudGuiseIcon {
    MenuItem* sprite;                       // 0x00
    F32 height;                             // 0x04
    S32 used;                               // 0x08, the sprite exists
    S32 hiddenForLoading;                   // 0x0C, by its place in HudGauge; only cleared
    S32 visible;                            // 0x10
    F32 cost;                               // 0x14, juju that the attack of the guise needs
};
SIZE_CHECK(HudGuiseIcon, 0x18);

extern "C" {
extern BaseMenu* gExecutingMenuItem;              // the entry whose action runs
extern S32 gGameMenuBytes;                    // bytes used by GameMenu objects
extern DebugMenu* gDebugMenu;             // the first DebugMenu
extern MenuPage* gMenuPages;              // list of the pages
extern MemoryCardMenu* gMemoryCardMenus;        // list of the memory card menus
extern S32 gCardJustFormatted;                    // the card was just formatted: the menus cannot be left
extern S32 gContinuedWithFullCard;                    // the player went on without a save because the card is full
extern S32 gMenuInputEnabled;                    // the menus take input
extern S32 gUnusedMainMenuValue;                 // no code uses it
extern F32 gMainMenuChoiceDelay;                    // seconds until the chosen entry acts
extern S32 gMainMenuChoicePending;                    // an entry of the main menu was chosen and waits for the delay
extern void* gItemIconTextures;                  // texture database fluff\inventoryicons_gcn.dbl
extern void* gMeterTextures;                  // that of the board or the catapult: snowsprites_GCN.dbl, catapultsprites.dbl
extern HudSpriteSet gBoardMeters[2];        // per player
extern HudBar gCatapultBars[2];
}

#endif
#endif
