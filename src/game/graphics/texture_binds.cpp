// The texture ids: 30 blocks of 100 TexBinds, how a texture gets its image, palette, wrap mode and filter, the GX display
// lists that load it, copies of the frame buffer, and the setters of the texture stages.
#define OWNS_802BED14
#include "game/functions.h"
#include "game/array.h"
#include "game/gfx.h"
#include "game/texture.h"

// TextureDesc::format
enum {
    kFormat_SizeMask = 7,               // 0: 4 bits per pixel, 1: 8, 2: 16, 3: 24, 4: 32, 5: compressed
    kFormat_KindMask = 0x38,
    kFormat_Color = 0,
    kFormat_Palette = 0x08,
    kFormat_IntensityAlpha = 0x10,
    kFormat_ColorAlpha = 0x18,
    kFormat_PaletteAlpha = 0x28,
    kFormat_SecondImage = 0x8000        // alpha in a second image or palette
};

// The GX values that are used here.
enum { kGxTexture_I8 = 1, kGxTexture_IA4 = 2, kGxTexture_IA8 = 3, kGxTexture_RGB565 = 4, kGxTexture_RGB5A3 = 5,
       kGxTexture_RGBA8 = 6, kGxTexture_C4 = 8, kGxTexture_C8 = 9, kGxTexture_C14X2 = 10, kGxTexture_CMPR = 14 };
enum { kGxPalette_IA8 = 0, kGxPalette_RGB565 = 1, kGxPalette_RGB5A3 = 2 };
enum { kGxFilter_Near = 0, kGxFilter_Linear = 1, kGxFilter_NearMipNear = 2, kGxFilter_LinearMipNear = 3,
       kGxFilter_NearMipLinear = 4, kGxFilter_LinearMipLinear = 5 };
enum { kGxWrap_Clamp = 0, kGxWrap_Repeat = 1 };
enum { kGxCache_32K = 0, kGxCache_None = 3 };

// lbl_804060C0
enum {
    kTexLock_Bind = 1,
    kTexLock_Wrap = 2,
    kTexLock_Filter = 4
};

enum {
    kBlockCount = 30,
    kBlockSize = 100,
    kNoTexture = 0xFFFF
};

// Display list that is being written.
struct GDLObj {
    GP(char) start;
    U32 length;
    GP(char) ptr;
    GP(char) top;
};

extern "C" {
extern GDLObj* __GDCurrentDL;
extern U16 lbl_804060BC;                // texture that the frame buffer is copied to
extern char lbl_803DA513[];             // 31 bytes after the start of the buffer of the white texture

int GXGetTexBufferSize(unsigned short width, unsigned short height, int format, int mipmap, int maxLod);

// The texture that the TextureMgr replaces by another.
int IsTextureReplaced() asm("TextureMgr__IsReplaceOn");
unsigned short ReplacedTexture() asm("TextureMgr__GetReplaceFrom");
unsigned short ReplacementTexture() asm("TextureMgr__GetReplaceTo");
char* ReplaceName() asm("TextureMgr__GetReplaceName");
int IsReplaceSearchOn() asm("TextureMgr__IsReplaceSearching");
void SetReplacedTexture(unsigned short id) asm("TextureMgr__StartReplace");
void SetTextureStage(int stage, int slot, int value) asm("TextureStageState__Store");

TexBindBlock* TexBind__FindBlock(TexBindTable* table, int id);
void TexBind__Release(int id, int force);
void TexBind__SetWrap(unsigned short id, int wrapS, int wrapT, int force);
void TexBind__SetFilter(unsigned short id, int filter, int force);
void TexBind__FreeLists(TexBind* bind);
void TexBind__BuildList(TexBind* bind, int unit, int coord);
void TexBind__ComputeTmemCacheRegions(TexBind* bind, int unit, S32* even, S32* evenSize, S32* odd, S32* oddSize);
void TexBind__ComputeTlutAddress(int unit, S32* tmem);
}

static inline TexBind* FindTexBind(TexBindTable* table, int id)
{
    TexBindBlock* block = TexBind__FindBlock(table, id);
    if (!block) return 0;
    return block->Get(id);
}

