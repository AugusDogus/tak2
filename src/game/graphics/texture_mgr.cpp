// Animated textures, and the texture manager: loading and freeing of texture sets, copies of the screen as textures.
#include "game/functions.h"
#include "math/geom.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/gx.h"
#include "game/texture.h"

// Order of the colours of a palette in the texture memory of the PlayStation 2: the second and the third eight of each 32 change
// places. No code uses it.
static U8 kPaletteOrderPs2[256] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
    0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
    0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
    0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77,
    0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F,
    0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
    0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F,
    0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7,
    0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF,
    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7,
    0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF,
    0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7,
    0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF
};
TextureMgr gTextureMgr;
S32 gTextureAnimsEnabled = 1;
S32 gClearedByEndDraw = 0;                       // cleared by TextureSet__EndDraw, never read
U16 gLastTexture = 0;                       // the texture loaded last

extern "C" {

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
    static Mtx44 matrix;
    if (self->angle == 0.0f) matrix.SetIdentity();
    else matrix.SetRotZ(self->angle);
    matrix.m[3][0] = self->u;
    matrix.m[3][1] = self->v;
    return &matrix;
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
    TexBind__OnCreateDefaults();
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

// Called at the start of a frame; does nothing.
void TextureMgr__OnBeginFrame() {}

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

// Always 0. Particles and swooshes with the texture kTextureNone ask for it and then take the default texture.
int TextureMgr__GetNoTextureId()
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
    gClearedByEndDraw = 0;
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
