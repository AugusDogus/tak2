#ifndef GAME_MENU_SCREENS_H
#define GAME_MENU_SCREENS_H
// The main menu, the screens of the memory card, and the states of the game that run them. The original defines the classes in this order.
#include "game/engine.h"
#include "game/menu_panels.h"
#ifndef TAK2_HOST

class CGameMgr;
struct GameSetup;

// Entry of a MainMenuList (descriptive name).
struct MainMenuItem : MenuItem {
    TextItem label;                         // 0x19C
    MenuItem icon;                          // 0x388
    MenuItem glow;                          // 0x524
    MenuItem place;                         // 0x6C0, position of the entry, parent of body
    MenuItem body;                          // 0x85C, parent of the icon, grows and fades when the menu is hidden
    S32 id;                                 // 0x9F8
    // vtable 0x803730F8

    MainMenuItem(int id);                               // 0x8003D670
    virtual MainMenuItem* GetNextItem();                // slot 101, 0x8003D72C
    virtual MainMenuItem* GetPrevItem();                // slot 102, 0x8003D734
    virtual int GetId();                                // slot 103, 0x80181E74
};
SIZE_CHECK(MainMenuItem, 0x9FC);
inline int MainMenuItem::GetId() { return id; }

// List of the entries of a MainMenuBase (descriptive name).
struct MainMenuList : MenuItem {
    S32 hasLayout;                          // 0x19C, UpdateSprites calls Layout
    MainMenuItem* selected;                 // 0x1A0
    MainMenuItem* previous;                 // 0x1A4
    // vtable 0x80372D18

    MainMenuList();                                     // 0x8003D73C
    virtual ~MainMenuList();                            // slot 0, 0x8003D790
    virtual void UpdateSprites();                       // slot 88, 0x8003DC74
    virtual void AddItem(const char* label, int id);    // slot 101, 0x8003D7D8
    virtual void DeleteItems();                         // slot 102, 0x8003D850
    virtual void Shutdown();                   // slot 103, 0x8003D8B4, calls DeleteItems
    virtual void OnUp();                                // slot 104, 0x8003D8E8
    virtual void OnDown();                              // slot 105, 0x8003D91C
    virtual void OnLeft();                              // slot 106, 0x8003D950, empty
    virtual void OnRight();                             // slot 107, 0x8003D954, empty
    virtual void OnSelect();                            // slot 108, 0x8003D958, empty
    virtual void OnCancel();                            // slot 109, 0x8003D95C, empty
    virtual void SelectNext();                          // slot 110, 0x8003D960
    virtual void SelectPrev();                          // slot 111, 0x8003D9F8
    virtual void SelectFirst();                         // slot 112, 0x8003DA9C
    virtual void SelectLast();                          // slot 113, 0x8003DAA8
    virtual void SetHasLayout(int on);                  // slot 114, 0x8003DB28
    virtual MainMenuItem* GetSelected();                // slot 115, 0x8003DB30
    virtual MainMenuItem* GetPrevious();                // slot 116, 0x8003DB4C
    virtual int GetSelectedId();                        // slot 117, 0x8003DB54, 0: none
    virtual void MarkUnchanged();                       // slot 118, 0x8003DA90, previous = selected
    virtual MainMenuItem* GetItem(int i);               // slot 119, 0x8003DC0C
    virtual int GetItemIndex(MainMenuItem* item);       // slot 120, 0x8003DB9C
    virtual void Layout();                              // slot 121, 0x8003DCC4, empty
};
SIZE_CHECK(MainMenuList, 0x1A8);

