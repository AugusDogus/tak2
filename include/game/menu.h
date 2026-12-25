#ifndef GAME_MENU_H
#define GAME_MENU_H

#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/string.h"
#include "game/text.h"      // UiAnimator, MenuItem, Font, TextItem

// Menus and the on-screen display. A class whose destructor is not declared has the one that the
// compiler generates.
#ifndef TAK2_HOST

class CActor;
struct EffectHandle;        // game/effect.h
struct Task;                // game/list.h
struct PersistentEntry;     // game/save.h

const int kNoMenuId = 0x80000000;           // no item was chosen
const int kCancelMenuId = 0x80000002;       // the menu was left with the cancel button

// A button that no GameCube controller has, so its key is never set.
const int kPadKeySelect = 14;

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

// ---- Tree nodes and the text menus built on them ----

// Node of a tree (original name, returned by GetTypeName).
struct EzNode {
    EzNode* parent;                         // 0x00
    EzNode* firstChild;
    EzNode* next;
    EzNode* prev;
    // vtable pointer at 0x10, vtable 0x80387AB0

    EzNode();                                           // 0x802CC34C
    virtual const char* GetTypeName();                  // slot 0, 0x802DC2B8
    virtual EzNode* Create();                           // slot 1, 0x802DC2C4, new object of the same class
    virtual ~EzNode();                                  // slot 2, 0x802CC374
    virtual void SetParent(EzNode* p);                  // slot 3
    virtual void AddChild(EzNode* child);               // slot 4
    virtual void InsertBefore(EzNode* n);               // slot 5, puts n before this node
    virtual void InsertAfter(EzNode* n);                // slot 6, puts n after this node
    virtual void Unlink();                              // slot 7
    virtual EzNode* GetParent();                        // slot 8, 0x802CC650
    virtual EzNode* GetNext();                          // slot 9, 0x802CC658
    virtual EzNode* GetPrev();                          // slot 10, 0x802CC660
    virtual EzNode* GetFirstChild();                    // slot 11, 0x802CC668
    virtual EzNode* GetLastChild();                     // slot 12
    virtual EzNode* GetChildAt(int i);                  // slot 13
    virtual int GetChildCount();                        // slot 14, 0x802CC6C0
    virtual int GetDescendantCount();                   // slot 15
    virtual int GetDepth();                             // slot 16
    virtual int GetIndex();                             // slot 17, nodes before this one
};
SIZE_CHECK(EzNode, 0x14);

struct MenuTarget;                                      // any class that a menu calls a method of
typedef void (*MenuFunction)();
typedef void (*MenuArgFunction)(int arg);
typedef void (*MenuCallback)(int a, int b);
typedef void (MenuTarget::*MenuMethod)();
typedef void (MenuTarget::*MenuArgMethod)(int arg);

// Text menu: every node is an entry, its children are the submenu (original name, from GetTypeName).
struct BaseMenu : EzNode {
    S32 activations;                        // 0x14, not yet consumed
    EzString columns[8];                    // 0x18, 0 is the label, 1 the value
    EzString command;                       // 0x78, read by Execute, not used
    BaseMenu* buildMenu;                    // 0x84, where AddItem puts the new entry
    BaseMenu* lastItem;                     // 0x88, the entry added last
    BaseMenu* current;                      // 0x8C, the submenu that is open
    BaseMenu* focus;                        // 0x90, the selected entry
    BaseMenu* previousFocus;                // 0x94
    MenuTarget* target;                     // 0x98, object of the two methods
    S32 arg;                                // 0x9C
    MenuArgFunction argFunction;            // 0xA0
    MenuFunction function;                  // 0xA4
    MenuArgMethod argMethod;                // 0xA8
    MenuMethod method;                      // 0xB0
    MenuCallback callback;                  // 0xB8, called with callbackArg and arg
    S32 callbackArg;                        // 0xBC
    // vtable 0x803878D8

    BaseMenu();                                         // 0x802C94C0
    virtual const char* GetTypeName();                  // slot 0, 0x802DC2EC
    virtual EzNode* Create();                           // slot 1, 0x802DC2F8
    virtual ~BaseMenu();                                // slot 2, 0x802C9548
    virtual void DestroyChildren();                     // slot 18
    virtual BaseMenu* AddItem(const char* label);       // slot 19
    virtual BaseMenu* AddLabelItem(const char* label, const char* command);     // slot 20
    virtual BaseMenu* AddCallbackItem(const char* label, MenuCallback f, int callbackArg, int arg);     // slot 21
    virtual BaseMenu* AddFunctionItem(const char* label, MenuFunction f);       // slot 22
    virtual BaseMenu* AddFunctionWithArgItem(const char* label, MenuArgFunction f, int arg);            // slot 23
    virtual BaseMenu* AddMethodItem(const char* label, MenuTarget* o, MenuMethod m);                    // slot 24, 0x802C9894
    virtual BaseMenu* AddMethodWithArgItem(const char* label, MenuTarget* o, MenuArgMethod m, int arg); // slot 25, 0x802C9910
    virtual void SetCommand(const char* s);             // slot 26, 0x802C9994
    virtual void SetCallback(MenuCallback f, int callbackArg, int arg);         // slot 27, 0x802C99B8
    virtual void SetFunction(MenuFunction f);           // slot 28
    virtual void SetFunctionWithArg(MenuArgFunction f, int arg);                // slot 29
    virtual void SetMethod(MenuTarget* o, MenuMethod m);                        // slot 30
    virtual void SetMethodWithArg(MenuTarget* o, MenuArgMethod m, int arg)
        asm("BaseMenu__SetMethodWithArg");              // slot 31, 0x802C9AC0, does not store the argument
    virtual void ResetState();                          // slot 32, removes the action
    virtual void Execute();                             // slot 33, runs the action
    virtual void BeginSubmenu();                        // slot 34, 0x802C9C38, new entries go into the last one
    virtual void EndSubmenu();                          // slot 35
    virtual void SetText(const char* s);                // slot 36, column 0
    virtual void SetColumnText(int i, const char* s);   // slot 37
    virtual const char* GetColumnText(int i);           // slot 38
    virtual void ClearColumn(int i);                    // slot 39
    virtual void ClearAllColumns();                     // slot 40
    virtual void SortByColumn(int i);                   // slot 41
    virtual void FocusPrev();                           // slot 42
    virtual void FocusNext();                           // slot 43
    virtual void FocusParent();                         // slot 44
    virtual void FocusChild();                          // slot 45
    virtual void Confirm();                             // slot 46
    virtual void BaseMenu_v47();                        // slot 47, 0x802CA1D8, calls FocusParent
    virtual void BaseMenu_v48();                        // slot 48, 0x802CA20C, empty
    virtual void FocusRoot();                           // slot 49
    virtual void Activate();                            // slot 50
    virtual int ConsumeActivation();                    // slot 51
    virtual void SetFocus(BaseMenu* item);              // slot 52, 0x802CA270
    virtual BaseMenu* GetCurrentMenu();                 // slot 53, 0x802CA290
    virtual BaseMenu* GetFocus();                       // slot 54
    virtual BaseMenu* GetPreviousFocus();               // slot 55, 0x802CA2F8
    virtual int IsSelectable();                         // slot 56, has an action
};
SIZE_CHECK(BaseMenu, 0xC0);
OFFSET_CHECK(BaseMenu, columns, 0x18);
OFFSET_CHECK(BaseMenu, target, 0x98);
OFFSET_CHECK(BaseMenu, callback, 0xB8);

