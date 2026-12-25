// Screen quads (EffectHandle): textured rectangles over the picture, for the HUD, the menus and the profiler, and the
// sprites of a texture set that are drawn with them.
#include "game/functions.h"
#include "game/effect.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/texture.h"
#include "math/color.h"
#include "math/geom.h"

enum { kKeepValue = 0xffff };   // for the group and the priority in EffectHandle__Update

extern "C" {
EffectHandleMgr gScreenQuads;
}
static Vec2f wholeTexture[4] = { Vec2f(0.0f, 0.0f), Vec2f(1.0f, 0.0f), Vec2f(1.0f, 1.0f), Vec2f(0.0f, 1.0f) };
static Color whiteColors[4] = { { 255, 255, 255, 255 }, { 255, 255, 255, 255 }, { 255, 255, 255, 255 }, { 255, 255, 255, 255 } };

static inline ImagePart* SpriteTable() { return TextureSet__GetSprites(gScreenQuads.textureSet); }

// Makes room for `count` quads, all of them free.
extern "C" void EffectHandle__InitializeSystem(int count)
{
    memset(&gScreenQuads, 0, sizeof(gScreenQuads));
    gScreenQuads.library = 0;
    gScreenQuads.count = count;
    gScreenQuads.entries = (EffectHandle*)MemAlloc(count * sizeof(EffectHandle), 8);
    IntrusiveList__Init(&gScreenQuads.free, 0, 4);
    IntrusiveList__LinkArray(&gScreenQuads.free, gScreenQuads.entries, gScreenQuads.count, sizeof(EffectHandle));
    IntrusiveList__Init(&gScreenQuads.used, 0, 4);
    for (EffectHandle* q = (EffectHandle*)gScreenQuads.free.head; q; q = q->next) q->id = 0;
    // Two buffers of four vertices for each quad
    gScreenQuads.vertexPos = (Vec3f*)MemAlloc(gScreenQuads.count * (2 * 4 * sizeof(Vec3f)), 8);
    gScreenQuads.vertexTexCoord = (Vec2f*)MemAlloc(gScreenQuads.count * (2 * 4 * sizeof(Vec2f)), 8);
    gScreenQuads.vertexColor = (Color*)MemAlloc(gScreenQuads.count * (2 * 4 * sizeof(Color)), 8);
    for (int i = 39; i >= 0; i--) gScreenQuads.unk_50[i] = 0;
    gScreenQuads.unk_F0 = 0;
}

extern "C" void EffectHandle__ResetSystem()
{
    EffectHandle__ReleaseAll();
    EffectHandleMgr* mgr = &gScreenQuads;
    mgr->library = 0;
    mgr->textureSet = 0;
    EffectHandle__FreeProfilerBars();
    for (int i = 39; i >= 0; i--) mgr->unk_50[i] = 0;
    gScreenQuads.unk_F0 = 0;
}

extern "C" void EffectHandle__ShutdownSystem()
{
    EffectHandleMgr* mgr = &gScreenQuads;
    if (mgr->entries) {
        MemFree(mgr->entries);
        MemFree(mgr->vertexPos);
        MemFree(mgr->vertexTexCoord);
        MemFree(mgr->vertexColor);
        EffectHandle__FreeProfilerBars();
        memset(mgr, 0, sizeof(*mgr));
    }
}

// Changes to the other half of the vertex arrays.
extern "C" void EffectHandle__SwapBuffers()
{
    EffectHandleMgr* mgr = &gScreenQuads;
    int buffer = mgr->buffer;
    mgr->buffer = buffer ^ 1;
    mgr->vertexCount = buffer * (4 * gScreenQuads.count);
}

static inline unsigned ScaleColor(unsigned c, unsigned alpha)
{
    unsigned v = (c * alpha) >> 8;
    if (v > 0xff) v = 0xff;
    return v;
}

// Typed views of the vertex arrays. Macros, because the arrays are read again for each vertex.
#define VERTEX_POS (gScreenQuads.vertexPos)
#define VERTEX_TEXCOORD (gScreenQuads.vertexTexCoord)
#define VERTEX_COLOR (gScreenQuads.vertexColor)
#define OWN_COLOR(q, i) ((q)->ownColors.rgba[i])