// "Audio Setting" screen: volumes, stereo and rumble (descriptive name).
struct AudioOptionsMenu : MenuList {
    enum { kBars = 10 };
    MenuList list;                          // 0x0AB0C
    MenuItem title;                         // 0x15618
    MenuItem stereo;                        // 0x157B4
    MenuItem mono;                          // 0x15950
    MenuItem rumbleBoxes[2];                // 0x15AEC
    MenuItem rumbleLabels[2];               // 0x15E24
    MenuItem soundOff[kBars];               // 0x1615C
    MenuItem soundOn[kBars];                // 0x17174
    MenuItem musicOn[kBars];                // 0x1818C
    MenuItem musicOff[kBars];               // 0x191A4
    S32 isStereo;                           // 0x1A1BC
    S32 rumble[2];                          // 0x1A1C0
    S32 oldRumble[2];                     // 0x1A1C8, the old values are those from when the screen was opened
    F32 oldSoundVolume, oldMusicVolume;     // 0x1A1D0
    F32 soundVolume, musicVolume;           // 0x1A1D8
    S32 oldStereo;                          // 0x1A1E0
    S32 unk_1A1E4;
    // vtable 0x803727C0

    AudioOptionsMenu();                                 // 0x8004A0D8
    virtual ~AudioOptionsMenu();                        // slot 0, 0x8004A2DC
    virtual void Update();                              // slot 99, 0x8004BE04
    virtual void OnUp();                                // slot 117, 0x8004BEB4
    virtual void OnDown();                              // slot 118, 0x8004BEDC
    virtual void OnLeft();                              // slot 119, 0x8004BF04
    virtual void OnRight();                             // slot 120, 0x8004C15C
    virtual void OnSelect();                            // slot 121, 0x8004C5EC
    virtual void OnCancel();                            // slot 122, 0x8004C3E0
    virtual void Setup();                               // slot 164, 0x8004A4E4
    virtual void PollInput();                           // slot 165, 0x8004B858
    virtual void LayoutBars();                          // slot 166, 0x8004B2FC
    virtual void ToggleStereo();                        // slot 167, 0x8004BADC
    virtual void ToggleRumble(int player);              // slot 168, 0x8004BBA0
};
SIZE_CHECK(AudioOptionsMenu, 0x1A1E8);
OFFSET_CHECK(AudioOptionsMenu, title, 0x15618);
OFFSET_CHECK(AudioOptionsMenu, isStereo, 0x1A1BC);
OFFSET_CHECK(AudioOptionsMenu, oldStereo, 0x1A1E0);

// Screen that shows what the pad buttons do (descriptive name).
struct ControlInfoMenu : MenuList {
    MenuList list;                          // 0x0AB0C
    ButtonHint buttons[2];                  // 0x15618
    S32 unk_16098;
    // vtable 0x80372280

    ControlInfoMenu();                                  // 0x8004C8A4
    virtual ~ControlInfoMenu();                         // slot 0, 0x8004C938
    virtual void Update();                              // slot 99, 0x8004E22C
    virtual void OnUp();                                // slot 117, 0x8004E28C, empty
    virtual void OnDown();                              // slot 118, 0x8004E290, empty
    virtual void OnLeft();                              // slot 119, 0x8004E294, empty
    virtual void OnRight();                             // slot 120, 0x8004E298, empty
    virtual void OnSelect();                            // slot 121, 0x8004E2FC, empty
    virtual void OnCancel();                            // slot 122, 0x8004E29C, closes the screen
    virtual void Setup();                               // slot 164, 0x8004C9D4
    virtual void PollInput();                           // slot 165, 0x8004DFE4
};
SIZE_CHECK(ControlInfoMenu, 0x1609C);

// Main menu without its contents (descriptive name).
struct MainMenuBase : FullScreenMenu {
    S32 inputDelay;                         // 0x0000C, updates until the next input
    MainMenuList list;                      // 0x00010
    ButtonHintBar hints;                    // 0x001B8
    AudioOptionsMenu audioOptions;          // 0x04258
    ControlInfoMenu controlInfo;            // 0x1E440
    S32 player;                             // 0x344DC, whose pad is read
    S32 playerCount;                        // 0x344E0
    // vtable 0x80372148

