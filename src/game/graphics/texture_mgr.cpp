// Animated textures, and the texture manager: loading and freeing of texture sets, copies of the screen as textures.
#define OWNS_802B3FBC
#include "game/functions.h"
#include "math/geom.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/offset.h"
#include "game/texture.h"

extern "C" {
extern S32 lbl_804058C8;                    // new texture animations are enabled
extern S32 lbl_804058CC;
extern U16 lbl_804058D0;                    // the texture loaded last
extern S32 lbl_80406090;                    // set once lbl_803DA4B4 exists
extern Mtx44 lbl_803DA4B4;                  // result of TextureAnim__GetMatrix

U16 AllocateTexture() asm("TexBind__Alloc");
int CreateTextureLevel(U16 id, int level, const TextureDesc* desc, int allocate) asm("TexBind__Create");
int SetTextureImage(int id, const TextureDesc* desc) asm("TexBind__SetImageData");
int GetTextureImage(int id) asm("TexBind__GetImageData");
void AddTextureFlags(int id, int flags) asm("TexBind__AddFlags");

int TextureAnim__SetFrame(TextureAnim* self, U16 frame);
void TextureAnim__Apply(TextureAnim* self);
void TextureMgr__CreateDefaults();
void TextureMgr__ReleaseScreenTextures();
short TextureMgr__CaptureScreenTexture();
TextureSet* TextureMgr__GetCurrentSet();
U16 TextureSet__GetTexture(TextureSet* set, int index);
void TextureMgr__DeleteAnim(TextureAnim* anim);
U16 gfxTexCache__LoadTexture(TextureSet* set, int index, TextureDesc* desc, TextureSetFile* file, int unused);

// Constructor. The animation starts at `frame` and shows each frame for `frameTime` milliseconds.
TextureAnim* TextureAnim__Init(TextureAnim* self, TextureSet* set, TextureAnimFile* file, U16 frame, U16 frameTime)
{
    int enabled = lbl_804058C8;
    self->timeLeft = frameTime;
    self->frameTime = frameTime;
    self->frame = 0xFFFF;
    self->file = file;
    self->set = set;
    self->u = 0.0f;
    self->v = 0.0f;
    self->angle = 0.0f;
    self->uSpeed = 0.0f;
    self->vSpeed = 0.0f;
    self->spin = 0.0f;
    self->flags = 0;
    if (enabled) self->flags = kTextureAnim_Enabled;
    TextureAnim__SetFrame(self, frame);
    TextureAnim__Apply(self);
    return self;
}

// Destructor; bit 0 of the flags frees the memory.
void TextureAnim__dtor(TextureAnim* self, int flags)
{
    if (flags & 1) Heap_Delete(self);
}

// Advances the frame and the texture coordinates by `dt` milliseconds.
void TextureAnim__Update(TextureAnim* self, int dt)
{
    if (self->flags & kTextureAnim_Enabled) {
        U16 frame = self->frame;
        if (self->frameTime != -1) {
            self->timeLeft -= dt;
            if (self->timeLeft <= 0) {
                do {
                    self->timeLeft += self->frameTime;
                    frame++;
                } while (self->timeLeft <= 0);
            }
        }
        TextureAnim__SetFrame(self, frame);
        if (self->flags & kTextureAnim_HasUv) {
            float seconds = (float)dt * 0.001f;
            self->u += self->uSpeed * seconds;
            if (self->u > 1.0f) self->u -= 1.0f;
            else if (self->u < 0.0f) self->u += 1.0f;
            self->v += self->vSpeed * seconds;
            if (self->v > 1.0f) self->v -= 1.0f;
            else if (self->v < 0.0f) self->v += 1.0f;
            self->angle = WrapPi(self->angle + self->spin * seconds);
        }
    }
}

// Frames past the last one start again at the first.
int TextureAnim__SetFrame(TextureAnim* self, U16 frame)
{
    if (self->file) {
        while (frame >= (U32)self->file->count) frame -= (U32)self->file->count;
    }
    self->frame = frame;
}

// Sets or clears kTextureAnim_HasUv: whether the texture is moved or turned, or going to be.
void TextureAnim__RefreshUvFlag(TextureAnim* self)
{
    if (self->u != 0.0f || self->v != 0.0f || self->angle != 0.0f || self->uSpeed != 0.0f || self->vSpeed != 0.0f || self->spin != 0.0f)
        self->flags = self->flags | kTextureAnim_HasUv;
    else
        self->flags = self->flags & ~kTextureAnim_HasUv;
}

// Puts the image of the current frame into the texture, unless it is there already.
void TextureAnim__Apply(TextureAnim* self)
{
    TextureAnimFile* file = self->file;
    if (file) {
        int frame = self->frame;
        if (file->current != frame) {
            SetTextureImage(file->target.id, &file->frames[frame]);
            self->file->current = self->frame;
        }
    }
}

// Texture coordinate matrix of the animation. It is valid until the next call.
Mtx44* TextureAnim__GetMatrix(TextureAnim* self)
{
    if (!lbl_80406090) lbl_80406090 = 1;
    if (self->angle == 0.0f) lbl_803DA4B4.SetIdentity();
    else lbl_803DA4B4.SetRotZ(self->angle);
    lbl_803DA4B4.m[3][0] = self->u;
    lbl_803DA4B4.m[3][1] = self->v;
    return &lbl_803DA4B4;
}

// Sets the manager up with room for `setCount` texture sets.
int TextureMgr__Init(int setCount)
{
    memset(&lbl_803DAE68, 0, sizeof(TextureMgr));
    lbl_803DAE68.defaultTexture = 0;
    lbl_803DAE68.targetsChanged = 0;
    lbl_803DAE68.setCount = setCount;
    lbl_803DAE68.sets = (TextureSet*)MemAlloc(setCount * sizeof(TextureSet), 8);
    SList__Init(&lbl_803DAE68.freeSets, 0);
    SList__LinkArray(&lbl_803DAE68.freeSets, lbl_803DAE68.sets, lbl_803DAE68.setCount, sizeof(TextureSet));
    SList__Init(&lbl_803DAE68.usedSets, 0);
    SList__Init(&lbl_803DAE68.anims, 0);
    TexBind__InitTable();
    TextureMgr__CreateDefaults();
    return 1;
}

// Creates the render targets and the default texture.
void TextureMgr__CreateDefaults()
{
    fn_802BEF48();
    TextureMgr__CreateRenderTargets();
    TexBind__CreateWhite((char*)&lbl_803DAE68);
}

// Frees all animations and textures. With `force` also the persistent textures and the table of texture ids.
void TextureMgr__UnloadAll(int force)
{
    TextureAnim* next = lbl_803DAE68.anims.head;
    while (next) {
        TextureAnim* anim = next;
        next = next->next;
        TextureMgr__DeleteAnim(anim);
    }
    TextureMgr__DestroyRenderTargets();
    TexBind__ReleaseWhite(&lbl_803DAE68);
    TextureMgr__ReleaseScreenTextures();
    TexBind__ReleaseAll(force);
}

// Shuts the manager down.
void TextureMgr__Shutdown()
{
    TextureMgr* mgr = &lbl_803DAE68;
    if (mgr->sets) {
        TextureMgr__UnloadAll(1);
        MemFree(mgr->sets);
    }
}

void TextureMgr__UpdateAnimations()
{
    short dt = (int)(gTime.dt * 1000.0f);
    for (TextureAnim* anim = lbl_803DAE68.anims.head; anim; anim = anim->next) TextureAnim__Update(anim, dt);
}

void fn_802B7870() {}

// Turns the file offsets of a texture and its mip levels into pointers.
void TextureSet__RelocatePointers(TextureDesc* desc, char* base)
{
    if (desc->data) desc->data = base + (int)desc->data;
    if (desc->tlut) desc->tlut = base + (int)desc->tlut;
    if (desc->mips) {
        desc->mips = (TextureDesc*)(base + (int)desc->mips);
        TextureSet__RelocatePointers(desc->mips, base);
    }
}

// Loads a texture set (chunk types 0x82 and 0x86) and creates its textures group by group. 0 if a texture fails.
int TextureMgr__LoadTextureSet(const char* name, TextureSetFile* file, DatabaseChunk* chunk, TextureSet** out, S32* outSize)
{
    TextureSet* set = (TextureSet*)SList__PopFront(&lbl_803DAE68.freeSets);
    int none = 0;                           // a separate variable: the order of the stores needs it
    SList__PushFront(&lbl_803DAE68.usedSets, set);
    set->count = file->count;
    set->paletteCount = file->paletteCount;
    set->palettes = 0;
    set->unk_48 = 0;
    set->persistent = none;
    strcpy(set->name, file->name);
    SList__Init(&set->anims, 0);
    set->ids = (U16*)MemAlloc(set->count * sizeof(U16), 8);
    if (set->paletteCount) {
        char* palettes = (char*)file + file->paletteOffset;
        set->palettes = (char*)MemAlloc(set->paletteCount * 16, 8);
        memcpy(set->palettes, palettes, set->paletteCount * 16);
    }
    for (unsigned group = 0; group < file->groups; group++) {
        TextureDesc* desc = file->textures;
        for (int i = 0; i < file->count; i++, desc++) {
            if (desc->group != group) continue;
            if (file->flags >= 0) TextureSet__RelocatePointers(desc, (char*)file);
            set->ids[i] = gfxTexCache__LoadTexture(set, i, desc, file, 0);
            if (!set->ids[i]) return 0;
        }
    }
    file->flags |= 0x80000000;
    chunk->flags &= ~kChunkDiscard;
    set->size = chunk->size;
    *out = set;
    *outSize = sizeof(TextureSet);
    return 1;
}

// The texture for copies of the back buffer, created again if the format changes. The default is format 2, RGB565.
short TextureMgr__GetScreenTexture(int unused, unsigned format)
{
    if (!(format & 0x3F)) format |= 2;
    if (lbl_803DAE68.screenTexture) {
        if (lbl_803DAE68.screenFormat == format) return lbl_803DAE68.screenTexture;
        TexBind__Release(lbl_803DAE68.screenTexture, 0);
    }
    lbl_803DAE68.screenTexture = AllocateTexture();
    lbl_803DAE68.screenFormat = format;
    TextureDesc desc;
    memset(&desc, 0, sizeof(TextureDesc));
    int width = gScreenWidth.width;
    int height = gScreenWidth.height;
    desc.width = width;
    desc.height = height;
    desc.format = lbl_803DAE68.screenFormat;
    CreateTextureLevel(lbl_803DAE68.screenTexture, 0, &desc, 1);
    return lbl_803DAE68.screenTexture;
}

// The texture for copies of the frame buffer, created if there is none.
short TextureMgr__GetFramebufferTexture()
{
    TextureMgr* mgr = &lbl_803DAE68;
    short result;
    int current = mgr->framebufferTexture;
    int id = (U16)current;
    if (id == 0) {
        mgr->framebufferTexture = AllocateTexture();
        mgr->framebufferCaptured = id;
        TextureDesc desc;
        memset(&desc, 0, sizeof(TextureDesc));
        int width = gScreenWidth.width;
        int height = gScreenWidth.height;
        desc.width = width;
        desc.height = height;
        desc.format = 2;
        CreateTextureLevel(mgr->framebufferTexture, 0, &desc, 1);
        result = mgr->framebufferTexture;
    } else {
        result = (short)current;
    }
    return result;
}

void TextureMgr__ReleaseScreenTextures()
{
    TextureMgr* mgr = &lbl_803DAE68;
    if (OFF(U16, mgr, 0x14)) {
        TexBind__Release(OFF(U16, mgr, 0x14), 0);
        OFF(U16, mgr, 0x14) = 0;
    }
    if (mgr->screenTexture) {
        TexBind__Release(mgr->screenTexture, 0);
        mgr->screenTexture = 0;
    }
    if (mgr->framebufferTexture) {
        TexBind__Release(mgr->framebufferTexture, 0);
        mgr->framebufferTexture = 0;
        mgr->framebufferCaptured = 0;
    }
}

// Copies the back buffer to its texture and returns the texture, 0 if it has no image.
short TextureMgr__CaptureScreenTexture()
{
    TextureMgr* mgr = &lbl_803DAE68;
    int gxFormat = 4;                           // GX_TF_RGB565
    U16 id = mgr->screenTexture;
    U16 width = TexBind__GetWidth(id);
    U16 height = TexBind__GetHeight(id);
    int image = GetTextureImage(id);
    if (!image) return 0;
    if ((mgr->screenFormat & 0x3F) == 0x12) gxFormat = 3;       // GX_TF_IA8
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, gxFormat, 0);
    GXCopyTex(image, 0);
    GXPixModeSync();
    return id;
}

