// The lens flare of a level: its elements, the settings, the test whether the source is in sight, and the white screen when
// the camera looks into it.
#define OWNS_802F1B10
#include "game/functions.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/light.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/variables.h"
#include "math/geom.h"

enum {
    kFlareGroup = 0x44,                 // sprite groups
    kBlindGroup = 0x46,
    kFlarePriority = 0x8000,
    kFlareQuad = kQuadExternalPos | kQuadExternalTexCoord | kQuadOneColor | kQuadTint,
    kBlindQuad = kQuadOneColor | kQuadTint
};

struct PerlinNoise;

// LensFlareElement with the constructor and the destructor that the header does not declare.
struct FlareElement : LensFlareElement {
    FlareElement();
    ~FlareElement();
};

extern "C" {
extern Vec2f lbl_803E0350[4];           // corners of the unit square
extern LensFlareDef lbl_803A9718[];     // elements of the standard flare
extern S32 lbl_80405958;                // how many
extern Mtx44 lbl_803E744C;              // projection of the camera
extern F32 lbl_80406404;                // its aspect ratio
extern PerlinNoise lbl_803E03C4;
extern char lbl_8038B1E0[];             // vtable of LensFlare

// Bind a value to a console variable.
int BindBool(CConsole* console, const char* section, const char* name, S32* value, int, int, int) asm("VarBool__Create");
int BindVec3(CConsole* console, const char* section, const char* name, Vec3f* value, int, int, int, int) asm("VarVector__Create");

int LensFlare__CreateElements(LensFlare* self, const LensFlareDef* defs, unsigned count);
int LensFlare__SetEnabled(LensFlare* self, unsigned on);
void LensFlare__CreateBlindSprite(LensFlare* self, int texture);
void LensFlare__UpdateBlindSprite(LensFlare* self, float facing, float closeness);
void LensFlare__HideBlindSprite(LensFlare* self);
float PerlinNoise__Noise1(PerlinNoise* noise, float x);
}

static inline Vec2f& HalfSize(LensFlareElement* self) { return *(Vec2f*)&self->halfWidth; }
static inline const Vec2f& Margin(const LensFlare* self) { return *(const Vec2f*)&self->marginX; }

FlareElement::FlareElement()
{
    sprite = 0;
    for (int i = 0; i < 4; i++) texCoords[i] = lbl_803E0350[i];
}

FlareElement::~FlareElement() {}