    MainMenuBase();                                     // 0x8003DCC8
    virtual void Update();                              // slot 5, 0x8003E428, also draws the list and the hints
    virtual void PollInput();                           // slot 6, 0x8003DD84
    virtual void OnUp();                                // slot 21, 0x8003E464
    virtual void OnDown();                              // slot 22, 0x8003E4AC
    virtual void OnLeft();                              // slot 23, 0x8003E584
    virtual void OnRight();                             // slot 24, 0x8003E53C
    virtual void OnSelect();                            // slot 25, 0x8003E4F4
    virtual void OnCancel();                            // slot 26, 0x8003E518
    virtual void OnShow();                              // slot 29, 0x8003E6D4, items fade in
    virtual void OnHide();                              // slot 30, 0x8003E8A4, items fade out
    virtual void DeleteItems();                         // slot 31, 0x8003DD3C
    virtual void AddItem(const char* label, int id);    // slot 32, 0x8003DD60
    virtual void SelectionChanged();                    // slot 33, 0x8003E378
    virtual void OnItemSelected();                      // slot 34, 0x8003E5CC, empty
    virtual void OnItemDeselected();                    // slot 35, 0x8003E5D0
    virtual void AfterItemDeselected();                    // slot 36, 0x8003E6D0, empty, after OnItemDeselected
};
SIZE_CHECK(MainMenuBase, 0x344E4);
OFFSET_CHECK(MainMenuBase, hints, 0x1B8);
OFFSET_CHECK(MainMenuBase, audioOptions, 0x4258);
OFFSET_CHECK(MainMenuBase, player, 0x344DC);

// The main menu (descriptive name).
struct MainMenu : MainMenuBase {
    MenuItem backgroundLeft;                // 0x344E4, halves of the screen
    MenuItem backgroundRight;               // 0x34680
    MenuItem panel;                         // 0x3481C, turns to the selected entry
    MenuItem extrasTop;                     // 0x349B8, title picture, not on the first screen
    MenuItem extrasTopBar;                  // 0x34B54, translucent bar behind it
    MenuItem cursor;                        // 0x34CF0
    // vtable 0x80371FE0

    virtual void Setup();                               // slot 1, 0x8003EA88
    virtual void Update();                              // slot 5, 0x800409D8, also draws the cursor and the panel
    virtual void OnUp();                                // slot 21, 0x800416B8
    virtual void OnDown();                              // slot 22, 0x8004159C
    virtual void OnLeft();                              // slot 23, 0x80041020
    virtual void OnRight();                             // slot 24, 0x80040AEC
    virtual void OnSelect();                            // slot 25, 0x8004246C
    virtual void OnCancel();                            // slot 26, 0x80040A18
    virtual void OnItemSelected();                      // slot 34, 0x80042590
    virtual void OnItemDeselected();                    // slot 35, 0x80042C10
    virtual void AfterItemDeselected();                    // slot 36, 0x80042E40, empty
    virtual void ChooseItem(int id);                  // slot 37, 0x800417CC, calls Choose
    virtual void PlayMovie(const char* name);           // slot 38, 0x800419A8
    virtual int HasEarlyStoryValue();                   // slot 39, 0x80041800, nothing calls it
    virtual int HasLateStoryValue();                    // slot 40, 0x800418C4, nor this
    virtual void Choose(int id);                        // slot 41, 0x80041AE8
    virtual void LayoutItems();                         // slot 42, 0x80042E44
};
SIZE_CHECK(MainMenu, 0x34E8C);
OFFSET_CHECK(MainMenu, cursor, 0x34CF0);

// List of the saved games (descriptive name).
struct PickGameMenu : MenuList {
    TextItem title;                         // 0x0AB0C
    MenuList games;                         // 0x0ACF8
    MenuList description;                   // 0x15804
    ButtonHintBar descriptionHints;         // 0x20310
    // vtable 0x80371AA8

    PickGameMenu();                                     // 0x80043508
    virtual void Setup(int withNewGame, int unused);    // slot 164, 0x800435B0
};
SIZE_CHECK(PickGameMenu, 0x243B0);