// Text menu drawn as a list of 18 rows (original name, from GetTypeName).
struct GameMenu : BaseMenu {
    enum { kRows = 18 };
    S32 editing;                            // 0x0C0, left and right change the value of the entry
    MenuItem root;                          // 0x0C4
    MenuItem* rowBacks[kRows];              // 0x260
    MenuItem* rowBars[kRows];               // 0x2A8
    MenuItem* rowFills[kRows];              // 0x2F0
    TextItem* rowTexts[kRows];              // 0x338
    UiAnimator pulse;                       // 0x380
    UiAnimator* rowScales[kRows];           // 0x3B0
    UiAnimator* rowBlends[kRows];           // 0x3F8
    S32 unk_440;
    S32 shown;                              // 0x444
    S32 unk_448;
    S32 unk_44C;
    void* textures;                         // 0x450, texture database in use
    void* ownTextures;                      // 0x454, the one LoadTextures loaded
    // vtable 0x803876C0

    GameMenu();                                         // 0x802CA374
    virtual const char* GetTypeName();                  // slot 0, 0x802DC320
    virtual EzNode* Create();                           // slot 1, 0x802DC32C
    virtual ~GameMenu();                                // slot 2, 0x802CA40C
    virtual void Activate();                            // slot 50, 0x802CB820
    virtual void SetFocus(BaseMenu* item);              // slot 52, 0x802CB7A4
    virtual void* LoadTextures(const char* name);       // slot 57, 0x802CA594
    virtual int ReleaseTextures();                      // slot 58, 0x802CA5FC
    virtual void SetTextures(void* textures);           // slot 59, 0x802CA65C
    virtual void* GetTextures();                        // slot 60, 0x802CA664
    virtual void BuildRows();                           // slot 61, 0x802CA66C
    virtual void Draw();                                // slot 62, 0x802CAE30
    virtual void Show();                                // slot 63, 0x802CB5CC
    virtual void Hide();                                // slot 64, 0x802CB6EC
};
SIZE_CHECK(GameMenu, 0x458);
OFFSET_CHECK(GameMenu, rowBacks, 0x260);
OFFSET_CHECK(GameMenu, pulse, 0x380);
OFFSET_CHECK(GameMenu, textures, 0x450);

// Variable shown in a column of a DebugMenu entry.
template <class T> struct DebugMenuBinding {
    T* value;
    S32 column;                             // -1: none
};

// Text menu whose entries can show and edit variables (original name, from GetTypeName).
struct DebugMenu : GameMenu {
    F32 minValue, maxValue;                 // 0x458
    F32 step;                               // 0x460, 0: a twentieth of the range
    DebugMenuBinding<S32> boolean;          // 0x464
    DebugMenuBinding<U8> u8;                // 0x46C
    DebugMenuBinding<S8> s8;                // 0x474
    DebugMenuBinding<U16> u16;              // 0x47C
    DebugMenuBinding<S16> s16;              // 0x484
    DebugMenuBinding<U32> u32;              // 0x48C
    DebugMenuBinding<S32> s32;              // 0x494
    DebugMenuBinding<F32> f32;              // 0x49C
    // vtable 0x80387418

    DebugMenu();                                        // 0x802CB840
    virtual const char* GetTypeName();                  // slot 0, 0x802DC354
    virtual EzNode* Create();                           // slot 1, 0x802DC360
    virtual ~DebugMenu();                               // slot 2, 0x802CB8F4
    virtual BaseMenu* AddItem(const char* label);       // slot 19, 0x802CBCA0
    virtual BaseMenu* AddLabelItem(const char* label, const char* command);     // slot 20, 0x802CBCC0
    virtual BaseMenu* AddFunctionItem(const char* label, MenuFunction f);       // slot 22, 0x802CBD0C
    virtual BaseMenu* AddFunctionWithArgItem(const char* label, MenuArgFunction f, int arg);            // slot 23, 0x802CBD2C
    virtual BaseMenu* AddMethodItem(const char* label, MenuTarget* o, MenuMethod m);                    // slot 24, 0x802CBD4C
    virtual BaseMenu* AddMethodWithArgItem(const char* label, MenuTarget* o, MenuArgMethod m, int arg); // slot 25, 0x802CBD80
    virtual const char* GetColumnText(int i);           // slot 38, 0x802CC1D0
    virtual void FocusPrev();                           // slot 42, 0x802CB934
    virtual void FocusNext();                           // slot 43, 0x802CB960
    virtual void FocusParent();                         // slot 44, 0x802CB98C, or lowers the value
    virtual void FocusChild();                          // slot 45, 0x802CBAA0, or raises the value
    virtual void Confirm();                             // slot 46
    virtual void BaseMenu_v47();                        // slot 47, 0x802CBC38
    virtual void Hide();                                // slot 64, 0x802CBC6C
    virtual BaseMenu* DebugMenu_v65(const char* label, int callbackArg, MenuCallback f, int arg);       // slot 65, 0x802CBCE0, AddCallbackItem
    virtual DebugMenu* AddBoolItem(const char* label, S32* p);  // slot 66
    virtual DebugMenu* AddU8Item(const char* label, U8* p);     // slot 67
    virtual DebugMenu* AddS8Item(const char* label, S8* p);     // slot 68
    virtual DebugMenu* AddU16Item(const char* label, U16* p);   // slot 69
    virtual DebugMenu* AddS16Item(const char* label, S16* p);   // slot 70
    virtual DebugMenu* AddU32Item(const char* label, U32* p);   // slot 71
    virtual DebugMenu* AddS32Item(const char* label, S32* p);   // slot 72
    virtual DebugMenu* AddFloatItem(const char* label, F32* p); // slot 73
    virtual void BindBool(int column, S32* p);          // slot 74, 0x802CC074
    virtual void BindU8(int column, U8* p);             // slot 75, 0x802CC080
    virtual void BindS8(int column, S8* p);             // slot 76, 0x802CC08C
    virtual void BindU16(int column, U16* p);           // slot 77, 0x802CC098
    virtual void BindS16(int column, S16* p);           // slot 78, 0x802CC0A4
    virtual void BindU32(int column, U32* p);           // slot 79, 0x802CC0B0
    virtual void BindS32(int column, S32* p);           // slot 80, 0x802CC0BC
    virtual void BindFloat(int column, F32* p);         // slot 81, 0x802CC0C8
    virtual void SetValueText(int column, const char* s);       // slot 82, 0x802CC0D4, also writes the variable
};
SIZE_CHECK(DebugMenu, 0x4A4);
OFFSET_CHECK(DebugMenu, boolean, 0x464);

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

