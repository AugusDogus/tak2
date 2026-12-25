// Sky, fog and light settings of a level (WorldLighting): defaults, registration as console variables, and use.
#define OWNS_802F5764
#include "game/functions.h"
#include "game/light.h"
#include "game/variables.h"
#include "math/color.h"

enum { kWorldLights = 5 };

inline void* operator new(unsigned, void* p) { return p; }

extern "C" {
void WorldLighting__SetLight(WorldLighting* self, unsigned index, int on, int infinite, Vec3f* pos, Vec3f* color,
                             float falloffStart, float falloff);
int WorldLighting__RegisterLightVariables(WorldLighting* self, const char* section, unsigned index, WorldLight* light);
void WorldLighting__InitHwLight(WorldLighting* self, WorldLight* light, HwLight* hwLight);

int BindVector(CConsole* console, const char* section, const char* name, Vec3f* value, int, int, int, int) asm("VarVector__Create");
int BindBool(CConsole* console, const char* section, const char* name, S32* value, int, int, int) asm("VarBool__Create");
void SetClearColor(Color color) asm("Gfx__SetClearColor");

// Constructor: the default settings, with two directional lights.
WorldLighting* WorldLighting__Construct(WorldLighting* self)
{
    new (self) WorldLighting;           // the empty constructors of the lights
    self->skyColor.Set(148.0f, 176.0f, 180.0f);
    self->clipNear = 0.1f;
    self->clipFar = 500.0f;
    self->fogDensity = 0.2f;
    self->fogStart = 0.4f;
    self->fogEnd = 1.0f;
    self->fogColor = self->skyColor;
    self->shadowColor.Set(208.0f, 208.0f, 208.0f);
    self->shadowAlpha = 255.0f;
    self->ambient.Set(0.25f, 0.25f, 0.25f);
    memset(self->lights, 0, sizeof(self->lights));
    Vec3f pos, color;
    pos.Set(783.89795f, 490.066f, 782.696f);
    color.Set(0.48600003f, 0.43200004f, 0.43400002f);
    WorldLighting__SetLight(self, 0, 1, 1, &pos, &color, 1.0f, 1.0f);
    pos.Set(-103.772f, 128.638f, -59.1549f);
    color.Set(0.28054905f, 0.24211767f, 0.2959216f);
    WorldLighting__SetLight(self, 1, 1, 1, &pos, &color, 4.0f, 6.0f);
    int used = 0;
    for (int i = 0; i < kWorldLights; i++) {
        if (used <= kWorldLights - 1) {
            self->handles[used] = 0;
            used++;
        }
    }
    return self;
}

// Reads the settings from a section of a variable file. They are console variables only while the file is read.
int WorldLighting__Load(WorldLighting* self, char* path, char* section, int)
{
    CmdCon__SetContextScriptPath(gConsole, section, path);
    BindVector(gConsole, section, "skyColor", &self->skyColor, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "clipNear", &self->clipNear, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "clipFar", &self->clipFar, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "fogDensity", &self->fogDensity, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "fogStart", &self->fogStart, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "fogEnd", &self->fogEnd, 0, 0, -1, 0);
    BindVector(gConsole, section, "fogColor", &self->fogColor, 0, 0, -1, 0);
    BindVector(gConsole, section, "shadowColor", &self->shadowColor, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "shadowAlpha", &self->shadowAlpha, 0, 0, -1, 0);
    BindVector(gConsole, section, "ambient", &self->ambient, 0, 0, -1, 0);
    for (int i = 0; i < kWorldLights; i++) WorldLighting__RegisterLightVariables(self, section, i, &self->lights[i]);
    CConsole__ExecVarFile(gConsole, section);
    CmdCon__RemoveContext(gConsole, section);
    return 1;
}
}

static inline Color ToColor(const Vec3f& v)
{
    Color c;
    *(U32*)&c = 0;
    c.r = (int)v.x;
    c.g = (int)v.y;
    c.b = (int)v.z;
    return c;
}

