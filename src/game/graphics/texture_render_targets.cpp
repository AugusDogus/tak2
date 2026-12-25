// Texture manager: creating texture animations, replacing one texture by another, and the textures the frame buffer is copied to.
#include "game/functions.h"
#include "game/texture.h"

enum {
    kRenderTargetKinds = 3,
    kRenderTargetHandle = 0x8000,   // set in the handle of a render target
    kRenderTargetIndex = 0x7FFF
};

extern "C" {
unsigned short TextureMgr__GetDefaultTexture() { return gTextureMgr.defaultTexture; }

// Starts an animation of a texture set at `frame`; frameTime in milliseconds, -1 for one that does not advance.
TextureAnim* TextureAnim__Create(TextureSet* set, TextureAnimFile* file, U16 frame, S16 frameTime)
{
    TextureAnim* anim = TextureAnim__Init((TextureAnim*)Heap_New(sizeof(TextureAnim)), set, file, frame, frameTime);
    SList__PushFront(&gTextureMgr.anims, anim);
    return anim;
}

// Animation without frames, for moving texture coordinates only.
TextureAnim* TextureAnim__CreateForSet(TextureSet* set)
{
    TextureAnim* anim = TextureAnim__Init((TextureAnim*)Heap_New(sizeof(TextureAnim)), set, 0, 0, -1);
    SList__PushFront(&gTextureMgr.anims, anim);
    return anim;
}

static inline TextureAnimFile* FindAnimFile(TextureSet* set, int texture)
{
    TextureAnimFile* file = set->anims.head;
    while (file && file->target.id != set->ids[texture]) file = file->next;
    return file;
}

// Starts the animation of texture number `texture` of the set; 0 if it has none.
TextureAnim* TextureAnim__CreateForTexture(TextureSet* set, int texture, U16 frame, S16 frameTime)
{
    TextureAnimFile* file = FindAnimFile(set, texture);
    if (file) return TextureAnim__Create(set, file, frame, frameTime);
    return 0;
}

// While a replacement is on, replaceTo is used wherever replaceFrom is asked for.
unsigned short TextureMgr__GetReplaceTo() { return gTextureMgr.replaceTo; }
unsigned short TextureMgr__GetReplaceFrom() { return gTextureMgr.replaceFrom; }
char* TextureMgr__GetReplaceName() { return gTextureMgr.replaceName; }
unsigned short TextureMgr__IsReplaceSearching() { return gTextureMgr.replaceSearch; }
unsigned short TextureMgr__IsReplaceOn() { return gTextureMgr.replaceOn; }

// Replaces `texture` from now on; called when a texture with replaceName in its name is loaded.
void TextureMgr__StartReplace(U16 texture)
{
    TextureMgr* mgr = &gTextureMgr;
    mgr->replaceOn = 1;
    mgr->replaceFrom = texture;
}

// Clears the texture replacement and creates the render targets that targetDescs asks for.
void TextureMgr__CreateRenderTargets()
{
    strcpy(gTextureMgr.replaceName, "none");
    gTextureMgr.replaceFrom = 0;
    gTextureMgr.replaceTo = 0;
    gTextureMgr.replaceSearch = 0;
    gTextureMgr.replaceOn = 0;
    for (int kind = 0; kind < kRenderTargetKinds; kind++) {
        if (gTextureMgr.targetDescs[kind].count) {
            gTextureMgr.targetCounts[kind] = gTextureMgr.targetDescs[kind].count;
            gTextureMgr.targets[kind] = (TextureRenderTarget*)MemAlloc(gTextureMgr.targetCounts[kind] * sizeof(TextureRenderTarget), 8);
            memset(gTextureMgr.targets[kind], 0, gTextureMgr.targetCounts[kind] * sizeof(TextureRenderTarget));
            for (int i = 0; i < gTextureMgr.targetCounts[kind]; i++) {
                gTextureMgr.targets[kind][i].bind = 0;
                gTextureMgr.targets[kind][i].secondBind = 0;
                TextureMgr__InitRenderTargetSlot(&gTextureMgr.targets[kind][i], gTextureMgr.targetDescs[kind].width,
                    gTextureMgr.targetDescs[kind].height, gTextureMgr.targetDescs[kind].format, gTextureMgr.targetDescs[kind].secondWidth,
                    gTextureMgr.targetDescs[kind].secondHeight, gTextureMgr.targetDescs[kind].secondFormat);
                gTextureMgr.targets[kind][i].unused = 1;
            }
        }
    }
}

// Releases the textures of all render targets and frees the targets.
void TextureMgr__DestroyRenderTargets()
{
    for (int kind = 0; kind < kRenderTargetKinds; kind++) {
        if (gTextureMgr.targets[kind]) {
            for (int i = 0; i < gTextureMgr.targetCounts[kind]; i++) {
                if (gTextureMgr.targets[kind][i].bind) TexBind__Release(gTextureMgr.targets[kind][i].bind, 0);
                if (gTextureMgr.targets[kind][i].secondBind) TexBind__Release(gTextureMgr.targets[kind][i].secondBind, 0);
            }
            MemFree(gTextureMgr.targets[kind]);
            gTextureMgr.targets[kind] = 0;
            gTextureMgr.targetCounts[kind] = 0;
        }
    }
}

// Asks for `count` render targets of a kind; TextureMgr__ApplyRenderTargetDescs creates them. Without a second size it is the same as the first.
void TextureMgr__SetRenderTargetDesc(int kind, int count, int format, int width, int height, int secondFormat, int secondWidth, int secondHeight)
{
    if (!count) {
        if (gTextureMgr.targetDescs[kind].count) gTextureMgr.targetsChanged = 1;
        gTextureMgr.targetDescs[kind].count = count;
        return;
    }
    if (!secondWidth) {
        secondWidth = width;
        secondHeight = height;
        secondFormat = format;
    }
    if (gTextureMgr.targetDescs[kind].count != count || gTextureMgr.targetDescs[kind].format != format ||
        gTextureMgr.targetDescs[kind].width != width || gTextureMgr.targetDescs[kind].height != height ||
        gTextureMgr.targetDescs[kind].secondFormat != secondFormat || gTextureMgr.targetDescs[kind].secondWidth != secondWidth ||
        gTextureMgr.targetDescs[kind].secondHeight != secondHeight)
        gTextureMgr.targetsChanged = 1;
    gTextureMgr.targetDescs[kind].count = count;
    gTextureMgr.targetDescs[kind].format = format;
    gTextureMgr.targetDescs[kind].width = width;
    gTextureMgr.targetDescs[kind].height = height;
    gTextureMgr.targetDescs[kind].secondFormat = secondFormat;
    gTextureMgr.targetDescs[kind].secondWidth = secondWidth;
    gTextureMgr.targetDescs[kind].secondHeight = secondHeight;
}

// If the wanted render targets have changed: unloads all textures but the persistent ones and creates the render targets
// and the default texture again.
void TextureMgr__ApplyRenderTargetDescs()
{
    TextureMgr* mgr = &gTextureMgr;
    if (mgr->targetsChanged) {
        TextureMgr__UnloadAll(0);
        TextureMgr__CreateDefaults();
        mgr->targetsChanged = 0;
    }
}

static inline TextureRenderTarget* GetTarget(int kind, unsigned handle)
{
    unsigned index = handle & kRenderTargetIndex;
    return gTextureMgr.targets[kind] + index;
}

// Makes a render target the current one, with a viewport of its size. The callee ignores arg.
void TextureMgr__BindRenderTarget(int kind, int handle, int arg)
{
    TexBind__BeginRenderTarget(gTextureMgr.targets[kind][handle & kRenderTargetIndex].bind, arg);
}

// Texture id, size and format of a render target; each pointer may be null.
void TextureMgr__GetRenderTargetBinds(int kind, unsigned handle, U16* texture, U16* width, U16* height, U16* format)
{
    TextureRenderTarget* target = GetTarget(kind, handle);
    if (texture) *texture = target->bind;
    if (width) *width = target->width;
    if (height) *height = target->height;
    if (format) *format = target->format;
}

void TextureMgr__GetRenderTargetSecondaryBinds(int kind, unsigned handle, U16* texture, U16* width, U16* height, U16* format)
{
    TextureRenderTarget* target = GetTarget(kind, handle);
    if (texture) *texture = target->secondBind;
    if (width) *width = target->secondWidth;
    if (height) *height = target->secondHeight;
    if (format) *format = target->secondFormat;
}

// Handle of an unused render target, 0 if there is none.
unsigned TextureMgr__AllocRenderTarget(int kind)
{
    TextureMgr* mgr = &gTextureMgr;
    if (!mgr->targets[kind]) return 0;
    int count = mgr->targetCounts[kind];
    TextureRenderTarget* target = mgr->targets[kind];
    for (int i = 0; i < count; i++, target++) {
        if (target->unused) {
            target->unused = 0;
            return i | kRenderTargetHandle;
        }
    }
    return 0;
}

void TextureMgr__FreeRenderTarget(int kind, unsigned handle)
{
    GetTarget(kind, handle)->unused = 1;
}

void TextureAnim__SetAllEnabled(int enabled)
{
    for (TextureAnim* anim = gTextureMgr.anims.head; anim; anim = anim->next) {
        if (enabled) anim->flags = anim->flags | kTextureAnim_Enabled;
        else anim->flags = anim->flags & ~kTextureAnim_Enabled;
    }
}
}
