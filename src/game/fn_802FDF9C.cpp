#include "port/types.h"
#include "math/vec.h"
struct Registry {
    int ReadByte(char*, const char*, void*, int, int, int, int, int) asm("fn_801C28EC");
    int ReadInt(char*, const char*, void*, int, int, int, int, int) asm("fn_801C2714");
    int ReadUInt(char*, const char*, void*, int, int, int, int, int) asm("fn_801C2800");
    int ReadBool(char*, const char*, void*, int, int, int) asm("VarBool__Create");
    int ReadFloat(char*, const char*, F32*, int, int, int, int, float) asm("CConsole_BindFloat");
    int ReadString(char*, const char*, void*, int, int, int, int) asm("fn_801C307C");
    int ReadVec(char*, const char*, Vec3f*, int, int, int, int) asm("fn_801C3164");
};
extern "C" {
extern GP(Registry) gConsole;        // settings registry
char* fn_802FEF50(const char*, int, int, const char*);   // "%s%d_%d%s"-style key into a static buffer
char* fn_802FEF04(const char*, int, const char*);        // "%s%d%s"-style key
}
inline Registry* Settings() { return gConsole; }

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

// Reads the whole tuning record p (a water surface definition) from the settings section `sec`: the flat table of
// named values first, then the 10x10 grid of byte flags (key "cell_<i>_<j><suffix>", 10 per cell), the
// texture file name, and the five texture layers (key "Layer<i><suffix>").
extern "C" void fn_802FDF9C(char* sec, WaterDef* p) {
    int i, j;
    Settings()->ReadBool(sec, "disableVisRegion", &p->disableVisRegion, 0, -1, 0);
    Settings()->ReadFloat(sec, "cellSizeX", &p->cellSizeX, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "cellSizeZ", &p->cellSizeZ, 0, 0, -1, 0, 1.0f);
    Settings()->ReadByte(sec, "subDivNodes", &p->subDivNodes, 0, 0, 0, -1, 0);
    Settings()->ReadByte(sec, "maxSubDivDepth", &p->maxSubDivDepth, 0, 0, 0, -1, 0);
    Settings()->ReadByte(sec, "minSubDivDepth", &p->minSubDivDepth, 0, 0, 0, -1, 0);
    Settings()->ReadByte(sec, "dampenSubDivisions", &p->dampenSubDivisions, 0, 0, 0, -1, 0);
    Settings()->ReadByte(sec, "shadowSubDivisions", &p->shadowSubDivisions, 0, 0, 0, -1, 0);
    Settings()->ReadByte(sec, "physicsSubDivisions", &p->physicsSubDivisions, 0, 0, 0, -1, 0);
    Settings()->ReadFloat(sec, "physicsWaveSpeed", &p->physicsWaveSpeed, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "physicsElasticity", &p->physicsElasticity, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "physicsForce", &p->physicsForce, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "physicsTrailAffector", &p->physicsTrailAffector, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "spriteFlowX", &p->spriteFlowX, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "spriteFlowZ", &p->spriteFlowZ, 0, 0, -1, 0, 1.0f);
    Settings()->ReadByte(sec, "cellsX", &p->cellsX, 0, 0, 0, -1, 0);
    Settings()->ReadByte(sec, "cellsZ", &p->cellsZ, 0, 0, 0, -1, 0);
    Settings()->ReadVec(sec, "position", &p->position, 0, 0, -1, 0);
    Settings()->ReadFloat(sec, "angle", &p->angle, 0, 0, -1, 0, 1.0f);
    Settings()->ReadBool(sec, "useAniHF", &p->useAniHF, 0, -1, 0);
    Settings()->ReadBool(sec, "usePhysics", &p->usePhysics, 0, -1, 0);
    Settings()->ReadBool(sec, "isVisible", &p->isVisible, 0, -1, 0);
    Settings()->ReadUInt(sec, "wakePointCount", &p->wakePointCount, 0, 0, 0, -1, 0);
    Settings()->ReadFloat(sec, "wakeRadius", &p->wakeRadius, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "wakeHeight", &p->wakeHeight, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "wakeLifetime", &p->wakeLifetime, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "wakeForwardContribution", &p->wakeForwardContribution, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "wakePerpendicularContribution", &p->wakePerpendicularContribution, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "wakeTrailAffector", &p->wakeTrailAffector, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "wakeDelay", &p->wakeDelay, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "ringAttack", &p->ringAttack, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "ringSustain", &p->ringSustain, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "ringRelease", &p->ringRelease, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "ringGrowRate", &p->ringGrowRate, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "ringWaveLength", &p->ringWaveLength, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "ringWaveStartPosition", &p->ringWaveStartPosition, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "ringWaveHeight", &p->ringWaveHeight, 0, 0, -1, 0, 1.0f);
    Settings()->ReadFloat(sec, "ringWavePhaseShift", &p->ringWavePhaseShift, 0, 0, -1, 0, 1.0f);
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            Settings()->ReadByte(sec, fn_802FEF50("cell_", i, j, "_inUse"), &p->cells[i][j].inUse, 0, 0, 0, -1, 0);
            Settings()->ReadByte(sec, fn_802FEF50("cell_", i, j, "_receiveShadows"), &p->cells[i][j].receiveShadows, 0, 0, 0, -1, 0);
            Settings()->ReadByte(sec, fn_802FEF50("cell_", i, j, "_runPhysics"), &p->cells[i][j].runPhysics, 0, 0, 0, -1, 0);
            Settings()->ReadByte(sec, fn_802FEF50("cell_", i, j, "_collides"), &p->cells[i][j].collides, 0, 0, 0, -1, 0);
            Settings()->ReadByte(sec, fn_802FEF50("cell_", i, j, "_clampN"), &p->cells[i][j].clampN, 0, 0, 0, -1, 0);
            Settings()->ReadByte(sec, fn_802FEF50("cell_", i, j, "_clampS"), &p->cells[i][j].clampS, 0, 0, 0, -1, 0);
            Settings()->ReadByte(sec, fn_802FEF50("cell_", i, j, "_clampE"), &p->cells[i][j].clampE, 0, 0, 0, -1, 0);
            Settings()->ReadByte(sec, fn_802FEF50("cell_", i, j, "_clampW"), &p->cells[i][j].clampW, 0, 0, 0, -1, 0);
            Settings()->ReadByte(sec, fn_802FEF50("cell_", i, j, "_scaleWaveOnDepth"), &p->cells[i][j].scaleWaveOnDepth, 0, 0, 0, -1, 0);
            Settings()->ReadByte(sec, fn_802FEF50("cell_", i, j, "_slowWavesOnDepth"), &p->cells[i][j].slowWavesOnDepth, 0, 0, 0, -1, 0);
        }
    }
    Settings()->ReadString(sec, "textureFile", p->textureFile, 0x63, 0, -1, 0);
    for (i = 0; i < 5; i++) {
        Settings()->ReadInt(sec, fn_802FEF04("Layer", i, "_textureIndex"), &p->layers[i].textureIndex, 0, 0, 0, -1, 0);
        Settings()->ReadString(sec, fn_802FEF04("Layer", i, "_method"), p->layers[i].method, 0x1f, 0, -1, 0);
        Settings()->ReadByte(sec, fn_802FEF04("Layer", i, "_pointsample"), &p->layers[i].pointsample, 0, 0, 0, -1, 0);
        Settings()->ReadString(sec, fn_802FEF04("Layer", i, "_blend"), p->layers[i].blend, 0x1f, 0, -1, 0);
        Settings()->ReadString(sec, fn_802FEF04("Layer", i, "_mapType"), p->layers[i].mapType, 0x1f, 0, -1, 0);
        Settings()->ReadFloat(sec, fn_802FEF04("Layer", i, "_uWrap"), &p->layers[i].uWrap, 0, 0, -1, 0, 1.0f);
        Settings()->ReadFloat(sec, fn_802FEF04("Layer", i, "_vWrap"), &p->layers[i].vWrap, 0, 0, -1, 0, 1.0f);
        Settings()->ReadFloat(sec, fn_802FEF04("Layer", i, "_uFlowRate"), &p->layers[i].uFlowRate, 0, 0, -1, 0, 1.0f);
        Settings()->ReadFloat(sec, fn_802FEF04("Layer", i, "_vFlowRate"), &p->layers[i].vFlowRate, 0, 0, -1, 0, 1.0f);
        Settings()->ReadVec(sec, fn_802FEF04("Layer", i, "_vertexAdj"), &p->layers[i].vertexAdj, 0, 0, -1, 0);
        Settings()->ReadVec(sec, fn_802FEF04("Layer", i, "_normalAdj"), &p->layers[i].normalAdj, 0, 0, -1, 0);
        Settings()->ReadVec(sec, fn_802FEF04("Layer", i, "_light"), &p->layers[i].light, 0, 0, -1, 0);
        Settings()->ReadBool(sec, fn_802FEF04("Layer", i, "_fadeEdges"), &p->layers[i].fadeEdges, 0, -1, 0);
        Settings()->ReadBool(sec, fn_802FEF04("Layer", i, "_fadeCenter"), &p->layers[i].fadeCenter, 0, -1, 0);
        Settings()->ReadBool(sec, fn_802FEF04("Layer", i, "_fadeHeight"), &p->layers[i].fadeHeight, 0, -1, 0);
        Settings()->ReadFloat(sec, fn_802FEF04("Layer", i, "_opacityOverTime"), &p->layers[i].opacityOverTime, 0, 0, -1, 0, 1.0f);
        Settings()->ReadFloat(sec, fn_802FEF04("Layer", i, "_opacity"), &p->layers[i].opacity, 0, 0, -1, 0, 1.0f);
    }
    Settings()->ReadVec(sec, "noiseScale", &p->noiseScale, 0, 0, -1, 0);
    Settings()->ReadFloat(sec, "noiseFrequency", &p->noiseFrequency, 0, 0, -1, 0, 1.0f);
}
