#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "port/types.h"
#include "game/check.h"

struct TextureSet;

// Description of one texture as stored in a texture set (name descriptive). `format` selects the pixel format:
// bits 3..5 the class, bits 0..2 the variant, 0x8000 a second alpha image; 0x40, 0x800 and 0x4000 become TexBind flags.
struct TextureDesc {
    U32 format;
    TextureDesc* mips;           // next smaller mip level
    S32 unk_08;
    char* data;                  // 0x0C, a file offset until TextureSet__RelocatePointers
    U16 width, height;           // 0x10
    U16 unk_14;
    char unk_16[2];
    U32 group;                   // 0x18, sets are created group by group
    char* tlut;                  // 0x1C, a file offset until TextureSet__RelocatePointers
    U16 unk_20, unk_22, unk_24;
    char unk_26[2];
    char name[0x20];             // 0x28
};
SIZE_CHECK(TextureDesc, 0x48);
OFFSET_CHECK(TextureDesc, data, 0x0C);
OFFSET_CHECK(TextureDesc, width, 0x10);
OFFSET_CHECK(TextureDesc, group, 0x18);
OFFSET_CHECK(TextureDesc, tlut, 0x1C);
OFFSET_CHECK(TextureDesc, name, 0x28);

// Texture set chunk (types 0x82 and 0x86) of a database file (name descriptive).
struct TextureSetFile {
    S32 count;
    S32 flags;                   // bit 31: the offsets are pointers already
    S32 unk_08;
    U32 groups;                  // 0x0C
    S32 paletteCount;
    S32 paletteOffset;
    char name[0x20];             // 0x18
    TextureDesc textures[1];     // 0x38, `count` of them
};
OFFSET_CHECK(TextureSetFile, name, 0x18);
OFFSET_CHECK(TextureSetFile, textures, 0x38);

// Animated texture chunk (name descriptive): the frames that TextureAnim copies into one texture id.
struct TextureAnimFile {
    TextureAnimFile* next;
    S32 unk_04;
    S32 current;                 // 0x08, frame shown now, 0xFFFF for none
    S32 count;
    union {
        S32 index;               // index in the texture set, before registration
        U16 id;                  // texture id, after registration
    } target;                    // 0x10
    S32 unk_14;
    TextureDesc frames[1];       // 0x18, `count` of them
};
OFFSET_CHECK(TextureAnimFile, frames, 0x18);

// SList (game/list.h) with typed nodes. The next pointer is the first member of T, so nextOff is 0.
template <class T> struct GfxSList {
    T* head;
    S32 nextOff;
    T* tail;
};

// A loaded texture set, a record of the TextureMgr pool (name as in the recovered function names).
struct TextureSet {
    TextureSet* next;
    char name[0x20];             // 0x04
    S32 count;                   // 0x24
    S32 paletteCount;
    U16* ids;                    // 0x2C, texture id per texture
    char* palettes;              // 0x30, 16 bytes each
    S32 persistent;              // 0x34
    GfxSList<TextureAnimFile> anims;     // 0x38
    S32 size;                    // 0x44, size of the chunk
    S32 unk_48;
};
SIZE_CHECK(TextureSet, 0x4C);
OFFSET_CHECK(TextureSet, count, 0x24);
OFFSET_CHECK(TextureSet, ids, 0x2C);
OFFSET_CHECK(TextureSet, persistent, 0x34);
OFFSET_CHECK(TextureSet, anims, 0x38);
OFFSET_CHECK(TextureSet, size, 0x44);

enum TextureAnimFlag {
    kTextureAnim_HasUv = 1,      // the texture coordinates move
    kTextureAnim_Enabled = 2
};

