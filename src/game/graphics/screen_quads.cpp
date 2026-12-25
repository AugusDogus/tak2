// Screen quads (EffectHandle): textured rectangles over the picture, for the HUD, the menus and the profiler, and the
// sprites of a texture set that are drawn with them.
#define OWNS_8029E9D4
#include "game/functions.h"
#include "game/effect.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/texture.h"
#include "math/color.h"
#include "math/geom.h"

// Entry of the sprite table of a texture set (the result of fn_802B7F54).
struct SpriteDef {
    S16 x, y;                    // in the texture, in texels
    S16 width, height;           // 0x04
    U16 texture;                 // 0x08, index in the set
    S16 offsetX, offsetY;        // 0x0A, in pixels
    U16 moreParts;               // 0x0E, the sprites after this one that belong to the same picture
};
SIZE_CHECK(SpriteDef, 0x10);

// QuadColor by components.
struct QuadColorBytes { Color c[4]; };

enum { kKeepValue = 0xffff };   // for the group and the priority in fn_8029F578

extern "C" {
extern QuadTexCoord lbl_803D6AB4;       // the whole texture
extern QuadColor lbl_803A9084;          // white

void EffectHandle__ReleaseAll();
int EffectHandle__Release(int id);
EffectHandle* EffectHandle__AllocateEntry();
void fn_8029F2C0(TextureSetFile* set);
int fn_8029F2E4(int texture, int group, int priority, unsigned flags, QuadPos* pos, QuadTexCoord* texCoord,
                QuadColor* colors, int sprite);
int EffectHandle__GetInfo(int id, S32* flags, GP(QuadPos)* pos, GP(QuadTexCoord)* texCoord, GP(QuadColor)* colors);
void fn_8029FB80();
void fn_8029FC40();
void fn_8029FEA0();
int fn_8029FEEC(int sprite);
short fn_8029FF2C(int sprite);
short fn_8029FF64(int sprite);
short fn_8029FFA4(int sprite);
short fn_8029FFE4(int sprite);
short fn_802A0024(int sprite);
}

static inline SpriteDef* SpriteTable() { return (SpriteDef*)fn_802B7F54(lbl_803D6F84.textureSet); }

// Makes room for `count` quads, all of them free.
extern "C" void EffectHandle__InitializeSystem(int count)
{
    memset(&lbl_803D6F84, 0, sizeof(lbl_803D6F84));
    lbl_803D6F84.library = 0;
    lbl_803D6F84.count = count;
    lbl_803D6F84.entries = (EffectHandle*)MemAlloc(count * sizeof(EffectHandle), 8);
    fn_801B7878(&lbl_803D6F84.free, 0, 4);
    fn_801B7890(&lbl_803D6F84.free, lbl_803D6F84.entries, lbl_803D6F84.count, sizeof(EffectHandle));
    fn_801B7878(&lbl_803D6F84.used, 0, 4);
    for (EffectHandle* q = (EffectHandle*)lbl_803D6F84.free.head; q; q = q->next) q->id = 0;
    // Two buffers of four vertices for each quad
    lbl_803D6F84.vertexPos = (char*)MemAlloc(lbl_803D6F84.count * (2 * 4 * sizeof(Vec3f)), 8);
    lbl_803D6F84.vertexTexCoord = (char*)MemAlloc(lbl_803D6F84.count * (2 * 4 * sizeof(Vec2f)), 8);
    lbl_803D6F84.vertexColor = (char*)MemAlloc(lbl_803D6F84.count * (2 * 4 * sizeof(Color)), 8);
    for (int i = 39; i >= 0; i--) lbl_803D6F84.unk_50[i] = 0;
    lbl_803D6F84.unk_F0 = 0;
}

extern "C" void EffectHandle__ResetSystem()
{
    EffectHandle__ReleaseAll();
    EffectHandleMgr* mgr = &lbl_803D6F84;
    mgr->library = 0;
    mgr->textureSet = 0;
    fn_8029FEA0();
    for (int i = 39; i >= 0; i--) mgr->unk_50[i] = 0;
    lbl_803D6F84.unk_F0 = 0;
}

