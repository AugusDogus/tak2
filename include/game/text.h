#ifndef GAME_TEXT_H
#define GAME_TEXT_H

#include "port/types.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/check.h"

// The 2D user interface library: value animators, the sprite item that every menu widget derives
// from, fonts and text items. Menus and the on-screen display built on it are in game/menu.h.
#ifndef TAK2_HOST

struct TextureSet;      // the image table of a texture database
struct MenuItem;

// The bits of a float. The menus use them to test for zero and to compare lengths, which are never negative.
static inline int FloatBits(float f)
{
    union { float f; int i; } u;
    u.f = f;
    return u.i;
}

// ---- Value animators ----

// Key of a UiAnimator (name as in dbzsagas-decomp, a game with the same engine).
struct UiKeyframe {
    UiKeyframe* prev;
    UiKeyframe* next;
    F32 time;
    F32 value;

    UiKeyframe(float time, float value);        // 0x802C6838
    ~UiKeyframe();                              // 0x802C6850, takes the key out of its list
};
SIZE_CHECK(UiKeyframe, 0x10);

// Flag bits of UiAnimator::flags
enum UiAnimatorFlags {
    kUiAnimRunning = 1,
    kUiAnimLoop = 2,
    kUiAnimInterpolate = 4,     // off: the value steps from key to key
    kUiAnimSmooth = 0x10,       // t * t * (3 - 2 * t)
    kUiAnimEaseIn = 0x20,       // t * t
    kUiAnimEaseOut = 0x40       // 1 - (1 - t) * (1 - t)
};

// Keyframed float that is written to a bound variable (name as in dbzsagas-decomp).
struct UiAnimator {
    F32 value;                  // current value
    F32 time;
    F32 loopStart;              // time added after a loop wraps
    F32 lastKeyTime;            // 0x0C, time of the key set last, base of AppendKey
    U8 flags;                   // 0x10, UiAnimatorFlags
    char unk_11;
    S8 unusedByte;              // 0x12, only SetUnusedByte and GetUnusedByte touch it
    S8 layer;                   // 0x13, animators below the global layer do not run
    UiKeyframe* from;           // 0x14, keys around the current time
    UiKeyframe* to;
    UiAnimator* nextRunning;    // 0x1C
    UiKeyframe* keys;           // 0x20
    F32* target;                // 0x24, may be null
    S32* intTarget;             // 0x28, may be null
    // vtable pointer at 0x2C, vtable 0x80389918

    UiAnimator();                                               // 0x802C68A4
    virtual ~UiAnimator();                                      // slot 0, 0x802C68FC
    virtual void Reset();                                       // slot 1
    virtual void Update(float dt);                              // slot 2
    virtual void SetTarget(F32* p);                             // slot 3, 0x802C6C60
    virtual void SetIntTarget(S32* p);                          // slot 4, 0x802C6C68
    virtual void SetLayer(int n);                               // slot 5, 0x802C6C70
    virtual int GetLayer();                                     // slot 6, 0x802C6C78
    virtual void SetUnusedByte(int n);                          // slot 7, 0x802C6C84, sets unusedByte
    virtual int GetUnusedByte();                                // slot 8, 0x802C6C8C, returns unusedByte
    virtual UiKeyframe* FindOrInsertKey(float t);               // slot 9
    virtual void SetKey(float t, float v);                      // slot 10, 0x802C6DA8
    virtual void SetHoldRange(float t0, float t1, float v);     // slot 11
    virtual void AppendKey(float dt, float v);                  // slot 12
    virtual void RemoveKey(float t);                            // slot 13
    virtual void RemoveKeysInRange(float t0, float t1);         // slot 14
    virtual void ClearKeys();                                   // slot 15
    virtual void CopyKeysOffset(const UiAnimator* from, float dt, float dv);    // slot 16
    virtual void ScaleKeyTimes(float s);                        // slot 17, 0x802C713C, does not end if there is a key
    virtual void SetLoopStart(float t);                         // slot 18, 0x802C715C
    virtual float GetEndTime();                                 // slot 19
    virtual void SetInterpolate(int on);                        // slot 20, 0x802C71AC
    virtual void SetSmooth(int on);                             // slot 21, 0x802C71CC
    virtual void SetEaseIn(int on);                             // slot 22, 0x802C71EC
    virtual void SetEaseOut(int on);                            // slot 23, 0x802C720C
    virtual void Restart(int loop);                             // slot 24
    virtual void Start(int loop);                               // slot 25
    virtual void Stop();                                        // slot 26
    virtual void Rewind();                                      // slot 27
    virtual void Seek(float t);                                 // slot 28, 0x802C7414
    virtual int IsRunning();                                    // slot 29, 0x802C7500
    virtual int IsStopped();                                    // slot 30, 0x802C7518
    virtual int IsLooping();                                    // slot 31, 0x802C7550
    virtual float GetValue();                                   // slot 32, 0x802C7568
    virtual void Apply();                                       // slot 33, 0x802C7570
};
SIZE_CHECK(UiAnimator, 0x30);
OFFSET_CHECK(UiAnimator, flags, 0x10);
OFFSET_CHECK(UiAnimator, keys, 0x20);

