#ifndef GAME_MENU_PANELS_H
#define GAME_MENU_PANELS_H

#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/text.h"      // UiAnimator, MenuItem, Font, EzString, TextItem
#include "game/widgets.h"   // WindowFrame, ButtonHint, ScrollBar
#include "game/text_menu.h" // EzNode, BaseMenu, GameMenu, DebugMenu

// Panels, lists and rows of texts of which the menus are built. A class whose destructor is not declared has the one that
// the compiler generates.
#ifndef TAK2_HOST

class CActor;
struct EffectHandle;        // game/effect.h
struct Task;                // game/list.h
struct PersistentEntry;     // game/save.h

const int kNoMenuId = 0x80000000;           // no item was chosen
const int kCancelMenuId = 0x80000002;       // the menu was left with the cancel button

// Images of shell\gadgets.dbl, the texture database of the menus. The buttons were worked out from their use.
enum GadgetImage {
    kGadgetPanel = 9,                       // frame of a window; its back frame has the images from 0
    kGadgetStick = 0x12,                    // moves the selection
    kGadgetY = 0x16,
    kGadgetA = 0x17,
    kGadgetB = 0x18,
    kGadgetX = 0x19,
    kGadgetL = 0x1A,
    kGadgetR = 0x1B,
    kGadgetZ = 0x1C,
    kGadgetControlStick = 0x1D,             // in the list of the controls
    kGadgetRumbleLabelOn = 0x1F,            // 0x1F to 0x29: the audio settings
    kGadgetRumbleLabelOff = 0x20,
    kGadgetRumbleBoxOn = 0x21,
    kGadgetRumbleBoxOff = 0x22,
    kGadgetAudioTitle = 0x23,
    kGadgetBarOff = 0x24,
    kGadgetBarOn = 0x25,
    kGadgetStereoOn = 0x26,
    kGadgetStereoOff = 0x27,
    kGadgetMonoOn = 0x28,
    kGadgetMonoOff = 0x29,
    kGadgetPaused = 0x2A,                   // the title "Paused"
    kGadgetSelect = kGadgetA,
    kGadgetBack = kGadgetB
};

// Images of PauseMenu::hudTextures.
enum HudImage {
    kImageFrameCorner = 4,                  // top left quarter of the alchemy screen, mirrored for the others
    kImageArrow = 5,                        // points up
    kImageIngredient0 = 7,
    kImageIngredient1 = 8,
    kImageIngredient2 = 9,
    kImageCard = 0xA,
    kImageHealthIcon = 0xD,
    kImageHealthFill = 0xE,
    kImageHealthFrame = 0xF,
    kImageBarrelIcon = 0x10,
    kImageKayakIcon = 0x11,
    kImageHelpIcon = 0x12
};

// The menus unit writes the vtables of its classes in the reverse order of their definitions, and the copies of their inline
// members in that order. So the order in text.h, widgets.h, text_menu.h and here down to FullScreenMenu is the original one.

// ---- Screens ----

// Base of the full-screen item trees (descriptive name).
struct MenuScreen : MenuItem {              // vtable 0x803870D8
    MenuScreen();                                       // 0x802C9328
    virtual ~MenuScreen();                              // slot 0, 0x802C936C
    virtual void Setup();                               // slot 101, 0x802C939C, empty
};
SIZE_CHECK(MenuScreen, 0x19C);

// Screen with a DebugMenu, loads menutex.dbl (descriptive name).
struct DebugMenuScreen : MenuScreen {
    Font font;                              // 0x019C
    TextItem text;                          // 0x41D8
    DebugMenu menu;                         // 0x43C4
    // vtable 0x80386D98

    virtual ~DebugMenuScreen();                         // slot 0, 0x802C93A0
    virtual void Draw();                                // slot 6, 0x802C948C
    virtual void Setup();                               // slot 101, 0x802C9408
};
OFFSET_CHECK(DebugMenuScreen, text, 0x41D8);
OFFSET_CHECK(DebugMenuScreen, menu, 0x43C4);

// ---- Windows and lists ----

// Entry of an ItemSelector (descriptive name).
struct ItemSelectorEntry : EzNode {         // vtable 0x80386CF8
    S32 id;                                 // 0x014
    TextItem text;                          // 0x018
    MenuItem icon;                          // 0x204
    S32 enabled;                            // 0x3A0, 0: skipped
};
SIZE_CHECK(ItemSelectorEntry, 0x3A4);