// The callers pass arguments that are not used.
int TextureMgr__CaptureScreen()
{
    return TextureMgr__CaptureScreenTexture();
}

// Copies the frame buffer to its texture and returns the texture, 0 if there is none.
short TextureMgr__CaptureFramebufferTexture()
{
    TextureMgr* mgr = &lbl_803DAE68;
    U16 id = mgr->framebufferTexture;
    if (id == 0) return 0;
    U16 width = TexBind__GetWidth(id);
    U16 height = TexBind__GetHeight(id);
    int image = GetTextureImage(id);
    if (image == 0) {
        mgr->framebufferCaptured = image;
        return 0;
    }
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, 4, 0);   // GX_TF_RGB565
    GXCopyTex(GetTextureImage(id), 0);
    GXPixModeSync();
    mgr->framebufferCaptured = 1;
    return id;
}

// Whether the frame buffer texture holds a picture.
int TextureMgr__IsFramebufferCaptured()
{
    return lbl_803DAE68.framebufferCaptured;
}

void TextureMgr__SetFramebufferCaptured(int captured)
{
    lbl_803DAE68.framebufferCaptured = captured;
}

// Registers the chunk of an animated texture with the texture set loaded last. The name is wrong: the chunk is not a set.
int TextureMgr__RegisterTextureSet(TextureAnimFile* file, DatabaseChunk* chunk, TextureAnimFile** out, S32* outSize)
{
    SList__PushFront(&TextureMgr__GetCurrentSet()->anims, file);
    TextureDesc* desc = file->frames;
    for (int i = 0; i < file->count; i++, desc++) TextureSet__RelocatePointers(desc, (char*)file);
    file->target.id = TextureSet__GetTexture(TextureMgr__GetCurrentSet(), file->target.index);
    AddTextureFlags(file->target.id, 0x10);
    file->current = 0xFFFF;
    chunk->flags &= ~kChunkDiscard;
    *out = file;
    *outSize = chunk->size;
    return 1;
}