// ---- Building blocks of the graphical menus ----

// Picture with a text beside it, e.g. a pad button and what it does (descriptive name).
struct ButtonHint : MenuItem {
    enum LabelSide {
        kLabelRight = 0,
        kLabelLeft = 1,
        kLabelRightBottom = 2,              // aligned with the bottom of the icon
        kLabelLeftBottom = 3
    };

    S32 on;                                 // 0x19C, selects one of the two images
    S32 unk_1A0;
    S32 imageOn, imageOff;                  // 0x1A4
    MenuItem icon;                          // 0x1AC
    TextItem label;                         // 0x348
    Vec2f hintScale;                        // 0x534, used by ButtonHintBar, 0: 1
    S32 labelSide;                          // 0x53C, LabelSide
    // vtable 0x80388288

    ButtonHint();                                       // 0x802C8158
    virtual void DrawSelf();                            // slot 7, 0x802C8248
    virtual void Toggle();                              // slot 50, 0x802C82B4, changes on
    virtual float GetWidth();                           // slot 64, 0x802C82CC
    virtual float GetHeight();                          // slot 65, 0x802C8334
    virtual void UpdateSprites();                       // slot 88, 0x802C83CC
    virtual void SetHint(const char* text, void* textures, int imageOn, int imageOff);          // slot 101, 0x802C81E4
    virtual void TurnOn();                              // slot 102, 0x802C829C
    virtual void TurnOff();                             // slot 103, 0x802C82A8
    virtual int IsOn();                                 // slot 104, 0x802C82C4
    virtual void SetLabelSide(int side);                // slot 105, 0x802DC1D0
};
SIZE_CHECK(ButtonHint, 0x540);
OFFSET_CHECK(ButtonHint, icon, 0x1AC);
OFFSET_CHECK(ButtonHint, label, 0x348);

// Row of up to 12 button hints (descriptive name).
struct ButtonHintBar : MenuItem {
    enum { kHints = 12 };
    ButtonHint hints[kHints];               // 0x019C
    S32 stacked;                            // 0x409C, all hints are at the same place
    // vtable 0x80387B50

    ButtonHintBar();                                    // 0x802C898C
    virtual void UpdateSprites();                       // slot 88, 0x802C8EE8
    virtual void SetHint(U32 i, const char* text, void* textures, int image);   // slot 101, 0x802C8A1C
    virtual void ClearHint(U32 i);                      // slot 102, 0x802C8A7C
    virtual void ClearHints();                          // slot 103, 0x802C8ACC
    virtual void SetLabel(int i, const char* text);     // slot 104, 0x802C8B28
    virtual void SetIcon(U32 i, void* textures, int image);     // slot 105, 0x802C8B58
    virtual void SetIconSize(U32 i, float w, float h);  // slot 106, 0x802C8BA4
    virtual void SetLabelStyles(float height, float spacing, float justify);    // slot 107, 0x802C8BDC, of every hint
    virtual void SetLabelStyle(int i, float height, float spacing, float justify);              // slot 108, 0x802C8C60
    virtual void SetLabelColors(float r, float g, float b, float a);    // slot 109, 0x802C8CC8, of every hint
    virtual void SetLabelColor(int i, float r, float g, float b, float a);      // slot 110, 0x802C8D4C
    virtual void SetLabelAlpha(int i, float a);         // slot 111, 0x802C8DA4
    virtual void SetIconAlpha(int i, float a);          // slot 112, 0x802C8DD0
    virtual void SetLabelOffset(int i, float x, float y);       // slot 113, 0x802C8D78
    virtual void SetLabelShadows(int on, int alpha, int x, int y);      // slot 114, 0x802C8E84, of every hint
    virtual void SetHintOffset(int i, float x, float y);        // slot 115, 0x802C8E28
    virtual void SetHintScale(int i, float x, float y);         // slot 116, 0x802C8E6C
    virtual void SetIconColor(int i, float r, float g, float b, float a);       // slot 117, 0x802C8DFC
    virtual void SetStacked(int on);                    // slot 118, 0x802C8A14
};
SIZE_CHECK(ButtonHintBar, 0x40A0);
OFFSET_CHECK(ButtonHintBar, stacked, 0x409C);

// Vertical scroll bar (descriptive name).
struct ScrollBar : MenuItem {
    MenuItem track;                         // 0x19C
    MenuItem topCap;                        // 0x338
    MenuItem bottomCap;                     // 0x4D4
    MenuItem thumb;                         // 0x670
    S32 maxValue;                           // 0x80C
    S32 minValue;                           // 0x810
    S32 value;                              // 0x814
    S32 pageSize;                           // 0x818, size of the thumb in units of the value
    // vtable 0x80387F18

    ScrollBar();                                        // 0x802C8530
    virtual void DrawSelf();                            // slot 7, 0x802C87BC
    virtual void Setup(void* textures, int thumbImage, int topImage, int bottomImage, float x, float y, float w, float h, int trackImage);  // slot 101, 0x802C85E4
    virtual void SetRange(int minValue, int maxValue);  // slot 102, 0x802C8710
    virtual void SetPageSize(int n);                    // slot 103, 0x802C871C
    virtual void SetValue(int v);                       // slot 104, 0x802C8724
    virtual int GetValue();                             // slot 105, 0x802C8750
    virtual void AddValue(int d);                       // slot 106, 0x802C8758
    virtual void Layout();                              // slot 107, 0x802C8800
};
SIZE_CHECK(ScrollBar, 0x81C);
OFFSET_CHECK(ScrollBar, maxValue, 0x80C);

// Rectangle with a border of corner and edge pieces and a title (descriptive name).
struct WindowFrame : MenuItem {
    MenuItem back;                          // 0x019C
    MenuItem topLeft;                       // 0x0338
    MenuItem top[5];                        // 0x04D4
    MenuItem topRight;                      // 0x0CE0
    MenuItem right[5];                      // 0x0E7C
    MenuItem bottomRight;                   // 0x1688
    MenuItem bottom[5];                     // 0x1824
    MenuItem bottomLeft;                    // 0x2030
    MenuItem left[5];                       // 0x21CC
    MenuItem titleBar;                      // 0x29D8
    TextItem title;                         // 0x2B74
    Vec2f titlePivot;                       // 0x2D60, also the place in units of the size
    F32 edgeShiftX, edgeShiftY;             // 0x2D68
    // vtable 0x803885E8