// Window with a row or column of entries (the name comes from the function ItemSelector__FindItemById).
struct ItemSelector : EzNode {
    MenuItem root;                          // 0x0014
    WindowFrame backFrame;                  // 0x01B0
    WindowFrame frame;                      // 0x2F20
    MenuItem hintParent;                    // 0x5C90, with the first hint; these three are in the tree, but never get an image or a text
    ButtonHint firstHint;
    ButtonHint secondHint;
    MenuItem unk_68AC;
    S32 horizontal;                         // 0x6A48, moves with left and right, else with up and down
    S32 isOpen;                             // 0x6A4C
    S32 unk_6A50;
    S32 selectedId;                         // 0x6A54
    void (*callback)(int id);               // 0x6A58
    // vtable 0x80386BA0

    ItemSelector();                                     // 0x802CC79C
    ItemSelectorEntry* FindItemById(int id);            // 0x802CD5FC
    virtual ~ItemSelector();                            // slot 2, 0x802CC880
    virtual int Init(int horizontal, void* textures, int image);        // slot 18, 0x802CC950
    virtual void SetTexture(int, void* textures, int image);    // slot 19, 0x802CC9C4
    virtual void Draw();                                // slot 20, 0x802CCA2C
    virtual void SetPos(float x, float y);              // slot 21, 0x802CCC54
    virtual void SetPivot(float x, float y);            // slot 22, 0x802CCC78
    virtual void SetScale(float x, float y);            // slot 23, 0x802CCC9C
    virtual void SetSize(float w, float h);             // slot 24, 0x802CCCC0
    virtual void OnUp();                                // slot 25, 0x802CCCE4
    virtual void OnDown();                              // slot 26, 0x802CCD28
    virtual void OnLeft();                              // slot 27, 0x802CCD6C
    virtual void OnRight();                             // slot 28, 0x802CCDB0
    virtual void OnSelect();                            // slot 29, 0x802CCDF4
    virtual void OnCancel();                            // slot 30, 0x802CCE28, the callback gets kCancelMenuId
    virtual void SelectionChanged();                    // slot 31, 0x802CCE5C, empty
    virtual void SetIdleAnimation(int on);              // slot 32, 0x802CCE60
    virtual void Open(int mode, float time);            // slot 33, 0x802CD004
    virtual void Close(int mode, float time);           // slot 34, 0x802CD268
    virtual void OnOpen();                              // slot 35, 0x802CD3CC, empty
    virtual void OnClose();                             // slot 36, 0x802CD3D0, empty
    virtual int GetSelectedId();                        // slot 37, 0x802CD3D4
    virtual void SelectPrev();                          // slot 38, 0x802CD3DC
    virtual void SelectNext();                          // slot 39, 0x802CD4D0
    virtual void SelectItem(int id);                    // slot 40, 0x802CD5C4
};
SIZE_CHECK(ItemSelector, 0x6A5C);
OFFSET_CHECK(ItemSelector, frame, 0x2F20);
OFFSET_CHECK(ItemSelector, firstHint, 0x5E2C);
OFFSET_CHECK(ItemSelector, horizontal, 0x6A48);

// Object that MenuPanel::SetFrameAnimation hands the frame to.
struct FrameAnimation {
    virtual void Apply(WindowFrame* frame);             // slot 0
};

// Window that opens and closes with an animation (descriptive name; one of its functions is called MenuPanel__Transition).
struct MenuPanel : MenuItem {
    S32 isOpen;                             // 0x019C
    WindowFrame frame;                      // 0x01A0
    WindowFrame backFrame;                  // 0x2F10, child of frame, drawn with the images 9 below those of frame
    // vtable 0x80386820