// Draws the visible quads in the order of their priority. Quads that share texture and blend mode are drawn together,
// up to the first one that differs in these and in the priority.
extern "C" void EffectHandle__DrawAll()
{
    EffectHandle__UpdateProfilerBars();
    if (!gScreenQuads.used.head) return;
    int visible = 0;
    int unsorted = 0;
    unsigned lastPriority = 0;
    EffectHandle* q;
    for (q = (EffectHandle*)gScreenQuads.used.head; q; q = q->next) {
        if (q->flags & kQuadHidden) {
            q->flags |= kQuadSkip;
        } else {
            q->flags &= ~kQuadSkip;
            visible++;
            if (q->priority < lastPriority) unsorted = 1;
            lastPriority = q->priority;
        }
    }
    if (!visible) return;
    if (unsorted) EffectHandle__SortByPriority();

    // The screen is 1 by 1, with the origin at the top left
    Gfx__SetFullViewport();
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__LoadIdentity();
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Push();
    MatrixStack__Ortho(-1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 1.0f);
    MatrixStack__LoadIdentity();
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    MatrixStack__Scale(2.0f, -2.0f, 1.0f);
    MatrixStack__Translate(-0.5f, -0.5f, -1.0f);
    CGfxContext__Reset(gGfxContext, 0xf);
    RenderState__SetDefaults();
    RenderState__Change(kRenderState_DepthFunc, 1);
    RenderState__Change(kRenderState_DepthWrite, 0);
    RenderState__Change(21, 10);
    RenderState__Change(kRenderState_CullMode, 2);
    RenderState__Change(kRenderState_Fog, 0);
    VertexStream__SetPositionArray(3, kVertexComponent_F32, 0, gScreenQuads.vertexPos);
    VertexStream__SetTexCoordArray(2, kVertexComponent_F32, 0, gScreenQuads.vertexTexCoord);
    // This is the colour array, in spite of its name
    VertexStream__SetColorArray(4, kVertexComponent_U8, 0, gScreenQuads.vertexColor);
    VertexStream__Enable(kVertexStream_Position);
    VertexStream__Enable(kVertexStream_TexCoord);
    VertexStream__Enable(kVertexStream_Color);

    int n = gScreenQuads.vertexCount;
    EffectHandle* next = (EffectHandle*)gScreenQuads.used.head;
    while (next) {
        q = next;
        while (q && (q->flags & kQuadSkip)) q = q->next;
        if (!q) {
            next = 0;
        } else {
            next = q->next;
            int start = n;
            int texture = q->texture;
            int priority = q->priority;
            int additive = q->flags & kQuadAdditive;
            while (q) {
                if (!(q->flags & kQuadSkip)) {
                    if (q->texture == texture && (int)(q->flags & kQuadAdditive) == additive) {
                        q->flags |= kQuadSkip;
                        *(QuadPos*)&VERTEX_POS[n] = *q->pos;
                        if (q->texture) *(QuadTexCoord*)&VERTEX_TEXCOORD[n] = *q->texCoord;
                        if (q->flags & kQuadOneColor) {
                            *(U32*)&VERTEX_COLOR[n] = q->colors->c[0];
                            *(U32*)&VERTEX_COLOR[n + 1] = q->colors->c[0];
                            *(U32*)&VERTEX_COLOR[n + 2] = q->colors->c[0];
                            *(U32*)&VERTEX_COLOR[n + 3] = q->colors->c[0];
                        } else {
                            *(QuadColor*)&VERTEX_COLOR[n] = *q->colors;
                        }
                        if (q->flags & kQuadTint) {
                            for (int i = 0; i < 4; i++) {
                                unsigned r = (unsigned)(OWN_COLOR(q, i).r * q->alpha) >> 8;
                                if (r > 0xff) r = 0xff;
                                unsigned g = (unsigned)(OWN_COLOR(q, i).g * q->alpha) >> 8;
                                if (r > 0xff) g = 0xff;   // the original tests r here, twice
                                unsigned b = (unsigned)(OWN_COLOR(q, i).b * q->alpha) >> 8;
                                if (r > 0xff) b = 0xff;
                                VERTEX_COLOR[n + i].r = r;
                                VERTEX_COLOR[n + i].g = g;
                                VERTEX_COLOR[n + i].b = b;
                            }
                        } else if (q->flags & kQuadTintAlpha) {
                            for (int i = 0; i < 4; i++) VERTEX_COLOR[n + i].a = ScaleColor(OWN_COLOR(q, i).a, q->alpha);
                        }
                        n += 4;
                    } else if (q->priority != priority) {
                        q = 0;
                    }
                }
                if (q) q = q->next;
            }
            if (!texture) TextureStageState__SetupStage(0, 0, 0, 0, 0, 0, 0);
            else TextureStageState__SetupStage(0, 1, texture, kTevMode_Modulate, 0, 0, 1);
            // The mask is repeated, the code differs without it
            if (additive & kQuadAdditive) RenderState__Change(kRenderState_BlendMode, kBlend_Add);
            else RenderState__Change(kRenderState_BlendMode, kBlend_Alpha);
            RenderState__BeginDeferred();
            int count = n - start;
            DCStoreRangeNoSync((char*)&VERTEX_POS[start], count * sizeof(Vec3f));
            DCStoreRangeNoSync((char*)&VERTEX_TEXCOORD[start], count * sizeof(Vec2f));
            DCStoreRangeNoSync((char*)&VERTEX_COLOR[start], count * sizeof(Color));
            VertexStream__Draw(kPrimitive_Quads, start, count);
            RenderState__Flush();
        }
    }
    gScreenQuads.vertexCount = n;
    RenderState__MarkDirty(kRenderState_Color);
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Pop();
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Pop();
}