extern "C" void EffectHandle__ShutdownSystem()
{
    EffectHandleMgr* mgr = &lbl_803D6F84;
    if (mgr->entries) {
        MemFree(mgr->entries);
        MemFree(mgr->vertexPos);
        MemFree(mgr->vertexTexCoord);
        MemFree(mgr->vertexColor);
        fn_8029FEA0();
        memset(mgr, 0, sizeof(*mgr));
    }
}

// Changes to the other half of the vertex arrays.
extern "C" void fn_8029EBC0()
{
    EffectHandleMgr* mgr = &lbl_803D6F84;
    int buffer = mgr->buffer;
    mgr->buffer = buffer ^ 1;
    mgr->vertexCount = buffer * (4 * lbl_803D6F84.count);
}

static inline unsigned ScaleColor(unsigned c, unsigned alpha)
{
    unsigned v = (c * alpha) >> 8;
    if (v > 0xff) v = 0xff;
    return v;
}

// Typed views of the vertex arrays. Macros, because the arrays are read again for each vertex.
#define VERTEX_POS ((Vec3f*)lbl_803D6F84.vertexPos)
#define VERTEX_TEXCOORD ((Vec2f*)lbl_803D6F84.vertexTexCoord)
#define VERTEX_COLOR ((Color*)lbl_803D6F84.vertexColor)
#define OWN_COLOR(q, i) (((QuadColorBytes*)&(q)->ownColors)->c[i])

// Draws the visible quads in the order of their priority. Quads that share texture and blend mode are drawn together,
// up to the first one that differs in these and in the priority.
extern "C" void fn_8029EBE8()
{
    fn_8029FC40();
    if (!lbl_803D6F84.used.head) return;
    int visible = 0;
    int unsorted = 0;
    unsigned lastPriority = 0;
    EffectHandle* q;
    for (q = (EffectHandle*)lbl_803D6F84.used.head; q; q = q->next) {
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
    if (unsorted) fn_8029FB80();

    // The screen is 1 by 1, with the origin at the top left
    fn_802BA074();
    fn_802B23A0(0);
    fn_802BA2C4(kMatrixStack_Texture);
    MatrixStack__LoadIdentity();
    fn_802BA2C4(kMatrixStack_Projection);
    MatrixStack__Push();
    MatrixStack__Ortho(-1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 1.0f);
    MatrixStack__LoadIdentity();
    fn_802BA2C4(kMatrixStack_Model);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    MatrixStack__Scale(2.0f, -2.0f, 1.0f);
    MatrixStack__Translate(-0.5f, -0.5f, -1.0f);
    TevMaterial__Bind(gGfxContext, 0xf);
    RenderState__SetDefaults();
    RenderState__Change(kRenderState_DepthFunc, 1);
    RenderState__Change(kRenderState_DepthWrite, 0);
    RenderState__Change(21, 10);
    RenderState__Change(kRenderState_CullMode, 2);
    RenderState__Change(kRenderState_Fog, 0);
    VertexStream__SetPositionArray(3, 1, 0, lbl_803D6F84.vertexPos);
    VertexStream__SetTexCoordArray(2, 1, 0, lbl_803D6F84.vertexTexCoord);
    // This is the colour array, in spite of its name
    VertexStream__SetNormalArray(4, 0, 0, lbl_803D6F84.vertexColor);
    VertexStream__Enable(kVertexStream_Position);
    VertexStream__Enable(kVertexStream_TexCoord);
    VertexStream__Enable(kVertexStream_Color);

    int n = lbl_803D6F84.vertexCount;
    EffectHandle* next = (EffectHandle*)lbl_803D6F84.used.head;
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
            else TextureStageState__SetupStage(0, 1, texture, 3, 0, 0, 1);
            // The mask is repeated, the code differs without it
            if (additive & kQuadAdditive) RenderState__Change(kRenderState_BlendMode, kBlend_Add);
            else RenderState__Change(kRenderState_BlendMode, kBlend_Alpha);
            fn_802B1C4C();
            int count = n - start;
            DCStoreRangeNoSync((char*)&VERTEX_POS[start], count * sizeof(Vec3f));
            DCStoreRangeNoSync((char*)&VERTEX_TEXCOORD[start], count * sizeof(Vec2f));
            DCStoreRangeNoSync((char*)&VERTEX_COLOR[start], count * sizeof(Color));
            fn_802B8FE0(5, start, count);
            fn_802B1C94();
        }
    }
    lbl_803D6F84.vertexCount = n;
    fn_802B1C0C(kRenderState_Color);
    fn_802BA2C4(kMatrixStack_Projection);
    MatrixStack__Pop();
    fn_802BA2C4(kMatrixStack_Model);
    MatrixStack__Pop();
}