extern "C" {

// Sets the element up and creates its sprite in the current texture set.
void LensFlareElement__Init(LensFlareElement* self, const LensFlareDef* def, float aspect)
{
    self->texture = def->texture;
    self->colors[0].r = def->color.r;
    self->colors[0].g = def->color.g;
    self->colors[0].b = def->color.b;
    self->colors[0].a = def->color.a;
    self->colors[1] = self->colors[0];
    self->colors[2] = self->colors[0];
    self->colors[3] = self->colors[0];
    HalfSize(self).Set(def->size * 0.5f, def->size * 0.5f * aspect);
    self->pos = def->pos;
    self->turns = def->turns;
    self->minSize = def->minSize;
    self->maxSize = def->maxSize;
    self->sizeVaries = self->minSize != self->maxSize;
    self->minAlpha = def->minAlpha;
    self->maxAlpha = def->maxAlpha;
    self->alpha = (float)def->color.a * (1.0f / 255.0f);
    self->shownAlpha = 0.0f;
    self->threshold = def->threshold;
    self->sprite = EffectHandle__Create(self->texture, kFlareGroup, kFlarePriority, kFlareQuad, self->corners, self->texCoords,
                               self->colors, -1);
}

// Places the element around (x, y), turns its texture and fades towards `alpha` by at most 7 per second.
void LensFlareElement__Update(LensFlareElement* self, float x, float y, float cosine, float sine, float scale, float alpha)
{
    Vec2f half;
    half = HalfSize(self) * scale;
    self->corners[0].Set(x - half.x, y - half.Ref().y, 0.0f);
    self->corners[1].Set(x + half.x, y - half.Ref().y, 0.0f);
    self->corners[2].Set(x + half.x, y + half.Ref().y, 0.0f);
    self->corners[3].Set(x - half.x, y + half.Ref().y, 0.0f);
    if (self->turns) {
        float du = sine * 0.5f - cosine * 0.5f;
        float dv = -(sine * 0.5f + cosine * 0.5f);
        for (int i = 0; i < 4; i++) {
            const Vec2f& t = lbl_803E0350[i];
            self->texCoords[i].Set((cosine * t.x - sine * t.y) + du + 0.5f, (sine * t.x + cosine * t.y) + dv + 0.5f);
        }
    }
    if (alpha < self->threshold) alpha = 0.0f;
    if (self->shownAlpha != alpha) {
        float change = alpha - self->shownAlpha;
        float seconds = (float)gTime.delta * 0.001f;
        float rate = change / seconds;
        if (rate > 7.0f) change = seconds * 7.0f;
        else if (rate < -7.0f) change = seconds * -7.0f;
        self->shownAlpha += change;
        self->colors[0].a = self->colors[1].a = self->colors[2].a = self->colors[3].a = (int)(self->shownAlpha * 255.0f);
    }
    EffectHandle__Update(self->sprite, kFlareGroup, kFlarePriority, kFlareQuad, 0, 0, self->colors);
}

// Makes the element transparent at once.
void LensFlareElement__HideEffect(LensFlareElement* self)
{
    self->shownAlpha = 0.0f;
    self->colors[0].a = self->colors[1].a = self->colors[2].a = self->colors[3].a = 0;
    EffectHandle__Update(self->sprite, kFlareGroup, kFlarePriority, kFlareQuad, 0, 0, self->colors);
}

inline void* operator new(unsigned, void* p) { return p; }

// Constructor.
LensFlare* LensFlare__Construct(LensFlare* self)
{
    OFF(char*, self, 0x08) = lbl_8038B1E0;
    new (&self->seeThrough) Array<S32>(1, 1);
    self->textureSet = 0;
    self->enabled = 0;
    self->elements = 0;
    self->count = 0;
    self->shown = 1;
    self->blindSprite = 0;
    self->marginX = 1.1f;
    self->marginY = 1.1f;
    self->blindCone = 0.97f;
    self->hidden = 0;
    self->flicker = 0;
    self->flickerRate = 25.0f;
    self->flickerAmount = 4.0f;
    self->flickerSpeed = 25.0f;
    self->lastCamera.Zero();
    self->lastTime = gTime.time;
    return self;
}

}

inline LevelObject::~LevelObject() {}

LensFlare::~LensFlare()
{
    if (textureSet) EffectHandle__ReleaseGroup(kFlareGroup);
    delete[] (FlareElement*)elements;
    if (blindSprite) EffectHandle__Release((void*)blindSprite);
}

extern "C" {

// Loads the textures of the elements.
int LensFlare__LoadTextures(LensFlare* self, const char* database)
{
    if (database == 0) return 0;
    self->textureSet = dblLoad(database, 0, 0);
    if (self->textureSet == 0) return 0;
    return 1;
}

// Reads the settings of the level from a file and creates the elements, those of the standard flare if `defs` is 0.
int LensFlare__ExecuteScript(LensFlare* self, char* file, const LensFlareDef* defs, int count)
{
    char* section = "flare";
    CmdCon__SetContextScriptPath(gConsole, section, file);
    BindBool(gConsole, section, "enabled", &self->enabled, 0, -1, 0);
    BindVec3(gConsole, section, "Source", &self->Source, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "blindCone", &self->blindCone, 0, 0, -1, 0);
    if (file != 0 && file[0] != '\0') {
        CConsole__ExecVarFile(gConsole, section);
        CmdCon__RemoveContext(gConsole, section);
    }
    if (self->enabled == 0) return 1;
    if (defs == 0) {
        count = lbl_80405958;
        defs = lbl_803A9718;
    }
    return LensFlare__CreateElements(self, defs, count);
}

}