// Animators that also write a rounded copy of the value. The destructors are generated by the compiler.
struct UiByteAnimator : UiAnimator {        // vtable 0x803897F0
    U8* byteTarget;                         // 0x30
    virtual void Apply();                   // slot 33
    virtual void SetByteTarget(U8* p);      // slot 34, 0x802C7650
};
struct UiShortAnimator : UiAnimator {       // vtable 0x803896C8
    S16* shortTarget;                       // 0x30
    virtual void Apply();                   // slot 33
    virtual void SetShortTarget(S16* p);    // slot 34, 0x802C76A4
};
struct UiUIntAnimator : UiAnimator {        // vtable 0x803895A0, descriptive name
    U32* uintTarget;                        // 0x30
    virtual void Apply();                   // slot 33, 0x802C7700
    virtual void SetUIntTarget(U32* p);     // slot 34, 0x802C76F8
};
SIZE_CHECK(UiUIntAnimator, 0x34);

// ---- Fonts ----

// Glyph record of a .fnt file: rectangle in the texture, metrics in 16.16 fixed point.
struct FontFileGlyph {
    S16 u0, v0, u1, v1;
    S32 left;                               // empty space before the glyph
    S32 top, width, height;                 // nothing reads height, its name follows from its place
    S32 after;                              // empty space behind the glyph
};
SIZE_CHECK(FontFileGlyph, 0x1C);

// Contents of a .fnt file.
struct FontFile {
    FontFileGlyph glyphs[256];
    S32 ascent;                             // 0x1C00
    S32 unusedMetrics[3];                   // 0x1C04, converted like the others, nothing reads them
    S32 descent;                            // 0x1C10
};
SIZE_CHECK(FontFile, 0x1C14);

// Glyph in texture coordinates and pixels.
struct FontGlyph {
    F32 u0, v0, u1, v1;
    F32 left, top, width, height, after;    // as in FontFileGlyph
};
SIZE_CHECK(FontGlyph, 0x24);

// Bitmap font, loaded from NAME.fnt and NAME.dbl (descriptive name).
struct Font {
    void* textures;                         // texture database, null: not loaded
    S32 image;
    F32 textureWidth, textureHeight;        // 0x0008
    FontFile file;                          // 0x0010
    FontGlyph glyphs[256];                  // 0x1C24
    F32 ascent;                             // 0x4024
    F32 unusedMetrics[3];                   // 0x4028
    F32 descent;                            // 0x4034
    // vtable pointer at 0x4038, vtable 0x80389588

    Font();                                 // 0x802C7870
    int Load(const char* name);             // 0x802C7938
    void Release();                         // 0x802C8104
    float GetAscent();                      // 0x802C8148
    float GetDescent();                     // 0x802C8150
    virtual ~Font();                        // slot 0, 0x802C788C
};
SIZE_CHECK(Font, 0x403C);
OFFSET_CHECK(Font, glyphs, 0x1C24);
OFFSET_CHECK(Font, ascent, 0x4024);

// Here, because the vtables of the menus unit lie in the order of the definitions of their classes.
#include "game/string.h"

// ---- Animators of a menu item ----

// Animators of one corner of a menu item, in the order of MenuItemVertex.
struct MenuItemVertexAnim {
    UiAnimator x, y;
    UiAnimator r, g, b, a;
    UiAnimator u, v;
};
struct MenuItemPointAnim {
    UiAnimator x, y;
};
struct MenuItemColorAnim {
    UiAnimator a, r, g, b;
};

