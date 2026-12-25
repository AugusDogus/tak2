// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802E4EA4=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
struct TexSet;
struct BlockTex {                        // 0x28
    U16 tex;
    U8 b2, b3, b4, b5, b6, b7;
    char pad[0x20];
};
#define BLOCK_SIZE 0xf6                  // without the tail padding
struct Block {
    S32 id;
    U8 n;
    char pad5;
    BlockTex tex[6];
};
struct Layer {                           // 0x60
    S32 type;
    S32 kind;
    F32 su, sv;
    char pad10[0x48 - 0x10];
    Vec3f axis;                          // +0x48, or a range: x low, y high, z = 0.5 / (high - low)
    Vec3f dir;                           // +0x54
};
struct LayerDesc {                       // 0x34
    S32 tex, i4, i8, ic, i10;
    F32 su, sv;
    S32 type;
    Vec3f dir;
    F32 lo, hi;
};
struct Decal {
    char pad[0x44];
    S32 i44;
    GP(char) texs;                       // +0x48
    char pad4c[0x11c - 0x4c];
    GP(Block) block;                     // +0x11c
    S32 n;                               // +0x120
    Layer layers[6];                     // +0x124
    S32 i364, i368, i36c;
};
extern "C" {
void* memset(void*, int, unsigned);
void* fn_801BA0CC(int size, int align);
TexSet* fn_80273AA0(void*, int, int);
char* fn_80274F60(int, const char*, TexSet*, int);   // find entry
unsigned short fn_802B7F44(char*, int);  // texture id of entry
int fn_802E4EA4(Decal*, int);
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
// Set up the texture layers of a decal from n descriptions; 0 if the texture set is missing.
extern "C" int fn_802E0A08(Decal* o, S32* id, void* set, int n, LayerDesc* d)
{
    o->block = (Block*)fn_801BA0CC(BLOCK_SIZE, 8);
    memset(o->block, 0, BLOCK_SIZE);
    o->n = 0;
    o->block->id = *id;
    o->i368 = 0;
    if (set) {
        TexSet* t = fn_80273AA0(set, 0, 0);
        if (!t) return 0;
        o->texs = fn_80274F60(0x82, "1000", t, 0);
        if (!o->texs) return 0;
        o->block->n = n;
        o->n = n;
        for (int i = 0; i < n; i++) {
            o->block->tex[i].tex = fn_802B7F44(o->texs, d[i].tex);
            o->block->tex[i].b2 = d[i].i4;
            o->block->tex[i].b3 = d[i].i8;
            o->block->tex[i].b4 = 1;
            o->block->tex[i].b5 = 1;
            o->block->tex[i].b6 = d[i].ic;
            o->block->tex[i].b7 = d[i].i10;
            if (i >= o->i44) {
                o->block->tex[i].b4 = 0;
                o->block->tex[i].b5 = 0;
            }
            o->layers[i].su = d[i].su;
            o->layers[i].sv = d[i].sv;
            o->layers[i].type = d[i].type;
            o->layers[i].kind = fn_802E4EA4(o, o->layers[i].type);
            if (o->layers[i].kind == 1) {
                o->i368 = 1;
                o->i364 = 1;
                if (o->layers[i].type != 2) {
                    o->layers[i].dir = d[i].dir;
                    NormFast(o->layers[i].dir);
                    o->layers[i].axis = o->layers[i].dir;
                }
            } else if (o->layers[i].kind == 2) {
                o->layers[i].axis.x = d[i].lo;
                o->layers[i].axis.y = d[i].hi;
                o->layers[i].axis.z = 0.5f / (o->layers[i].axis.y - o->layers[i].axis.x);
            } else if (o->layers[i].type == 6) {
                o->layers[i].axis.x = d[i].lo;
                o->layers[i].axis.y = d[i].hi;
            } else if (o->layers[i].type == 7) {
                o->i36c = 1;
                o->i364 = 1;
                o->layers[i].dir = d[i].dir;
                NormFast(o->layers[i].dir);
                o->layers[i].axis = o->layers[i].dir;
            }
        }
    }
    return 1;
}