    WindowFrame();                                      // 0x802D9A8C
    float GetBorderWidth();                             // 0x802DBEA0
    float GetBorderHeight();                            // 0x802DBF10
    float GetTitleBarHeight();                          // 0x802DBF80
    virtual ~WindowFrame();                             // slot 0, 0x802D9C94
    virtual void Reset();                               // slot 5, 0x802D9EFC
    virtual void UpdateSprites();                       // slot 88, 0x802DAA14
    virtual void ShowBack();                            // slot 101, 0x802D9E3C
    virtual void HideBack();                            // slot 102, 0x802D9E60
    virtual void SetTitle(float x, float y, const char* text);  // slot 103, 0x802D9E84
    virtual void WindowFrame_v104();                    // slot 104, 0x802D9ED4, empty
    virtual void HideTitleBar();                        // slot 105, 0x802D9ED8
    virtual void SetFrameTexture(void* textures, int image);    // slot 106, 0x802DA6DC, all parts
    virtual void SetBorderTexture(void* textures, int image);   // slot 107, 0x802DA898, corners and edges
};
SIZE_CHECK(WindowFrame, 0x2D70);
OFFSET_CHECK(WindowFrame, topRight, 0xCE0);
OFFSET_CHECK(WindowFrame, titleBar, 0x29D8);
OFFSET_CHECK(WindowFrame, title, 0x2B74);

// Object that MenuPanel::SetFrameAnimation hands the frame to.
struct FrameAnimation {
    virtual void Apply(WindowFrame* frame);             // slot 0
};

// Window that opens and closes with an animation (descriptive name; one of its functions is called BaseMenu__Transition).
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
// functions are called BaseMenu__AddItem_802CE8B8 and BaseMenu__SetMessage).
struct MenuList : MenuPanel {
    TextItem message;                       // 0x5C80
    ButtonHintBar hints;                    // 0x5E6C
    ScrollBar scrollBar;                    // 0x9F0C
    MenuItem highlight;                     // 0xA728, bar behind the selected entry
    MenuItem unk_A8C4;
    S32 unk_AA60;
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
    virtual void MenuList_v123();                       // slot 123, 0x802CEC00, same as OnCancel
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
    virtual void SetCallbackArg(void* arg);             // slot 136, 0x802DC45C, stores userData
    virtual void* GetCallbackArg();                     // slot 137, 0x802DC468, returns userData
    virtual void SelectFirst();                         // slot 138, 0x802CEE4C
    virtual void SelectNext();                          // slot 139, 0x802CEEB8
    virtual void SelectPrev();                          // slot 140, 0x802CEF4C
    virtual void SelectLast();                          // slot 141, 0x802CF02C
    virtual void SetCallback(void (*f)(int id, void* arg), int arg);    // slot 142, 0x802CF0D8, arg is passed on to f
    virtual void SelectItem(int id);                    // slot 143, 0x802CF0E8
    virtual int GetSelectedId();                        // slot 144, 0x802CF198, 0: none
    virtual void MenuList_v145(int v);                  // slot 145, 0x802CF1B4, sets unk_AA60
    virtual int MenuList_v146();                        // slot 146, 0x802CF1C0, returns unk_AA60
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
    virtual void MenuList_v162();                       // slot 162, 0x802D04A8, after a selection was left, calls slot 163
    virtual void MenuList_v163();                       // slot 163, 0x802D04DC, empty
};
SIZE_CHECK(MenuList, 0xAB0C);
OFFSET_CHECK(MenuList, hints, 0x5E6C);
OFFSET_CHECK(MenuList, scrollBar, 0x9F0C);
OFFSET_CHECK(MenuList, choice, 0xAA64);
OFFSET_CHECK(MenuList, selected, 0xAA84);
OFFSET_CHECK(MenuList, showHighlight, 0xAAB4);
OFFSET_CHECK(MenuList, entryHeight, 0xAAD4);
OFFSET_CHECK(MenuList, callback, 0xAAF8);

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
    MenuItem unk_5C90;
    ButtonHint unk_5E2C;
    ButtonHint unk_636C;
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
OFFSET_CHECK(ItemSelector, unk_5E2C, 0x5E2C);
OFFSET_CHECK(ItemSelector, horizontal, 0x6A48);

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

// Page of the on-screen display: a message, a meter, three icons with counts and a caption (descriptive name).
struct MenuPage : MenuItem {
    TextItem message;                       // 0x019C
    MenuItem meterFrame;                    // 0x0388
    MenuItem meterBar;                      // 0x0524
    MenuItem meterIcon;                     // 0x06C0
    MenuItem icon0, icon1, icon2;           // 0x085C
    TextItem count0, count1, count2;        // 0x0D30
    TextItem caption;                       // 0x12F4
    MenuPage* nextPage;                     // 0x14E0, list lbl_80404F60
    void* textures;                         // 0x14E4, texture database
    // vtable 0x8036EF50

    MenuPage();                                         // 0x8005F8B4
    virtual ~MenuPage();                                // slot 0, 0x8005F980
    virtual void Setup();                               // slot 101, 0x8005FAE0
    virtual void MenuPage_v102();                       // slot 102, 0x8005FC1C, calls ReleaseTextures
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
    virtual void MenuPage_v116();                       // slot 116, 0x80060A18, empty
    virtual void MenuPage_v117();                       // slot 117, 0x80060A1C, empty
    virtual void MenuPage_v118();                       // slot 118, 0x80060A20, empty
    virtual void MenuPage_v119();                       // slot 119, 0x80060A24, empty
    virtual void MenuPage_v120();                       // slot 120, 0x80060A28, empty
    virtual void MenuPage_v121();                       // slot 121, 0x80060A2C, empty
    virtual void MenuPage_v122();                       // slot 122, 0x80060A30, empty
    virtual void MenuPage_v123();                       // slot 123, 0x80060A34, empty
    virtual void ShowMessage(const char* text, float x, float y);       // slot 124, 0x8005FC50
    virtual void HideMessage();                         // slot 125, 0x8005FE2C, fades out
};
OFFSET_CHECK(MenuPage, icon0, 0x85C);
OFFSET_CHECK(MenuPage, caption, 0x12F4);
OFFSET_CHECK(MenuPage, textures, 0x14E4);

// Title screen with the "Press START" text (descriptive name).
struct TitleScreen : MenuPage {
    S32 unk_14E8;
    F32 fadeTime;                           // 0x14EC, after START, -1: not running
    MenuItem logo;                          // 0x14F0
    TextItem pressStart;                    // 0x168C
    // vtable 0x8036EB30