// Ids of the entries in the lists of the memory card screens, for MemoryCardMenu__OnResult. The two that start a new
// game without a save and kShowLoadMenu also go to PauseMenu::OnResult.
enum CardMenuResult {
    kContinueWithoutSave = 0x100,           // back to the pause menu, or from the main menu into a new game
    kStartWithoutSave = 0x128,              // starts the new adventure; also "Yes" to a slot whose game the next save replaces
    kShowLoadMenu = 0x129,                  // choose the save slot again
    kStartCardFull = 0x16A,                 // like kStartWithoutSave, also sets gContinuedWithFullCard
    kShowGames = 0x180,
    kRetry = 0x201,
    kAskFormat = 0x202,
    kConfirmFormat = 0x203,
    kRefuseFormat = 0x204,
    kManageCard = 0x205,                    // resets into the memory card screen of the console
    kConfirmDelete = 0x206,
    kRefuseDelete = 0x207,
    kConfirmOverwrite = 0x208,
    kRefuseOverwrite = 0x209,
    kGame1 = 0x210,
    kGame2 = 0x211,
    kGame3 = 0x212,
    kNewGame = 0x213,
    kAskDeleteFile = 0x214,
    kConfirmNewSave = 0x215,
    kBackToPauseMenu = 0x216,               // no list has these two
    kBackToPauseMenu2 = 0x217
};

// Base of the screens that use the memory card (descriptive name). A task runs the pending action.
struct MemoryCardMenu : MenuItem {
    typedef void (MemoryCardMenu::*Action)();

    MessagePanel statusPanel;               // 0x0019C, title and text
    MessagePanel accessPanel;               // 0x06548, "Accessing Data / Please wait"
    MenuList errorList;                     // 0x0C8F4, message about the state of the card
    PickGameMenu games;                     // 0x17400
    MenuList confirmList;                   // 0x3B7B0, "Yes" and "No"
    TextItem text;                          // 0x462BC
    MenuItem icon;                          // 0x464A8
    S32 unk_46644;
    S32 recheckAfterFormat;                 // 0x46648, FormatCard starts the check again, otherwise it saves the game
    S32 cardStatus;                         // 0x4664C
    S32 unk_46650;
    MemoryCardMenu* nextMenu;               // 0x46654, list gMemoryCardMenus
    void* textures;                         // 0x46658, texture database
    Task* task;                             // 0x4665C, null while no action runs
    Action action;                          // 0x46660, what the task runs
    // vtable 0x803715E8