// Frame and texture coordinate animation of a texture (name as in the recovered function names).
class TextureAnim {
public:
    TextureAnim* next;
    S32 unk_04;
    S16 timeLeft;                // 0x08, milliseconds until the next frame
    S16 frameTime;               // 0x0A, -1: the frame does not advance
    U16 frame;                   // 0x0C
    U16 flags;                   // 0x0E, TextureAnimFlag
    TextureAnimFile* file;       // 0x10
    TextureSet* set;             // 0x14
    F32 u, v, angle;             // 0x18
    F32 uSpeed, vSpeed, spin;    // 0x24, per second
};
SIZE_CHECK(TextureAnim, 0x30);
OFFSET_CHECK(TextureAnim, file, 0x10);
OFFSET_CHECK(TextureAnim, u, 0x18);
OFFSET_CHECK(TextureAnim, uSpeed, 0x24);

enum TexBindFlag {
    kTexBind_Used = 1,
    kTexBind_Palette = 2,
    kTexBind_Persistent = 0x20   // survives a release that is not forced
};

enum TexBindState {
    kTexBind_OwnsImage = 1,
    kTexBind_OwnsPalette = 2,
    kTexBind_SecondImage = 4,    // alpha in a second image, takes two texture units
    kTexBind_Dirty = 8           // the display lists have to be built again
};

// One texture id with its GX state (name as in the recovered function names).
class TexBind {
public:
    char* image;
    char* tlut;                  // 0x04
    S32 imageSize;
    S32 tlutSize;                // 0x0C
    S32 gxFormat[2];             // 0x10, of the first and of the second image
    S32 tlutFormat[2];           // 0x18
    S32 tlutEntries;             // 0x20
    U8 wrapS, wrapT;             // 0x24
    U8 filter;                   // 0x26, 0..5
    U8 levels;                   // 0x27
    S32 gxWrapS, gxWrapT;        // 0x28
    S32 minFilter, magFilter;    // 0x30
    S32 anisotropy;              // 0x38
    char* lists[8];              // 0x3C, display list per texture unit
    S32 listSizes[8];            // 0x5C
    S32 coords[8];               // 0x7C, texture coordinate the list was built for
    U16 width, height;           // 0x9C
    U16 flags;                   // 0xA0, TexBindFlag
    U16 state;                   // 0xA2, TexBindState
    U8 edgeLod;                  // 0xA4
    char unk_A5[3];
};
SIZE_CHECK(TexBind, 0xA8);
OFFSET_CHECK(TexBind, gxFormat, 0x10);
OFFSET_CHECK(TexBind, tlutEntries, 0x20);
OFFSET_CHECK(TexBind, gxWrapS, 0x28);
OFFSET_CHECK(TexBind, minFilter, 0x30);
OFFSET_CHECK(TexBind, lists, 0x3C);
OFFSET_CHECK(TexBind, coords, 0x7C);
OFFSET_CHECK(TexBind, width, 0x9C);
OFFSET_CHECK(TexBind, flags, 0xA0);
OFFSET_CHECK(TexBind, edgeLod, 0xA4);

// 100 consecutive texture ids; the binds are allocated with the first id in use.
struct TexBindBlock {
    U16 first;
    U16 unused;                  // ids still free
    TexBind* binds;
    TexBind* Get(int id)
    {
        if (!binds) return 0;
        return binds + (id - first);
    }
};
SIZE_CHECK(TexBindBlock, 8);

// All texture ids.
struct TexBindTable {
    TexBindBlock blocks[30];
    U16 last;                    // 0xF0, highest id handed out
};
SIZE_CHECK(TexBindTable, 0xF4);
OFFSET_CHECK(TexBindTable, last, 0xF0);

// Texture that the frame buffer is copied to (name descriptive).
struct TextureRenderTarget {
    S32 unk_00;
    U16 bind;                    // 0x04
    U16 width, height, format;   // 0x06
    U16 secondBind;              // 0x0C
    U16 secondWidth, secondHeight, secondFormat;
    S32 unused;                  // 0x14
};
SIZE_CHECK(TextureRenderTarget, 0x18);
OFFSET_CHECK(TextureRenderTarget, secondBind, 0x0C);
OFFSET_CHECK(TextureRenderTarget, unused, 0x14);