// One animator per animated property of a menu item, made on demand (descriptive name).
struct MenuItemAnimSet {
    UiUIntAnimator image;                   // 0x000
    MenuItemPointAnim pos;                  // 0x034
    MenuItemPointAnim size;                 // 0x094
    MenuItemPointAnim scale;                // 0x0F4
    MenuItemPointAnim pivot;                // 0x154
    MenuItemPointAnim offset;               // 0x1B4
    UiAnimator rotation;                    // 0x214
    MenuItemColorAnim color;                // 0x244
    MenuItemColorAnim treeColor;            // 0x304
    MenuItemVertexAnim corners[4];          // 0x3C4
    MenuItemPointAnim clip[4];              // 0x9C4
    // vtable pointer at 0xB44, vtable 0x80389498

    MenuItemAnimSet();                      // 0x802D11D8
    void Bind(MenuItem* item);              // 0x802D1590, targets are the properties of item
    void SetLayers(int layer);              // 0x802D17F4
    void RestartAll(int loop);              // 0x802D19DC
    void StartAll(int loop);                // 0x802D1BC4
    void StopAll();                         // 0x802D1DAC
    void ClearAllKeys();                    // 0x802D1F1C
    virtual ~MenuItemAnimSet();             // slot 0, 0x802D1338
};
SIZE_CHECK(MenuItemAnimSet, 0xB48);
OFFSET_CHECK(MenuItemAnimSet, scale, 0xF4);
OFFSET_CHECK(MenuItemAnimSet, rotation, 0x214);
OFFSET_CHECK(MenuItemAnimSet, treeColor, 0x304);
OFFSET_CHECK(MenuItemAnimSet, clip, 0x9C4);

// ---- Sprite items ----

const U32 kNoImage = 0x12345678;            // image index of an untextured item

// Colour with the alpha first, 0 to 1.
struct MenuItemColor {
    F32 a, r, g, b;
    MenuItemColor() {}
};

// Corner of a menu item: distance from the corner of the rectangle, colour, texture coordinates.
struct MenuItemVertex {
    F32 x, y;
    F32 r, g, b, a;
    F32 u, v;
};

// Point without a constructor: an array of Vec2f would add a loop to the constructor of MenuItem.
struct MenuItemPoint {
    F32 x, y;
};

// Layer and visibility of a menu item.
struct MenuItemState {
    S32 layer, visible;
};

// The members of MenuItemProps and TextItem in unions were structures in the original: its assignments copy them as a block.

// Image of a menu item. A base of MenuItemProps, whose assignment copies it as a whole.
struct MenuItemImage {
    TextureSet* textureSet;                 // 0x010, offsets are those in MenuItem
    void* textures;                         // 0x014, texture database, from dblLoad
    U32 image;                              // 0x018, index in the set, kNoImage: plain colour
    S32 imageWidth;                         // 0x01C
};

struct MenuItemShadow {
    S32 on;
    U8 alpha;
    S8 x, y;                                // pixels
};
SIZE_CHECK(MenuItemShadow, 8);

// What CopyProperties copies from one menu item to another.
struct MenuItemProps : MenuItemImage {
    S32 imageHeight;                        // 0x020
    Vec2f pos;                              // 0x024, on the parent
    union { MenuItemPoint size; struct { F32 width, height; }; };       // 0x02C, 0: size of the image
    Vec2f scale;                            // 0x034
    Vec2f pivot;                            // 0x03C, in units of the size
    Vec2f offset;                           // 0x044, added to pos
    F32 rotation;                           // 0x04C, degrees
    MenuItemColor color;                    // 0x050
    MenuItemColor treeColor;                // 0x060, multiplies the colours of this item and its children
    MenuItemVertex corners[4];              // 0x070, top left, top right, bottom right, bottom left
    MenuItemPoint clip[4];                  // 0x0F0, corners of the drawn part in the unit square
    union { MenuItemState state; struct { S32 layer, visible; }; };     // 0x110
    MenuItemShadow shadow;                  // 0x118
    Mtx44 matrix;                           // 0x120, on the parent, then on the screen
    S32 unk_160;

};
SIZE_CHECK(MenuItemProps, 0x154);