    virtual void Clear();                               // slot 3, 0x8005F878
    virtual void Update();                              // slot 99, 0x8005F7C0
    virtual void Setup();                               // slot 101, 0x8005F440
    virtual void MenuPage_v116();                       // slot 116, 0x8005F89C, empty
    virtual void MenuPage_v117();                       // slot 117, 0x8005F8A0, empty
    virtual void MenuPage_v120();                       // slot 120, 0x8005F8A4, empty
    virtual void MenuPage_v121();                       // slot 121, 0x8005F8A8, empty
    virtual void TitleScreen_v126();                    // slot 126, 0x8005F700, to the main menu, or back to the start
    virtual void TitleScreen_v127();                    // slot 127, 0x8005F79C
    virtual void ShowTitle();                           // slot 128, 0x8005F4BC, loads shell\titlescr.dbl
    virtual void FadeOut();                             // slot 129, 0x8005F654
};
SIZE_CHECK(TitleScreen, 0x1878);
OFFSET_CHECK(TitleScreen, logo, 0x14F0);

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
    MenuItem unk_3484;                      // shown with a card, but it never gets an image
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
    int UpdateMessage();                                // 0x80062A14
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
    virtual int AlchemyCardMenu_v108();                 // slot 108, 0x80063104, returns 0
    virtual void OnUp();                                // slot 109, 0x8006340C
    virtual void OnDown();                              // slot 110, 0x80063500
    virtual void OnLeft();                              // slot 111, 0x800635DC
    virtual void OnRight();                             // slot 112, 0x80063650
    virtual void AlchemyCardMenu_v113();                // slot 113, 0x800636C4, empty
    virtual void OnBack();                              // slot 114, 0x800636C8
    virtual void OnSelect();                            // slot 115, 0x80063924
    virtual void OnHelp();                              // slot 116, 0x800637C0
    virtual void PrevCard();                            // slot 117, 0x8006310C
    virtual void NextCard();                            // slot 118, 0x800631E0
    virtual void AlchemyCardMenu_v119();                // slot 119, 0x8006338C, empty
    virtual void AlchemyCardMenu_v120();                // slot 120, 0x80063390, empty
    virtual void AlchemyCardMenu_v121();                // slot 121, 0x80063394, empty
    virtual void AlchemyCardMenu_v122();                // slot 122, 0x80063398, empty
};
SIZE_CHECK(AlchemyCardMenu, 0x4218);
OFFSET_CHECK(AlchemyCardMenu, ownedIcon0, 0x1C8);
OFFSET_CHECK(AlchemyCardMenu, cardName, 0x16F8);
OFFSET_CHECK(AlchemyCardMenu, background, 0x2940);
OFFSET_CHECK(AlchemyCardMenu, messageBack, 0x3E88);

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
    kStartWithoutSave = 0x128,              // no save slot was chosen for the new adventure
    kShowLoadMenu = 0x129,                  // choose the save slot again
    kStartCardFull = 0x16A,                 // like kStartWithoutSave, also sets lbl_80404E84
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
    S32 cardFormatted;                      // 0x46648
    S32 cardStatus;                         // 0x4664C
    S32 unk_46650;
    MemoryCardMenu* nextMenu;               // 0x46654, list lbl_80404E9C
    void* textures;                         // 0x46658, texture database
    Task* task;                             // 0x4665C, null while no action runs
    Action action;                          // 0x46660, what the task runs
    // vtable 0x803715E8

    MemoryCardMenu();                                   // 0x80043BDC
    virtual ~MemoryCardMenu();                          // slot 0, 0x80043D10
    virtual void Update();                              // slot 99, 0x8004577C
    virtual void Setup();                               // slot 101, 0x80043F4C
    virtual void StartFirstAction();                    // slot 102, 0x80044040, slot 142
    virtual void AskFormat();                           // slot 103, 0x80044090
    virtual void StartFormat();                         // slot 104, 0x8004431C
    virtual void AskDelete();                           // slot 105, 0x80044ED8
    virtual void LoadTextures(const char* name);        // slot 106, 0x8004436C
    virtual void ReleaseTextures();                     // slot 107, 0x800443C8
    virtual void* GetTextures();                        // slot 108, 0x800443D8
    virtual void MemoryCardMenu_v109();                 // slot 109, 0x800443E4, empty
    virtual void ShowCardStatus(int status);            // slot 110, 0x800443E8
    virtual void MemoryCardMenu_v111();                 // slot 111, 0x80044738, shows CARD_IO_ERROR; its callers pass the error of MemoryCard::Format
    virtual void MemoryCardMenu_v112(int status);       // slot 112, 0x80044770, calls ShowCardStatus
    virtual void SetupCardStatus(int status);           // slot 113, 0x80049B68, text and entries of errorList
    virtual void ShowAccessing();                       // slot 114, 0x800447A4
    virtual void ShowStatus(const char* title, const char* text);       // slot 115, 0x80044984
    virtual void SetSaveSlot(int i);                    // slot 116, 0x80044BAC
    virtual int GetSaveSlot();                          // slot 117, 0x80044BBC
    virtual void MemoryCardMenu_v118();                 // slot 118, 0x80044BCC, calls slot 140
    virtual void MemoryCardMenu_v119();                 // slot 119, 0x80044B84, reads the save file
    virtual void ClearSaveSlot();                       // slot 120, 0x80044C00, makes the current slot valid and writes the save file
    virtual void StartAction(Action a);                 // slot 121, 0x80045688, null: slot 142
    virtual void StopTask();                            // slot 122, 0x8004573C
    virtual void Leave();                               // slot 123, 0x80044C60, also for the cancel button
    virtual void MemoryCardMenu_v124();                 // slot 124, 0x80044D14, kContinueWithoutSave
    virtual void Retry();                               // slot 125, 0x80044D88, kRetry
    virtual void MemoryCardMenu_v126();                 // slot 126, 0x80044DF4, kAskFormat, calls AskFormat
    virtual void ConfirmFormat();                       // slot 127, 0x80044E28, kConfirmFormat
    virtual void RefuseFormat();                        // slot 128, 0x80044E80, kRefuseFormat
    virtual void HardReset();                           // slot 129, 0x800451E4, kManageCard
    virtual void MemoryCardMenu_v130();                 // slot 130, 0x800451B0, kAskDeleteFile, calls AskDelete
    virtual void ConfirmDelete();                       // slot 131, 0x80045514, kConfirmDelete
    virtual void RefuseDelete();                        // slot 132, 0x80045588, kRefuseDelete
    virtual void ConfirmOverwrite();                    // slot 133, 0x80045214, kConfirmOverwrite
    virtual void RefuseOverwrite();                     // slot 134, 0x800452AC, kRefuseOverwrite
    virtual void ConfirmNewSave();                      // slot 135, 0x80045304, kConfirmNewSave
    virtual void MemoryCardMenu_v136();                 // slot 136, 0x8004542C, kBackToPauseMenu
    virtual void MemoryCardMenu_v137();                 // slot 137, 0x800454A0, kBackToPauseMenu2
    virtual void StartGameAction();                     // slot 138, 0x800455E0, a game was picked, slot 144
    virtual void PickNewGame();                         // slot 139, 0x80045630, kNewGame
    virtual void MemoryCardMenu_v140();                 // slot 140, 0x80045680, empty, another game has the focus
    virtual void MemoryCardMenu_v141();                 // slot 141, 0x80045684, empty
    virtual void MemoryCardMenu_v142();                 // slot 142, 0x80045DC4, empty, first action of the task
    virtual void FormatCard();                          // slot 143, 0x80045DC8, task action
    virtual void MemoryCardMenu_v144();                 // slot 144, 0x80045F98, empty, task action for the picked game
    virtual void DeleteGame();                          // slot 145, 0x80045F9C, task action
    virtual void DeleteGameFile();                      // slot 146, 0x800461A0, task action
    virtual void MemoryCardMenu_v147();                 // slot 147, 0x80045F90, empty
    virtual void MemoryCardMenu_v148();                 // slot 148, 0x80045F94, empty
    virtual void ShowGames();                           // slot 149, 0x80045394, kShowGames
};
SIZE_CHECK(MemoryCardMenu, 0x46668);
OFFSET_CHECK(MemoryCardMenu, errorList, 0xC8F4);
OFFSET_CHECK(MemoryCardMenu, confirmList, 0x3B7B0);
OFFSET_CHECK(MemoryCardMenu, nextMenu, 0x46654);
OFFSET_CHECK(MemoryCardMenu, action, 0x46660);