// How many render targets of a kind to create, and their size.
struct TextureRenderTargetDesc {
    S32 count;
    S32 width, height, format;
    S32 secondWidth, secondHeight, secondFormat;
};
SIZE_CHECK(TextureRenderTargetDesc, 0x1C);

// Texture sets, texture animations, screen copies and render targets (name as in the recovered function names).
class TextureMgr {
public:
    S32 setCount;
    U16 defaultTexture;          // 0x04, used by stages without a texture of their own
    U16 screenTexture;           // 0x06, copy of the back buffer
    U16 framebufferTexture;      // 0x08
    char unk_0A[2];
    S32 framebufferCaptured;     // 0x0C
    U32 screenFormat;            // 0x10
    char unk_14[2];
    char replaceName[0x20];      // 0x16, a texture with this text in its name becomes replaceTo
    U16 replaceFrom;             // 0x36
    U16 replaceTo;               // 0x38
    U16 replaceSearch;           // 0x3A, look for replaceName in the textures that are loaded
    U16 replaceOn;               // 0x3C
    char unk_3E[2];
    S32 unk_40, unk_44;
    TextureSet* unk_48;          // a remembered usedSets.head
    TextureRenderTargetDesc targetDescs[3];     // 0x4C
    TextureRenderTarget* targets[3];            // 0xA0
    S32 targetCounts[3];                        // 0xAC
    S32 targetsChanged;                         // 0xB8
    TextureSet* sets;            // 0xBC, setCount records
    GfxSList<TextureSet> freeSets;       // 0xC0
    GfxSList<TextureSet> usedSets;       // 0xCC, the newest first
    GfxSList<TextureAnim> anims;         // 0xD8
    char unk_E4[0x0C];
};
SIZE_CHECK(TextureMgr, 0xF0);
OFFSET_CHECK(TextureMgr, replaceName, 0x16);
OFFSET_CHECK(TextureMgr, replaceFrom, 0x36);
OFFSET_CHECK(TextureMgr, unk_40, 0x40);
OFFSET_CHECK(TextureMgr, targetDescs, 0x4C);
OFFSET_CHECK(TextureMgr, targets, 0xA0);
OFFSET_CHECK(TextureMgr, targetsChanged, 0xB8);
OFFSET_CHECK(TextureMgr, sets, 0xBC);
OFFSET_CHECK(TextureMgr, usedSets, 0xCC);
OFFSET_CHECK(TextureMgr, anims, 0xD8);

enum MaterialStageFlag {
    kMaterialStage_Environment = 2,     // the texture coordinates come from the normal
    kMaterialStage_DefaultTexture = 0x10
};

// One texture layer of a material (name as in the recovered function names).
struct MaterialStage {
    U16 texture;                 // index in the texture set, a texture id after MaterialDef__ResolveStageTextures
    U8 tevMode;                  // 0x02, how the layer is combined, 1..7
    U8 blendMode;                // 0x03, value of kRenderState_BlendMode
    U8 wrapS, wrapT;             // 0x04
    U8 filter;                   // 0x06
    U8 flags;                    // 0x07, MaterialStageFlag
    char unk_08[0x20];
};
SIZE_CHECK(MaterialStage, 0x28);

// Material: up to eight texture layers, stored with only `count` of them. No padding before the first stage.
struct Material {
    S32 color;
    U8 count;                    // 0x04
    U8 unk_05;
    MaterialStage stages[1];     // 0x06
};
OFFSET_CHECK(Material, count, 0x04);
OFFSET_CHECK(Material, stages, 0x06);

extern "C" {
extern TexBindTable* gGfxState244;      // all texture ids
extern TextureMgr lbl_803DAE68;         // the texture manager
extern TexBind* lbl_803DAFA0[8];        // texture bound to each unit
extern S32 lbl_804060C0;                // bit 0: textures are not bound, bit 1: wrap modes and bit 2: filters are locked
}

#endif
