#ifndef GAME_GX_H
#define GAME_GX_H

// The graphics library as the renderer uses it: constants with their names in the SDK, display lists, vertex descriptions.
#include "port/types.h"
#include "game/check.h"

// Vertex data
enum { GX_QUADS = 0x80, GX_TRIANGLES = 0x90, GX_TRIANGLESTRIP = 0x98, GX_TRIANGLEFAN = 0xA0, GX_LINES = 0xA8, GX_LINESTRIP = 0xB0, GX_POINTS = 0xB8 };
enum { GX_VTXFMT0 = 0 };
enum { GX_VA_POS = 9, GX_VA_NRM = 10, GX_VA_CLR0 = 11, GX_VA_TEX0 = 13, GX_POS_MTX_ARRAY = 21, GX_NRM_MTX_ARRAY = 22,
       GX_TEX_MTX_ARRAY = 23, GX_VA_NULL = 0xFF };
enum { GX_NONE = 0, GX_DIRECT = 1, GX_INDEX8 = 2, GX_INDEX16 = 3 };
enum { GX_POS_XYZ = 1, GX_NRM_XYZ = 0, GX_CLR_RGB = 0, GX_CLR_RGBA = 1, GX_TEX_ST = 1 };
enum { GX_S8 = 1, GX_F32 = 4, GX_RGB565 = 0, GX_RGBA8 = 5 };

// Textures
enum { GX_TF_I8 = 1, GX_TF_IA4 = 2, GX_TF_IA8 = 3, GX_TF_RGB565 = 4, GX_TF_RGB5A3 = 5, GX_TF_RGBA8 = 6, GX_TF_C4 = 8, GX_TF_C8 = 9,
       GX_TF_C14X2 = 10, GX_TF_CMPR = 14 };
enum { GX_TL_IA8 = 0, GX_TL_RGB565 = 1, GX_TL_RGB5A3 = 2 };
enum { GX_NEAR = 0, GX_LINEAR = 1, GX_NEAR_MIP_NEAR = 2, GX_LIN_MIP_NEAR = 3, GX_NEAR_MIP_LIN = 4, GX_LIN_MIP_LIN = 5 };
enum { GX_CLAMP = 0, GX_REPEAT = 1 };
enum { GX_TEXCACHE_32K = 0, GX_TEXCACHE_NONE = 3 };

// Texture coordinates
enum { GX_TEXCOORD0 = 0, GX_TEXCOORD_NULL = 0xFF };
enum { GX_TG_MTX3x4 = 0, GX_TG_MTX2x4 = 1 };
enum { GX_TG_POS = 0, GX_TG_NRM = 1, GX_TG_TEX0 = 4 };
enum { GX_MTX3x4 = 0 };
enum { GX_PNMTX0 = 0, GX_PNMTX1 = 3, GX_PNMTX2 = 6, GX_PNMTX3 = 9, GX_TEXMTX0 = 30, GX_TEXMTX1 = 33, GX_TEXMTX2 = 36, GX_TEXMTX3 = 39,
       GX_TEXMTX4 = 42, GX_TEXMTX5 = 45, GX_TEXMTX6 = 48, GX_TEXMTX7 = 51, GX_TEXMTX8 = 54, GX_TEXMTX9 = 57,
       GX_IDENTITY = 60, GX_PTIDENTITY = 125 };

// Texture combiner (TEV)
enum { GX_TEXMAP0 = 0, GX_TEXMAP_NULL = 0xFF };
enum { GX_TEVPREV = 0, GX_TEVREG0 = 1, GX_TEVREG1 = 2, GX_TEVREG2 = 3 };
enum { GX_TEV_ADD = 0, GX_TB_ZERO = 0, GX_CS_SCALE_1 = 0 };
enum { GX_CC_CPREV = 0, GX_CC_APREV = 1, GX_CC_C0 = 2, GX_CC_C1 = 4, GX_CC_C2 = 6, GX_CC_TEXC = 8, GX_CC_TEXA = 9, GX_CC_RASC = 10,
       GX_CC_KONST = 14, GX_CC_ZERO = 15 };
