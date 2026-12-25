#ifndef GAME_TEXT_MENU_H
#define GAME_TEXT_MENU_H

#include "port/types.h"
#include "game/check.h"
#include "game/text.h"

// Tree nodes and the text menus built on them. The inline functions with the names of the classes are in
// game/inline/menu.h.
#ifndef TAK2_HOST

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
    virtual BaseMenu* AddCommandItem(const char* label, const char* command);     // slot 20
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
    virtual void SetMethodWithArg(MenuTarget* o, MenuArgMethod m, int arg); // slot 31, 0x802C9AC0, does not store the argument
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
    virtual void Cancel();                        // slot 47, 0x802CA1D8, calls FocusParent
    virtual void Start();                               // slot 48, 0x802CA20C, empty; by its place the START button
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
    virtual BaseMenu* AddCommandItem(const char* label, const char* command);     // slot 20, 0x802CBCC0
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
    virtual void Cancel();                        // slot 47, 0x802CBC38
    virtual void Hide();                                // slot 64, 0x802CBC6C
    virtual BaseMenu* AddCallbackItem(const char* label, int callbackArg, MenuCallback f, int arg);       // slot 65, 0x802CBCE0, AddCallbackItem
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

#endif
#endif