// Screen quads of a menu item, and the image they were made for.
struct MenuItemSprites {
    S32* quads;                             // 0x168, ids from EffectHandle__Create, one per part of the image
    S32 count;
    S32* shadowQuads;                       // 0x170
    S32 shadowCount;
    TextureSet* textureSet;                 // 0x178
    void* textures;                         // 0x17C
    U32 image;                              // 0x180
    S32 unk_184;
};
SIZE_CHECK(MenuItemSprites, 0x20);

// Base of every widget: a textured rectangle in a tree of items (descriptive name; symbols.txt
// calls its functions CMenuItem__*).
struct MenuItem {
    MenuItem* parent;                       // 0x000
    MenuItem* firstChild;
    MenuItem* next;
    MenuItem* prev;
    MenuItemProps props;                    // 0x010
    MenuItemAnimSet* anims;                 // 0x164, null until EnsureAnimSet
    MenuItemSprites sprites;                // 0x168
    MenuItem* nextQueued;                   // 0x188, list of items to draw
    S32 unk_18C;
    S32 queued;                             // 0x190
    S32 treeReleased;                       // 0x194, no item of the subtree has screen quads
    // vtable pointer at 0x198, vtable 0x80389160

    MenuItem();                                                 // 0x802D208C

    void SetParent(MenuItem* p);                                // 0x802D2190
    void MarkParentsUnreleased();                               // 0x802D21F8
    void AddChild(MenuItem* child);                             // 0x802D2230
    void RemoveFromParent();                                    // 0x802D22FC
    int CountChildren();                                        // 0x802D2358