int fn_802B7ED0()
{
    return 0;
}

U16 TextureMgr__GetFramebufferTextureId()
{
    return lbl_803DAE68.framebufferTexture;
}

// The texture set loaded or used last.
TextureSet* TextureMgr__GetCurrentSet()
{
    return lbl_803DAE68.usedSets.head;
}

// Moves a texture set to the front of the list of sets in use.
void TextureMgr__MakeSetCurrent(TextureSet* set)
{
    SList__Remove(&lbl_803DAE68.usedSets, set);
    SList__PushFront(&lbl_803DAE68.usedSets, set);
}

// Called after the particles of a texture set are drawn.
void fn_802B7F34()
{
    lbl_804058CC = 0;
}

// Called before the particles of a texture set are drawn.
void fn_802B7F40() {}

// Texture id of a texture of the set.
U16 TextureSet__GetTexture(TextureSet* set, int index)
{
    return set->ids[index];
}

// Table of the set with 16 bytes per entry; screen sprites find their place in the texture there.
char* TextureSet__GetSprites(TextureSet* set)
{
    return set->palettes;
}

// Keeps the textures of the set when everything is unloaded without force.
void TextureSet__SetPersistent(TextureSet* set)
{
    set->persistent = 1;
    for (int i = 0; i < set->count; i++) AddTextureFlags(set->ids[i], kTexBind_Persistent);
}

