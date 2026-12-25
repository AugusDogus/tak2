// MenuItem, last part: clip rectangle, matrix, and the screen quads that show the item and its shadow.
#define OWNS_802D4B74
#include "game/functions.h"
#include "game/effect.h"
#include "game/text.h"
#include "game/texture.h"
#include "math/color.h"

// Part of an image, the records behind TextureSet::palettes. An image of several parts has them one after the other.
struct ImagePart {
    U16 unk_00, unk_02;
    U16 x, y;                               // 0x04
    U16 texture;                            // 0x08, index in the texture set
    U16 width, height;                      // 0x0A
    U16 partsAfter;                         // 0x0E, parts that follow the first one
};
SIZE_CHECK(ImagePart, 0x10);

struct QuadUv {
    F32 u, v;
    QuadUv() {}
    void Set(float au, float av) { u = au; v = av; }
};

// Texture coordinates of a quad, copied as words.
struct QuadUvWords { U32 word[8]; };

// Vertex arrays of a quad.
struct QuadArrays {
    Vec3f* pos;
    QuadUvWords* uv;
    Color* colors;
    void* unk_0C;
};

// What a new quad starts with until UpdateSprites fills it in, all 0. The first two are static arrays of RebuildSprites.
extern Vec3f newQuadPos[4] asm("lbl_803DAFE8");
extern Vec2f newQuadUv[4] asm("lbl_803DB018");
extern S32 newQuadPosIsSet asm("lbl_804060C8");
extern S32 newQuadUvIsSet asm("lbl_804060CC");
extern Color newQuadColors[4] asm("lbl_803DB038");

extern "C" {

// Fills in the addresses of the vertex arrays; a null pointer is skipped.
int GetQuadArrays(EffectHandle* quad, U32* flags, Vec3f** pos, QuadUvWords** uv, Color** colors) asm("EffectHandle__GetInfo");
}

// Texture flag: width and height of the image are exchanged, and so are u and v.
enum { kTexBind_Turned = 8 };

const float kByteInMantissa = 255.0f / 8388608.0f;

static inline ImagePart* Parts(TextureSet* set) { return (ImagePart*)set->palettes; }

static inline int FloatBits(float f)
{
    union { float f; int i; } u;
    u.f = f;
    return u.i;
}

// Compares the bits, not the value.
#define IS_ZERO(f) (*(S32*)&(f) == 0)

// Sum of layer + 100 over the item and its parents, at most 0xFFFF.
int MenuItem::GetAccumulatedLayer()
{
    int sum = 0;
    for (MenuItem* item = this; item; item = item->parent) {
        int step = item->props.layer + 100;
        sum += step;
    }
    if (sum > 0xFFFF) sum = 0xFFFF;
    return sum;
}

void MenuItem::SetClipQuad(float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3)
{
    props.clip[0].x = x0;
    props.clip[0].y = y0;
    props.clip[1].x = x1;
    props.clip[1].y = y1;
    props.clip[2].x = x2;
    props.clip[2].y = y2;
    props.clip[3].x = x3;
    props.clip[3].y = y3;
}

void MenuItem::SetClipRect(float x0, float y0, float x1, float y1)
{
    SetClipQuad(x0, y0, x1, y0, x1, y1, x0, y1);
}

// The matrix of the parent must be up to date.
void MenuItem::UpdateMatrix()
{
    BuildLocalMatrix(&props.matrix);
    if (parent) props.matrix = props.matrix * parent->props.matrix;
}