static inline TextureSetFile* FindTextureSet(int library)
{
    char* set = dblFindSection(kChunkTextures, "1000", (void*)library, 0);
    if (!set) set = dblFindSection(kChunkTextures86, "1000", (void*)library, 0);
    return (TextureSetFile*)set;
}

// Takes the textures of new quads from the texture set of a database. Returns 0 if the database has none.
extern "C" int EffectHandle__SelectTextureSet(int library)
{
    EffectHandleMgr* mgr = &lbl_803D6F84;
    if (mgr->library == library) return 1;
    TextureSetFile* set = FindTextureSet(library);
    mgr->textureSet = set;
    mgr->library = library;
    int found = 1;
    if (!set) found = 0;
    return found;
}

extern "C" void EffectHandle__ForgetTextureSetByName(int library)
{
    fn_8029F2C0(FindTextureSet(library));
}

// Deselects a texture set if it is the current one.
extern "C" void fn_8029F2C0(TextureSetFile* set)
{
    EffectHandleMgr* mgr = &lbl_803D6F84;
    if (set != mgr->textureSet) return;
    mgr->textureSet = 0;
    mgr->library = 0;
}

// Creates a quad and returns its id, 0 if there is no free one. `texture` is an index in the current set, with
// kQuadTextureId a texture id, or kQuadNoTexture. Without the kQuadExternal flags the arrays are copied.
extern "C" int fn_8029F2E4(int texture, int group, int priority, unsigned flags, QuadPos* pos, QuadTexCoord* texCoord,
                           QuadColor* colors, int sprite)
{
    EffectHandle* q = EffectHandle__AllocateEntry();
    if (texture != kQuadNoTexture) {
        // Empty in the original too, but the test is made before that of q
    }
    if (!q) return 0;
    IntrusiveList__PushFront(&lbl_803D6F84.used, q);
    if (texture != kQuadNoTexture) texture &= 0xffffff;
    if ((flags & kQuadWholeTexture) || texture == kQuadNoTexture) {
        flags &= ~kQuadExternalTexCoord;
        texCoord = &lbl_803D6AB4;
    }
    if (flags & kQuadWhite) {
        flags &= ~kQuadExternalColor;
        colors = &lbl_803A9084;
        flags |= kQuadOneColor;
    }
    q->sprite = sprite;
    if (texture == kQuadNoTexture) q->texture = 0;
    else if (flags & kQuadTextureId) q->texture = texture;
    else q->texture = fn_802B7F44(lbl_803D6F84.textureSet, texture);
    q->group = group;
    q->priority = priority;
    if (flags & kQuadExternalPos) {
        q->pos = pos;
    } else {
        q->pos = &q->ownPos;
        if (pos) q->ownPos = *pos;
    }
    if (flags & kQuadExternalTexCoord) {
        q->texCoord = texCoord;
    } else {
        q->texCoord = &q->ownTexCoord;
        if (texCoord) q->ownTexCoord = *texCoord;
    }
    if (flags & kQuadExternalColor) {
        q->colors = colors;
    } else {
        q->colors = &q->ownColors;
        if (colors) {
            q->ownColors = *colors;
            if (!(flags & kQuadOneColor) && !memcmp(&colors->c[0], &colors->c[1], 4)
                && !memcmp(&colors->c[0], &colors->c[2], 4) && !memcmp(&colors->c[0], &colors->c[3], 4))
                flags |= kQuadOneColor;
        }
    }
    q->flags = flags;
    q->alpha = 0xff;
    return q->id;
}