// Place on the screen (0 to 1) of a point; false when it is behind the camera or too far off the screen.
static inline bool Project(const Vec3f& p, const Mtx44& m, const Vec2f& margin, Vec2f& out)
{
    Vec4f clip;
    clip = Vec4f(p.x * m.m[0][0] + p.y * m.m[1][0] + p.z * m.m[2][0] + m.m[3][0],
                 p.x * m.m[0][1] + p.y * m.m[1][1] + p.z * m.m[2][1] + m.m[3][1],
                 p.x * m.m[0][2] + p.y * m.m[1][2] + p.z * m.m[2][2] + m.m[3][2],
                 p.x * m.m[0][3] + p.y * m.m[1][3] + p.z * m.m[2][3] + m.m[3][3]);
    if (clip.w < 0.0f) return false;
    Vec2f limit;
    limit = margin * clip.w;
    const Vec2f& l = limit;
    if (clip.x < -limit.x || clip.x > limit.x || clip.y < -l.y || clip.y > l.y) return false;
    float inv = 1.0f / clip.w;
    out.x = clip.x * inv * 0.5f + 0.5f;
    out.y = clip.y * inv * -0.5f + 0.5f;
    return true;
}
static inline Mtx44 FullProduct(const Mtx44& a, const Mtx44& b) { Mtx44 r; r.MulFull(a, b); return r; }
static inline void Aim(RayShape& ray, const Vec3f& from, const Vec3f& to) { ray.Start() = from; ray.Dir() = to - from; }
static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

// Fades out while something between the camera and the source hides it. The elements lie on the line from the source
// through the middle of the screen.
void LensFlare::Draw(const Mtx44& view)
{
    if (!textureSet) return;
    if (!count) return;
    if (hidden) {
        LensFlare__SetEnabled(this, 0);
        return;
    }
    Vec2f screen;
    Mtx44 viewProjection = FullProduct(view, lbl_803E744C);
    if (!Project(Source, viewProjection, Margin(this), screen)) {
        LensFlare__SetEnabled(this, 0);
        return;
    }
    Vec3f t;
    t = view.Pos();
    Vec3f camera = view.Unrotate(t);
    Negate(camera);
    Vec3f forward;
    forward = view.Col2();
    Negate(forward);
    LensFlare__SetEnabled(this, 1);
    gCollision->pool.Rewind();
    CQueryLine query;
    query.includeMask = kLayerC0000000.Plus(kLayer10000000);
    Aim(query.GetRay(), camera, Source);
    query.GetRay().SetMode(kRayNearest);
    RayHit hit;
    int blocked = Cast(query, hit);
    if (blocked) {
        for (int i = 0; i < seeThrough.Count(); i++) {
            if (hit.surface == seeThrough[i]) {
                blocked = 0;
                break;
            }
        }
    }
    float dx = screen.x - 0.5f;
    float dy = screen.y - 0.5f;
    float angle = Atan2(dy, dx) * 0.5f;
    float cosine = cosf(angle);
    float sine = sinf(angle);
    Vec3f toSource = Source - camera;
    NormFast(toSource);
    float facing = Dot(forward, toSource);
    float off = Abs(ACos(facing)) / lbl_80406F68;       // 0 straight ahead, 1 behind the camera
    float fade = 1.0f - off * 4.0f;
    float pulse;
    if (!flicker)
        pulse = 1.0f;
    else {
        float speed = (camera - lastCamera).Length() / (gTime.time - lastTime) / flickerSpeed;
        if (speed > 1.0f) speed = 1.0f;
        pulse = Abs(PerlinNoise__Noise1(&lbl_803E03C4, gTime.time * flickerRate)) * flickerAmount + (1.0f - speed);
        if (pulse > 1.0f) pulse = 1.0f;
    }
    for (unsigned i = 0; i < count; i++) {
        float k = elements[i].pos;
        float x = dx * k + 0.5f;
        float y = dy * k + 0.5f;
        float size;
        if (!elements[i].sizeVaries) size = 1.0f;
        else size = Clampf((elements[i].maxSize - elements[i].minSize) * (fade * fade * fade) + elements[i].minSize,
                                elements[i].minSize, elements[i].maxSize);
        float alpha;
        if (blocked) alpha = 0.0f;
        else alpha = Clampf((elements[i].maxAlpha - elements[i].minAlpha) * fade + elements[i].minAlpha,
                                 elements[i].minAlpha, elements[i].maxAlpha) * pulse;
        LensFlareElement__Update(&elements[i], x, y, cosine, sine, size, alpha);
    }
    if (blocked) LensFlare__HideBlindSprite(this);
    else LensFlare__UpdateBlindSprite(this, facing, 1.0f - off);
    lastCamera = camera;
    lastTime = gTime.time;
}