// Makes new quads, one per part of the image, if the texture or the image changed.
void MenuItem::RebuildSprites()
{
    if (sprites.quads && sprites.quads[0] && sprites.textures == props.textures && sprites.image == props.image) return;
    // The empty loops are the constructors of the array elements.
    if (!newQuadPosIsSet) {
        for (int i = 3; i != -1; i--) {}
        newQuadPosIsSet = 1;
    }
    if (!newQuadUvIsSet) {
        for (int i = 3; i != -1; i--) {}
        newQuadUvIsSet = 1;
    }
    if (props.textures) {
        EffectHandle__SelectTextureSet((int)props.textures);
        if (props.textureSet) {
            if (!Parts(props.textureSet) || props.image == kNoImage) {
                SetSpriteCount(1);
                if (sprites.quads[0]) EffectHandle__Release(sprites.quads[0]);
                sprites.quads[0] = (EffectHandle*)EffectHandle__Create(props.image, 0, 0, 0, newQuadPos, newQuadUv, newQuadColors, -1);
                if (sprites.quads[0]) EffectHandle__SetFlags((int)sprites.quads[0], 0);
            } else {
                SetSpriteCount(Parts(props.textureSet)[props.image].partsAfter + 1);
                for (int i = 0; i < sprites.count; i++) {
                    if (sprites.quads[i]) EffectHandle__Release(sprites.quads[i]);
                    sprites.quads[i] = (EffectHandle*)EffectHandle__Create(Parts(props.textureSet)[props.image + i].texture, 0, 0, 0,
                                                                  newQuadPos, newQuadUv, newQuadColors, -1);
                    if (sprites.quads[i]) EffectHandle__SetFlags((int)sprites.quads[i], 0);
                }
            }
            sprites.textureSet = props.textureSet;
            sprites.textures = props.textures;
            sprites.image = props.image;
        }
    }
    MenuItem::DeleteShadowSprites();
}

