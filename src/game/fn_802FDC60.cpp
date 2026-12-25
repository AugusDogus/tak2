#include "port/types.h"
#include "math/vec.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned);
#endif
struct Layer {
    S32 textureIndex;
    U8 pointsample;
    char method[0x20], blend[0x20], mapType[0x20];
    F32 uWrap, vWrap, uFlowRate, vFlowRate;
    S32 fadeEdges, fadeCenter, fadeHeight;
    F32 opacityOverTime, opacity;
    Vec3f vertexAdj, normalAdj, light;
};
struct Cell { U8 inUse, receiveShadows, runPhysics, collides, clampN, clampS, clampE, clampW, scaleWaveOnDepth, slowWavesOnDepth; };
struct WaterDef {
    S32 disableVisRegion;
    F32 cellSizeX, cellSizeZ;
    U8 subDivNodes, maxSubDivDepth, minSubDivDepth, dampenSubDivisions, shadowSubDivisions, physicsSubDivisions;
    F32 physicsWaveSpeed, physicsElasticity, physicsForce, physicsTrailAffector;
    S32 useAniHF, usePhysics, isVisible;
    F32 spriteFlowX, spriteFlowZ;
    char textureFile[0x64];
    Layer layers[5];          // +0x9c
    U8 cellsX, cellsZ;        // +0x40c
    Vec3f position;
    F32 angle;
    Cell cells[10][10];       // +0x420
    S32 wakePointCount;       // +0x808
    F32 wakeRadius, wakeHeight, wakeLifetime, wakeForwardContribution, wakePerpendicularContribution, f820;
    F32 wakeTrailAffector, wakeDelay;
    F32 ringAttack, ringSustain, ringRelease, ringGrowRate, ringWaveLength, ringWaveStartPosition, ringWaveHeight, ringWavePhaseShift;
    F32 f84c;
    Vec3f noiseScale;         // +0x850
    F32 noiseFrequency;
};
// Default water surface: one cell, no layers fading, small wakes and rings.
extern "C" void fn_802FDC60(WaterDef* p)
{
    int i, j, next;
    memset(p, 0, sizeof(WaterDef));
    p->disableVisRegion = 0;
    p->cellsX = 1;
    p->cellsZ = 1;
    p->cellSizeX = 1.0f;
    p->cellSizeZ = 1.0f;
    p->subDivNodes = 0x7f;
    p->maxSubDivDepth = 4;
    p->minSubDivDepth = 0;
    p->dampenSubDivisions = 0;
    p->shadowSubDivisions = 0;
    p->physicsSubDivisions = 0;
    p->physicsWaveSpeed = 0.5f;
    p->physicsElasticity = 0.9f;
    p->physicsForce = 1.0f;
    p->physicsTrailAffector = 0.0f;
    p->spriteFlowX = 0.0f;
    p->spriteFlowZ = 0.0f;
    p->noiseScale.y = 0.0f;
    p->useAniHF = 0;
    p->usePhysics = 0;
    p->isVisible = 1;
    p->wakePointCount = 0;
    p->wakeRadius = 0.0125f;
    p->wakeHeight = 0.125f;
    p->wakeLifetime = 0.25f;
    p->wakeForwardContribution = 0.25f;
    p->wakePerpendicularContribution = 1.0f;
    p->f820 = 0.2f;
    p->wakeTrailAffector = 0.325f;
    p->wakeDelay = 0.0f;
    p->ringAttack = 0.1f;
    p->ringSustain = 1.0f;
    p->ringRelease = 1.0f;
    p->ringGrowRate = 0.2f;
    p->ringWaveLength = 0.02f;
    p->ringWaveStartPosition = 0.1f;
    p->ringWaveHeight = 0.1f;
    p->f84c = 10.0f;
    p->ringWavePhaseShift = 3.14f;
    for (i = 0; i < 10; i = next) {
        next = i + 1;
        for (j = 0; j < 10; j++) {
            p->cells[i][j].inUse = 1;
            p->cells[i][j].receiveShadows = 0;
            p->cells[i][j].runPhysics = 1;
            p->cells[i][j].collides = 1;
            p->cells[i][j].clampN = 0;
            p->cells[i][j].clampS = 0;
            p->cells[i][j].clampE = 0;
            p->cells[i][j].clampW = 0;
            p->cells[i][j].scaleWaveOnDepth = 0;
            p->cells[i][j].slowWavesOnDepth = 0;
        }
    }
    for (int k = 0; k < 5; k++) {
        p->layers[k].textureIndex = k;
        p->layers[k].uWrap = 1.0f;
        p->layers[k].vWrap = 1.0f;
        p->layers[k].uFlowRate = 0.0f;
        p->layers[k].vFlowRate = 0.0f;
        p->layers[k].vertexAdj.Set(1.0f, 1.0f, 1.0f);
        p->layers[k].normalAdj.Set(0.0f, 1.0f, 0.0f);
        p->layers[k].opacityOverTime = 0.0f;
        p->layers[k].opacity = 1.0f;
        p->layers[k].fadeEdges = 0;
        p->layers[k].fadeCenter = 0;
        p->layers[k].fadeHeight = 0;
    }
}