// Changes a quad; null arrays and kKeepValue leave the old values. Returns 0 if the quad is gone.
extern "C" int fn_8029F578(int id, int group, int priority, int flags, QuadPos* pos, QuadTexCoord* texCoord,
                           QuadColor* colors)
{
    EffectHandle* q = lbl_803D6F84.Get(id);
    if (q->id != id) return 0;
    if (flags & kQuadWholeTexture) {
        q->flags &= ~kQuadExternalTexCoord;
        texCoord = &lbl_803D6AB4;
    }
    if (flags & kQuadWhite) {
        q->flags &= ~kQuadExternalColor;
        colors = &lbl_803A9084;
        flags |= kQuadOneColor;
    }
    if (group != kKeepValue) q->group = group;
    if (priority != kKeepValue) q->priority = priority;
    if (pos) q->ownPos = *pos;
    if (texCoord) {
        q->ownTexCoord = *texCoord;
        q->flags = (q->flags & ~kQuadWholeTexture) | (flags & kQuadWholeTexture);
    }
    if (colors) {
        q->ownColors = *colors;
        unsigned f = (q->flags & ~(kQuadOneColor | kQuadWhite)) | (flags & (kQuadOneColor | kQuadWhite));
        q->flags = f;
        if (!(f & kQuadOneColor)) {
            if (colors->c[0] == colors->c[1] && colors->c[0] == colors->c[2] && colors->c[0] == colors->c[3])
                q->flags = f | kQuadOneColor;
        }
    }
    return 1;
}

// The functions from here to EffectHandle__SetFrontPriority return 0 if the quad is gone, fn_8029F7FC returns -1.
extern "C" int EffectHandle__GetInfo(int id, S32* flags, GP(QuadPos)* pos, GP(QuadTexCoord)* texCoord,
                                     GP(QuadColor)* colors)
{
    EffectHandle* q = lbl_803D6F84.Get(id);
    if (q->id != id) return 0;
    if (flags) *flags = q->flags;
    if (pos) *pos = q->pos;
    if (texCoord) *texCoord = q->texCoord;
    if (colors) *colors = q->colors;
    return 1;
}

extern "C" int EffectHandle__GetTexBind(int id)
{
    EffectHandle* q = lbl_803D6F84.Get(id);
    if (q->id != id) return 0;
    return q->texture;
}

// The index in the sprite table that the quad was made from.
extern "C" int fn_8029F7FC(int id)
{
    EffectHandle* q = lbl_803D6F84.Get(id);
    if (q->id != id) return -1;
    return q->sprite;
}

extern "C" int EffectHandle__SetPriority(int id, int priority)
{
    EffectHandle* q = lbl_803D6F84.Get(id);
    if (q->id != id) return 0;
    q->priority = priority;
    return 1;
}

extern "C" int EffectHandle__GetPriority(int id)
{
    EffectHandle* q = lbl_803D6F84.Get(id);
    if (q->id != id) return 0;
    return q->priority;
}

extern "C" int EffectHandle__SetFlags(int id, int flags)
{
    EffectHandle* q = lbl_803D6F84.Get(id);
    if (q->id != id) return 0;
    q->flags = flags;
    return 1;
}

// Sets the alpha that kQuadTint and kQuadTintAlpha multiply the colours with.
extern "C" int fn_8029F8BC(int id, int alpha)
{
    EffectHandle* q = lbl_803D6F84.Get(id);
    if (q->id != id) return 0;
    q->alpha = alpha;
    return 1;
}

// Shows a quad again.
extern "C" int EffectHandle__ClearFrontPriority(int id)
{
    EffectHandle* q = lbl_803D6F84.Get(id);
    if (q->id != id) return 0;
    q->flags &= ~kQuadHidden;
    return 1;
}

// Hides a quad. The sorting moves hidden quads to the front of the list.
extern "C" int EffectHandle__SetFrontPriority(int id)
{
    EffectHandle* q = lbl_803D6F84.Get(id);
    if (q->id != id) return 0;
    q->flags |= kQuadHidden;
    return 1;
}

// Shows the quads of a group.
extern "C" void EffectHandle__ClearFrontPriorityForGroup(int group)
{
    for (EffectHandle* q = (EffectHandle*)lbl_803D6F84.used.head; q; q = q->next) {
        if (q->group == group) q->flags &= ~kQuadHidden;
    }
}