    MenuPanel();                                        // 0x802CD674
    virtual ~MenuPanel();                               // slot 0, 0x802CD700
    virtual void Reset();                               // slot 5, 0x802CD75C
    virtual void UpdateSprites();                       // slot 88, 0x802CE0D4
    virtual void SetIdleAnimation(int on);              // slot 101, 0x802CD864, frame rocks and pulses
    virtual void SetFrameAnimation(int on, FrameAnimation* a);  // slot 102, 0x802CD818
    virtual void Open(float time, int mode);            // slot 103, 0x802CDA1C, 0: grows, 1: from the left
    virtual void Transition(float time, int mode);      // slot 104, closes, 0: shrinks, 1: to the right
    virtual void SetTitle(const char* text);            // slot 105, 0x802CDFF0
    virtual void SetTitleColor(float r, float g, float b, float a);     // slot 106, 0x802CE024
    virtual void SetTitleStyle(float height, float spacing, float justify);     // slot 107, 0x802CE048
    virtual void SetTitleShadow(int on, int alpha, int x, int y);       // slot 108, 0x802CE0A8
    virtual int IsOpen();                               // slot 109, 0x802CE0CC
};
SIZE_CHECK(MenuPanel, 0x5C80);
OFFSET_CHECK(MenuPanel, frame, 0x1A0);
OFFSET_CHECK(MenuPanel, backFrame, 0x2F10);

// Entry of a MenuList (descriptive name).
struct MenuListEntry : EzNode {
    S32 id;                                 // 0x014
    TextItem text;                          // 0x018
    MenuItem icons[2];                      // 0x204, left of the text
    // vtable 0x80386770

    MenuListEntry(int id);                              // 0x802CE21C
    virtual void SetId(int id);                         // slot 18, 0x802CE2B4
    virtual int GetId();                                // slot 19, 0x802CE2BC
};
SIZE_CHECK(MenuListEntry, 0x53C);
OFFSET_CHECK(MenuListEntry, icons, 0x204);

// Colour with the alpha last, 0 to 1.
struct MenuListColor {
    F32 r, g, b, a;
};

// Panel with a message, a scrolling list of entries and button hints (descriptive name; two of its
// functions are called MenuList__AddItem and MenuList__SetMessage).
struct MenuList : MenuPanel {
    TextItem message;                       // 0x5C80
    ButtonHintBar hints;                    // 0x5E6C
    ScrollBar scrollBar;                    // 0x9F0C
    MenuItem highlight;                     // 0xA728, bar behind the selected entry
    MenuItem messageBack;                   // 0xA8C4, dark bar behind the message, only the hint box has it
    S32 unusedValue;                        // 0xAA60, only SetUnusedValue and GetUnusedValue touch it
    S32 choice;                             // 0xAA64, kNoMenuId: none
    S32 firstVisible, lastVisible;          // 0xAA68
    EzNode entries;                         // 0xAA70, parent of the entries
    MenuListEntry* selected;                // 0xAA84
    MenuListEntry* previous;                // 0xAA88
    MenuListColor entryColor;               // 0xAA8C
    MenuListColor selectedColor;            // 0xAA9C
    Vec2f selectedScale;                    // 0xAAAC
    S32 showHighlight;                      // 0xAAB4
    S32 centerSelected;                     // 0xAAB8, scrolls so that the selected entry is in the middle
    S32 cancelId;                           // 0xAABC, what the callback gets for the cancel button
    S32 columnCount;                        // 0xAAC0
    F32 entryGap;                           // 0xAAC4
    F32 entriesOffset;                      // 0xAAC8
    S32 entryShadow;                        // 0xAACC
    U8 entryShadowAlpha;                    // 0xAAD0
    S8 entryShadowX, entryShadowY;
    char unk_AAD3;
    F32 entryHeight;                        // 0xAAD4
    F32 entrySpacing;                       // 0xAAD8, between letters
    F32 entryPivot;                         // 0xAADC, 0 left, 0.5 centre
    F32 entryWrapWidth;                     // 0xAAE0
    S32 minVisible;                         // 0xAAE4, entries that a long message leaves room for
    F32 marginLeft, marginRight;            // 0xAAE8, 0: width of the border
    F32 marginTop, marginBottom;            // 0xAAF0
    void (*callback)(int id, void* arg);    // 0xAAF8
    void* callbackArg;                      // 0xAAFC, second argument of the callback
    void* textures;                         // 0xAB00, texture database
    void* userData;                         // 0xAB04, not used by the list; PauseMenu keeps the id of the open message here
    S32 wrapped;                            // 0xAB08, the last move went over the end
    // vtable 0x80386240