    virtual ~MenuItem();                                        // slot 0, 0x802D2124
    virtual void Init(void* textures, U32 image, int, int, int);        // slot 1, 0x802D24E4, SetTexture and defaults
    virtual void CopyProperties(const MenuItem* from);          // slot 2
    virtual void Clear();                                       // slot 3, 0x802D259C, no texture, quads or animators
    virtual void ClearTree();                                   // slot 4, 0x802D2620
    virtual void Reset();                                       // slot 5, 0x802D2690, default properties
    virtual void Draw();                                        // slot 6, this item and its children
    virtual void DrawSelf();                                    // slot 7, 0x802D2B44
    virtual void ReleaseTreeSprites();                          // slot 8, 0x802D2D10
    virtual void ReleaseSprites();                              // slot 9, 0x802D2CB8
    virtual void ClearTexture();                                // slot 10, 0x802D2D98
    virtual void SetTexture(void* textures, U32 image, int, int, int);  // slot 11, the last three are not used
    virtual void SetImage(U32 image, int, int, int);            // slot 12, 0x802D2FB0
    virtual void UnusedHookA();                                 // slot 13, 0x802D2D94, empty
    virtual void UseImageSize();                                // slot 14, 0x802D30D4
    virtual void SetSize(float w, float h);                     // slot 15, 0x802D3130
    virtual void SetWidth(float w);                             // slot 16, 0x802D3198
    virtual void SetHeight(float h);                            // slot 17, 0x802D31A0
    virtual void AddSize(float w, float h);                     // slot 18, 0x802D31A8
    virtual void SetPos(float x, float y);                      // slot 19
    virtual void GetPos(F32* x, F32* y);                        // slot 20, 0x802D3010
    virtual void SetScreenPos(float x, float y);                // slot 21, 0x802D3024, in units of the screen
    virtual void Move(float dx, float dy);                      // slot 22, 0x802D31FC
    virtual void SetScale(float x, float y);                    // slot 23, 0x802D30C8
    virtual void MultiplyScale(float x, float y);               // slot 24, 0x802D3240
    virtual void SetRotation(float degrees);                    // slot 25, 0x802D31EC
    virtual void Rotate(float degrees);                         // slot 26, 0x802D3284
    virtual void SetPivot(float x, float y);                    // slot 27, 0x802D309C
    virtual void SetOffset(float x, float y);                   // slot 28, 0x802D30A8
    virtual void GetOffset(F32* x, F32* y);                     // slot 29, 0x802D30B4
    virtual void CopyColor(const MenuItem* from);               // slot 30
    virtual void SetColor(float r, float g, float b, float a);  // slot 31
    virtual void SetColorRGBA8(int r, int g, int b, int a);     // slot 32, 0x802D3300
    virtual void SetColorPacked(U32 rgba);                      // slot 33, 0x802D33CC
    virtual void SetAlpha(float a);                             // slot 34, 0x802D348C
    virtual void SetTreeColor(float r, float g, float b, float a);      // slot 35, 0x802D3494
    virtual void SetTreeColorRGBA8(int r, int g, int b, int a); // slot 36, 0x802D34A8
    virtual void AddCornerColors(float r, float g, float b, float a);   // slot 37, 0x802D3574, clamped to 0 .. 1
    virtual void BlendColor(float r, float g, float b, float a, float t);       // slot 38, 0x802D36B8
    virtual void SetCornerColor(int i, float r, float g, float b, float a);     // slot 39
    virtual void SetCornerColorRGBA8(int i, int r, int g, int b, int a);        // slot 40
    virtual void SetCornerOffset(int i, float x, float y);      // slot 41, 0x802D3818
    virtual void SetCornerUV(int i, float u, float v);          // slot 42, 0x802D3830
    virtual void SetUVRect(float u0, float v0, float u1, float v1);     // slot 43
    virtual void SetMainColor(float r, float g, float b, float a);      // slot 44, 0x802D386C, calls SetColor
    virtual void SetMainColorRGBA8(int r, int g, int b, int a);  // slot 45, 0x802D38A0, calls SetColorRGBA8
    virtual void FadeColorTo(float time, float r, float g, float b, float a);           // slot 46, 0x802D38D4
    virtual void FadeTreeColorTo(float time, float r, float g, float b, float a);       // slot 47, 0x802D3AB4
    virtual void FadeAlphaTo(float time, float a);              // slot 48, 0x802D3C94
    virtual void SetLayer(int n);                               // slot 49, 0x802D31F4
    virtual void Toggle();                                      // slot 50, 0x802D3D54, shows or hides this item
    virtual void ShowSelf();                                    // slot 51, 0x802D3DB4
    virtual void Show();                                        // slot 52, 0x802D3DC0, this item and its children
    virtual void HideSelf();                                    // slot 53, 0x802D3E30
    virtual void Hide();                                        // slot 54, 0x802D3E3C, this item and its children
    virtual void EnsureAnimSet(int layer);                      // slot 55
    virtual void DestroyAnimSet();                              // slot 56
    virtual void EnableShadow();                                // slot 57, 0x802D3EAC
    virtual void DisableShadow();                               // slot 58, 0x802D3EB8
    virtual void SetShadowOffset(int x, int y);                 // slot 59, 0x802D3EC4
    virtual void SetShadowAlpha(int a);                         // slot 60, 0x802D3ED0
    virtual void SetShadow(int on, int alpha, int x, int y);    // slot 61, 0x802D3ED8
    virtual int HasShadow() { return props.shadow.on; }                                    // slot 62, 0x802DC058
    virtual int GetSprite();                                    // slot 63, 0x802D4044, id of the first quad
    virtual float GetWidth();                                   // slot 64, 0x802D405C
    virtual float GetHeight();                                  // slot 65, 0x802D4064
    virtual void BuildLocalMatrix(Mtx44* out);                  // slot 66, 0x802D406C
    virtual void GetCorners(const Mtx44* m, Vec3f* out);        // slot 67, 0x802D44E0, four points
    virtual Mtx44 GetLocalMatrix();                             // slot 68, 0x802D462C
    virtual Mtx44 GetWorldMatrix();                             // slot 69, 0x802D46E4
    virtual void GetBounds(F32* left, F32* top, F32* right, F32* bottom);       // slot 70, 0x802D4968
    virtual void GetTreeBounds(F32* left, F32* top, F32* right, F32* bottom);   // slot 71, 0x802D4A84
    virtual int GetAccumulatedLayer();                          // slot 72
    virtual int IsDrawable();                                   // slot 73
    virtual int IsNotDrawable();                                // slot 74, 0x802D4004
    virtual float GetAlpha();                                   // slot 75, 0x802D403C
    virtual float GetScaleX() { return props.scale.x; }                                  // slot 76, 0x802DC060
    virtual float GetScaleY() { return props.scale.y; }                                  // slot 77, 0x802DC068
    virtual float GetRed() { return props.color.r; }                                     // slot 78, 0x802DC070
    virtual float GetGreen() { return props.color.g; }                                   // slot 79, 0x802DC078
    virtual float GetBlue() { return props.color.b; }                                    // slot 80, 0x802DC080
    virtual float GetRotation() { return props.rotation; }                                // slot 81, 0x802DC088
    virtual void SetClipQuad(float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3);  // slot 82
    virtual void SetClipRect(float x0, float y0, float x1, float y1);   // slot 83, 0x802D4BDC
    virtual void QueueDraw();                                   // slot 84, 0x802D2BFC
    virtual void UnqueueDraw();                                 // slot 85, 0x802D2C3C
    virtual void UpdateMatrix();                                // slot 86, 0x802D4C24
    virtual void RebuildSprites();                              // slot 87, 0x802D4F08
    virtual void UpdateSprites();                               // slot 88, 0x802D5154
    virtual void UpdateShadowSprites();                         // slot 89, 0x802D586C
    virtual int SetSpriteCount(int n);                          // slot 90, 0x802D5AF4
    virtual void DeleteSprites();                               // slot 91, 0x802D5C20
    virtual int CreateShadowSprites();                          // slot 92, 0x802D5CAC
    virtual void DeleteShadowSprites();                         // slot 93, 0x802D5E18
    virtual void OnInit();                                // slot 94, 0x802D5EA8, end of Init, calls Reset
    virtual void UnusedHookB();                                 // slot 95, 0x802D5EDC, empty
    virtual void UnusedHookC();                                 // slot 96, 0x802D5EE4, empty
    virtual void UnusedHookD();                                 // slot 97, 0x802D5EE0, empty
    virtual void OnDrawSelf();                                // slot 98, 0x802D5EE8, start of DrawSelf, empty
    virtual void Update();                                      // slot 99, 0x802D5EEC, start of Draw, empty
    virtual int HasNoSprites();                                 // slot 100, 0x802D21D4
};
SIZE_CHECK(MenuItem, 0x19C);
OFFSET_CHECK(MenuItem, anims, 0x164);
OFFSET_CHECK(MenuItem, nextQueued, 0x188);
OFFSET_CHECK(MenuItem, treeReleased, 0x194);