// Checks the memory card when the game starts (descriptive name).
struct MemoryCardBootCheck : MemoryCardMenu {
    MenuItem background;                    // 0x46668
    TextItem title;                         // 0x46804
    S32 done;                               // 0x469F0
    // vtable 0x80370790

    virtual void Setup();                               // slot 101, 0x80048DC0
    virtual void SetupCardStatus(int status);           // slot 113, 0x8004952C
    virtual void Leave();                               // slot 123, 0x800494DC, starts Finish
    virtual void MemoryCardMenu_v124();                 // slot 124, 0x8004948C, starts Finish
    virtual void MemoryCardMenu_v142();                 // slot 142, 0x80048F9C, checks the card
    virtual void FormatCard();                          // slot 143, 0x800492E8
    virtual void Finish();                              // slot 150, 0x80049440, task action
    virtual int MemoryCardBootCheck_v151(int v);        // slot 151, 0x80049B60, returns v
};
OFFSET_CHECK(MemoryCardBootCheck, done, 0x469F0);

// Screen for saving a game (descriptive name).
struct SaveGameMenu : MemoryCardMenu {
    char unk_46668[0x88];
    // vtable 0x80370C60

    virtual void Leave();                               // slot 123, 0x80048890
    virtual void MemoryCardMenu_v140();                 // slot 140, 0x8004891C, shows the description of the game
    virtual void MemoryCardMenu_v142();                 // slot 142, 0x80047B48
    virtual void MemoryCardMenu_v144();                 // slot 144, 0x80048440, asks before saving
    virtual void MemoryCardMenu_v147();                 // slot 147, 0x80047EC0
    virtual void ShowSaveError(int error);              // slot 150, 0x80048D04
};
SIZE_CHECK(SaveGameMenu, 0x466F0);

// Screen for loading a game, and for choosing the save slot of a new one (descriptive name).
struct LoadGameMenu : MemoryCardMenu {
    MenuList unk_46668;
    MenuList unk_51174;
    char unk_5BC80[0x84];
    // vtable 0x80371128

    virtual void SetupCardStatus(int status);           // slot 113, 0x80046824
    virtual void Leave();                               // slot 123, 0x80047658
    virtual void MemoryCardMenu_v140();                 // slot 140, 0x800476C8
    virtual void MemoryCardMenu_v142();                 // slot 142, 0x80046F68, reads the save slots
    virtual void MemoryCardMenu_v144();                 // slot 144, 0x800471C8, loads the picked game
    virtual void MemoryCardMenu_v148();                 // slot 148, 0x800473D4, loads and reports success
};
SIZE_CHECK(LoadGameMenu, 0x5BD04);

// MenuList with a vtable of its own but no new functions (descriptive name).
struct PauseMenuList : MenuList {           // vtable 0x8036FEC8
};
SIZE_CHECK(PauseMenuList, 0xAB0C);

// The screen of a level: pause menu, message boxes, health display, warp dialog, hints (descriptive name).
struct PauseMenu : MenuScreen {
    typedef void (*ResultFunction)(int id, void* arg);