    MenuList();                                         // 0x802CE2C4
    virtual ~MenuList();                                // slot 0, 0x802CE3F8
    virtual void Reset();                               // slot 5, 0x802CE57C
    virtual void UpdateSprites();                       // slot 88, 0x802CF6E8
    virtual void LoadTextures(const char* name);        // slot 110, 0x802CE504
    virtual void ReleaseTextures();                     // slot 111, 0x802CE560
    virtual void* GetTextures();                        // slot 112, 0x802CE570
    virtual void AddItem(const char* text, int id);     // slot 113
    virtual void RemoveItem(int id);                    // slot 114, 0x802CE990, looks in a new entry, not in the list
    virtual void ClearItems();                          // slot 115, 0x802CEA2C
    virtual void SetCancelId(int id);                   // slot 116, 0x802CEAD4
    virtual void OnUp();                                // slot 117, 0x802CEAE0
    virtual void OnDown();                              // slot 118, 0x802CEB14
    virtual void OnLeft();                              // slot 119, 0x802CEB48, empty
    virtual void OnRight();                             // slot 120, 0x802CEB4C, empty
    virtual void OnSelect();                            // slot 121, 0x802CEB50
    virtual void OnCancel();                            // slot 122, 0x802CEBC4
    virtual void OnStart();                       // slot 123, 0x802CEC00, same as OnCancel
    virtual void SetEntryColor(float r, float g, float b, float a);     // slot 124, 0x802CEC3C
    virtual void SetSelectedColor(float r, float g, float b, float a);  // slot 125, 0x802CEC54
    virtual void SetSelectedScale(float x, float y);    // slot 126, 0x802CED14
    virtual void SetEntryShadow(int on, int alpha, int x, int y);       // slot 127, 0x802CED24
    virtual void SetEntryStyle(float height, float spacing, float wrapWidth);   // slot 128, 0x802CED3C
    virtual void SetEntryPivot(float x);                // slot 129, 0x802CED50
    virtual void SetMinVisible(int n);                  // slot 130, 0x802CED5C
    virtual void SetMessage(const char* text);          // slot 131
    virtual void SetMessageColor(float r, float g, float b, float a);   // slot 132, 0x802CED8C
    virtual void SetMessageStyle(float height, float spacing, float justify);   // slot 133, 0x802CEDB0
    virtual void SetMessageShadow(int on, int alpha, int x, int y);     // slot 134, 0x802CEE10
    virtual void SetMargins(float left, float right, float top, float bottom);  // slot 135, 0x802CEE34
    virtual void SetUserData(void* arg) { userData = arg; }             // slot 136, 0x802DC45C, stores userData
    virtual void* GetUserData() { return userData; }                     // slot 137, 0x802DC468, returns userData
    virtual void SelectFirst();                         // slot 138, 0x802CEE4C
    virtual void SelectNext();                          // slot 139, 0x802CEEB8
    virtual void SelectPrev();                          // slot 140, 0x802CEF4C
    virtual void SelectLast();                          // slot 141, 0x802CF02C
    virtual void SetCallback(void (*f)(int id, void* arg), int arg);    // slot 142, 0x802CF0D8, arg is passed on to f
    virtual void SelectItem(int id);                    // slot 143, 0x802CF0E8
    virtual int GetSelectedId();                        // slot 144, 0x802CF198, 0: none
    virtual void SetUnusedValue(int v);                 // slot 145, 0x802CF1B4, sets unusedValue
    virtual int GetUnusedValue();                       // slot 146, 0x802CF1C0, returns unusedValue
    virtual int TakeChoice();                           // slot 147, 0x802CF1CC, returns and forgets choice
    virtual void Choose(int id);                        // slot 148, 0x802CF1E4, calls the callback
    virtual MenuListEntry* FindItem(int id);            // slot 149, 0x802CF224
    virtual void SetItemIcons(int id, void* textures, int image0, int image1);  // slot 150, 0x802CF2C4, image1 -1: one icon
    virtual void SetItemIconScale(int id, float x, float y);    // slot 151, 0x802CF37C
    virtual void SetItemIconOffset(int id, float x, float y);   // slot 152, 0x802CF414
    virtual void SetItemOffset(int id, float x, float y);       // slot 153, 0x802CF4AC
    virtual void SetColumnCount(int n);                 // slot 154, 0x802CF2AC
    virtual void SetEntryGap(float g);                  // slot 155, 0x802CF2B8
    virtual void ShowHighlight(int on);                 // slot 156, 0x802CF558
    virtual void SetCenterSelected(int on);             // slot 157, 0x802CF6D0
    virtual void SetEntriesOffset(float y);             // slot 158, 0x802CF6DC
    virtual void SelectionChanged();                    // slot 159, 0x802D0248
    virtual void OnItemSelected();                      // slot 160, 0x802D02E0
    virtual void OnItemDeselected();                    // slot 161, 0x802D03C4
    virtual void AfterItemDeselected();                       // slot 162, 0x802D04A8, after a selection was left, calls OnDeselectionDone
    virtual void OnDeselectionDone();                   // slot 163, 0x802D04DC, empty
};
SIZE_CHECK(MenuList, 0xAB0C);
OFFSET_CHECK(MenuList, hints, 0x5E6C);
OFFSET_CHECK(MenuList, scrollBar, 0x9F0C);
OFFSET_CHECK(MenuList, choice, 0xAA64);
OFFSET_CHECK(MenuList, selected, 0xAA84);
OFFSET_CHECK(MenuList, showHighlight, 0xAAB4);
OFFSET_CHECK(MenuList, entryHeight, 0xAAD4);
OFFSET_CHECK(MenuList, callback, 0xAAF8);