static inline TextureSet* FindTextureSet(int library)
{
    char* set = dblFindSection(kChunkTextures, "1000", (DatabaseFile*)library, 0);
    if (!set) set = dblFindSection(kChunkTextures86, "1000", (DatabaseFile*)library, 0);
    return (TextureSet*)set;
}

// Takes the textures of new quads from the texture set of a database. Returns 0 if the database has none.
extern "C" int EffectHandle__SelectTextureSet(int library)
{
    EffectHandleMgr* mgr = &gScreenQuads;
    if (mgr->library == library) return 1;
    TextureSet* set = FindTextureSet(library);
    mgr->textureSet = set;
    mgr->library = library;
    int found = 1;
    if (!set) found = 0;
    return found;
}

extern "C" void EffectHandle__ForgetTextureSetOf(int library)
{
    EffectHandle__ForgetTextureSet(FindTextureSet(library));
}

// Deselects a texture set if it is the current one.
extern "C" void EffectHandle__ForgetTextureSet(TextureSet* set)
{
    EffectHandleMgr* mgr = &gScreenQuads;
    if (set != mgr->textureSet) return;
    mgr->textureSet = 0;
    mgr->library = 0;
}

// Creates a quad and returns its id, 0 if there is no free one. `texture` is an index in the current set, with
// kQuadTextureId a texture id, or kQuadNoTexture. Without the kQuadExternal flags the arrays are copied.
extern "C" int EffectHandle__Create(int texture, int group, int priority, unsigned flags, Vec3f* pos, Vec2f* texCoord,
                                    Color* colors, int sprite)
{
    EffectHandle* q = EffectHandle__AllocateEntry();
    if (texture != kQuadNoTexture) {
        // Empty in the original too, but the test is made before that of q
    }
    if (!q) return 0;
    IntrusiveList__PushFront(&gScreenQuads.used, q);
    if (texture != kQuadNoTexture) texture &= 0xffffff;
    if ((flags & kQuadWholeTexture) || texture == kQuadNoTexture) {
        flags &= ~kQuadExternalTexCoord;
        texCoord = wholeTexture;
    }
    if (flags & kQuadWhite) {
        flags &= ~kQuadExternalColor;
        colors = whiteColors;
        flags |= kQuadOneColor;
    }
    q->sprite = sprite;
    if (texture == kQuadNoTexture) q->texture = 0;
    else if (flags & kQuadTextureId) q->texture = texture;
    else q->texture = TextureSet__GetTexture(gScreenQuads.textureSet, texture);
    q->group = group;
    q->priority = priority;
    if (flags & kQuadExternalPos) {
        q->pos = (QuadPos*)pos;
    } else {
        q->pos = &q->ownPos;
        if (pos) q->ownPos = *(QuadPos*)pos;
    }
    if (flags & kQuadExternalTexCoord) {
        q->texCoord = (QuadTexCoord*)texCoord;
    } else {
        q->texCoord = &q->ownTexCoord;
        if (texCoord) q->ownTexCoord = *(QuadTexCoord*)texCoord;
    }
    if (flags & kQuadExternalColor) {
        q->colors = (QuadColor*)colors;
    } else {
        q->colors = &q->ownColors;
        if (colors) {
            q->ownColors = *(QuadColor*)colors;
            if (!(flags & kQuadOneColor) && !memcmp(&colors[0], &colors[1], sizeof(Color))
                && !memcmp(&colors[0], &colors[2], sizeof(Color)) && !memcmp(&colors[0], &colors[3], sizeof(Color)))
                flags |= kQuadOneColor;
        }
    }
    q->flags = flags;
    q->alpha = 0xff;
    return q->id;
}