// Gives the quads their place, colour and texture coordinates. With a clip quad other than the whole rectangle the
// colours and texture coordinates are interpolated between the corners.
void MenuItem::UpdateSprites()
{
    if ((!firstChild && (!props.visible || IS_ZERO(props.color.a))) || !props.visible) {
        ReleaseSprites();
        return;
    }
    MenuItemColor color;
    color.a = props.color.a;
    color.r = props.color.r;
    color.g = props.color.g;
    color.b = props.color.b;
    for (MenuItem* item = this; item; item = item->parent) {
        color.a *= item->props.treeColor.a;
        color.r *= item->props.treeColor.r;
        color.g *= item->props.treeColor.g;
        color.b *= item->props.treeColor.b;
    }
    if (!props.visible || IS_ZERO(color.a)) {
        ReleaseSprites();
        return;
    }
    float toScreenX = 1.0f / GetScreenWidthF();
    float toScreenY = 1.0f / GetScreenHeightF();
    RebuildSprites();
    if (!sprites.quads || !sprites.quads[0]) return;
    U16 priority = GetAccumulatedLayer();
    for (int i = 0; i < sprites.count; i++) EffectHandle__SetPriority((int)sprites.quads[i], priority);

    Vec3f place[4];
    GetCorners(&props.matrix, place);
    Vec3f pos[4];
    QuadUv uv[4];
    Color colors[4];
    int clipped = 0;
    if (props.clip[0].x > 0.0f || props.clip[3].x > 0.0f || props.clip[0].y > 0.0f || props.clip[1].y > 0.0f
        || props.clip[1].x < 1.0f || props.clip[2].x < 1.0f || props.clip[2].y < 1.0f || !(props.clip[3].y >= 1.0f))
        clipped = 1;
    // A value scaled this way and added to 1 has its 0 to 255 byte in the lowest bits of the float.
    color.r *= kByteInMantissa;
    color.g *= kByteInMantissa;
    color.b *= kByteInMantissa;
    color.a *= kByteInMantissa;
    if (clipped) {
        for (int i = 0; i < 4; i++) {
            float x = props.clip[i].x;
            float y = props.clip[i].y;
            float w0 = (1.0f - x) * (1.0f - y);
            float w1 = x * (1.0f - y);
            float w2 = x * y;
            float w3 = (1.0f - x) * y;
            pos[i].Set(place[i].X() * toScreenX, place[i].Y() * toScreenY, place[i].Z());
            uv[i].Set(props.corners[0].u * w0 + props.corners[1].u * w1 + props.corners[2].u * w2 + props.corners[3].u * w3,
                      props.corners[0].v * w0 + props.corners[1].v * w1 + props.corners[2].v * w2 + props.corners[3].v * w3);
            float r = color.r * (props.corners[0].r * w0 + props.corners[1].r * w1 + props.corners[2].r * w2 + props.corners[3].r * w3) + 1.0f;
            float g = color.g * (props.corners[0].g * w0 + props.corners[1].g * w1 + props.corners[2].g * w2 + props.corners[3].g * w3) + 1.0f;
            float b = color.b * (props.corners[0].b * w0 + props.corners[1].b * w1 + props.corners[2].b * w2 + props.corners[3].b * w3) + 1.0f;
            float a = color.a * (props.corners[0].a * w0 + props.corners[1].a * w1 + props.corners[2].a * w2 + props.corners[3].a * w3) + 1.0f;
            colors[i].r = FloatBits(r);
            colors[i].g = FloatBits(g);
            colors[i].b = FloatBits(b);
            colors[i].a = FloatBits(a);
        }
    } else {
        for (int i = 0; i < 4; i++) {
            float r = color.r * props.corners[i].r + 1.0f;
            float g = color.g * props.corners[i].g + 1.0f;
            float b = color.b * props.corners[i].b + 1.0f;
            float a = color.a * props.corners[i].a + 1.0f;
            pos[i].Set(place[i].X() * toScreenX, place[i].Y() * toScreenY, place[i].Z());
            uv[i].Set(props.corners[i].u, props.corners[i].v);
            colors[i].r = FloatBits(r);
            colors[i].g = FloatBits(g);
            colors[i].b = FloatBits(b);
            colors[i].a = FloatBits(a);
        }
    }

    for (int i = 0; i < sprites.count; i++) {
        if (!sprites.quads[i]) continue;
        if (sprites.image == kNoImage) {
            EffectHandle__Update((int)sprites.quads[i], 0, priority, 0, pos, 0, colors);
        } else if (!TexBind__TestFlags(TextureSet__GetTexture(sprites.textureSet, sprites.image), kTexBind_Turned)) {
            EffectHandle__Update((int)sprites.quads[i], 0, priority, 0, pos, uv, colors);
        } else {
            QuadUv turned[4];
            turned[0].u = uv[0].v;
            turned[0].v = uv[0].u;
            turned[1].u = uv[1].v;
            turned[1].v = uv[1].u;
            turned[2].u = uv[2].v;
            turned[2].v = uv[2].u;
            turned[3].u = uv[3].v;
            turned[3].v = uv[3].u;
            EffectHandle__Update((int)sprites.quads[i], 0, priority, 0, pos, turned, colors);
        }
        EffectHandle__ClearFrontPriority((int)sprites.quads[i]);
    }
    UpdateShadowSprites();
}

// The shadow is a copy of the quads, moved by a few pixels, one step behind them and without colour.
void MenuItem::UpdateShadowSprites()
{
    if (props.shadow == 0) {
        DeleteShadowSprites();
        return;
    }
    if (sprites.shadowQuads == 0) {
        CreateShadowSprites();
        if (sprites.shadowQuads == 0) return;
    }
    float pixelX = 1.0f / GetScreenWidthF();
    float pixelY = 1.0f / GetScreenHeightF();
    EffectHandle__SelectTextureSet((int)props.textures);
    for (int i = 0; i < sprites.shadowCount; i++) {
        if (sprites.quads[i] && sprites.shadowQuads[i]) {
            QuadArrays from, to;
            GetQuadArrays(sprites.quads[i], 0, &from.pos, &from.uv, &from.colors);
            GetQuadArrays(sprites.shadowQuads[i], 0, &to.pos, &to.uv, &to.colors);
            *to.uv = *from.uv;
            for (int j = 0; j < 4; j++) {
                to.pos[j].Set(props.shadowX * pixelX + from.pos[j].x, props.shadowY * pixelY + from.pos[j].y, from.pos[j].z);
                to.colors[j].a = from.colors[j].a * props.shadowAlpha / 255;
            }
            EffectHandle__SetPriority((int)sprites.shadowQuads[i], (U16)(EffectHandle__GetPriority((int)sprites.quads[i]) - 1));
            EffectHandle__ClearFrontPriority((int)sprites.shadowQuads[i]);
        }
    }
}