// Panel with a message and one button hint (descriptive name).
struct MessagePanel : MenuPanel {
    TextItem message;                       // 0x5C80
    ButtonHint button;                      // 0x5E6C
    // vtable 0x80385E90

    MessagePanel();                                     // 0x802D04E0
    virtual void Reset();                               // slot 5, 0x802D0550
    virtual void UpdateSprites();                       // slot 88, 0x802D08C0
    virtual void SetMessage(const char* text);          // slot 110, 0x802D0730
    virtual void SetMessageColor(float r, float g, float b, float a);   // slot 111, 0x802D079C
    virtual void SetMessageStyle(float height, float spacing);          // slot 112, 0x802D0754
    virtual void SetMessageShadow(int on, int alpha, int x, int y);     // slot 113, 0x802D07C0, also of the button
    virtual void SetButton(const char* text, void* textures, int image);        // slot 114, 0x802D0830
    virtual void SetButtonStyle(float height, float spacing);           // slot 115, 0x802D0878
};
SIZE_CHECK(MessagePanel, 0x63AC);

// Panel with eight texts and four button hints (descriptive name).
struct TextPanel : MenuPanel {
    TextItem texts[8];                      // 0x5C80
    ButtonHint buttons[4];                  // 0x6BE0
    // vtable 0x80385AC8

    TextPanel();                                        // 0x802D09EC
    virtual void Reset();                               // slot 5, 0x802D0AAC
    virtual void UpdateSprites();                       // slot 88, 0x802D107C
    virtual void SetText(int i, const char* text);      // slot 110, 0x802D0D3C
    virtual void SetTextColor(int i, float r, float g, float b, float a);       // slot 111, 0x802D0E00
    virtual void SetTextStyle(int i, float height, float spacing);      // slot 112, 0x802D0D84
    virtual void SetTextShadow(int i, int on, int alpha, int x, int y);         // slot 113, 0x802D0E44
    virtual void SetButtonShadow(int i, int on, int alpha, int x, int y);       // slot 114, 0x802D0E98
    virtual void SetButton(int i, const char* text, void* textures, int image); // slot 115, 0x802D0F08
    virtual void SetButtonStyle(float height, float spacing);   // slot 116, 0x802D0F8C, of all buttons
    virtual void SetButtonPos(int i, float x, float y);         // slot 117, 0x802D0FF4
    virtual void SetButtonPivot(int i, float x, float y);       // slot 118, 0x802D1038
};
SIZE_CHECK(TextPanel, 0x80E0);
OFFSET_CHECK(TextPanel, buttons, 0x6BE0);

// Line of eight texts (descriptive name).
struct TextRow : EzNode {
    MenuItem root;                          // 0x0014
    TextItem columns[8];                    // 0x01B0
    S32 id;                                 // 0x1110
    // vtable 0x80385A08