// Hides the quads of a group.
extern "C" void EffectHandle__SetFrontPriorityForGroup(int group)
{
    for (EffectHandle* q = (EffectHandle*)lbl_803D6F84.used.head; q; q = q->next) {
        if (q->group == group) q->flags |= kQuadHidden;
    }
}

extern "C" int EffectHandle__Release(int id)
{
    int released;
    EffectHandleMgr* mgr = &lbl_803D6F84;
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
extern "C" void fn_8029FA4C(int group)
{
    EffectHandle* next = (EffectHandle*)lbl_803D6F84.used.head;
    while (next) {
        EffectHandle* q = next;
        next = next->next;
        if (q->group == group) EffectHandle__Release(q->id);
    }
}

extern "C" void EffectHandle__ReleaseAll()
{
    while (lbl_803D6F84.used.head) EffectHandle__Release(((EffectHandle*)lbl_803D6F84.used.head)->id);
}

// Takes a quad from the free list and gives it an id: index << 16 | serial, never 0.
extern "C" EffectHandle* EffectHandle__AllocateEntry()
{
    EffectHandle* q = (EffectHandle*)fn_801B79A8(&lbl_803D6F84.free);
    if (!q) return 0;
    EffectHandleMgr* mgr = &lbl_803D6F84;
    q->index = q - mgr->entries;
    q->serial = mgr->nextSerial++;
    if (!q->id) q->serial = mgr->nextSerial++;
    return q;
}

// Sorts the quads by priority (insertion sort), the hidden ones first.
extern "C" void fn_8029FB80()
{
    EffectHandle* next = (EffectHandle*)lbl_803D6F84.used.head;
    while (next) {
        EffectHandle* q = next;
        next = next->next;
        if (q->flags & kQuadHidden) {
            IntrusiveList__Remove(&lbl_803D6F84.used, q);
            IntrusiveList__PushFront(&lbl_803D6F84.used, q);
        } else {
            while (1) {
                EffectHandle* prev = q->prev;
                if (prev && !(prev->flags & kQuadHidden) && q->priority < prev->priority)
                    IntrusiveList__InsertBefore(&lbl_803D6F84.used, (char*)prev, (char*)q);
                else break;
            }
        }
    }
}

// The bars of the profiler, one for each section, at the left of the screen. The right edge follows the time of the
// section. They are made again when the number of sections changes.
extern "C" void fn_8029FC40()
{
    Vec3f corners[4];
    int i;
    int count = fn_801BCFE4();
    if (count != lbl_803D6F84.profilerBarCount) {
        if (lbl_803D6F84.profilerBars) {
            for (i = 0; i < lbl_803D6F84.profilerBarCount; i++) EffectHandle__Release(lbl_803D6F84.profilerBars[i]);
            MemFree(lbl_803D6F84.profilerBars);
        }
        lbl_803D6F84.profilerBarCount = count;
        lbl_803D6F84.profilerBars = (S32*)MemAlloc(count * sizeof(S32), 8);
        SetX(corners[0], 0.13f);
        SetX(corners[3], 0.13f);
        SetX(corners[1], 0.14f);
        SetX(corners[2], 0.14f);
        SetZ(corners[0], 0.0f);
        SetZ(corners[1], 0.0f);
        SetZ(corners[2], 0.0f);
        SetZ(corners[3], 0.0f);
        float y = 0.04f;
        for (i = 0; i < count; i++) {
            SetY(corners[0], y);
            SetY(corners[1], y);
            SetY(corners[2], y + 0.005f);
            SetY(corners[3], y + 0.005f);
            y += 0.005f * 2.5f;
            U32 color = *(U32*)Profiler__GetSectionColor(i);
            lbl_803D6F84.profilerBars[i] =
                fn_8029F2E4(kQuadNoTexture, 0, 0x8000, kQuadOneColor, (QuadPos*)corners, 0, (QuadColor*)&color, -1);
        }
    }
    for (i = 0; i < count; i++) {
        float load = fn_801BD02C(i);
        if (!(load >= 0.005f)) load = 0.005f;
        if (!(load <= 1.0f)) load = 1.0f;
        GP(QuadPos) pos;
        EffectHandle__GetInfo(lbl_803D6F84.profilerBars[i], 0, &pos, 0, 0);
        float right = load * 0.8f + 0.13f;
        ((Vec3f*)pos)[1].x = right;
        ((Vec3f*)pos)[2].x = right;
    }
}

// Frees the list of the profiler bars, not the quads.
extern "C" void fn_8029FEA0()
{
    EffectHandleMgr* mgr = &lbl_803D6F84;
    if (mgr->profilerBars) {
        MemFree(mgr->profilerBars);
        mgr->profilerBars = 0;
    }
    mgr->profilerBarCount = 0;
}

// Index of the texture of a sprite in the current set.
extern "C" int fn_8029FEEC(int sprite) { return SpriteTable()[sprite].texture; }

// Width of the texture that a sprite is in.
extern "C" short fn_8029FF2C(int sprite)
{
    int texture = fn_8029FEEC(sprite);
    return TexBind__GetWidth(fn_802B7F44(lbl_803D6F84.textureSet, texture));
}

// Width, height and offset of a sprite.
extern "C" short fn_8029FF64(int sprite) { return SpriteTable()[sprite].width; }
extern "C" short fn_8029FFA4(int sprite) { return SpriteTable()[sprite].height; }
extern "C" short fn_8029FFE4(int sprite) { return SpriteTable()[sprite].offsetX; }
extern "C" short fn_802A0024(int sprite) { return SpriteTable()[sprite].offsetY; }

// Texture coordinates of a rectangle in a texture, all in texels.
extern "C" void fn_802A0064(QuadTexCoord* out, float x, float y, float width, float height, float textureWidth,
                            float textureHeight)
{
    float right = (x + width) / textureWidth;
    float bottom = (y + height) / textureHeight;
    out->v[2] = right;
    out->v[4] = right;
    x = x / textureWidth;
    out->v[5] = bottom;
    out->v[7] = bottom;
    out->v[0] = x;
    out->v[6] = x;
    y = y / textureHeight;
    out->v[1] = y;
    out->v[3] = y;
}

// Texture coordinates of a sprite.
extern "C" void fn_802A00A0(QuadTexCoord* out, int sprite)
{
    float x = (float)SpriteTable()[sprite].x;
    float y = (float)SpriteTable()[sprite].y;
    float width = (float)fn_8029FF64(sprite);
    float height = (float)fn_8029FFA4(sprite);
    float textureWidth = (float)fn_8029FF2C(sprite);
    int texture = fn_8029FEEC(sprite);
    float textureHeight = (float)(short)TexBind__GetHeight(fn_802B7F44(lbl_803D6F84.textureSet, texture));
    fn_802A0064(out, x, y, width, height, textureWidth, textureHeight);
}

// Corners of a rectangle given in pixels of a 512 by 448 screen.
extern "C" void fn_802A0210(Vec3f* corner, float x, float y, float width, float height)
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
extern "C" void fn_802A0274(Vec3f* corners, int sprite, float x, float y, float scaleX, float scaleY)
{
    float width = (float)fn_8029FF64(sprite) * scaleX;
    float height = (float)fn_8029FFA4(sprite) * scaleY;
    fn_802A0210(corners, x, y, width, height);
}

// Makes the quads of a sprite and of its further parts at x, y in pixels. `color` is 0xRRGGBB. Returns the id of the
// last one.
extern "C" int fn_802A0348(int library, int sprite, float x, float y, float scaleX, float scaleY, int group,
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
        float offsetX = (float)fn_8029FFE4(sprite) * scaleX;
        float offsetY = (float)fn_802A0024(sprite) * scaleY;
        fn_802A0274(corners, sprite, x + offsetX, y + offsetY, scaleX, scaleY);
        fn_802A00A0((QuadTexCoord*)texCoord, sprite);
        id = fn_8029F2E4(fn_8029FEEC(sprite), group, priority, kQuadTint, (QuadPos*)corners, (QuadTexCoord*)texCoord,
                         (QuadColor*)colors, sprite);
        sprite++;
        more--;
    } while (more >= 0);
    return id;
}
