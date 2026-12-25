// Animated textures, and the texture manager: loading and freeing of texture sets, copies of the screen as textures.
#include "game/functions.h"
#include "math/geom.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/gx.h"
#include "game/texture.h"

extern "C" {
extern S32 lbl_804058CC;                    // cleared by TextureSet__EndDraw, never read
extern U16 gLastTexture;                    // the texture loaded last
extern S32 gTextureAnimMatrixSet;                    // set once gTextureAnimMatrix exists
extern Mtx44 gTextureAnimMatrix;                  // result of TextureAnim__GetMatrix

// Constructor. The animation starts at `frame` and shows each frame for `frameTime` milliseconds.
TextureAnim* TextureAnim__Init(TextureAnim* self, TextureSet* set, TextureAnimFile* file, U16 frame, S16 frameTime)
{
    int enabled = gTextureAnimsEnabled;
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
void TextureAnim__SetFrame(TextureAnim* self, U16 frame)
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
            TexBind__SetImageData(file->target.id, &file->frames[frame]);
            self->file->current = self->frame;
        }
    }
}

// Texture coordinate matrix of the animation. It is valid until the next call.
Mtx44* TextureAnim__GetMatrix(TextureAnim* self)
{
    if (!gTextureAnimMatrixSet) gTextureAnimMatrixSet = 1;
    if (self->angle == 0.0f) gTextureAnimMatrix.SetIdentity();
    else gTextureAnimMatrix.SetRotZ(self->angle);
    gTextureAnimMatrix.m[3][0] = self->u;
    gTextureAnimMatrix.m[3][1] = self->v;
    return &gTextureAnimMatrix;
}

// Sets the manager up with room for `setCount` texture sets.
int TextureMgr__Init(int setCount)
{
    memset(&gTextureMgr, 0, sizeof(TextureMgr));
    gTextureMgr.defaultTexture = 0;
    gTextureMgr.targetsChanged = 0;
    gTextureMgr.setCount = setCount;
    gTextureMgr.sets = (TextureSet*)MemAlloc(setCount * sizeof(TextureSet), 8);
    SList__Init(&gTextureMgr.freeSets, 0);
    SList__LinkArray(&gTextureMgr.freeSets, gTextureMgr.sets, gTextureMgr.setCount, sizeof(TextureSet));
    SList__Init(&gTextureMgr.usedSets, 0);
    SList__Init(&gTextureMgr.anims, 0);
    TexBind__InitTable();
    TextureMgr__CreateDefaults();
    return 1;
}

// Creates the render targets and the default texture.
void TextureMgr__CreateDefaults()
{
    fn_802BEF48();
    TextureMgr__CreateRenderTargets();
    TexBind__CreateWhite(&gTextureMgr);
}

// Frees all animations and textures. With `force` also the persistent textures and the table of texture ids.
void TextureMgr__UnloadAll(int force)
{
    TextureAnim* next = gTextureMgr.anims.head;
    while (next) {
        TextureAnim* anim = next;
        next = next->next;
        TextureMgr__DeleteAnim(anim);
    }
    TextureMgr__DestroyRenderTargets();
    TexBind__ReleaseWhite(&gTextureMgr);
    TextureMgr__ReleaseScreenTextures();
    TexBind__ReleaseAll(force);
}

// Shuts the manager down.
void TextureMgr__Shutdown()
{
    TextureMgr* mgr = &gTextureMgr;
    if (mgr->sets) {
        TextureMgr__UnloadAll(1);
        MemFree(mgr->sets);
    }
}