// Keeps the quads that fit and releases the rest; new entries are 0. Returns 0 if there is no memory.
int MenuItem::SetSpriteCount(int n)
{
    if (sprites.count == n) return 1;
    EffectHandle** quads = new EffectHandle*[n];
    if (!quads) return 0;
    int count = sprites.count;
    if (count < n) {
        if (sprites.quads) memcpy(quads, sprites.quads, count * 4);
        for (int i = sprites.count; i < n; i++) quads[i] = 0;
    } else {
        if (sprites.quads) memcpy(quads, sprites.quads, n * 4);
        for (int i = n; i < sprites.count; i++) {
            if (sprites.quads[i]) EffectHandle__Release(sprites.quads[i]);
        }
    }
    if (sprites.quads) delete[] sprites.quads;
    sprites.quads = quads;
    sprites.count = n;
    MarkParentsUnreleased();
    return 1;
}

void MenuItem::DeleteSprites()
{
    if (sprites.quads) {
        for (int i = 0; i < sprites.count; i++) {
            if (sprites.quads[i]) EffectHandle__Release(sprites.quads[i]);
        }
        if (sprites.quads) delete[] sprites.quads;
        sprites.quads = 0;
        sprites.count = 0;
    }
}

// Copies the quads of the item, in transparent black. Returns 0 if there are none or no memory.
int MenuItem::CreateShadowSprites()
{
    DeleteShadowSprites();
    if (!sprites.quads) return 0;
    sprites.shadowQuads = new EffectHandle*[sprites.count];
    if (!sprites.shadowQuads) return 0;
    sprites.shadowCount = sprites.count;
    EffectHandle__SelectTextureSet((int)props.textures);
    Vec3f* pos;
    QuadUvWords* uv;
    Color* colors;
    for (int i = 0; i < sprites.shadowCount; i++) {
        GetQuadArrays(sprites.quads[i], 0, &pos, &uv, &colors);
        sprites.shadowQuads[i] = (EffectHandle*)EffectHandle__Create(EffectHandle__GetTexBind((int)sprites.quads[i]), 0, 0, kQuadTextureId, pos, uv, colors, -1);
        if (sprites.shadowQuads[i]) {
            GetQuadArrays(sprites.shadowQuads[i], 0, 0, 0, &colors);
            for (int k = 0; k < 4; k++) {
                colors[k].r = 0;
                colors[k].g = 0;
                colors[k].b = 0;
                colors[k].a = 0;
            }
        }
    }
    MarkParentsUnreleased();
    return 1;
}

void MenuItem::DeleteShadowSprites()
{
    if (!sprites.shadowQuads) return;
    for (int i = 0; i < sprites.shadowCount; i++) {
        if (sprites.shadowQuads[i]) EffectHandle__Release(sprites.shadowQuads[i]);
        sprites.shadowQuads[i] = 0;
    }
    operator delete(sprites.shadowQuads);
    sprites.shadowQuads = 0;
    sprites.shadowCount = 0;
}

void MenuItem::MenuItem_v94() { Reset(); }

void MenuItem::MenuItem_v95() {}

void MenuItem::MenuItem_v97() {}

void MenuItem::MenuItem_v96() {}

void MenuItem::MenuItem_v98() {}

void MenuItem::Update() {}