    void* textures;                         // 0x0019C, texture database of the menus
    S32 unk_1A0[2];
    void* hudTextures;                      // 0x001A8, texture database of the display
    MenuItem tint;                          // 0x001AC, over the whole screen
    ItemSelector unk_348;
    MenuList shopList;                      // 0x06DA4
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
    MessagePanel unk_2B8F8;
    AudioOptionsMenu audioOptions;          // 0x31CA4
    ControlInfoMenu controlInfo;            // 0x4BE8C
    MenuList messageBox;                    // 0x61F28
    MenuItem unk_6CA34;
    MenuItem unk_6CBD0;
    MenuItem errorBackdrop;                 // 0x6CD6C, black screen behind the message about a disc error
    TitleScreen* titleScreen;               // 0x6CF08, only in LEVEL_INTRO
    S32 unk_6CF0C;
    S32 unk_6CF10;
    S32 statusShown;                        // 0x6CF14, health and item are shown until holdTime is over
    S32 statusExpired;                      // 0x6CF18, holdTime is over: the next item icon is not shown
    S32 levelEnded;                         // 0x6CF1C, the pause menu is the menu at the end of the level
    S32 unk_6CF20;
    S32 warpHeld;                           // 0x6CF24
    S32 messageOpen;                        // 0x6CF28, the game does not take input
    S32 messageAnswered;                    // 0x6CF2C
    S32 templeMessageOpen;                  // 0x6CF30, messageBox shows a message of the Dinky Temple, which Y closes
    S32 ignoreSelect;                       // 0x6CF34, the next press of the select button is ignored
    TextItem unk_6CF38;
    TextItem objectiveText;                 // 0x6D124, "Objective Completed"
    TextItem bonusText;                     // 0x6D310, "Bonus Feature Unlocked"
    TextItem unk_6D4FC;
    TextPanel warpDialog;                   // 0x6D6E8
    PersistentEntry** warps;                // 0x757C8, "warp" records of the unlocked destinations, owned
    S32 warpCount;                          // 0x757CC
    S32 warpIndex;                          // 0x757D0, the chosen one
    PersistentEntry* warpHere;              // 0x757D4, record of the shrine at which the dialog was opened, or null
    MenuList hintBox;                       // 0x757D8
    MenuList unk_802E4;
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
    virtual void PauseMenu_v107();                      // slot 107, 0x8005DB80, empty
    virtual void PauseMenu_v108();                      // slot 108, 0x8005DB08, empty
    virtual void PauseMenu_v109();                      // slot 109, 0x8005DB0C, empty
    virtual void BuildPauseMenu();                      // slot 110, 0x8005DB84
    virtual void OpenChoice(const char* title, const char* item1, const char* item2, int id1, int id2, ResultFunction f, void* arg);        // slot 111, 0x8005C8B0, null arg: this screen
    virtual void OpenMessage(const char* title, const char* text, const char* item1, const char* item2, int id1, int id2, ResultFunction f, void* arg, int selectFirst);    // slot 112, 0x8005C738
    virtual void CloseMessage();                        // slot 113, 0x8005CB90
    virtual void PollInput();                           // slot 114, 0x8005B448
    virtual void ShowAutosaveDisabled();                // slot 115, 0x8005B1D4
    virtual void CloseShopList();                       // slot 116, 0x800587E8
    virtual void OpenPauseList();                       // slot 117, 0x8005CAEC
    virtual void ClosePauseList();                      // slot 118, 0x8005CB5C
    virtual void UpdateResults();                       // slot 119, 0x8005A264
    virtual void PauseMenu_v120();                      // slot 120, 0x8005AEAC, calls UpdateResults
    virtual void ResetResults();                        // slot 121, 0x8005AEF8
    virtual void ShowHealth(int force);                 // slot 122, 0x8005A4CC
    virtual void ShowRecord();                          // slot 123, 0x8005AC80
    virtual void HideRecord();                          // slot 124, 0x8005AE7C
    virtual void ShowObjectiveCompleted();              // slot 125, 0x8005AF44
    virtual void ShowBonusUnlocked();                   // slot 126, 0x8005B08C
    virtual void OnResult(int id);                      // slot 127, 0x8005CC24, entry of any of the lists
};
SIZE_CHECK(PauseMenu, 0x8AE04);
OFFSET_CHECK(PauseMenu, shopList, 0x6DA4);
OFFSET_CHECK(PauseMenu, optionsList, 0x1C558);
OFFSET_CHECK(PauseMenu, alchemy, 0x276E0);
OFFSET_CHECK(PauseMenu, audioOptions, 0x31CA4);
OFFSET_CHECK(PauseMenu, messageBox, 0x61F28);
OFFSET_CHECK(PauseMenu, titleScreen, 0x6CF08);
OFFSET_CHECK(PauseMenu, messageOpen, 0x6CF28);
OFFSET_CHECK(PauseMenu, warps, 0x757C8);
OFFSET_CHECK(PauseMenu, repeatUp, 0x8ADF0);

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
    S32 logStart;                           // 0x6B00, index of the oldest line, which is at the top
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
    virtual void DebugOverlay_v103();                   // slot 103, 0x80059DE8, toggles with slot 104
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

// Display with a two-part bar, hints, a window, sprites and texts; nothing creates it (descriptive name).
struct UnusedStatusScreen : MenuItem {
    ButtonHintBar hints;                    // 0x019C
    WindowFrame frame;                      // 0x423C
    MenuItem sprites[16];                   // 0x6FAC, 0 and 1 are the two parts of the bar
    TextItem texts[11];                     // 0x896C
    // vtable 0x803703F8

    virtual void Reset();                               // slot 5, 0x8017D588
    virtual void DrawSelf();                            // slot 7, 0x8017D638
    virtual void MenuItem_v94();                        // slot 94, 0x8017D840
};
SIZE_CHECK(UnusedStatusScreen, 0x9E90);
OFFSET_CHECK(UnusedStatusScreen, sprites, 0x6FAC);
OFFSET_CHECK(UnusedStatusScreen, texts, 0x896C);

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
    virtual void MainMenuList_v103();                   // slot 103, 0x8003D8B4, calls DeleteItems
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

// Base of the full-screen menus that are not menu items (the name comes from the functions DebugTextPager__*).
struct DebugTextPager {
    S32 visible;                            // 0x0
    void* textures;                         // 0x4, texture database
    // vtable pointer at 0x8, vtable 0x803855A8

    DebugTextPager();                                   // 0x802D96B4
    virtual ~DebugTextPager();                          // slot 0, 0x802D96D0
    virtual void Setup();                               // slot 1, 0x802D971C, empty
    virtual int LoadResource(const char* name);         // slot 2
    virtual void ReleaseResource();                     // slot 3, 0x802D9788
    virtual void* GetResource();                        // slot 4, 0x802D9794
    virtual void RefreshTexture();                      // slot 5, runs every frame, calls PollInput while visible
    virtual void PollInput();                           // slot 6, 0x802D97FC, empty
    virtual void Show();                                // slot 7, 0x802D9814
    virtual void Hide();                                // slot 8, 0x802D9850
    virtual int IsVisible();                            // slot 9, 0x802D9800
    virtual int IsHidden();                             // slot 10, 0x802D9808
    virtual void OnStickUp();                           // slot 11, 0x802D988C, calls OnUp
    virtual void OnStickDown();                         // slot 12, 0x802D98C0, calls OnDown
    virtual void OnStickLeft();                         // slot 13, 0x802D98F4, calls OnLeft
    virtual void OnStickRight();                        // slot 14, 0x802D9928, calls OnRight
    virtual void DebugTextPager_v15();                  // slot 15, 0x802D995C, Y, calls OnCancel
    virtual void DebugTextPager_v16();                  // slot 16, 0x802D9990, X, empty
    virtual void DebugTextPager_v17();                  // slot 17, 0x802D9994, B, calls OnCancel
    virtual void DebugTextPager_v18();                  // slot 18, 0x802D99C8, A, calls OnSelect
    virtual void DebugTextPager_v19();                  // slot 19, 0x802D99FC, START, calls slot 27
    virtual void DebugTextPager_v20();                  // slot 20, 0x802D9A30, kPadKeySelect, calls slot 28
    virtual void OnUp();                                // slot 21, 0x802D9A64, empty
    virtual void OnDown();                              // slot 22, 0x802D9A68, empty
    virtual void OnLeft();                              // slot 23, 0x802D9A6C, empty
    virtual void OnRight();                             // slot 24, 0x802D9A70, empty
    virtual void OnSelect();                            // slot 25, 0x802D9A74, empty
    virtual void OnCancel();                            // slot 26, 0x802D9A78, empty
    virtual void DebugTextPager_v27();                  // slot 27, 0x802D9A7C, empty
    virtual void DebugTextPager_v28();                  // slot 28, 0x802D9A80, empty
    virtual void OnShow();                              // slot 29, 0x802D9A84, empty
    virtual void OnHide();                              // slot 30, 0x802D9A88, empty
};
SIZE_CHECK(DebugTextPager, 0xC);