// Changes a quad; null arrays and kKeepValue leave the old values. Returns 0 if the quad is gone.
extern "C" int EffectHandle__Update(int id, int group, int priority, int flags, Vec3f* pos, Vec2f* texCoord, Color* colors)
{
    EffectHandle* q = gScreenQuads.Get(id);
    if (q->id != id) return 0;
    if (flags & kQuadWholeTexture) {
        q->flags &= ~kQuadExternalTexCoord;
        texCoord = wholeTexture;
    }
    if (flags & kQuadWhite) {
        q->flags &= ~kQuadExternalColor;
        colors = whiteColors;
        flags |= kQuadOneColor;
    }
    if (group != kKeepValue) q->group = group;
    if (priority != kKeepValue) q->priority = priority;
    if (pos) q->ownPos = *(QuadPos*)pos;
    if (texCoord) {
        q->ownTexCoord = *(QuadTexCoord*)texCoord;
        q->flags = (q->flags & ~kQuadWholeTexture) | (flags & kQuadWholeTexture);
    }
    if (colors) {
        q->ownColors = *(QuadColor*)colors;
        unsigned f = (q->flags & ~(kQuadOneColor | kQuadWhite)) | (flags & (kQuadOneColor | kQuadWhite));
        q->flags = f;
        if (!(f & kQuadOneColor)) {
            if (colors[0].Word() == colors[1].Word() && colors[0].Word() == colors[2].Word() && colors[0].Word() == colors[3].Word())
                q->flags = f | kQuadOneColor;
        }
    }
    return 1;
}

// The functions from here to EffectHandle__Hide return 0 if the quad is gone, EffectHandle__GetSprite returns -1.
extern "C" int EffectHandle__GetInfo(int id, S32* flags, Vec3f** pos, Vec2f** texCoord, Color** colors)
{
    EffectHandle* q = gScreenQuads.Get(id);
    if (q->id != id) return 0;
    if (flags) *flags = q->flags;
    if (pos) *pos = (Vec3f*)q->pos;
    if (texCoord) *texCoord = (Vec2f*)q->texCoord;
    if (colors) *colors = (Color*)q->colors;
    return 1;
}

extern "C" int EffectHandle__GetTexBind(int id)
{
    EffectHandle* q = gScreenQuads.Get(id);
    if (q->id != id) return 0;
    return q->texture;
}

// The index in the sprite table that the quad was made from.
extern "C" int EffectHandle__GetSprite(int id)
{
    EffectHandle* q = gScreenQuads.Get(id);
    if (q->id != id) return -1;
    return q->sprite;
}