    TextRow();                                          // 0x802D5EF0
    virtual ~TextRow();                                 // slot 2, 0x802D5F78
    virtual void SetColumnText(int i, const char* s);   // slot 18, 0x802D6008
    virtual const char* GetColumnText(int i);           // slot 19, 0x802D6050
    virtual void SetId(int n);                          // slot 20, 0x802D6094
    virtual int GetId();                                // slot 21, 0x802D609C
};
SIZE_CHECK(TextRow, 0x1114);

// Tree of text rows (descriptive name).
struct TextRowTree : MenuItem {
    MenuItem unk_19C;
    MenuItem unk_338;
    TextRow root;                           // 0x04D4
    TextRow* lastRow;                       // 0x15E8, the row added last
    TextRow* current;                       // 0x15EC, parent of the next row
    S32 unk_15F0;
    S32 lastId;                             // 0x15F4
    // vtable 0x803856B0

    virtual ~TextRowTree();                             // slot 0, 0x802D60A4
    virtual void Draw();                                // slot 6, 0x802D6198, empty
    virtual void DeleteRows();                          // slot 101, 0x802D6110
    virtual int AddRow(const char* text);               // slot 102, 0x802D619C, returns the id
    virtual TextRow* EnterLastRow();                    // slot 103, 0x802D6250
    virtual void LeaveRow();                            // slot 104, 0x802D6268
};
SIZE_CHECK(TextRowTree, 0x15F8);
OFFSET_CHECK(TextRowTree, lastRow, 0x15E8);

// Base of the full-screen menus that are not menu items (the name comes from the functions DebugTextPager__*).
struct FullScreenMenu {
    S32 visible;                            // 0x0
    void* textures;                         // 0x4, texture database
    // vtable pointer at 0x8, vtable 0x803855A8

    FullScreenMenu();                                   // 0x802D96B4
    virtual ~FullScreenMenu();                          // slot 0, 0x802D96D0
    virtual void Setup();                               // slot 1, 0x802D971C, empty
    virtual int LoadTextures(const char* name);         // slot 2
    virtual void ReleaseTextures();                     // slot 3, 0x802D9788
    virtual void* GetTextures();                        // slot 4, 0x802D9794
    virtual void Update();                              // slot 5, runs every frame, calls PollInput while visible
    virtual void PollInput();                           // slot 6, 0x802D97FC, empty
    virtual void Show();                                // slot 7, 0x802D9814
    virtual void Hide();                                // slot 8, 0x802D9850
    virtual int IsVisible();                            // slot 9, 0x802D9800
    virtual int IsHidden();                             // slot 10, 0x802D9808
    virtual void OnStickUp();                           // slot 11, 0x802D988C, calls OnUp
    virtual void OnStickDown();                         // slot 12, 0x802D98C0, calls OnDown
    virtual void OnStickLeft();                         // slot 13, 0x802D98F4, calls OnLeft
    virtual void OnStickRight();                        // slot 14, 0x802D9928, calls OnRight
    virtual void OnButtonY();                  // slot 15, 0x802D995C, Y, calls OnCancel
    virtual void OnButtonX();                  // slot 16, 0x802D9990, X, empty
    virtual void OnButtonB();                  // slot 17, 0x802D9994, B, calls OnCancel
    virtual void OnButtonA();                  // slot 18, 0x802D99C8, A, calls OnSelect
    virtual void OnButtonStart();                  // slot 19, 0x802D99FC, START, calls OnStart
    virtual void OnButtonSelect();                  // slot 20, 0x802D9A30, PADKEY_SELECT, calls OnSelectKey
    virtual void OnUp();                                // slot 21, 0x802D9A64, empty
    virtual void OnDown();                              // slot 22, 0x802D9A68, empty
    virtual void OnLeft();                              // slot 23, 0x802D9A6C, empty
    virtual void OnRight();                             // slot 24, 0x802D9A70, empty
    virtual void OnSelect();                            // slot 25, 0x802D9A74, empty
    virtual void OnCancel();                            // slot 26, 0x802D9A78, empty
    virtual void OnStart();                  // slot 27, 0x802D9A7C, empty
    virtual void OnSelectKey();                  // slot 28, 0x802D9A80, empty
    virtual void OnShow();                              // slot 29, 0x802D9A84, empty
    virtual void OnHide();                              // slot 30, 0x802D9A88, empty
};
SIZE_CHECK(FullScreenMenu, 0xC);

#endif
#endif