// Main menu without its contents (descriptive name).
struct MainMenuBase : DebugTextPager {
    S32 inputDelay;                         // 0x0000C, updates until the next input
    MainMenuList list;                      // 0x00010
    ButtonHintBar hints;                    // 0x001B8
    AudioOptionsMenu audioOptions;          // 0x04258
    ControlInfoMenu controlInfo;            // 0x1E440
    S32 player;                             // 0x344DC, whose pad is read
    S32 playerCount;                        // 0x344E0
    // vtable 0x80372148

    MainMenuBase();                                     // 0x8003DCC8
    virtual void RefreshTexture();                      // slot 5, 0x8003E428, also draws the list and the hints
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
    virtual void MainMenuBase_v36();                    // slot 36, 0x8003E6D0, empty, after OnItemDeselected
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
    virtual void RefreshTexture();                      // slot 5, 0x800409D8
    virtual void OnUp();                                // slot 21, 0x800416B8
    virtual void OnDown();                              // slot 22, 0x8004159C
    virtual void OnLeft();                              // slot 23, 0x80041020
    virtual void OnRight();                             // slot 24, 0x80040AEC
    virtual void OnSelect();                            // slot 25, 0x8004246C
    virtual void OnCancel();                            // slot 26, 0x80040A18
    virtual void OnItemSelected();                      // slot 34, 0x80042590
    virtual void OnItemDeselected();                    // slot 35, 0x80042C10
    virtual void MainMenuBase_v36();                    // slot 36, 0x80042E40, empty
    virtual void MainMenu_v37(int id);                  // slot 37, 0x800417CC, calls Choose
    virtual void PlayMovie(const char* name);           // slot 38, 0x800419A8
    virtual int MainMenu_v39();                         // slot 39, 0x80041800
    virtual int MainMenu_v40();                         // slot 40, 0x800418C4
    virtual void Choose(int id);                        // slot 41, 0x80041AE8
    virtual void LayoutItems();                         // slot 42, 0x80042E44
};
SIZE_CHECK(MainMenu, 0x34E8C);
OFFSET_CHECK(MainMenu, cursor, 0x34CF0);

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
struct HudExtraGauge {
    MenuItem* sprite;                       // 0x00
    F32 height;                             // 0x04
    S32 used;                               // 0x08, the sprite exists
    S32 unk_0C;
    S32 visible;                            // 0x10
    F32 cost;                               // 0x14, juju that the attack of the guise needs
};
SIZE_CHECK(HudExtraGauge, 0x18);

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
    EffectHandle* digits[2][4];             // 0x658, cells below the meters of the players
    TextItem title;                         // 0x678
    TextItem subtitle;                      // 0x864
    S32 cellCounts[2];                      // 0xA50
    S32 cellKinds[2];                       // 0xA58, image of the cells

    DinkMeters();                                       // 0x800F04F4
    ~DinkMeters();                                      // 0x800F09C4
};
SIZE_CHECK(DinkMeters, 0xA60);
OFFSET_CHECK(DinkMeters, title, 0x678);

// Element of the display of the Dinky games, in the list lbl_803A14E4 (descriptive name). The
// destructor is inline in the original.
struct DinkyHudElement {
    S32 modal;                              // 0x0, stops the game
    S32 slot;                               // 0x4, index in the list
    S32 finished;                           // 0x8, the list deletes the element
    // vtable pointer at 0xC, vtable 0x8036A328

    virtual ~DinkyHudElement();                         // slot 0, 0x80183224
    virtual void Update() = 0;                          // slot 1
};
SIZE_CHECK(DinkyHudElement, 0x10);

// Base of the elements with a running time (descriptive name).
struct DinkyTimer : DinkyHudElement {
    S32 running;                            // 0x10
    virtual void Start();                               // slot 2, 0x80183258
    virtual void Stop();                                // slot 3, 0x80183264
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

// Menu before a Dinky game; its items are in the DinkyMenu.
struct DinkyStartUpMenu : DinkyHudElement {     // vtable 0x8036A2D0
    S32 menu;                               // 0x10, which one

    DinkyStartUpMenu(int menu, int modal);              // 0x800EE504
    virtual ~DinkyStartUpMenu();                        // slot 0, 0x800EE568
    virtual void Update();                              // slot 1, 0x800EE5C8
};
SIZE_CHECK(DinkyStartUpMenu, 0x14);

// Time limit, ticks every second and sends message 0x800CE at the end.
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

// Text that is hidden after some time.
struct DinkyMessage : DinkyHudElement {     // vtable 0x8036A240
    TextItem* text;                         // 0x10
    F32 time;                               // 0x14, seconds left

    DinkyMessage(const char* text, int x, int y, int color, float scale, float time);   // 0x800EF000
    virtual ~DinkyMessage();                            // slot 0, 0x800EF1A8
    virtual void Update();                              // slot 1, 0x800EF224
};
SIZE_CHECK(DinkyMessage, 0x18);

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
    MenuItem* listBack;                     // 0xB8, picture of the controller
    MenuItem* back;                         // 0xBC
    TextItem* text1;                        // 0xC0
    TextItem* text2;                        // 0xC4
};
SIZE_CHECK(DinkyMenu, 0xC8);

extern "C" {
extern BaseMenu* lbl_80405928;              // the entry whose action runs
extern S32 lbl_8040592C;                    // bytes used by GameMenu objects
extern DebugMenu* lbl_80405930;             // the first DebugMenu
extern MenuPage* lbl_80404F60;              // list of the pages
extern MemoryCardMenu* lbl_80404E9C;        // list of the memory card menus
extern S32 lbl_80404E94;                    // the card was just formatted: the menus cannot be left
extern S32 lbl_80404E84;                    // the player went on without a save because the card is full
extern S32 lbl_80404E98;                    // the menus take input
extern S32 lbl_80405C38;                    // an entry of the main menu was chosen and waits for the delay
extern F32 lbl_80405C34;                    // seconds until the chosen entry acts
extern void* lbl_80404EA0;                  // texture database fluff\inventoryicons_gcn.dbl
extern void* lbl_80404EA4;                  // that of the board or the catapult: snowsprites_GCN.dbl, catapultsprites.dbl
extern HudMeter* lbl_80390DDC[];            // enemy health bars of the scripts
extern HudSpriteSet lbl_803BF7B8[2];        // per player
extern HudBar lbl_803BF7E8[2];
extern HudGauge lbl_803C6B10[2];
extern HudExtraGauge lbl_803C6B58;
extern DinkMeters* gDinkMeters;
extern DinkyHudElement* lbl_803A14E4[10];
extern S32 lbl_804050E4;                    // a DinkyStartUpMenu is up
extern S32 lbl_804050E8;                    // a modal element is up
extern F32 lbl_8040641C[2];                 // scores by player
}

#endif
#endif