    MemoryCardMenu();                                   // 0x80043BDC
    virtual ~MemoryCardMenu();                          // slot 0, 0x80043D10
    virtual void Update();                              // slot 99, 0x8004577C
    virtual void Setup();                               // slot 101, 0x80043F4C
    virtual void StartFirstAction();                    // slot 102, 0x80044040, starts CheckCard
    virtual void AskFormat();                           // slot 103, 0x80044090
    virtual void StartFormat();                         // slot 104, 0x8004431C
    virtual void AskDelete();                           // slot 105, 0x80044ED8
    virtual void LoadTextures(const char* name);        // slot 106, 0x8004436C
    virtual void ReleaseTextures();                     // slot 107, 0x800443C8
    virtual void* GetTextures();                        // slot 108, 0x800443D8
    virtual void UnusedHandlerA();                      // slot 109, 0x800443E4, empty
    virtual void ShowCardStatus(int status);            // slot 110, 0x800443E8
    virtual void ShowFormatError(int error);        // slot 111, 0x80044738, shows CARD_IO_ERROR; ignores the error of MemoryCard::Format
    virtual void OnCardError(int status);       // slot 112, 0x80044770, calls ShowCardStatus
    virtual void SetupCardStatus(int status);           // slot 113, 0x80049B68, text and entries of errorList
    virtual void ShowAccessing();                       // slot 114, 0x800447A4
    virtual void ShowStatus(const char* title, const char* text);       // slot 115, 0x80044984
    virtual void SetSaveSlot(int i);                    // slot 116, 0x80044BAC
    virtual int GetSaveSlot();                          // slot 117, 0x80044BBC
    virtual void RefreshDescription();                 // slot 118, 0x80044BCC, calls DescribeGame
    virtual void ReadSaveFile();                 // slot 119, 0x80044B84, reads the save file
    virtual void WriteSaveSlot();                       // slot 120, 0x80044C00, makes the current slot valid and writes the save file
    virtual void StartAction(Action a);                 // slot 121, 0x80045688, null: CheckCard
    virtual void StopTask();                            // slot 122, 0x8004573C
    virtual void Leave();                               // slot 123, 0x80044C60, also for the cancel button
    virtual void ContinueWithoutSave();                 // slot 124, 0x80044D14, kContinueWithoutSave
    virtual void Retry();                               // slot 125, 0x80044D88, kRetry
    virtual void OnFormat();                 // slot 126, 0x80044DF4, kAskFormat, calls AskFormat
    virtual void ConfirmFormat();                       // slot 127, 0x80044E28, kConfirmFormat
    virtual void RefuseFormat();                        // slot 128, 0x80044E80, kRefuseFormat
    virtual void ResetToConsoleMenu();                  // slot 129, 0x800451E4, kManageCard
    virtual void OnDeleteFile();                 // slot 130, 0x800451B0, kAskDeleteFile, calls AskDelete
    virtual void ConfirmDelete();                       // slot 131, 0x80045514, kConfirmDelete
    virtual void RefuseDelete();                        // slot 132, 0x80045588, kRefuseDelete
    virtual void ConfirmOverwrite();                    // slot 133, 0x80045214, kConfirmOverwrite
    virtual void RefuseOverwrite();                     // slot 134, 0x800452AC, kRefuseOverwrite
    virtual void ConfirmNewSave();                      // slot 135, 0x80045304, kConfirmNewSave
    virtual void BackToPauseMenu();                 // slot 136, 0x8004542C, kBackToPauseMenu
    virtual void BackToPauseMenu2();                 // slot 137, 0x800454A0, kBackToPauseMenu2
    virtual void StartGameAction();                     // slot 138, 0x800455E0, a game was picked, starts UsePickedGame
    virtual void PickNewGame();                         // slot 139, 0x80045630, kNewGame
    virtual void DescribeGame();                 // slot 140, 0x80045680, empty, another game has the focus
    virtual void UnusedHandlerB();                      // slot 141, 0x80045684, empty
    virtual void CheckCard();                 // slot 142, 0x80045DC4, empty, first action of the task
    virtual void FormatCard();                          // slot 143, 0x80045DC8, task action
    virtual void UsePickedGame();                 // slot 144, 0x80045F98, empty, task action for the picked game
    virtual void DeleteGame();                          // slot 145, 0x80045F9C, task action that nothing starts
    virtual void DeleteGameFile();                      // slot 146, 0x800461A0, task action, the file of one game
    virtual void WriteGame();                 // slot 147, 0x80045F90, empty
    virtual void LoadGame();                 // slot 148, 0x80045F94, empty
    virtual void ShowGames();                           // slot 149, 0x80045394, kShowGames
};
SIZE_CHECK(MemoryCardMenu, 0x46668);
OFFSET_CHECK(MemoryCardMenu, errorList, 0xC8F4);
OFFSET_CHECK(MemoryCardMenu, confirmList, 0x3B7B0);
OFFSET_CHECK(MemoryCardMenu, nextMenu, 0x46654);
OFFSET_CHECK(MemoryCardMenu, action, 0x46660);

// Screen for loading a game, and for choosing the save slot of a new one (descriptive name).
struct LoadGameMenu : MemoryCardMenu {
    MenuList unk_46668;
    MenuList unk_51174;
    char unk_5BC80[0x84];
    // vtable 0x80371128

    virtual void SetupCardStatus(int status);           // slot 113, 0x80046824
    virtual void Leave();                               // slot 123, 0x80047658
    virtual void DescribeGame();                 // slot 140, 0x800476C8
    virtual void CheckCard();                 // slot 142, 0x80046F68, reads the save slots
    virtual void UsePickedGame();                 // slot 144, 0x800471C8, loads the picked game
    virtual void LoadGame();                 // slot 148, 0x800473D4, loads and reports success
};
SIZE_CHECK(LoadGameMenu, 0x5BD04);

