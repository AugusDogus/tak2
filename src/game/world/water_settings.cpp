// Settings of the water surfaces: defaults, the variables of the files water%d.var, and how a surface is made from them.
#define OWNS_802DC628
#include "game/functions.h"
#include "game/variables.h"
#include "game/water.h"

// What WaterSurface__GetMeshKind returns.
enum WaterMeshKind {
    kMeshKind_None = 0,          // the grid is too small
    kMeshKind_Grid = 1,          // WaterMesh
    kMeshKind_Path = 2           // WaterPathMesh
};

// MaterialStage::tevMode
enum WaterTevMode {
    kTevMode_Decal = 1,
    kTevMode_Replace = 2,
    kTevMode_Modulate = 3,
    kTevMode_Interpolate = 4,
    kTevMode_ConstantAlpha = 5,
    kTevMode_DotProduct = 6
};

// Values of MaterialStage::blendMode that BlendMode does not name.
enum {
    kBlend_Saturate = 3,
    kBlend_FixedAlpha = 7
};

extern "C" {
Color PackColor(CWaterMgr* self, S32* rgba, ...) asm("Color__PackFromInt4");
int BindVectorVar(CConsole* console, const char* context, const char* name, Vec3f* target, int normalize, int flags,
                  int changeEvent, EventHandler* listener) asm("VarVector__Create");
int BindStringVar(CConsole* console, const char* context, const char* name, char* target, int size, int flags,
                  int changeEvent, EventHandler* listener) asm("VarString__Create");
int BindIntVar(CConsole* console, const char* context, const char* name, S32* target, int hex, int flags,
               int changeEvent, EventHandler* listener) asm("VarInt__CreateSigned");
int BindBoolVar(CConsole* console, const char* context, const char* name, S32* target, int flags,
                int changeEvent, EventHandler* listener) asm("VarBool__Create");
int BindFloatVar(float scale, CConsole* console, const char* context, const char* name, F32* target, int inverse, int flags,
                 int changeEvent, EventHandler* listener) asm("CConsole__BindFloat");

void WaterSurface__ResetLayer(CWaterMgr* self, WaterLayerDef* layer);
void WaterSurface__BindSettings(CWaterMgr* self, const char* context, WaterSurfaceDef* def);
void WaterSurface__BindLayer(CWaterMgr* self, const char* context, int index, WaterLayerDef* layer);
void WaterSurface__BindSignal(CWaterMgr* self, const char* context, const char* name, WaterSignalDef* signal);
void WaterSurface__JoinPath(CWaterMgr* self, const char* directory, const char* name, char* out);
char* WaterSurface__SignalVarName(CWaterMgr* self, const char* name, const char* suffix, char* out);
char* WaterSurface__LayerVarName(CWaterMgr* self, const char* name, int index, char* out);
int Water__SetupMaterial(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def);
int Water__SetupSurfaceWaves(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def);
int Water__SetupLayerSignals(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def);
int Water__SetupLODs(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def);
int Water__SetupPhysics(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def);
int MaterialLayer__Parse(CWaterMgr* self, WaterLayerDef* def, WaterLayerParams* params);
}

static inline bool IsNegligible(float f) { return __builtin_fabsf(f) < 1e-7f; }

// Bind a member of the settings to a variable of a context. Macros, since inline functions load gConsole too late.
#define BIND_VECTOR(context, name, target) BindVectorVar(gConsole, context, name, target, 0, 0, -1, 0)
#define BIND_STRING(context, name, target) BindStringVar(gConsole, context, name, target, sizeof(target) - 1, 0, -1, 0)
#define BIND_INT(context, name, target) BindIntVar(gConsole, context, name, target, 0, 0, -1, 0)
#define BIND_BOOL(context, name, target) BindBoolVar(gConsole, context, name, target, 0, -1, 0)
#define BIND_FLOAT(context, name, target) BindFloatVar(1.0f, gConsole, context, name, target, 0, 0, -1, 0)