// Max of math/geom.h gives other code.
static inline int Larger(int a, int b)
{
    if (a < b) a = b;
    return a;
}

extern "C" {

// Creates the elements and the white screen; 0 without textures or definitions.
int LensFlare__CreateElements(LensFlare* self, const LensFlareDef* defs, unsigned count)
{
    if (count == 0 || defs == 0 || self->textureSet == 0) return 0;
    self->count = count;
    self->elements = new FlareElement[count];
    EffectHandle__SelectTextureSet(self->textureSet);
    for (unsigned i = 0; i < self->count; i++) {
        LensFlareDef def = defs[i];
        if (def.bright) {
            // The original takes the larger value: up to 127 becomes 255, and the double of more is cut to its low byte.
            def.color.r = Larger(def.color.r * 2, 0xff);
            def.color.g = Larger(def.color.g * 2, 0xff);
            def.color.b = Larger(def.color.b * 2, 0xff);
            def.color.a = Larger(def.color.a * 2, 0xff);
        }
        LensFlareElement__Init(&self->elements[i], &def, lbl_80406404);
    }
    LensFlare__CreateBlindSprite(self, 0);
    return 1;
}

// Shows or hides all elements. The white screen is hidden with them, but LensFlare__UpdateBlindSprite has to show it.
int LensFlare__SetEnabled(LensFlare* self, unsigned on)
{
    if (self->shown != on) {
        if (on) EffectHandle__ClearFrontPriorityForGroup(kFlareGroup);
        else {
            for (unsigned i = 0; i < self->count; i++) LensFlareElement__HideEffect(&self->elements[i]);
            EffectHandle__SetFrontPriorityForGroup(kFlareGroup);
        }
        self->shown = on;
    }
    if (self->shown == 0) EffectHandle__SetFrontPriority(self->blindSprite);
    return self->shown;
}

// Creates the white screen, hidden. It shows the middle of the texture.
void LensFlare__CreateBlindSprite(LensFlare* self, int texture)
{
    Color colors[4];
    memset(colors, 0, sizeof(colors));
    Vec3f corners[4];
    corners[0].Set(0.0f, 0.0f, 0.0f);
    corners[1].Set(1.0f, 0.0f, 0.0f);
    corners[2].Set(1.0f, 1.0f, 0.0f);
    corners[3].Set(0.0f, 1.0f, 0.0f);
    Vec2f center(0.5f, 0.5f);
    Vec2f half(1.0f / 64.0f, 1.0f / 64.0f);
    Vec2f texCoords[4];
    texCoords[0].Set(center.x - half.x, center.y - half.y);
    texCoords[1].Set(center.x + half.x, center.y - half.y);
    texCoords[2].Set(center.x + half.x, center.y + half.y);
    texCoords[3].Set(center.x - half.x, center.y + half.y);
    self->blindSprite = EffectHandle__Create(texture, kBlindGroup, kFlarePriority, kBlindQuad, corners, texCoords, colors, -1);
    EffectHandle__SetFrontPriority(self->blindSprite);
}

// Makes the screen white when the camera looks into the source: `facing` is the cosine of the angle to it, `closeness` goes
// from 0 (behind the camera) to 1 (straight ahead).
void LensFlare__UpdateBlindSprite(LensFlare* self, float facing, float closeness)
{
    if (facing < 0.0f || closeness < self->blindCone) {
        EffectHandle__SetFrontPriority(self->blindSprite);
        return;
    }
    Color colors[4];
    colors[0].r = 255;
    colors[0].g = 255;
    colors[0].b = 255;
    unsigned alpha = (unsigned)((closeness - self->blindCone) / (1.0f - self->blindCone) * 255.0f);
    colors[0].a = alpha > 255 ? 255 : alpha;
    colors[1] = colors[0];
    colors[2] = colors[0];
    colors[3] = colors[0];
    EffectHandle__ClearFrontPriority(self->blindSprite);
    EffectHandle__Update(self->blindSprite, kBlindGroup, kFlarePriority, kBlindQuad, 0, 0, colors);
}

// Hides the white screen.
void LensFlare__HideBlindSprite(LensFlare* self) { EffectHandle__SetFrontPriority(self->blindSprite); }

}