// Screen for saving a game (descriptive name).
struct SaveGameMenu : MemoryCardMenu {
    char unk_46668[0x88];
    // vtable 0x80370C60

    virtual void Leave();                               // slot 123, 0x80048890
    virtual void DescribeGame();                 // slot 140, 0x8004891C, shows the description of the game
    virtual void CheckCard();                 // slot 142, 0x80047B48
    virtual void UsePickedGame();                 // slot 144, 0x80048440, asks before saving
    virtual void WriteGame();                 // slot 147, 0x80047EC0
    virtual void ShowSaveError(int error);              // slot 150, 0x80048D04
};
SIZE_CHECK(SaveGameMenu, 0x466F0);

// Checks the memory card when the game starts (descriptive name).
struct MemoryCardBootCheck : MemoryCardMenu {
    MenuItem background;                    // 0x46668
    TextItem message;                       // 0x46804, that the card is being read
    S32 done;                               // 0x469F0
    // vtable 0x80370790

    virtual void Setup();                               // slot 101, 0x80048DC0
    virtual void SetupCardStatus(int status);           // slot 113, 0x8004952C
    virtual void Leave();                               // slot 123, 0x800494DC, starts Finish
    virtual void ContinueWithoutSave();                 // slot 124, 0x8004948C, starts Finish
    virtual void CheckCard();                 // slot 142, 0x80048F9C, checks the card
    virtual void FormatCard();                          // slot 143, 0x800492E8
    virtual void Finish();                              // slot 150, 0x80049440, task action
    virtual int ReturnsArgument(int v);                 // slot 151, 0x80049B60, returns v
};
OFFSET_CHECK(MemoryCardBootCheck, done, 0x469F0);

// The copyright text before the main menu (descriptive name). The items without a name are not used; they could have shown logos.
class TitleState : public AppState {
public:
    GP(CGameMgr) game;                // 0x004
    GP(GameSetup) setup;              // 0x008
    GP(void) sprites;                 // 0x00C, texture set
    S32 unk_010;
    U8 clearColor[4];                 // 0x014
    TextItem text;                    // 0x018, copyright
    MenuItem background;              // 0x204
    MenuItem unk_3A0;
    MenuItem unk_53C[3];
    MenuItem unk_A10;
    MenuItem unk_BAC;
    MenuItem unk_D48;
    S32 step;                         // 0xEE4
    F32 timeLeft;                     // 0xEE8, of the copyright text
    S32 unk_EEC;

    TitleState(CGameMgr* game, GameSetup* setup);     // 0x8003C2E8
    virtual ~TitleState();                            // slot 0, 0x8003C384
    virtual int Init();                               // slot 1, 0x8003C460
    virtual int Update();                             // slot 2, 0x8003C968
    virtual int Exit();                               // slot 3, 0x8003CA38
};
SIZE_CHECK(TitleState, 0xEF0);
OFFSET_CHECK(TitleState, step, 0xEE4);

// The memory card check when the game starts (descriptive name).
class CardCheckState : public AppState {
public:
    GP(CGameMgr) game;                // 0x00004
    GP(GameSetup) setup;              // 0x00008
    MemoryCardBootCheck menu;         // 0x0000C
    U8 clearColor[4];                 // 0x46A00
    S32 unk_46A04;

    CardCheckState(CGameMgr* game, GameSetup* setup); // 0x8003CA9C
    virtual ~CardCheckState();                        // slot 0, 0x8003CB08
    virtual int Init();                               // slot 1, 0x8003CB88
    virtual int Update();                             // slot 2, 0x8003CC08
    virtual int Exit();                               // slot 3, 0x8003CCE8
};
SIZE_CHECK(CardCheckState, 0x46A08);
OFFSET_CHECK(CardCheckState, clearColor, 0x46A00);

#endif
#endif