// The texture with this id, or the one that replaces it.
static inline TexBind* GetTexBind(int id)
{
    TexBindTable* table = gGfxState244;
    if (IsTextureReplaced()) {
        ReplacementTexture();
        if (id == ReplacedTexture()) id = ReplacementTexture();
    }
    return FindTexBind(table, id);
}

// Frees p once the GPU is done with the frame that is built now.
static inline void AddFreeBlock(FrameMemory* memory)
{
    memory->current = new DeferredFrees;
    MemDebugStub(memory->current);
    memory->frees.AddHead(memory->current);
}
static inline void FreeAfterFrame(FrameMemory* memory, void* p)
{
    if (!memory->current) AddFreeBlock(memory);
    if (!memory->current->Add(p)) {
        AddFreeBlock(memory);
        memory->current->Add(p);
    }
}

// The next id in use after `id`, 0 if there is none.
static inline unsigned short NextUsed(unsigned short id)
{
    TexBindTable* table = gGfxState244;
    unsigned end = kBlockCount * kBlockSize;
    do {
        id = id + 1;
        TexBindBlock* block = TexBind__FindBlock(table, id);
        if (block->unused == kBlockSize) {
            id = block->first + kBlockSize - 1;
        } else {
            if (block->Get(id)->flags & kTexBind_Used) return id;
        }
    } while (id < end);
    return 0;
}