extern "C" int EffectHandle__SetPriority(int id, int priority)
{
    EffectHandle* q = gScreenQuads.Get(id);
    if (q->id != id) return 0;
    q->priority = priority;
    return 1;
}

extern "C" int EffectHandle__GetPriority(int id)
{
    EffectHandle* q = gScreenQuads.Get(id);
    if (q->id != id) return 0;
    return q->priority;
}

extern "C" int EffectHandle__SetFlags(int id, int flags)
{
    EffectHandle* q = gScreenQuads.Get(id);
    if (q->id != id) return 0;
    q->flags = flags;
    return 1;
}

// Sets the alpha that kQuadTint and kQuadTintAlpha multiply the colours with.
extern "C" int EffectHandle__SetAlpha(int id, int alpha)
{
    EffectHandle* q = gScreenQuads.Get(id);
    if (q->id != id) return 0;
    q->alpha = alpha;
    return 1;
}

// Shows a quad again.
extern "C" int EffectHandle__Show(int id)
{
    EffectHandle* q = gScreenQuads.Get(id);
    if (q->id != id) return 0;
    q->flags &= ~kQuadHidden;
    return 1;
}

// Hides a quad. The sorting moves hidden quads to the front of the list.
extern "C" int EffectHandle__Hide(int id)
{
    EffectHandle* q = gScreenQuads.Get(id);
    if (q->id != id) return 0;
    q->flags |= kQuadHidden;
    return 1;
}

// Shows the quads of a group.
extern "C" void EffectHandle__ShowGroup(int group)
{
    for (EffectHandle* q = (EffectHandle*)gScreenQuads.used.head; q; q = q->next) {
        if (q->group == group) q->flags &= ~kQuadHidden;
    }
}

// Hides the quads of a group.
extern "C" void EffectHandle__HideGroup(int group)
{
    for (EffectHandle* q = (EffectHandle*)gScreenQuads.used.head; q; q = q->next) {
        if (q->group == group) q->flags |= kQuadHidden;
    }
}

extern "C" int EffectHandle__Release(int id)
{
    int released;
    EffectHandleMgr* mgr = &gScreenQuads;
    EffectHandle* q = mgr->Get(id);
    if (q->id == id) {
        q->id = 0;
        IntrusiveList__Remove(&mgr->used, q);
        IntrusiveList__PushFront(&mgr->free, q);
        released = 1;
    } else {
        released = 0;
    }
    return released;
}

// Releases the quads of a group.
extern "C" void EffectHandle__ReleaseGroup(int group)
{
    EffectHandle* next = (EffectHandle*)gScreenQuads.used.head;
    while (next) {
        EffectHandle* q = next;
        next = next->next;
        if (q->group == group) EffectHandle__Release(q->id);
    }
}

extern "C" void EffectHandle__ReleaseAll()
{
    while (gScreenQuads.used.head) EffectHandle__Release(((EffectHandle*)gScreenQuads.used.head)->id);
}

// Takes a quad from the free list and gives it an id: index << 16 | serial, never 0.
extern "C" EffectHandle* EffectHandle__AllocateEntry()
{
    EffectHandle* q = (EffectHandle*)IntrusiveList__PopFront(&gScreenQuads.free);
    if (!q) return 0;
    EffectHandleMgr* mgr = &gScreenQuads;
    q->index = q - mgr->entries;
    q->serial = mgr->nextSerial++;
    if (!q->id) q->serial = mgr->nextSerial++;
    return q;
}

// Sorts the quads by priority (insertion sort), the hidden ones first.
extern "C" void EffectHandle__SortByPriority()
{
    EffectHandle* next = (EffectHandle*)gScreenQuads.used.head;
    while (next) {
        EffectHandle* q = next;
        next = next->next;
        if (q->flags & kQuadHidden) {
            IntrusiveList__Remove(&gScreenQuads.used, q);
            IntrusiveList__PushFront(&gScreenQuads.used, q);
        } else {
            while (1) {
                EffectHandle* prev = q->prev;
                if (prev && !(prev->flags & kQuadHidden) && q->priority < prev->priority)
                    IntrusiveList__InsertBefore(&gScreenQuads.used, (char*)prev, (char*)q);
                else break;
            }
        }
    }
}