// ---- Text ----

// Corner of a laid out glyph; the colour is kept as float bits, the low byte is the 0..255 value.
struct TextVertex {
    F32 x, y;
    F32 a, r, g, b;
    F32 u, v;
};

// One quad of a laid out text.
struct TextGlyph {
    S32 quad;                               // 0x00, id from EffectHandle__Create, 0: none
    TextVertex corners[4];                  // 0x04
    F32 left, top, right, bottom;           // 0x84, cell of the character
    S32 index;                              // 0x94, character of the text
    U8 ch;                                  // 0x98
    U8 lineStart;                           // 0x99
};
SIZE_CHECK(TextGlyph, 0x9C);

struct TextGlyphArray {
    TextGlyph* items;
    S32 count;
};

// Quads of the shadow, one per glyph.
struct TextShadowArray {
    S32* quads;                             // ids from EffectHandle__Create
    S32 count;
};

// Result of TextItem::GetTextBounds.
struct TextBounds {
    F32 left, top, right, bottom;
    F32 width, height;
};

// Changes the glyphs of a text after the layout (descriptive name).
struct TextEffect {
    // vtable pointer at 0x00, vtable 0x80389A38

    virtual ~TextEffect() {}                  // slot 0, 0x802DC59C
    virtual void Apply(float left, float right, float top, float bottom, int n, TextGlyph* glyphs) = 0;     // slot 1
};

// The numbers of a TextItem from lineHeight to indent.
struct TextStyle {
    F32 lineHeight, spacing, cellWidth, justify, lineGap, wrapWidth, maxWidth, maxHeight, indent;
};