extern "C" {
// Creates the table without any binds. The first id is 1.
void TexBind__InitTable()
{
    TexBindTable* table = PORT_NEW(TexBindTable);
    table->last = 0;
    TexBindBlock* block = table->blocks;
    int first = 1;
    for (int i = 0; i < kBlockCount; i++) {
        block->first = first;
        block->unused = kBlockSize;
        first += kBlockSize;
        block->binds = 0;
        block++;
    }
    gGfxState244 = table;
    MemDebugStub(table);
    for (int unit = 7; unit >= 0; unit--) lbl_803DAFA0[unit] = 0;
    lbl_804060C0 = 0;
}

// Releases all textures. `force` includes the persistent ones and deletes the table.
void TexBind__ReleaseAll(int force)
{
    unsigned short id = NextUsed(0);
    while (id) {
        TexBind__Release(id, force);
        id = NextUsed(id);
    }
    if (force) {
        TexBindTable* table = gGfxState244;
        if (table) {
            TexBindBlock* block = table->blocks + kBlockCount;
            while (table->blocks != block) {
                block--;
                if (block->binds) MemFree(block->binds);
            }
            delete table;
        }
        gGfxState244 = 0;
    }
}

void fn_802BEF44() {}

void fn_802BEF48() {}

// Takes a free texture id, kNoTexture if there is none. The binds of a block are allocated with its first id.
unsigned short TexBind__Alloc()
{
    TexBindTable* table = gGfxState244;
    TexBindBlock* block = table->blocks;
    if (!block->unused) {
        int n = kBlockCount;
        do {
            block++;
            if (block->unused) break;
        } while (--n);
    }
    if (!block->binds) {
        block->binds = (TexBind*)MemAlloc(kBlockSize * sizeof(TexBind), 8);
        MemDebugStub(block->binds);
        memset(block->binds, 0, kBlockSize * sizeof(TexBind));
    }
    TexBind* bind = block->binds;
    int found;
    int i;
    for (i = 0; i < kBlockSize; bind++, i++) {
        unsigned short flags = bind->flags;
        if (flags & kTexBind_Used) continue;
        bind->flags = flags | kTexBind_Used;
        block->unused--;
        found = block->first + i;
        goto done;
    }
    found = kNoTexture;
done:
    unsigned short id = found;
    if (id > table->last) table->last = id;
    return id;
}

// Releases a texture id with its image, palette and display lists. A persistent texture only loses its display lists,
// unless `force` is set.
void TexBind__Release(int id, int force)
{
    TexBind* bind = FindTexBind(gGfxState244, id);
    TexBind__FreeLists(bind);
    if (force == 0 && (bind->flags & kTexBind_Persistent)) return;
    if (bind->flags & kTexBind_Used) {
        if (bind->state & kTexBind_OwnsImage) FreeAfterFrame(lbl_8040586C, bind->image);
        if (bind->flags & kTexBind_Palette) {
            if (bind->state & kTexBind_OwnsPalette) FreeAfterFrame(lbl_8040586C, bind->tlut);
        }
        TexBindBlock* block = TexBind__FindBlock(gGfxState244, id);
        memset(block->Get(id), 0, sizeof(TexBind));
        block->unused++;
        if (block->unused == kBlockSize) {
            MemFree(block->binds);
            block->binds = 0;
        }
    }
    for (int unit = 0; unit < 8; unit++) {
        if (lbl_803DAFA0[unit] == bind) lbl_803DAFA0[unit] = 0;
    }
}

void TexBind__AddFlags(int id, unsigned short flags)
{
    GetTexBind(id)->flags |= flags;
}

void TexBind__ClearFlags(unsigned short id, unsigned short flags)
{
    GetTexBind(id)->flags &= ~flags;
}

int TexBind__TestFlags(int id, int flags)
{
    return (GetTexBind(id)->flags & flags) != 0;
}

// Sets up a texture from its description. With `copy` it gets an image and a palette of its own, which are not filled;
// otherwise it uses those of the description. With `skip` it does nothing. Always returns 1.
int TexBind__Create(unsigned short id, int skip, TextureDesc* desc, int copy)
{
    TextureDesc* mips = desc->mips;
    if (skip) return 1;
    TexBind* bind = GetTexBind(id);
    bind->state = 0;
    TexBind__ClearFlags(id, kTexBind_Palette);
    bind->width = desc->width;
    bind->height = desc->height;
    // The sizes without a GX format leave the format as it is.
    switch (desc->format & kFormat_KindMask) {
    case kFormat_Color:
        switch (desc->format & kFormat_SizeMask) {
        case 5: bind->gxFormat[0] = kGxTexture_CMPR; break;
        case 4: break;
        case 3: break;
        case 2: bind->gxFormat[0] = kGxTexture_RGB565; break;
        case 1: break;
        case 0: break;
        }
        break;
    case kFormat_ColorAlpha:
        switch (desc->format & kFormat_SizeMask) {
        case 0: break;
        case 1: break;
        case 2: bind->gxFormat[0] = kGxTexture_RGB5A3; break;
        case 4:
            if (desc->format & kFormat_SecondImage) {
                bind->gxFormat[0] = kGxTexture_CMPR;
                bind->gxFormat[1] = kGxTexture_I8;
            } else {
                bind->gxFormat[0] = kGxTexture_RGBA8;
            }
            break;
        }
        break;
    case kFormat_Palette:
    case kFormat_PaletteAlpha:
        switch (desc->format & kFormat_SizeMask) {
        case 2: bind->gxFormat[0] = kGxTexture_C14X2; break;
        case 1:
            bind->gxFormat[0] = kGxTexture_C8;
            bind->gxFormat[1] = kGxTexture_C8;
            bind->tlutFormat[1] = kGxPalette_IA8;
            break;
        case 0:
            bind->gxFormat[0] = kGxTexture_C4;
            bind->gxFormat[1] = kGxTexture_C4;
            bind->tlutFormat[1] = kGxPalette_IA8;
            break;
        }
        break;
    case kFormat_IntensityAlpha:
        switch (desc->format & kFormat_SizeMask) {
        case 2: bind->gxFormat[0] = kGxTexture_IA8; break;
        case 1: bind->gxFormat[0] = kGxTexture_IA4; break;
        case 0: break;
        }
        break;
    }
    bind->imageSize = GXGetTexBufferSize(desc->width, desc->height, bind->gxFormat[0], 0, 0);
    if (copy) {
        bind->image = (char*)MemAlloc(bind->imageSize, 32);
        if (bind->image) bind->state |= kTexBind_OwnsImage;
    } else {
        bind->image = desc->data;
    }
    if ((desc->format & kFormat_KindMask) == kFormat_Palette || (desc->format & kFormat_KindMask) == kFormat_PaletteAlpha) {
        int colors;
        bind->flags |= kTexBind_Palette;
        // tlutEntries counts groups of 16 colours.
        if (bind->gxFormat[0] == kGxTexture_C4) {
            bind->tlutEntries = 1;
            colors = 16;
        } else {
            bind->tlutEntries = 16;
            colors = 256;
        }
        bind->tlutSize = colors * 2;
        if (copy) {
            bind->tlut = (char*)MemAlloc(bind->tlutSize, 32);
            if (bind->tlut) bind->state |= kTexBind_OwnsPalette;
        } else {
            bind->tlut = desc->tlut;
        }
        if ((desc->format & kFormat_KindMask) == kFormat_PaletteAlpha) {
            bind->tlutFormat[0] = kGxPalette_IA8;
        } else if (desc->format & kFormat_SecondImage) {
            bind->tlutFormat[0] = kGxPalette_RGB565;
            bind->state |= kTexBind_SecondImage;
        } else {
            bind->tlutFormat[0] = kGxPalette_RGB5A3;
        }
    } else if (desc->format & kFormat_SecondImage) {
        bind->state |= kTexBind_SecondImage;
    }
    bind->wrapS = 0;
    bind->wrapT = 0;
    int noLevels = 0;
    TexBind__SetWrap(id, 0, 0, 1);
    bind->filter = 1;
    bind->levels = noLevels;
    while (mips) {
        mips = mips->mips;
        bind->filter = 5;
        bind->levels++;
    }
    TexBind__SetFilter(id, bind->filter, 1);
    bind->state |= kTexBind_Dirty;
    if (IsReplaceSearchOn() && strstr(desc->name, ReplaceName())) SetReplacedTexture(id);
    return 1;
}

// Sets up a texture that uses `pixels`, with 1 to 4 bytes per pixel. Only 2 (intensity and alpha) and 4 (RGBA8) have a
// GX format.
void TexBind__CreateFromPixels(unsigned short id, unsigned short width, unsigned short height, int bytesPerPixel, char* pixels)
{
    TextureDesc desc;
    memset(&desc, 0, sizeof(TextureDesc));
    switch (bytesPerPixel) {
    case 1: desc.format = 0x20 | 1; break;
    case 2: desc.format = kFormat_IntensityAlpha | 2; break;
    case 3: desc.format = bytesPerPixel; break;
    case 4: desc.format = kFormat_ColorAlpha | 4; break;
    }
    desc.data = pixels;
    desc.width = width;
    desc.height = height;
    desc.unk_14 = 0;
    desc.tlut = 0;
    desc.unk_20 = 0;
    desc.unk_22 = 0;
    desc.unk_24 = 0;
    TexBind__Create(id, 0, &desc, 0);
}

// Makes the texture show the image and the palette of the description, which must have the same size and format.
int TexBind__SetImageData(int id, TextureDesc* desc)
{
    TexBind* bind = GetTexBind(id);
    bind->image = desc->data;
    unsigned kind = desc->format & kFormat_KindMask;
    if (kind == kFormat_Palette || kind == kFormat_PaletteAlpha) bind->tlut = desc->tlut;
    bind->state |= kTexBind_Dirty;
    return 1;
}

int TexBind__GetWidth(int id)
{
    return GetTexBind(id)->width;
}

int TexBind__GetHeight(int id)
{
    return GetTexBind(id)->height;
}

int TexBind__GetImageSize(int id)
{
    return GetTexBind(id)->imageSize;
}

void* TexBind__GetImageData(int id, int)
{
    return GetTexBind(id)->image;
}

// Sets the wrap modes: 1 repeats, everything else clamps. `force` sets them even if they are the same.
void TexBind__SetWrap(unsigned short id, int wrapS, int wrapT, int force)
{
    TexBind* bind = GetTexBind(id);
    if (lbl_804060C0 & kTexLock_Wrap) return;
    if (!force && wrapS == bind->wrapS && wrapT == bind->wrapT) return;
    bind->wrapS = wrapS;
    bind->wrapT = wrapT;
    bind->state |= kTexBind_Dirty;
    if (wrapS == 1) bind->gxWrapS = kGxWrap_Repeat;
    else bind->gxWrapS = kGxWrap_Clamp;
    if (wrapT == 1) bind->gxWrapT = kGxWrap_Repeat;
    else bind->gxWrapT = kGxWrap_Clamp;
}

// Sets the filter. 0: nearest, 1: linear. With mip levels, 2: nearest level, 3: nearest texel between two levels,
// 4: linear in the nearest level, 5: linear between two levels. GX cannot blend the levels of a palette texture.
void TexBind__SetFilter(unsigned short id, int filter, int force)
{
    TexBind* bind = GetTexBind(id);
    int locked = lbl_804060C0 & kTexLock_Filter;
    if (locked) return;
    if (!force && filter == bind->filter) return;
    bind->filter = filter;
    bind->edgeLod = locked;             // 0
    bind->state |= kTexBind_Dirty;
    // The cases that store `filter` use the same number as GX.
    switch (filter) {
    case 0:
        bind->minFilter = filter;
        bind->magFilter = filter;
        bind->anisotropy = filter;
        break;
    case 1:
        bind->minFilter = filter;
        bind->magFilter = filter;
        bind->anisotropy = 0;
        break;
    case 2:
        if (bind->levels) {
            bind->minFilter = filter;
            bind->magFilter = kGxFilter_Linear;
            bind->anisotropy = 0;
        } else {
            bind->minFilter = kGxFilter_Near;
            bind->magFilter = kGxFilter_Near;
            bind->anisotropy = 0;
        }
        break;
    case 3:
        if (!bind->levels) {
            bind->minFilter = kGxFilter_Near;
            bind->magFilter = kGxFilter_Near;
            bind->anisotropy = 0;
        } else if (bind->flags & kTexBind_Palette) {
            bind->minFilter = kGxFilter_NearMipNear;
            bind->magFilter = kGxFilter_Near;
            bind->anisotropy = 0;
        } else {
            bind->minFilter = kGxFilter_NearMipLinear;
            bind->magFilter = kGxFilter_Near;
            bind->anisotropy = 0;
        }
        break;
    case 4:
        if (!bind->levels) {
            bind->minFilter = kGxFilter_Linear;
            bind->magFilter = kGxFilter_Linear;
            bind->anisotropy = 0;
        } else {
            bind->minFilter = kGxFilter_LinearMipNear;
            bind->magFilter = kGxFilter_Linear;
            bind->anisotropy = 0;
        }
        break;
    case 5:
        if (!bind->levels) {
            bind->minFilter = kGxFilter_Linear;
            bind->magFilter = kGxFilter_Linear;
            bind->anisotropy = 0;
        } else if (bind->flags & kTexBind_Palette) {
            bind->minFilter = kGxFilter_LinearMipNear;
            bind->magFilter = kGxFilter_Linear;
            bind->anisotropy = 0;
        } else {
            bind->minFilter = filter;
            bind->magFilter = kGxFilter_Linear;
            bind->anisotropy = 1;
            bind->edgeLod = 1;
        }
        break;
    }
}

// Locks what the bits name: 1 binding, 2 wrap modes, 4 filters.
void TexBind__Lock(int locks)
{
    lbl_804060C0 |= locks;
}

void TexBind__Unlock(int locks)
{
    lbl_804060C0 &= ~locks;
}

// Loads a texture into a texture unit, with texture coordinate `coord`. A texture with a second image takes the next unit
// too. Returns the unit after it.
int TexBind__Bind(unsigned short id, int unit, int coord)
{
    TexBind* bind = GetTexBind(id);
    if (lbl_804060C0 & kTexLock_Bind) {
        unit++;
        if (bind->state & kTexBind_SecondImage) unit++;
        return unit;
    }
    if (lbl_803DAFA0[unit] == bind && !(bind->state & kTexBind_Dirty) && bind->coords[unit] == coord) {
        return bind->state & kTexBind_SecondImage ? unit + 2 : unit + 1;
    }
    if ((bind->state & kTexBind_Dirty) || bind->coords[unit] != coord) {
        TexBind__FreeLists(bind);
        bind->state &= ~kTexBind_Dirty;
    }
    if (!bind->lists[unit]) TexBind__BuildList(bind, unit, coord);
    lbl_803DAFA0[unit] = bind;
    bind->coords[unit] = coord;
    GXCallDisplayList(bind->lists[unit], bind->listSizes[unit]);
    unit++;
    if (bind->state & kTexBind_SecondImage) unit++;
    return unit;
}

// The name is wrong: true if the texture has a second image (kTexBind_SecondImage).
int TexBind__IsPaletteAllocated(int id)
{
    return (GetTexBind(id)->state >> 2) & 1;
}

// Creates the texture of a render target, always RGB565. The first size and format are ignored: both halves of the
// target get the second one and the same texture.
void TextureMgr__InitRenderTargetSlot(TextureRenderTarget* target, int, int, int, int width, int height, int format)
{
    int id = TexBind__Alloc();
    target->secondFormat = format;
    target->format = format;
    target->secondWidth = width;
    target->secondHeight = height;
    target->width = width;
    target->height = height;
    target->secondBind = id;
    target->bind = id;
    TextureDesc desc;
    memset(&desc, 0, sizeof(TextureDesc));
    desc.width = width;
    desc.height = height;
    desc.format = kFormat_Color | 2;
    TexBind__Create(target->secondBind, 0, &desc, 1);
}

// Starts drawing into a texture: the viewport gets its size, TexBind__CopyFramebuffer copies to it.
void TexBind__BeginRenderTarget(int id)
{
    lbl_804060BC = id;
    int width = TexBind__GetWidth(id);
    int height = TexBind__GetHeight(id);
    Gfx__SetViewport(0, 0, width, height);
}

// Copies the frame buffer to the texture of TexBind__BeginRenderTarget, without clearing it.
void TexBind__CopyFramebuffer()
{
    // GetTexBind written out: the table has to be read before the id.
    TexBindTable* table = gGfxState244;
    unsigned short id = lbl_804060BC;
    if (IsTextureReplaced()) {
        ReplacementTexture();
        if (id == ReplacedTexture()) id = ReplacementTexture();
    }
    TexBind* bind = FindTexBind(table, id);
    GXSetTexCopySrc(0, 0, bind->width, bind->height);
    GXSetTexCopyDst(bind->width, bind->height, kGxTexture_RGB565, 0);
    GXCopyTex((int)bind->image, 0);
    GXPixModeSync();
}

// Creates the default texture.
void TexBind__CreateWhite(TextureMgr* textures)
{
    DebugPrintf("Loading %d x %d 32-bit all-white texture\n", 4, 4);
    textures->defaultTexture = TexBind__Alloc();
    char* pixels = (char*)((unsigned)lbl_803DA513 & ~31);
    memset(pixels, 0xFF, 4 * 4 * 4);
    TexBind__CreateFromPixels(textures->defaultTexture, 4, 4, 4, pixels);
}

// Releases the default texture.
void TexBind__ReleaseWhite(TextureMgr* textures)
{
    TexBind__Release(textures->defaultTexture, 0);
    textures->defaultTexture = 0;
}

// Frees the display lists of a texture.
void TexBind__FreeLists(TexBind* bind)
{
    int unit;
    for (unit = 0; unit < 8; unit++) {
        if (bind->lists[unit]) {
            FreeAfterFrame(lbl_8040586C, bind->lists[unit]);
            bind->lists[unit] = 0;
        }
    }
    for (unit = 0; unit < 8; unit++) bind->coords[unit] = 0xFF;
}

// Overflow callback of the display lists: stops the game with an illegal instruction.
void TexBind__ListOverflow()
{
    asm volatile(".long 1");
}

// Builds the display list that loads a texture into a unit, and its second image or palette into the next one.
void TexBind__BuildList(TexBind* bind, int unit, int coord)
{
    int size = 45;
    if (bind->flags & kTexBind_Palette) size = 80;
    if (bind->state & kTexBind_SecondImage) size *= 2;
    size = (size + 31) & ~31;
    char* list = (char*)MemAlloc(size, 32);
    MemDebugStub(list);
    OSLockMutex(gGfxContext->mutex);
    GDLObj writer;
    GDInitGDLObj(&writer, list, size);
    __GDCurrentDL = &writer;
    GDSetOverflowCallback((void*)TexBind__ListOverflow);
    S32 even, evenSize, odd, oddSize;
    GDSetTexLookupMode(unit, bind->gxWrapS, bind->gxWrapT, bind->minFilter, bind->magFilter, 0.0f, (float)bind->levels, 0.0f,
                       0, bind->edgeLod, bind->anisotropy);
    GDSetTexImgAttr(unit, bind->width, bind->height, bind->gxFormat[0]);
    GDSetTexImgPtr(unit, bind->image);
    TexBind__ComputeTmemCacheRegions(bind, unit, &even, &evenSize, &odd, &oddSize);
    GDSetTexCached(unit, even, evenSize, odd, oddSize);
    if (bind->flags & kTexBind_Palette) {
        S32 tmem;
        TexBind__ComputeTlutAddress(unit, &tmem);
        GDSetTexTlut(unit, tmem, bind->tlutFormat[0]);
        GDLoadTlut(bind->tlut, tmem, bind->tlutEntries);
    }
    if (bind->state & kTexBind_SecondImage) {
        int second = unit + 1;
        GDSetTexLookupMode(second, bind->gxWrapS, bind->gxWrapT, bind->minFilter, bind->magFilter, 0.0f, (float)bind->levels,
                           0.0f, 0, bind->edgeLod, bind->anisotropy);
        GDSetTexImgAttr(second, bind->width, bind->height, bind->gxFormat[1]);
        // A palette texture has one image and two palettes.
        if (bind->flags & kTexBind_Palette) GDSetTexImgPtr(second, bind->image);
        else GDSetTexImgPtr(second, bind->image + bind->imageSize);
        TexBind__ComputeTmemCacheRegions(bind, unit + 1, &even, &evenSize, &odd, &oddSize);
        GDSetTexCached(second, even, evenSize, odd, oddSize);
        if (bind->flags & kTexBind_Palette) {
            S32 tmem;
            TexBind__ComputeTlutAddress(unit + 1, &tmem);
            GDSetTexTlut(second, tmem, bind->tlutFormat[1]);
            GDLoadTlut(bind->tlut + bind->tlutSize, tmem, bind->tlutEntries);
        }
    }
    GDSetTexCoordScale2(coord, bind->width, bind->wrapS == 1, 0, bind->height, bind->wrapT == 1, 0);
    GDPadCurr32();
    GDFlushCurrToMem();
    int used = __GDCurrentDL->ptr - __GDCurrentDL->start;
    OSUnlockMutex(gGfxContext->mutex);
    bind->lists[unit] = list;
    bind->listSizes[unit] = used;
}

// Texture memory that a unit uses as cache: addresses and GX sizes for the even and the odd mip levels. RGBA8 textures use
// the second region for half of each texel.
void TexBind__ComputeTmemCacheRegions(TexBind* bind, int unit, S32* even, S32* evenSize, S32* odd, S32* oddSize)
{
    *even = unit << 16;
    *evenSize = kGxCache_32K;
    *odd = 0;
    *oddSize = kGxCache_None;
    if (bind->gxFormat[0] == kGxTexture_RGBA8) {
        *odd = (unit << 15) + 0x80000;
        *oddSize = kGxCache_32K;
        return;
    }
    if (!bind->levels) return;
    if (bind->flags & kTexBind_Palette) {
        *odd = *even + 0x8000;
        *oddSize = kGxCache_32K;
        return;
    }
    *odd = (unit << 15) + 0x80000;
    *oddSize = kGxCache_32K;
}

// Address of the palette of a unit in texture memory.
void TexBind__ComputeTlutAddress(int unit, S32* tmem)
{
    *tmem = (unit << 13) + 0xC0000;
}

// Selects the current texture stage.
void TextureStageState__SetCurrent(int stage)
{
    lbl_80405858 = stage;
}

// The setters that TextureStageState__Change calls, one for each TextureStageSlot. They only store the value.
void TextureStageState__SetEnabled(int stage, int enabled)
{
    SetTextureStage(stage, kTextureStage_Enabled, enabled);
}

void TextureStageState__SetTexture(int stage, int texture)
{
    TextureStageState__Get(stage, kTextureStage_Enabled);      // the result is not used
    SetTextureStage(stage, kTextureStage_Texture, texture);
}

void TextureStageState__SetTevMode(int stage, int mode)
{
    SetTextureStage(stage, kTextureStage_TevMode, mode);
}

void TextureStageState__SetWrapS(int stage, int wrap)
{
    SetTextureStage(stage, kTextureStage_WrapS, wrap);
}

void TextureStageState__SetWrapT(int stage, int wrap)
{
    SetTextureStage(stage, kTextureStage_WrapT, wrap);
}

void TextureStageState__SetFilter(int stage, int filter)
{
    SetTextureStage(stage, kTextureStage_Filter, filter);
}

// Slot 6, whose meaning is not known.
void TextureStageState__SetSlot6(int stage, int value)
{
    SetTextureStage(stage, 6, value);
}
}