// The bars of the profiler, one for each section, at the left of the screen. The right edge follows the time of the
// section. They are made again when the number of sections changes.
extern "C" void EffectHandle__UpdateProfilerBars()
{
    Vec3f corners[4];
    int i;
    int count = Profiler__GetSectionCount();
    if (count != gScreenQuads.profilerBarCount) {
        if (gScreenQuads.profilerBars) {
            for (i = 0; i < gScreenQuads.profilerBarCount; i++) EffectHandle__Release(gScreenQuads.profilerBars[i]);
            MemFree(gScreenQuads.profilerBars);
        }
        gScreenQuads.profilerBarCount = count;
        gScreenQuads.profilerBars = (S32*)MemAlloc(count * sizeof(S32), 8);
        const float top = 0.04f;
        SetX(corners[0], 0.13f);
        SetX(corners[3], 0.13f);
        SetX(corners[1], 0.14f);
        SetX(corners[2], 0.14f);
        SetZ(corners[0], 0.0f);
        SetZ(corners[1], 0.0f);
        SetZ(corners[2], 0.0f);
        SetZ(corners[3], 0.0f);
        float y = top;
        for (i = 0; i < count; i++) {
            SetY(corners[0], y);
            SetY(corners[1], y);
            SetY(corners[2], y + 0.005f);
            SetY(corners[3], y + 0.005f);
            y += 0.005f * 2.5f;
            Color color = *(Color*)Profiler__GetSectionColor(i);
            gScreenQuads.profilerBars[i] =
                EffectHandle__Create(kQuadNoTexture, 0, 0x8000, kQuadOneColor, corners, 0, &color, -1);
        }
    }
    for (i = 0; i < count; i++) {
        float load = Profiler__GetSectionLoad(i);
        if (!(load >= 0.005f)) load = 0.005f;
        if (!(load <= 1.0f)) load = 1.0f;
        Vec3f* pos;
        EffectHandle__GetInfo(gScreenQuads.profilerBars[i], 0, &pos, 0, 0);
        float right = load * 0.8f + 0.13f;
        pos[1].x = right;
        pos[2].x = right;
    }
}

// Frees the list of the profiler bars, not the quads.
extern "C" void EffectHandle__FreeProfilerBars()
{
    EffectHandleMgr* mgr = &gScreenQuads;
    if (mgr->profilerBars) {
        MemFree(mgr->profilerBars);
        mgr->profilerBars = 0;
    }
    mgr->profilerBarCount = 0;
}

// These were dropped by the linker of the original, which kept their constants. The code is a guess.
extern "C" void EffectHandle__Dropped1(Vec3f* corner, float x)
{
    x *= 1.0f / 60.5f;
    corner[0].Set(x * 0.5f, 0.98f, 0.0f);
}
extern "C" void EffectHandle__Dropped2(Vec3f* corner)
{
    corner[0].x = 0.0f;
    corner[1].x = 0.1f;
    corner[1].y = 0.98f;
}
extern "C" void EffectHandle__Dropped3(Vec3f* corner)
{
    corner[0].x = 0.0f;
    corner[0].y = 0.98f;
    corner[0].z = -10.0f;
}

// Index of the texture of a sprite in the current set.
extern "C" int Sprite__GetTextureIndex(int sprite) { return SpriteTable()[sprite].texture; }

// Width of the texture that a sprite is in.
extern "C" short Sprite__GetTextureWidth(int sprite)
{
    int texture = Sprite__GetTextureIndex(sprite);
    return TexBind__GetWidth(TextureSet__GetTexture(gScreenQuads.textureSet, texture));
}