enum { GX_CA_APREV = 0, GX_CA_A0 = 1, GX_CA_A1 = 2, GX_CA_A2 = 3, GX_CA_TEXA = 4, GX_CA_RASA = 5, GX_CA_KONST = 6, GX_CA_ZERO = 7 };
enum { GX_KCOLOR0 = 0, GX_KCOLOR1 = 1 };
enum { GX_TEV_KCSEL_1 = 0, GX_TEV_KCSEL_K1_A = 0x1D };
enum { GX_TEV_KASEL_1 = 0, GX_TEV_KASEL_K0_A = 0x1C, GX_TEV_KASEL_K1_A = 0x1D };

// Colour channels and lighting
enum { GX_COLOR0 = 0, GX_ALPHA0 = 2, GX_COLOR0A0 = 4, GX_COLOR1A1 = 5, GX_COLOR_NULL = 0xFF };
enum { GX_SRC_REG = 0, GX_SRC_VTX = 1, GX_DF_CLAMP = 2, GX_AF_SPOT = 1, GX_DA_MEDIUM = 2 };

// Pixels
enum { GX_CULL_NONE = 0, GX_CULL_FRONT = 1, GX_CULL_BACK = 2 };
enum { GX_NEVER = 0, GX_LESS = 1, GX_EQUAL = 2, GX_LEQUAL = 3, GX_GREATER = 4, GX_NEQUAL = 5, GX_GEQUAL = 6, GX_ALWAYS = 7 };
enum { GX_AOP_AND = 0 };
enum { GX_BM_NONE = 0, GX_BM_BLEND = 1 };
enum { GX_BL_ZERO = 0, GX_BL_ONE = 1, GX_BL_DSTCLR = 2, GX_BL_INVDSTCLR = 3, GX_BL_SRCALPHA = 4, GX_BL_INVSRCALPHA = 5 };
enum { GX_LO_NOOP = 5 };
enum { GX_FOG_NONE = 0, GX_FOG_LIN = 2, GX_FOG_EXP = 4, GX_FOG_EXP2 = 5 };
enum { GX_PERSPECTIVE = 0, GX_ORTHOGRAPHIC = 1 };
enum { GX_CLAMP_TOP_BOTTOM = 3 };        // of a copy
enum { GX_MAX_Z24 = 0xFFFFFF };

// Counters
enum { GX_PERF0_NONE = 0x23, GX_PERF1_NONE = 0x16 };

struct GXLightObj { U32 words[16]; };

// The write-gather pipe: what is written to it goes to the GPU.
union GxPipe {
    U8 u8;
    U16 u16;
    U32 u32;
    F32 f32;
};

// Display list that the GD functions write to.
struct GDLObj {
    char* start;
    U32 length;
    char* ptr;
    char* top;
};
SIZE_CHECK(GDLObj, 0x10);

extern "C" {
extern GDLObj* __GDCurrentDL;
void DCFlushRange(void* data, unsigned size);
void DCFlushRangeNoSync(void* data, unsigned size);
}

// GXVtxDescList for GDSetVtxDescv, with its length: how each attribute of a vertex is given. GX_VA_NULL ends it.
struct VertexDesc {
    S32 attr, type;
};
struct VertexDescList {
    VertexDesc items[27];
    S32 count;                   // 0xD8

    VertexDescList() { Clear(); }
    void Clear();
    void Add(int attr, int type)
    {
        if (count < 26) {
            items[count].attr = attr;
            items[count].type = type;
            count++;
        }
    }
};
SIZE_CHECK(VertexDescList, 0xDC);

// Behind the class, so that the constructor calls it.
// Empties the list: every attribute becomes GX_VA_NULL.
inline void VertexDescList::Clear()
{
    for (int i = 0; i < 27; i++) {
        items[i].attr = GX_VA_NULL;
        items[i].type = GX_NONE;
    }
    count = 0;
}

#endif