extern "C" {
// Makes these settings the current ones; the lights only if withLights is set. Only the directional lights are used.
void WorldLighting__Apply(WorldLighting* self, int withLights)
{
    if (!(self->fogEnd >= self->fogStart)) self->fogEnd = self->fogStart;
    float clipFar = self->clipFar;
    float fogEnd = clipFar * self->fogEnd;
    float fogStart = clipFar * self->fogStart;
    float farPlane = clipFar;
    if (!(fogEnd > farPlane)) farPlane = fogEnd + 100.0f;
    Vec3f& shadow = self->shadowColor;
    ShadowMgr__SetColor(shadow.x * (1.0f / 255.0f), shadow.y * (1.0f / 255.0f), shadow.z * (1.0f / 255.0f),
                self->shadowAlpha * (1.0f / 255.0f));
    Gfx__SetNearZ(self->clipNear);
    Gfx__SetFarZ(farPlane);
    Color sky = ToColor(self->skyColor);
    SetClearColor(sky);
    Gfx__SetFogEnabled(1);
    Gfx__SetFogStart(fogStart);
    Gfx__SetFogEnd(fogEnd);
    Color fog = ToColor(self->fogColor);
    Gfx__SetFogColor(fog);
    Gfx__SetFogMode(0);
    Gfx__SetFogDensity(self->fogDensity);
    if (withLights) {
        SceneLights__SetAmbientColor(&self->ambient);
        int used = 0;
        for (int i = 0; i < kWorldLights; i++) {
            if (used <= kWorldLights - 1 && self->lights[i].infinite == 1) {
                WorldLighting__InitHwLight(self, &self->lights[i], &self->hwLights[used]);
                if (self->handles[used]) SceneLights__RemoveLight(self->handles[used]);
                self->handles[used] = SceneLights__AddLight(&self->hwLights[used]);
                used++;
            }
        }
    }
}

void WorldLighting__SetLight(WorldLighting* self, unsigned index, int on, int infinite, Vec3f* pos, Vec3f* color,
                             float falloffStart, float falloff)
{
    if (index <= kWorldLights - 1) {
        self->lights[index].on = on;
        self->lights[index].infinite = infinite;
        self->lights[index].pos = *pos;
        self->lights[index].color = *color;
        self->lights[index].falloffStart = falloffStart;
        self->lights[index].falloff = falloff;
    }
}

// Registers the variables of one light: "1on", "1infinite" and so on for index 0. Nothing is returned.
int WorldLighting__RegisterLightVariables(WorldLighting* self, const char* section, unsigned index, WorldLight* light)
{
    char name[0x100];
    if (index <= kWorldLights - 1) {
        int number = index + 1;
        sprintf(name, "%d%s", number, "on");
        BindBool(gConsole, section, name, &light->on, 0, -1, 0);
        sprintf(name, "%d%s", number, "infinite");
        BindBool(gConsole, section, name, &light->infinite, 0, -1, 0);
        sprintf(name, "%d%s", number, "pos");
        BindVector(gConsole, section, name, &light->pos, 0, 0, -1, 0);
        sprintf(name, "%d%s", number, "color");
        BindVector(gConsole, section, name, &light->color, 0, 0, -1, 0);
        sprintf(name, "%d%s", number, "falloffStart");
        CConsole__BindFloat(1.0f, gConsole, section, name, &light->falloffStart, 0, 0, -1, 0);
        sprintf(name, "%d%s", number, "falloff");
        CConsole__BindFloat(1.0f, gConsole, section, name, &light->falloff, 0, 0, -1, 0);
    }
}

// Converts a light of the settings.
void WorldLighting__InitHwLight(WorldLighting* self, WorldLight* light, HwLight* hwLight)
{
    memset(hwLight, 0, sizeof(HwLight));
    if (light->on) hwLight->flags |= kHwLight_On;
    if (light->infinite) hwLight->flags |= kHwLight_Directional;
    else hwLight->flags |= kHwLight_Point;
    hwLight->pos = light->pos;
    hwLight->falloffStart = light->falloffStart;
    hwLight->falloff = light->falloff;
    Vec3f& color = light->color;
    hwLight->color.x = color.x;
    hwLight->color.y = color.y;
    hwLight->color.z = color.z;
}
}