// Menu item that draws a text (descriptive name; symbols.txt calls its functions CTextItem__*).
struct TextItem : MenuItem {
    Font* font;                             // 0x19C
    EzString text;                          // 0x1A0
    union {
        TextStyle style;
        struct {
            F32 lineHeight;                 // 0x1AC, 0: 32
            F32 spacing;                    // 0x1B0, between letters, in 1/48 of the line height
            F32 cellWidth;                  // 0x1B4, 0: proportional
            F32 justify;                    // 0x1B8, 0 left, 0.5 centre, 1 right
            F32 lineGap;                    // 0x1BC
            F32 wrapWidth;                  // 0x1C0, 0: no word wrap
            F32 maxWidth, maxHeight;        // 0x1C4, larger text is scaled down, 0: no limit
            F32 indent;                     // 0x1CC, of the first line
        };
    };
    S32 subdivision;                        // 0x1D0, a glyph is subdivision * subdivision quads
    S32 effectEnabled;                      // 0x1D4
    TextGlyphArray glyphs;                  // 0x1D8
    TextShadowArray shadows;                // 0x1E0
    TextEffect* effect;                     // 0x1E8
    // vtable 0x80388D18

    TextItem();                                                 // 0x802D6D08

    virtual ~TextItem();                                        // slot 0, 0x802D6D6C
    virtual void Clear();                                       // slot 3, 0x802D7078
    virtual void Reset();                                       // slot 5, 0x802D6DF4
    virtual void ReleaseSprites();                              // slot 9, 0x802D896C
    virtual int IsDrawable();                                   // slot 73
    virtual void UpdateSprites();                               // slot 88, 0x802D70F4
    virtual void DeleteShadowSprites();                         // slot 93, 0x802D8880
    virtual int HasNoSprites();                                 // slot 100, 0x802D8918
    virtual void SetFont(Font* font, float height, float spacing);      // slot 101, 0x802D6F8C, null: default font
    virtual void SetText(const char* s);                        // slot 102
    virtual void ClearText();                                   // slot 103, 0x802D703C
    virtual void CopyText(const TextItem* from);                // slot 104, 0x802D8314
    virtual void SetEffect(TextEffect* e);                      // slot 105, 0x802D83EC, owned by the item
    virtual TextEffect* GetEffect();                            // slot 106, 0x802D8484
    virtual void EnableEffect();                                // slot 107, 0x802D848C
    virtual void DisableEffect();                               // slot 108, 0x802D8498
    virtual Font* GetFont();                                    // slot 109, 0x802D84A4
    virtual const char* GetText();                              // slot 110, 0x802D84AC
    virtual float GetTextWidth();                               // slot 111, 0x802D84D0
    virtual float GetTextHeight();                              // slot 112, 0x802D8510
    virtual void GetTextBounds(TextBounds* out);                // slot 113, 0x802D8550
    virtual void ReserveGlyphs(int n);                          // slot 114, 0x802D8598
    virtual void DeleteGlyphs();                                // slot 115, 0x802D86CC
    virtual void ReserveGlyphShadows(int n);                    // slot 116, 0x802D8758
    virtual void SetTextStyle(float height, float spacing, float justify, float wrapWidth, float unused); // slot 117, 0x802D89C8
    virtual void SetLineHeight(float h);                        // slot 118, 0x802D8A88
    virtual float GetLineHeight();                              // slot 119, 0x802D8A90
    virtual void SetSpacing(float s);                           // slot 120, 0x802D8ADC, stores s + 1
    virtual float GetSpacing();                                 // slot 121, 0x802D8B08
    virtual void SetLineGap(float g);                           // slot 122, 0x802D8AF8
    virtual float GetLineGap();                                 // slot 123, 0x802D8B00
    virtual void SetJustify(float j);                           // slot 124, 0x802D8B20
    virtual float GetJustify();                                 // slot 125, 0x802D8B28
    virtual void SetWrapWidth(float w);                         // slot 126, 0x802D8B10
    virtual float GetWrapWidth();                               // slot 127, 0x802D8B18
    virtual void SetMaxSize(float w, float h);                  // slot 128, 0x802D8B30
    virtual void SetSubdivision(int n);                         // slot 129, 0x802D8B3C, 1 to 8
    virtual void SetLetterSpacing(float s) { SetSpacing(s); }                     // slot 130, 0x802DC090, calls SetSpacing
    virtual void SetLineWidth(float w) { SetWrapWidth(w); }                         // slot 131, 0x802DC0C4, calls SetWrapWidth
    virtual void SetCellWidth(float w);                         // slot 132, 0x802D8AF0
    virtual void SetIndent(float x);                            // slot 133, 0x802D8A80
    virtual void Layout(int measure, TextBounds* bounds);       // slot 134, 0x802D7140, measure: only fills bounds
};
SIZE_CHECK(TextItem, 0x1EC);
OFFSET_CHECK(TextItem, text, 0x1A0);
OFFSET_CHECK(TextItem, lineHeight, 0x1AC);
OFFSET_CHECK(TextItem, effect, 0x1E8);

