// Texture manager: creating texture animations, replacing one texture by another, and the textures the frame buffer is copied to.
#define OWNS_802B81D8
#include "game/functions.h"
#include "game/texture.h"

enum {
    kRenderTargetKinds = 3,
    kRenderTargetHandle = 0x8000,   // set in the handle of a render target
    kRenderTargetIndex = 0x7FFF
};

extern "C" {
unsigned short TextureMgr__GetDefaultTexture() { return lbl_803DAE68.defaultTexture; }

// Starts an animation of a texture set at `frame`; frameTime in milliseconds, -1 for one that does not advance.
TextureAnim* TextureAnim__Create(TextureSet* set, TextureAnimFile* file, int frame, int frameTime)
{
    void* memory = Heap_New(sizeof(TextureAnim));
    TextureAnim* anim = (TextureAnim*)TextureAnim__Init(memory, (int)set, (int)file, frame, frameTime);
    SList__PushFront(&lbl_803DAE68.anims, anim);
    return anim;
}

// Animation without frames, for moving texture coordinates only.
TextureAnim* TextureAnim__CreateForSet(TextureSet* set)
{
    void* memory = Heap_New(sizeof(TextureAnim));
    TextureAnim* anim = (TextureAnim*)TextureAnim__Init(memory, (int)set, 0, 0, -1);
    SList__PushFront(&lbl_803DAE68.anims, anim);
    return anim;
}

static inline TextureAnimFile* FindAnimFile(TextureSet* set, int texture)
{
    TextureAnimFile* file = set->anims.head;
    while (file && file->target.id != set->ids[texture]) file = file->next;
    return file;
}

// Starts the animation of texture number `texture` of the set; 0 if it has none.
TextureAnim* TextureAnim__CreateForTexture(TextureSet* set, int texture, int frame, int frameTime)
{
    TextureAnimFile* file = FindAnimFile(set, texture);
    if (file) return TextureAnim__Create(set, file, frame, frameTime);
    return 0;
}

// While a replacement is on, replaceTo is used wherever replaceFrom is asked for.
unsigned short TextureMgr__GetReplaceTo() { return lbl_803DAE68.replaceTo; }
unsigned short TextureMgr__GetReplaceFrom() { return lbl_803DAE68.replaceFrom; }
char* TextureMgr__GetReplaceName() { return lbl_803DAE68.replaceName; }
unsigned short TextureMgr__IsReplaceSearching() { return lbl_803DAE68.replaceSearch; }
unsigned short TextureMgr__IsReplaceOn() { return lbl_803DAE68.replaceOn; }

// Replaces `texture` from now on; called when a texture with replaceName in its name is loaded.
void TextureMgr__StartReplace(short texture)
{
    TextureMgr* mgr = &lbl_803DAE68;
    mgr->replaceOn = 1;
    mgr->replaceFrom = texture;
}

// Clears the texture replacement and creates the render targets that targetDescs asks for.
void TextureMgr__CreateRenderTargets()
{
    strcpy(lbl_803DAE68.replaceName, "none");
    lbl_803DAE68.replaceFrom = 0;
    lbl_803DAE68.replaceTo = 0;
    lbl_803DAE68.replaceSearch = 0;
    lbl_803DAE68.replaceOn = 0;
    for (int kind = 0; kind < kRenderTargetKinds; kind++) {
        if (lbl_803DAE68.targetDescs[kind].count) {
            lbl_803DAE68.targetCounts[kind] = lbl_803DAE68.targetDescs[kind].count;
            lbl_803DAE68.targets[kind] = (TextureRenderTarget*)MemAlloc(lbl_803DAE68.targetCounts[kind] * sizeof(TextureRenderTarget), 8);
            memset(lbl_803DAE68.targets[kind], 0, lbl_803DAE68.targetCounts[kind] * sizeof(TextureRenderTarget));
            for (int i = 0; i < lbl_803DAE68.targetCounts[kind]; i++) {
                lbl_803DAE68.targets[kind][i].bind = 0;
                lbl_803DAE68.targets[kind][i].secondBind = 0;
                TextureMgr__InitRenderTargetSlot(&lbl_803DAE68.targets[kind][i], lbl_803DAE68.targetDescs[kind].width,
                    lbl_803DAE68.targetDescs[kind].height, lbl_803DAE68.targetDescs[kind].format, lbl_803DAE68.targetDescs[kind].secondWidth,
                    lbl_803DAE68.targetDescs[kind].secondHeight, lbl_803DAE68.targetDescs[kind].secondFormat);
                lbl_803DAE68.targets[kind][i].unused = 1;
            }
        }
    }
}

// Releases the textures of all render targets and frees the targets.
void TextureMgr__DestroyRenderTargets()
{
    for (int kind = 0; kind < kRenderTargetKinds; kind++) {
        if (lbl_803DAE68.targets[kind]) {
            for (int i = 0; i < lbl_803DAE68.targetCounts[kind]; i++) {
                if (lbl_803DAE68.targets[kind][i].bind) TexBind__Release(lbl_803DAE68.targets[kind][i].bind, 0);
                if (lbl_803DAE68.targets[kind][i].secondBind) TexBind__Release(lbl_803DAE68.targets[kind][i].secondBind, 0);
            }
            MemFree(lbl_803DAE68.targets[kind]);
            lbl_803DAE68.targets[kind] = 0;
            lbl_803DAE68.targetCounts[kind] = 0;
        }
    }
}

// Asks for `count` render targets of a kind; TextureMgr__ApplyRenderTargetDescs creates them. Without a second size it is the same as the first.
void TextureMgr__SetRenderTargetDesc(int kind, int count, int format, int width, int height, int secondFormat, int secondWidth, int secondHeight)
{
    if (!count) {
        if (lbl_803DAE68.targetDescs[kind].count) lbl_803DAE68.targetsChanged = 1;
        lbl_803DAE68.targetDescs[kind].count = count;
        return;
    }
    if (!secondWidth) {
        secondWidth = width;
        secondHeight = height;
        secondFormat = format;
    }
    if (lbl_803DAE68.targetDescs[kind].count != count || lbl_803DAE68.targetDescs[kind].format != format ||
        lbl_803DAE68.targetDescs[kind].width != width || lbl_803DAE68.targetDescs[kind].height != height ||
        lbl_803DAE68.targetDescs[kind].secondFormat != secondFormat || lbl_803DAE68.targetDescs[kind].secondWidth != secondWidth ||
        lbl_803DAE68.targetDescs[kind].secondHeight != secondHeight)
        lbl_803DAE68.targetsChanged = 1;
    lbl_803DAE68.targetDescs[kind].count = count;
    lbl_803DAE68.targetDescs[kind].format = format;
    lbl_803DAE68.targetDescs[kind].width = width;
    lbl_803DAE68.targetDescs[kind].height = height;
    lbl_803DAE68.targetDescs[kind].secondFormat = secondFormat;
    lbl_803DAE68.targetDescs[kind].secondWidth = secondWidth;
    lbl_803DAE68.targetDescs[kind].secondHeight = secondHeight;
}

// Unloads all textures and starts the manager again if the wanted render targets have changed.
void TextureMgr__ApplyRenderTargetDescs()
{
    TextureMgr* mgr = &lbl_803DAE68;
    if (mgr->targetsChanged) {
        TextureMgr__UnloadAll(0);
        TextureMgr__CreateDefaults();
        mgr->targetsChanged = 0;
    }
}

static inline TextureRenderTarget* GetTarget(int kind, unsigned handle)
{
    unsigned index = handle & kRenderTargetIndex;
    return lbl_803DAE68.targets[kind] + index;
}

// Makes a render target the current one, with a viewport of its size. The callee ignores arg.
void TextureMgr__BindRenderTarget(int kind, int handle, int arg)
{
    TexBind__BeginRenderTarget(lbl_803DAE68.targets[kind][handle & kRenderTargetIndex].bind, arg);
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
    TextureMgr* mgr = &lbl_803DAE68;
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
    for (TextureAnim* anim = lbl_803DAE68.anims.head; anim; anim = anim->next) {
        if (enabled) anim->flags = anim->flags | kTextureAnim_Enabled;
        else anim->flags = anim->flags & ~kTextureAnim_Enabled;
    }
}
}
