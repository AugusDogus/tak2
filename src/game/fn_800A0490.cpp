// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_POKE=a1+8=0
// ppcdiff-run: PPC_FEWVALS=2 PPC_POKE=a1+8=0x92100000,0x92100008=0x92100100,0x92100108=0
// ppcdiff-run: PPC_POKE=a1+8=0x92100000,0x92100008=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0,a1+0x20=0,a1+0x24=0,a1+0x28=0,a1+0x2c=0,a1+0x30=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x40=0,a1+0x44=0,a1+0x48=0,a1+0x4c=0,a1+0x50=0,a1+0x54=0,a1+0x58=0,a1+0x5c=0,a1+0x60=0,a1+0x64=0,a1+0x68=0,a1+0x6c=0,a1+0x70=0,a1+0x74=0,a1+0x78=0,a1+0x7c=0,a1+0x80=0,a1+0x84=0,a1+0x88=0,a1+0x8c=0,a1+0x90=0,a1+0x94=0,a1+0x98=0,a1+0x9c=0,a1+0xa0=0,a1+0xa4=0,a1+0xa8=0,a1+0xac=0,a1+0xb0=0,a1+0xb4=0,a1+0xb8=0,a1+0xbc=0,a1+0xc0=0,a1+0xc4=0,a1+0xc8=0,a1+0xcc=0,a1+0xd0=0,a1+0xd4=0,a1+0xd8=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0,a1+0x20=0,a1+0x24=0,a1+0x28=0,a1+0x2c=0,a1+0x30=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x40=0,a1+0x44=0,a1+0x48=0,a1+0x4c=0,a1+0x50=0,a1+0x54=0,a1+0x58=0,a1+0x5c=0,a1+0x60=0,a1+0x64=0,a1+0x68=0,a1+0x6c=0,a1+0x70=0,a1+0x74=0,a1+0x78=0,a1+0x7c=0,a1+0x80=0,a1+0x84=0,a1+0x88=0,a1+0x8c=0,a1+0x90=0,a1+0x94=0,a1+0x98=0,a1+0x9c=0,a1+0xa0=0,a1+0xa4=0,a1+0xa8=0,a1+0xac=0,a1+0xb0=0,a1+0xb4=0,a1+0xb8=0,a1+0xbc=0,a1+0xc0=0,a1+0xc4=0,a1+0xc8=0,a1+0xcc=0,a1+0xd0=0,a1+0xd4=0,a1+0xd8=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct PlantParamChild {
    GP(void) item;
    char pad_04[4];
    GP(struct PlantParamChild) next;
} PlantParamChild;
typedef struct PlantVec3 {
    F32 x, y, z;
} PlantVec3;
typedef struct PlantParameterEntry {
    S32 field_00;
    GP(struct PlantParameterEntry) next;
    GP(PlantParamChild) children;
    char pad_0C[16];
    F32 new00;
    F32 cur00;
    F32 new01;
    F32 cur01;
    S32 new02;
    S32 cur02;
    F32 new03;
    F32 cur03;
    F32 new04;
    F32 cur04;
    F32 new05;
    F32 cur05;
    F32 new06;
    F32 cur06;
    F32 new07;
    F32 cur07;
    F32 new08;
    F32 cur08;
    F32 new09;
    F32 cur09;
    F32 new10;
    F32 cur10;
    S32 new11;
    S32 cur11;
    S32 new12;
    S32 cur12;
    PlantVec3 src0;
    PlantVec3 dst0;
    PlantVec3 src1;
    PlantVec3 dst1;
    PlantVec3 src2;
    PlantVec3 dst2;
    F32 new16;
    F32 cur16;
    F32 new17;
    F32 cur17;
} PlantParameterEntry;
void fn_8009D3D8(void *self);
}
// Emitter parameter block (s): every editable value has a shadow copy right behind it (floats and ints at
// +0x1c..+0x80 and +0xcc/+0xd4, three vectors at +0x84/+0x9c/+0xb4). The shadows are brought up to date and, when
// anything changed, every emitter using the block (list s+8: {emitter, ?, next}) is refreshed.
extern "C" void fn_800A0490(PlantParameterEntry *entry) {
    int changed;
    float new00 = entry->new00;
    PlantParamChild *child;
    changed = 0;
    if (entry->cur00 != new00) { entry->cur00 = new00; changed = 1; }
    if (entry->cur01 != entry->new01) { entry->cur01 = entry->new01; changed = 1; }
    if (entry->cur02 != entry->new02) { entry->cur02 = entry->new02; changed = 1; }
    if (entry->cur03 != entry->new03) { entry->cur03 = entry->new03; changed = 1; }
    if (entry->cur04 != entry->new04) { entry->cur04 = entry->new04; changed = 1; }
    if (entry->cur05 != entry->new05) { entry->cur05 = entry->new05; changed = 1; }
    if (entry->cur06 != entry->new06) { entry->cur06 = entry->new06; changed = 1; }
    if (entry->cur07 != entry->new07) { entry->cur07 = entry->new07; changed = 1; }
    if (entry->cur08 != entry->new08) { entry->cur08 = entry->new08; changed = 1; }
    if (entry->cur09 != entry->new09) { entry->cur09 = entry->new09; changed = 1; }
    if (entry->cur10 != entry->new10) { entry->cur10 = entry->new10; changed = 1; }
    if (entry->cur11 != entry->new11) { entry->cur11 = entry->new11; changed = 1; }
    if (entry->cur12 != entry->new12) { entry->cur12 = entry->new12; changed = 1; }
    {
        int same = 0;
        PlantVec3 *dst = &entry->dst0;
        PlantVec3 *src = &entry->src0;
        same = (entry->dst0.x == entry->src0.x) && (dst->y == src->y) && (dst->z == src->z);
        if (same == 0) {
            entry->dst0 = entry->src0;
            changed = 1;
        }
    }
    {
        int same = 0;
        PlantVec3 *dst = &entry->dst1;
        PlantVec3 *src = &entry->src1;
        same = (entry->dst1.x == entry->src1.x) && (dst->y == src->y) && (dst->z == src->z);
        if (same == 0) {
            entry->dst1 = entry->src1;
            changed = 1;
        }
    }
    {
        int same = 0;
        PlantVec3 *dst = &entry->dst2;
        PlantVec3 *src = &entry->src2;
        same = (entry->dst2.x == entry->src2.x) && (dst->y == src->y) && (dst->z == src->z);
        if (same == 0) {
            entry->dst2 = entry->src2;
            changed = 1;
        }
    }
    if (entry->cur16 != entry->new16) { entry->cur16 = entry->new16; changed = 1; }
    if (entry->cur17 != entry->new17) { entry->cur17 = entry->new17; changed = 1; }
    if (changed != 0) {
        child = entry->children;
        if (child != 0) {
            do {
                fn_8009D3D8(child->item);
                child = child->next;
            } while (child != 0);
        }
    }
}
