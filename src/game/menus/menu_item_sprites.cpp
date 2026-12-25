// MenuItem: its layer, clip rectangle and matrix, and the screen quads that show the item and its shadow.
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

// Vertex arrays of a quad.
struct QuadArrays {
    Vec3f* pos;
    Vec2f* uv;
    Color* colors;
    void* unk_0C;
};

// What a new quad starts with until UpdateSprites fills it in, all 0. The first two are static arrays of RebuildSprites.
extern Vec3f newQuadPos[4] asm("lbl_803DAFE8");
extern Vec2f newQuadUv[4] asm("lbl_803DB018");
extern S32 newQuadPosIsSet asm("lbl_804060C8");
extern S32 newQuadUvIsSet asm("lbl_804060CC");
extern Color newQuadColors[4] asm("lbl_803DB038");

// Texture flag: width and height of the image are exchanged, and so are u and v.
enum { kTexBind_Turned = 8 };

const float kByteInMantissa = 255.0f / 8388608.0f;

static inline ImagePart* Parts(TextureSet* set) { return (ImagePart*)set->palettes; }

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
                sprites.quads[0] = EffectHandle__Create(props.image, 0, 0, 0, newQuadPos, newQuadUv, newQuadColors, -1);
                if (sprites.quads[0]) EffectHandle__SetFlags(sprites.quads[0], 0);
            } else {
                SetSpriteCount(Parts(props.textureSet)[props.image].partsAfter + 1);
                for (int i = 0; i < sprites.count; i++) {
                    if (sprites.quads[i]) EffectHandle__Release(sprites.quads[i]);
                    sprites.quads[i] = EffectHandle__Create(Parts(props.textureSet)[props.image + i].texture, 0, 0, 0,
                                                                  newQuadPos, newQuadUv, newQuadColors, -1);
                    if (sprites.quads[i]) EffectHandle__SetFlags(sprites.quads[i], 0);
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
    if ((!firstChild && (!props.visible || FloatBits(props.color.a) == 0)) || !props.visible) {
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
    if (!props.visible || FloatBits(color.a) == 0) {
        ReleaseSprites();
        return;
    }
    float toScreenX = 1.0f / GetScreenWidthF();
    float toScreenY = 1.0f / GetScreenHeightF();
    RebuildSprites();
    if (!sprites.quads || !sprites.quads[0]) return;
    U16 priority = GetAccumulatedLayer();
    for (int i = 0; i < sprites.count; i++) EffectHandle__SetPriority(sprites.quads[i], priority);

    Vec3f place[4];
    GetCorners(&props.matrix, place);
    Vec3f pos[4];
    Vec2f uv[4];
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
            EffectHandle__Update(sprites.quads[i], 0, priority, 0, pos, 0, colors);
        } else if (!TexBind__TestFlags(TextureSet__GetTexture(sprites.textureSet, sprites.image), kTexBind_Turned)) {
            EffectHandle__Update(sprites.quads[i], 0, priority, 0, pos, uv, colors);
        } else {
            Vec2f turned[4];
            turned[0].x = uv[0].y;
            turned[0].y = uv[0].x;
            turned[1].x = uv[1].y;
            turned[1].y = uv[1].x;
            turned[2].x = uv[2].y;
            turned[2].y = uv[2].x;
            turned[3].x = uv[3].y;
            turned[3].y = uv[3].x;
            EffectHandle__Update(sprites.quads[i], 0, priority, 0, pos, turned, colors);
        }
        EffectHandle__ClearFrontPriority(sprites.quads[i]);
    }
    UpdateShadowSprites();
}

// The shadow is a copy of the quads, moved by a few pixels, one step behind them and without colour.
void MenuItem::UpdateShadowSprites()
{
    if (!props.shadow.on) {
        DeleteShadowSprites();
        return;
    }
    if (!sprites.shadowQuads) {
        CreateShadowSprites();
        if (!sprites.shadowQuads) return;
    }
    float pixelX = 1.0f / GetScreenWidthF();
    float pixelY = 1.0f / GetScreenHeightF();
    EffectHandle__SelectTextureSet((int)props.textures);
    for (int i = 0; i < sprites.shadowCount; i++) {
        if (sprites.quads[i] && sprites.shadowQuads[i]) {
            QuadArrays from, to;
            EffectHandle__GetInfo(sprites.quads[i], 0, &from.pos, &from.uv, &from.colors);
            EffectHandle__GetInfo(sprites.shadowQuads[i], 0, &to.pos, &to.uv, &to.colors);
            *(QuadTexCoord*)to.uv = *(const QuadTexCoord*)from.uv;
            for (int j = 0; j < 4; j++) {
                to.pos[j].Set(props.shadow.x * pixelX + from.pos[j].x, props.shadow.y * pixelY + from.pos[j].y, from.pos[j].z);
                to.colors[j].a = from.colors[j].a * props.shadow.alpha / 255;
            }
            EffectHandle__SetPriority(sprites.shadowQuads[i], (U16)(EffectHandle__GetPriority(sprites.quads[i]) - 1));
            EffectHandle__ClearFrontPriority(sprites.shadowQuads[i]);
        }
    }
}

// Keeps the quads that fit and releases the rest; new entries are 0. Returns 0 if there is no memory.
int MenuItem::SetSpriteCount(int n)
{
    if (sprites.count == n) return 1;
    S32* quads = new S32[n];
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
    sprites.shadowQuads = new S32[sprites.count];
    if (!sprites.shadowQuads) return 0;
    sprites.shadowCount = sprites.count;
    EffectHandle__SelectTextureSet((int)props.textures);
    Vec3f* pos;
    Vec2f* uv;
    Color* colors;
    for (int i = 0; i < sprites.shadowCount; i++) {
        EffectHandle__GetInfo(sprites.quads[i], 0, &pos, &uv, &colors);
        sprites.shadowQuads[i] = EffectHandle__Create(EffectHandle__GetTexBind(sprites.quads[i]), 0, 0, kQuadTextureId, pos, uv, colors, -1);
        if (sprites.shadowQuads[i]) {
            EffectHandle__GetInfo(sprites.shadowQuads[i], 0, 0, 0, &colors);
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