// Width, height and offset of a sprite.
extern "C" short Sprite__GetWidth(int sprite) { return SpriteTable()[sprite].width; }
extern "C" short Sprite__GetHeight(int sprite) { return SpriteTable()[sprite].height; }
extern "C" short Sprite__GetOffsetX(int sprite) { return SpriteTable()[sprite].offsetX; }
extern "C" short Sprite__GetOffsetY(int sprite) { return SpriteTable()[sprite].offsetY; }

// Texture coordinates of a rectangle in a texture, all in texels.
extern "C" void Quad__SetTexCoordsFromTexels(Vec2f* out, float x, float y, float width, float height, float textureWidth,
                            float textureHeight)
{
    float right = (x + width) / textureWidth;
    float bottom = (y + height) / textureHeight;
    out[1].x = right;
    out[2].x = right;
    x = x / textureWidth;
    out[2].y = bottom;
    out[3].y = bottom;
    out[0].x = x;
    out[3].x = x;
    y = y / textureHeight;
    out[0].y = y;
    out[1].y = y;
}

// Texture coordinates of a sprite.
extern "C" void Sprite__GetTexCoords(Vec2f* out, int sprite)
{
    float x = (float)SpriteTable()[sprite].x;
    float y = (float)SpriteTable()[sprite].y;
    float width = (float)Sprite__GetWidth(sprite);
    float height = (float)Sprite__GetHeight(sprite);
    float textureWidth = (float)Sprite__GetTextureWidth(sprite);
    int texture = Sprite__GetTextureIndex(sprite);
    float textureHeight = (float)(short)TexBind__GetHeight(TextureSet__GetTexture(gScreenQuads.textureSet, texture));
    Quad__SetTexCoordsFromTexels(out, x, y, width, height, textureWidth, textureHeight);
}

// Corners of a rectangle given in pixels of a 512 by 448 screen.
extern "C" void Quad__SetCornersFromPixels(Vec3f* corner, float x, float y, float width, float height)
{
    corner->Set(x * (1.0f / 512.0f), y * (1.0f / 448.0f), 0.0f);
    corner++;
    corner->Set((x + width) * (1.0f / 512.0f), y * (1.0f / 448.0f), 0.0f);
    corner++;
    corner->Set((x + width) * (1.0f / 512.0f), (y + height) * (1.0f / 448.0f), 0.0f);
    corner++;
    corner->Set(x * (1.0f / 512.0f), (y + height) * (1.0f / 448.0f), 0.0f);
}

// Corners of a sprite at x, y in pixels.
extern "C" void Sprite__GetCorners(Vec3f* corners, int sprite, float x, float y, float scaleX, float scaleY)
{
    float width = (float)Sprite__GetWidth(sprite) * scaleX;
    float height = (float)Sprite__GetHeight(sprite) * scaleY;
    Quad__SetCornersFromPixels(corners, x, y, width, height);
}

// Makes the quads of a sprite and of its further parts at x, y in pixels. `color` is 0xRRGGBB. Returns the id of the
// last one.
extern "C" int Sprite__CreateQuads(int library, int sprite, float x, float y, float scaleX, float scaleY, int group,
                           int priority, int color, int alpha)
{
    Vec3f corners[4];
    Vec2f texCoord[4];
    Color colors[4];
    int id;
    EffectHandle__SelectTextureSet(library);
    int more = SpriteTable()[sprite].moreParts;
    do {
        for (int i = 0; i < 4; i++) {
            colors[i].r = (color & 0xff0000) >> 16;
            colors[i].g = (color & 0xff00) >> 8;
            colors[i].b = color;
            colors[i].a = alpha;
        }
        float offsetX = (float)Sprite__GetOffsetX(sprite) * scaleX;
        float offsetY = (float)Sprite__GetOffsetY(sprite) * scaleY;
        Sprite__GetCorners(corners, sprite, x + offsetX, y + offsetY, scaleX, scaleY);
        Sprite__GetTexCoords(texCoord, sprite);
        id = EffectHandle__Create(Sprite__GetTextureIndex(sprite), group, priority, kQuadTint, corners, texCoord, colors, sprite);
        sprite++;
        more--;
    } while (more >= 0);
    return id;
}