void TextureMgr__UpdateAnimations()
{
    short dt = (int)(gTime.dt * 1000.0f);
    for (TextureAnim* anim = gTextureMgr.anims.head; anim; anim = anim->next) TextureAnim__Update(anim, dt);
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
    TextureSet* set = (TextureSet*)SList__PopFront(&gTextureMgr.freeSets);
    int none = 0;                           // a separate variable: the order of the stores needs it
    SList__PushFront(&gTextureMgr.usedSets, set);
    set->count = file->count;
    set->partCount = file->partCount;
    set->parts = 0;
    set->materials = 0;
    set->persistent = none;
    strcpy(set->name, file->name);
    SList__Init(&set->anims, 0);
    set->ids = (U16*)MemAlloc(set->count * sizeof(U16), 8);
    if (set->partCount) {
        ImagePart* parts = (ImagePart*)((char*)file + file->partOffset);
        set->parts = (ImagePart*)MemAlloc(set->partCount * sizeof(ImagePart), 8);
        memcpy(set->parts, parts, set->partCount * sizeof(ImagePart));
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

// The texture for copies of the back buffer, created again if the format changes. Without a format it is RGB565.
// The first two arguments are not used, here and in the two capture functions.
short TextureMgr__GetScreenTexture(float, int, unsigned format)
{
    if (!(format & (kFormat_KindMask | kFormat_SizeMask))) format |= kFormat_Color | 2;
    if (gTextureMgr.screenTexture) {
        if (gTextureMgr.screenFormat == format) return gTextureMgr.screenTexture;
        TexBind__Release(gTextureMgr.screenTexture, 0);
    }
    gTextureMgr.screenTexture = TexBind__Alloc();
    gTextureMgr.screenFormat = format;
    TextureDesc desc;
    memset(&desc, 0, sizeof(TextureDesc));
    int width = gDisplay.width;
    int height = gDisplay.height;
    desc.width = width;
    desc.height = height;
    desc.format = gTextureMgr.screenFormat;
    TexBind__Create(gTextureMgr.screenTexture, 0, &desc, 1);
    return gTextureMgr.screenTexture;
}

// The texture for copies of the frame buffer, created if there is none.
short TextureMgr__GetFramebufferTexture()
{
    TextureMgr* mgr = &gTextureMgr;
    short result;
    int current = mgr->framebufferTexture;
    int id = (U16)current;
    if (id == 0) {
        mgr->framebufferTexture = TexBind__Alloc();
        mgr->framebufferCaptured = id;
        TextureDesc desc;
        memset(&desc, 0, sizeof(TextureDesc));
        int width = gDisplay.width;
        int height = gDisplay.height;
        desc.width = width;
        desc.height = height;
        desc.format = kFormat_Color | 2;
        TexBind__Create(mgr->framebufferTexture, 0, &desc, 1);
        result = mgr->framebufferTexture;
    } else {
        result = (short)current;
    }
    return result;
}

void TextureMgr__ReleaseScreenTextures()
{
    TextureMgr* mgr = &gTextureMgr;
    if (mgr->unk_14) {
        TexBind__Release(mgr->unk_14, 0);
        mgr->unk_14 = 0;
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
short TextureMgr__CaptureScreenTexture(int, int, float)
{
    TextureMgr* mgr = &gTextureMgr;
    int gxFormat = GX_TF_RGB565;
    U16 id = mgr->screenTexture;
    U16 width = TexBind__GetWidth(id);
    U16 height = TexBind__GetHeight(id);
    int image = (int)TexBind__GetImageData(id);
    if (!image) return 0;
    if ((mgr->screenFormat & (kFormat_KindMask | kFormat_SizeMask)) == (kFormat_IntensityAlpha | 2)) gxFormat = GX_TF_IA8;
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, gxFormat, 0);
    GXCopyTex(image, 0);
    GXPixModeSync();
    return id;
}

short TextureMgr__CaptureScreen(int multiply, int force, float scale)
{
    return TextureMgr__CaptureScreenTexture(multiply, force, scale);
}

// Copies the frame buffer to its texture and returns the texture, 0 if there is none.
short TextureMgr__CaptureFramebufferTexture()
{
    TextureMgr* mgr = &gTextureMgr;
    U16 id = mgr->framebufferTexture;
    if (id == 0) return 0;
    U16 width = TexBind__GetWidth(id);
    U16 height = TexBind__GetHeight(id);
    int image = (int)TexBind__GetImageData(id);
    if (image == 0) {
        mgr->framebufferCaptured = image;
        return 0;
    }
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, GX_TF_RGB565, 0);
    GXCopyTex((int)TexBind__GetImageData(id), 0);
    GXPixModeSync();
    mgr->framebufferCaptured = 1;
    return id;
}

// Whether the frame buffer texture holds a picture.
int TextureMgr__IsFramebufferCaptured()
{
    return gTextureMgr.framebufferCaptured;
}

void TextureMgr__SetFramebufferCaptured(int captured)
{
    gTextureMgr.framebufferCaptured = captured;
}

// Registers the chunk of an animated texture with the texture set loaded last. The name is wrong: the chunk is not a set.
int TextureMgr__RegisterAnimFile(TextureAnimFile* file, DatabaseChunk* chunk, TextureAnimFile** out, S32* outSize)
{
    SList__PushFront(&TextureMgr__GetCurrentSet()->anims, file);
    TextureDesc* desc = file->frames;
    for (int i = 0; i < file->count; i++, desc++) TextureSet__RelocatePointers(desc, (char*)file);
    file->target.id = TextureSet__GetTexture(TextureMgr__GetCurrentSet(), file->target.index);
    TexBind__AddFlags(file->target.id, 0x10);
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
    return gTextureMgr.framebufferTexture;
}

// The texture set loaded or used last.
TextureSet* TextureMgr__GetCurrentSet()
{
    return gTextureMgr.usedSets.head;
}

// Moves a texture set to the front of the list of sets in use.
void TextureMgr__MakeSetCurrent(TextureSet* set)
{
    SList__Remove(&gTextureMgr.usedSets, set);
    SList__PushFront(&gTextureMgr.usedSets, set);
}

// Called after the particles of a texture set are drawn.
void TextureSet__EndDraw(TextureSet*, int)
{
    lbl_804058CC = 0;
}

// Called before the particles of a texture set are drawn.
void TextureSet__BeginDraw(TextureSet*, int) {}

// Texture id of a texture of the set.
U16 TextureSet__GetTexture(TextureSet* set, int index)
{
    return set->ids[index];
}

// Table of the parts of all images of the set.
ImagePart* TextureSet__GetSprites(TextureSet* set)
{
    return set->parts;
}

// Keeps the textures of the set when everything is unloaded without force.
void TextureSet__SetPersistent(TextureSet* set)
{
    set->persistent = 1;
    for (int i = 0; i < set->count; i++) TexBind__AddFlags(set->ids[i], kTexBind_Persistent);
}

// Frees a texture set with its textures and the animations that use it.
void TextureMgr__UnloadTextureSet(TextureSet* set)
{
    EffectHandle__ForgetTextureSet(set);
    for (int i = 0; i < set->count; i++) TexBind__Release(set->ids[i], 1);
    TextureAnim* next = gTextureMgr.anims.head;
    while (next) {
        TextureAnim* anim = next;
        next = next->next;
        if (anim->set == set) TextureMgr__DeleteAnim(anim);
    }
    MemFree(set->ids);
    if (set->parts) MemFree(set->parts);
    SList__Remove(&gTextureMgr.usedSets, set);
    SList__PushFront(&gTextureMgr.freeSets, set);
}

// Deletes a texture animation.
void TextureMgr__DeleteAnim(TextureAnim* anim)
{
    if (anim) {
        SList__Remove(&gTextureMgr.anims, anim);
        TextureAnim__dtor(anim, 3);
    }
}

// Called when the chunk of an animated texture is unloaded; walks the frames and does nothing with them.
void TextureMgr__UnloadAnimFile(TextureAnimFile* file)
{
    for (int i = 0; i < file->count; i++) {}
}

// Creates a texture with its mip levels and returns its id. If that fails, returns the texture loaded before it.
U16 gfxTexCache__LoadTexture(TextureSet* set, int index, TextureDesc* desc, TextureSetFile* file, int unused)
{
    U16 id = TexBind__Alloc();
    if (!TexBind__Create(id, 0, desc, 0)) {
        char text[100];
        sprintf(text, "*** Error loading texture \"%s\": gfxTexCache failed. Using bind %d\n", desc->name, gLastTexture);
        DebugPrintf(text);
        return gLastTexture;
    }
    gLastTexture = id;
    if (desc->format & 0x800) TexBind__AddFlags(id, 4);
    if (desc->format & kFormat_Rotated) TexBind__AddFlags(id, kTexBind_Rotated);
    if (desc->format & 0x40) TexBind__AddFlags(id, 0x10);
    int level = 1;
    for (TextureDesc* mip = desc->mips; mip; mip = mip->mips) TexBind__Create(id, level++, mip, 0);
    return id;
}

}