// Rotation by angles in degrees about z, then x, then y.
static inline void SetEulerDegrees(Mtx44& m, const Vec3f& angles)
{
    Mtx44 rotX;
    Mtx44& x = rotX;
    Mtx44 y;
    Mtx44 z;
    Mtx44 xy;
    x.SetRotX(Rad(angles.x));
    y.SetRotY(Rad(angles.y));
    z.SetRotZ(Rad(angles.z));
    xy.Mul(x, y);
    m.Mul(z, xy);
}

extern "C" {
// Default settings.
void WaterSurface__SetDefaults(CWaterMgr* self, WaterSurfaceDef* def)
{
    memset(def, 0, sizeof(WaterSurfaceDef));
    def->xGridSize = 1.0f;
    def->yGridSize = 1.0f;
    Vec3f* light = &def->shadowLightSource;
    light->Set(0.0f, 1.0f, 0.0f);
    def->shadowColor[0] = 100;
    def->shadowColor[1] = 100;
    def->shadowColor[2] = 100;
    def->shadowColor[3] = 100;
    def->shadowLightYFactor = 1.0f;
    def->shadowTestD = 100.0f;
    def->baseColor[0] = 255;
    def->baseColor[1] = 255;
    def->baseColor[2] = 255;
    def->baseColor[3] = 255;
    def->defaultVertexColor[0] = 255;
    def->defaultVertexColor[1] = 255;
    def->defaultVertexColor[2] = 255;
    def->defaultVertexColor[3] = 255;
    def->waveSpeed = 0.5f;
    def->viscosity = 0.01f;
    def->geometryAnimateLOD = 10.0f;
    def->textureAnimateLOD = 20.0f;
    def->nothingLOD = 100.0f;
    def->isSeeThru = 1;
    def->isVisible = 1;
    for (int i = 0; i < 6; i++) WaterSurface__ResetLayer(self, &def->layers[i]);
}

void WaterSurface__ResetLayer(CWaterMgr* self, WaterLayerDef* layer)
{
    layer->uWrap = 1.0f;
    layer->vWrap = 1.0f;
    strcpy(layer->mapType, "DECAL");
    Vec3f* light = &layer->light;
    light->Set(0.0f, 1.0f, 0.0f);
}

// Reads the settings from the file name.var in the directory; 0 if it fails.
int WaterSurface__LoadSettings(CWaterMgr* self, const char* directory, char* name, WaterSurfaceDef* def)
{
    char path[0x100];
    WaterSurface__BindSettings(self, name, def);
    WaterSurface__JoinPath(self, directory, name, path);
    CmdCon__SetContextScriptPath(gConsole, name, path);
    int ok = CConsole__ExecVarFile(gConsole, name);
    CmdCon__RemoveContext(gConsole, name);
    return ok;
}

int WaterSurface__GetMeshKind(CWaterMgr* self, WaterSurfaceDef* def)
{
    if (def->xPoints <= 1 || def->yPoints <= 1) return kMeshKind_None;
    if (def->sidePathA[0]) {
        int kind = kMeshKind_Path;
        if (def->sidePathB[0]) return kind;
    }
    return kMeshKind_Grid;
}

// Makes a surface; 0 if it fails. With fromPool, layerCount is the number of layers of the pool settings, else that of the
// layers with a valid method.
WaterMesh* WaterSurface__Create(CWaterMgr* self, WaterSurfaceDef* def, int fromPool)
{
    int kind = WaterSurface__GetMeshKind(self, def);
    if (kind == kMeshKind_None) return 0;
    WaterMesh* mesh;
    if (kind != kMeshKind_Path) mesh = new WaterMesh;
    else mesh = new WaterPathMesh;
    if (!mesh) return 0;
    if (fromPool) mesh->layerCount = def->layerCount;
    if (!Water__SetupMaterial(self, mesh, def)) {
        delete mesh;
        return 0;
    }
    if (!fromPool) mesh->layerCount = def->layerCount;
    Color vertexColor = PackColor(self, def->defaultVertexColor);
    if (!WaterMesh__Create(mesh, def->xPoints, def->yPoints, def->xGridSize, def->yGridSize, def->lighting, def->lockEdges,
                     def->wantVertexColors, def->isSeeThru, def->isVisible, &vertexColor)) {
        delete mesh;
        return 0;
    }
    if (kind == kMeshKind_Path) {
        if (!WaterPathMesh__BindPath(self, mesh, def)) {
            delete mesh;
            return 0;
        }
    } else {
        Mtx44 world;
        SetEulerDegrees(world, def->euler);
        {
            Mtx44 place;
            place.SetTranslate(def->position);
            const Mtx44& translation = place;
            world.Mul(world, translation);
        }
        WaterMesh__SetTransform(mesh, &world);
    }
    // A flat box gets some height.
    Vec3f& lo = mesh->instance->box.lo;
    Vec3f& hi = mesh->instance->box.hi;
    if (__builtin_fabsf(hi.y - lo.y) < 0.05f) hi.y = lo.y + 0.05f;
    if (!Water__SetupSurfaceWaves(self, mesh, def) || !Water__SetupLayerSignals(self, mesh, def) || !Water__SetupLODs(self, mesh, def)
        || !Water__SetupPhysics(self, mesh, def)) {
        delete mesh;
        return 0;
    }
    if (def->castShadows && def->wantVertexColors) Water__BakeShadows(self, mesh, def);
    if (def->autoFindSurfaces && def->usePhysics) Water__AutoFindSurfaces(self, mesh, def);
    return mesh;
}

// Binds the settings to the variables of a context.
void WaterSurface__BindSettings(CWaterMgr* self, const char* context, WaterSurfaceDef* def)
{
    BIND_VECTOR(context, "position", &def->position);
    BIND_VECTOR(context, "euler", &def->euler);
    BIND_STRING(context, "sidePathA", def->sidePathA);
    BIND_STRING(context, "sidePathB", def->sidePathB);
    BIND_INT(context, "xPoints", &def->xPoints);
    BIND_INT(context, "yPoints", &def->yPoints);
    BIND_FLOAT(context, "xGridSize", &def->xGridSize);
    BIND_FLOAT(context, "yGridSize", &def->yGridSize);
    BIND_INT(context, "baseColorR", &def->baseColor[0]);
    BIND_INT(context, "baseColorG", &def->baseColor[1]);
    BIND_INT(context, "baseColorB", &def->baseColor[2]);
    BIND_INT(context, "baseColorA", &def->baseColor[3]);
    BIND_BOOL(context, "lighting", &def->lighting);
    BIND_BOOL(context, "lockEdges", &def->lockEdges);
    BIND_BOOL(context, "isSeeThru", &def->isSeeThru);
    BIND_BOOL(context, "isVisible", &def->isVisible);
    BIND_BOOL(context, "wantVertexColors", &def->wantVertexColors);
    BIND_INT(context, "defaultVertexColorR", &def->defaultVertexColor[0]);
    BIND_INT(context, "defaultVertexColorG", &def->defaultVertexColor[1]);
    BIND_INT(context, "defaultVertexColorB", &def->defaultVertexColor[2]);
    BIND_INT(context, "defaultVertexColorA", &def->defaultVertexColor[3]);
    BIND_BOOL(context, "castShadows", &def->castShadows);
    BIND_VECTOR(context, "shadowLightSource", &def->shadowLightSource);
    BIND_INT(context, "shadowColorR", &def->shadowColor[0]);
    BIND_INT(context, "shadowColorG", &def->shadowColor[1]);
    BIND_INT(context, "shadowColorB", &def->shadowColor[2]);
    BIND_INT(context, "shadowColorA", &def->shadowColor[3]);
    BIND_FLOAT(context, "shadowLightYFactor", &def->shadowLightYFactor);
    BIND_FLOAT(context, "shadowTestD", &def->shadowTestD);
    BIND_BOOL(context, "usePhysics", &def->usePhysics);
    BIND_BOOL(context, "autoFindSurfaces", &def->autoFindSurfaces);
    BIND_FLOAT(context, "waveSpeed", &def->waveSpeed);
    BIND_FLOAT(context, "viscosity", &def->viscosity);
    BIND_FLOAT(context, "geometryAnimateLOD", &def->geometryAnimateLOD);
    BIND_FLOAT(context, "textureAnimateLOD", &def->textureAnimateLOD);
    BIND_FLOAT(context, "nothingLOD", &def->nothingLOD);
    WaterSurface__BindSignal(self, context, "wave", &def->wave);
    WaterSurface__BindSignal(self, context, "xSignal", &def->xSignal);
    WaterSurface__BindSignal(self, context, "ySignal", &def->ySignal);
    BIND_STRING(context, "textureFile", def->textureFile);
    WaterLayerDef* layer = def->layers;
    for (int i = 0; i <= 5; i++) {
        WaterSurface__BindLayer(self, context, i, layer);
        layer++;
    }
}

// Binds the settings of a texture layer: Layer0_textureIndex and so on.
void WaterSurface__BindLayer(CWaterMgr* self, const char* context, int index, WaterLayerDef* layer)
{
    char name[0x40];
    BIND_INT(context, WaterSurface__LayerVarName(self, "textureIndex", index, name), &layer->textureIndex);
    BIND_STRING(context, WaterSurface__LayerVarName(self, "method", index, name), layer->method);
    BIND_STRING(context, WaterSurface__LayerVarName(self, "blend", index, name), layer->blend);
    BIND_BOOL(context, WaterSurface__LayerVarName(self, "noFilter", index, name), &layer->noFilter);
    BIND_BOOL(context, WaterSurface__LayerVarName(self, "diffuseMap", index, name), &layer->diffuseMap);
    BIND_FLOAT(context, WaterSurface__LayerVarName(self, "uWrap", index, name), &layer->uWrap);
    BIND_FLOAT(context, WaterSurface__LayerVarName(self, "vWrap", index, name), &layer->vWrap);
    BIND_STRING(context, WaterSurface__LayerVarName(self, "mapType", index, name), layer->mapType);
    BIND_VECTOR(context, WaterSurface__LayerVarName(self, "light", index, name), &layer->light);
    BIND_FLOAT(context, WaterSurface__LayerVarName(self, "lowHeight", index, name), &layer->lowHeight);
    BIND_FLOAT(context, WaterSurface__LayerVarName(self, "highHeight", index, name), &layer->highHeight);
    BIND_FLOAT(context, WaterSurface__LayerVarName(self, "turbXFactor", index, name), &layer->turbXFactor);
    BIND_FLOAT(context, WaterSurface__LayerVarName(self, "turbYFactor", index, name), &layer->turbYFactor);
    WaterSurface__BindSignal(self, context, WaterSurface__LayerVarName(self, "uSignal", index, name), &layer->uSignal);
    WaterSurface__BindSignal(self, context, WaterSurface__LayerVarName(self, "vSignal", index, name), &layer->vSignal);
    BIND_FLOAT(context, WaterSurface__LayerVarName(self, "uFlow", index, name), &layer->uFlow);
    BIND_FLOAT(context, WaterSurface__LayerVarName(self, "vFlow", index, name), &layer->vFlow);
}

// Binds the settings of a signal: <name>Freq, <name>Amp and <name>Type.
void WaterSurface__BindSignal(CWaterMgr* self, const char* context, const char* name, WaterSignalDef* signal)
{
    char variable[0x40];
    BIND_FLOAT(context, WaterSurface__SignalVarName(self, name, "Freq", variable), &signal->Freq);
    BIND_FLOAT(context, WaterSurface__SignalVarName(self, name, "Amp", variable), &signal->Amp);
    BIND_STRING(context, WaterSurface__SignalVarName(self, name, "Type", variable), signal->Type);
}

// Joins a directory and a file name.
void WaterSurface__JoinPath(CWaterMgr* self, const char* directory, const char* name, char* out)
{
    strcpy(out, directory);
    int length = strlen(out);
    if (length > 0) {
        if (out[length - 1] != '\\') strcat(out, "\\");
    }
    strcat(out, name);
}

char* WaterSurface__SignalVarName(CWaterMgr* self, const char* name, const char* suffix, char* out)
{
    strcpy(out, name);
    strcat(out, suffix);
    return out;
}

// Name of the variable of a texture layer.
char* WaterSurface__LayerVarName(CWaterMgr* self, const char* name, int index, char* out)
{
    sprintf(out, "Layer%d_%s", index, name);
    return out;
}

// WaterSignalType of a signal, kWaterSignal_None if its frequency or amplitude is 0.
int WaterSurface__ParseSignalType(CWaterMgr* self, WaterSignalDef* signal)
{
    if (IsNegligible(signal->Amp) || IsNegligible(signal->Freq)) return kWaterSignal_None;
    if (strcasecmp(signal->Type, "SIN") == 0) return kWaterSignal_Sin;
    if (strcasecmp(signal->Type, "COS") == 0) return kWaterSignal_Cos;
    if (strcasecmp(signal->Type, "NOISE") == 0) return kWaterSignal_Noise;
    if (strcasecmp(signal->Type, "FASTNOISE") == 0) return kWaterSignal_FastNoise;
    if (strcasecmp(signal->Type, "FASTSMOOTHNOISE") == 0) return kWaterSignal_FastSmoothNoise;
    return kWaterSignal_None;
}

// WaterTevMode of the setting "method", -1 if it has none: the layer is off.
int MaterialLayer__ParseTevMode(CWaterMgr* self, const char* method)
{
    if (strcasecmp(method, "REPLACE") == 0) return kTevMode_Replace;
    if (strcasecmp(method, "MODULATE") == 0) return kTevMode_Modulate;
    if (strcasecmp(method, "DECAL") == 0) return kTevMode_Decal;
    if (strcasecmp(method, "CONSTANTALPHA") == 0) return kTevMode_ConstantAlpha;
    if (strcasecmp(method, "INTERPOLATE") == 0) return kTevMode_Interpolate;
    if (strcasecmp(method, "DOTPRODUCT") == 0) return kTevMode_DotProduct;
    return -1;
}

// BlendMode of the setting "blend".
int MaterialLayer__ParseLightingMode(CWaterMgr* self, const char* blend)
{
    if (strcasecmp(blend, "DIFFUSE") == 0) return kBlend_Multiply;
    if (strcasecmp(blend, "NONE") == 0) return kBlend_Off;
    if (strcasecmp(blend, "SATURATE") == 0) return kBlend_Saturate;
    if (strcasecmp(blend, "FIXEDALPHA") == 0) return kBlend_FixedAlpha;
    return kBlend_Alpha;
}

// WaterMapType of the setting "mapType".
int MaterialLayer__ParseMapType(CWaterMgr* self, const char* mapType)
{
    if (strcasecmp(mapType, "SPECULAR") == 0) return kWaterMap_Specular;
    if (strcasecmp(mapType, "ENVIRONMENT") == 0) return kWaterMap_Environment;
    if (strcasecmp(mapType, "HEIGHT") == 0) return kWaterMap_Height;
    if (strcasecmp(mapType, "NEGHEIGHT") == 0) return kWaterMap_NegHeight;
    if (strcasecmp(mapType, "ABSHEIGHT") == 0) return kWaterMap_AbsHeight;
    if (strcasecmp(mapType, "TURBULENCE") == 0) return kWaterMap_Turbulence;
    if (strcasecmp(mapType, "BUMPMAP") == 0) return kWaterMap_BumpMap;
    return kWaterMap_Diffuse;
}

// Makes the material from the valid layers and stores their number in the settings.
int Water__SetupMaterial(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def)
{
    Color color = PackColor(self, def->baseColor);
    WaterLayerParams layers[6];
    int count = 0;
    for (int i = 0; i < 6; i++) {
        if (MaterialLayer__Parse(self, &def->layers[i], &layers[count])) count++;
    }
    def->layerCount = count;
    if (!count || !def->textureFile[0]) return WaterMesh__SetupMaterial(mesh, &color, 0, 0, 0);
    return WaterMesh__SetupMaterial(mesh, &color, def->textureFile, count, layers);
}

int Water__SetupSurfaceWaves(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def)
{
    int type = WaterSurface__ParseSignalType(self, &def->wave);
    WaterMesh__SetHeightWave(mesh, type, def->wave.Freq, def->wave.Amp);
    int xType = WaterSurface__ParseSignalType(self, &def->xSignal);
    int yType = WaterSurface__ParseSignalType(self, &def->ySignal);
    WaterMesh__SetXYWaves(mesh, xType, def->xSignal.Freq, def->xSignal.Amp, def->ySignal.Freq, def->ySignal.Amp, yType);
    return 1;
}

// Passes the signals and the flow of the valid layers to the mesh.
int Water__SetupLayerSignals(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def)
{
    int layer = 0;
    for (int i = 0; i < 6; i++) {
        S32 params[sizeof(WaterLayerParams) / 4];    // without the constructor, which would change the code
        if (MaterialLayer__Parse(self, &def->layers[i], (WaterLayerParams*)params)) {
            int uType = WaterSurface__ParseSignalType(self, &def->layers[i].uSignal);
            int vType = WaterSurface__ParseSignalType(self, &def->layers[i].vSignal);
            WaterMesh__SetLayerWaves(mesh, layer, uType, vType, def->layers[i].uSignal.Freq, def->layers[i].uSignal.Amp,
                        def->layers[i].vSignal.Freq, def->layers[i].vSignal.Amp);
            WaterMesh__SetLayerFlow(mesh, layer, def->layers[i].uFlow, def->layers[i].vFlow);
            layer++;
        }
    }
    return 1;
}

int Water__SetupLODs(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def)
{
    WaterMesh__SetLODDistances(mesh, def->geometryAnimateLOD, def->textureAnimateLOD, def->nothingLOD);
    return 1;
}

int Water__SetupPhysics(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def)
{
    if (def->usePhysics) WaterMesh__EnablePhysics(mesh, def->waveSpeed, def->viscosity);
    return 1;
}

// Parses the settings of a layer; 0 if its method is not valid.
int MaterialLayer__Parse(CWaterMgr* self, WaterLayerDef* def, WaterLayerParams* params)
{
    params->tevMode = MaterialLayer__ParseTevMode(self, def->method);
    if (params->tevMode < 0) return 0;
    params->textureIndex = def->textureIndex;
    params->blendMode = MaterialLayer__ParseLightingMode(self, def->blend);
    if (def->noFilter) params->filter = 0;
    else params->filter = 1;
    if (!def->diffuseMap) params->diffuseMap = 0;
    else params->diffuseMap = 1;
    params->uWrap = def->uWrap;
    params->vWrap = def->vWrap;
    int mapType = MaterialLayer__ParseMapType(self, def->mapType);
    params->mapType = mapType;
    switch (mapType) {
    case kWaterMap_Specular:
        params->light = def->light;
        break;
    case kWaterMap_Height:
    case kWaterMap_NegHeight:
    case kWaterMap_AbsHeight:
        params->low = def->lowHeight;
        params->high = def->highHeight;
        break;
    case kWaterMap_Turbulence:
        params->low = def->turbXFactor;
        params->high = def->turbYFactor;
        break;
    }
    return 1;
}
}