// Frees a texture set with its textures and the animations that use it.
void TextureMgr__UnloadTextureSet(TextureSet* set)
{
    EffectHandle__ForgetTextureSet((int)set);
    for (int i = 0; i < set->count; i++) TexBind__Release(set->ids[i], 1);
    TextureAnim* next = lbl_803DAE68.anims.head;
    while (next) {
        TextureAnim* anim = next;
        next = next->next;
        if (anim->set == set) TextureMgr__DeleteAnim(anim);
    }
    MemFree(set->ids);
    if (set->palettes) MemFree(set->palettes);
    SList__Remove(&lbl_803DAE68.usedSets, set);
    SList__PushFront(&lbl_803DAE68.freeSets, set);
}

// Deletes a texture animation.
void TextureMgr__DeleteAnim(TextureAnim* anim)
{
    if (anim) {
        SList__Remove(&lbl_803DAE68.anims, anim);
        TextureAnim__dtor(anim, 3);
    }
}

// Called when the chunk of an animated texture is unloaded; walks the frames and does nothing with them.
void fn_802B80C4(TextureAnimFile* file)
{
    for (int i = 0; i < file->count; i++) {}
}

// Creates a texture with its mip levels and returns its id. If that fails, returns the texture loaded before it.
U16 gfxTexCache__LoadTexture(TextureSet* set, int index, TextureDesc* desc, TextureSetFile* file, int unused)
{
    U16 id = AllocateTexture();
    if (!CreateTextureLevel(id, 0, desc, 0)) {
        char text[100];
        sprintf(text, "*** Error loading texture \"%s\": gfxTexCache failed. Using bind %d\n", desc->name, lbl_804058D0);
        DebugPrintf(text);
        return lbl_804058D0;
    }
    lbl_804058D0 = id;
    if (desc->format & 0x800) TexBind__AddFlags(id, 4);
    if (desc->format & 0x4000) TexBind__AddFlags(id, 8);
    if (desc->format & 0x40) TexBind__AddFlags(id, 0x10);
    int level = 1;
    for (TextureDesc* mip = desc->mips; mip; mip = mip->mips) CreateTextureLevel(id, level++, mip, 0);
    return id;
}

}