// Twists the glyphs around a point, with an animated strength (descriptive name).
struct TwirlTextEffect : TextEffect {       // vtable 0x80388CF8
    UiAnimator anim;                        // 0x04, drives centerX
    F32 centerX, centerY;                   // 0x34, in units of the size
    F32 amount;                             // 0x3C
    F32 turns;                              // 0x40, degrees over the width of the text
    F32 phase;                              // 0x44, degrees
    S32 unk_48;

    TwirlTextEffect(float centerX, float centerY, float amount, float turns, float phase, int animate);     // 0x802D8B5C
    virtual void Apply(float left, float right, float top, float bottom, int n, TextGlyph* glyphs);         // slot 1, 0x802D8C80
};
SIZE_CHECK(TwirlTextEffect, 0x4C);

// Places the glyphs on an arc (descriptive name).
struct ArcTextEffect : TextEffect {         // vtable 0x80388CD8
    F32 bottomRadius, topRadius;            // 0x04, of the edges of the glyphs
    F32 unk_0C;
    F32 startAngle;                         // 0x10, degrees
    virtual void Apply(float left, float right, float top, float bottom, int n, TextGlyph* glyphs);         // slot 1, 0x802D8E8C
};

// Column of text lines that scrolls when it is higher than its parent (descriptive name).
struct ScrollingText : MenuItem {
    TextItem* lines;                        // 0x19C, array
    S32 lineCount;                          // 0x1A0
    F32 scroll;                             // 0x1A4
    F32 speed;                              // 0x1A8, per second
    S32 unk_1AC;
    S32 mode;                               // 0x1B0, 0: only if too long, 1: always, 2: the first line moves left
    Font* font;                             // 0x1B4
    F32 lineHeight;                         // 0x1B8
    F32 spacing;                            // 0x1BC
    F32 cellWidth;                          // 0x1C0, from here on in the order of TextItem; nothing reads them
    F32 justify;                            // 0x1C4
    F32 lineGap;                            // 0x1C8
    F32 wrapWidth;                          // 0x1CC
    F32 maxWidth, maxHeight;                // 0x1D0
    F32 indent;                             // 0x1D8
    // vtable 0x80388958

    virtual ~ScrollingText();                                   // slot 0, 0x802D91A4
    virtual void Draw();                                        // slot 6, 0x802D9240
    virtual void SetColor(float r, float g, float b, float a);  // slot 31, 0x802D9604
    virtual void SetLayer(int n);                               // slot 49, 0x802D958C
    virtual void SetFont(Font* font, float height, float spacing);      // slot 101, 0x802D94B0, null: default font
    virtual void SetLineHeight(float h);                        // slot 102, 0x802D953C
    virtual void SetSpacing(float s);                           // slot 103, 0x802D9544, stores s + 1
    virtual void SetCellWidth(float w);                   // slot 104, 0x802D9558, sets cellWidth
    virtual void SetLineGap(float g);                   // slot 105, 0x802D9560, sets lineGap
    virtual void SetJustify(float j);                   // slot 106, 0x802D9568, sets justify
    virtual void SetWrapWidth(float w);                   // slot 107, 0x802D9570, sets wrapWidth
    virtual void SetMaxSize(float w, float h);          // slot 108, 0x802D9578, sets maxWidth and maxHeight
    virtual void SetIndent(float x);                   // slot 109, 0x802D9584, sets indent
};
OFFSET_CHECK(ScrollingText, mode, 0x1B0);
OFFSET_CHECK(ScrollingText, indent, 0x1D8);

extern "C" {
extern UiAnimator* gRunningAnimators;            // list of the running animators
extern S8 gMinAnimatorLayer;                     // lowest animator layer that runs
extern MenuItem* gDrawQueueFirst;              // first and last item queued for drawing
extern MenuItem* gDrawQueueLast;
extern F32 gScreenWidthOverride;            // size of the menu screen, 0: size of the real one
extern F32 gScreenHeightOverride;
extern Font gDefaultFont;                   // default font
}

#endif
#endif
