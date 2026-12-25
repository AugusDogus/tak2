#ifndef GAME_WIDGETS_H
#define GAME_WIDGETS_H

#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/text.h"

// The building blocks of the graphical menus. A class whose destructor is not declared has the one that the compiler
// generates.
#ifndef TAK2_HOST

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
    virtual void ShowTitleBar();                    // slot 104, 0x802D9ED4, empty
    virtual void HideTitleBar();                        // slot 105, 0x802D9ED8
    virtual void SetFrameTexture(void* textures, int image);    // slot 106, 0x802DA6DC, all parts
    virtual void SetBorderTexture(void* textures, int image);   // slot 107, 0x802DA898, corners and edges
};
SIZE_CHECK(WindowFrame, 0x2D70);
OFFSET_CHECK(WindowFrame, topRight, 0xCE0);
OFFSET_CHECK(WindowFrame, titleBar, 0x29D8);
OFFSET_CHECK(WindowFrame, title, 0x2B74);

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
    virtual void SetLabelSide(int side) { labelSide = side; }                // slot 105, 0x802DC1D0
};
SIZE_CHECK(ButtonHint, 0x540);
OFFSET_CHECK(ButtonHint, icon, 0x1AC);
OFFSET_CHECK(ButtonHint, label, 0x348);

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

#endif
#endif
