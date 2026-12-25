// Light glows: screen sprites around the lamps of a level and around moving lights, hidden when something is in front of them.
#define OWNS_802EAA4C
#include "game/functions.h"
#include "game/effect.h"
#include "game/files.h"
#include "game/light.h"
#include "game/offset.h"
#include "game/pool.h"
#include "game/query.h"

enum {
    kMaxShownGlows = 10,            // LightGlowSet::sprites
    kGlowGroup = 0x45,              // EffectHandle::group
    kGlowPriority = 0x8000,
    kLightGlow_Additive = 4,        // LightGlow::flags
    kChunkLightGlows = 0x608
};

// A glow in the level file.
struct LightGlowRecord {
    Vec3f pos, dir;
    Color color;
    F32 size;
    S16 flags;                      // LightGlowFlag
    S16 texture;                    // index in the texture set; the last glow gives it for all
};
SIZE_CHECK(LightGlowRecord, 0x24);

// MovingLightGlow::driver
struct GlowDriver {
    char unk_00[0x38];
    virtual void GlowDriver_v00();
    virtual void Update();
};

extern "C" {
extern Mtx44 lbl_803E744C;          // projection
extern Vec2f lbl_803E0330[4];       // texture coordinates of the corners of a quad
extern F32 lbl_80406404;            // aspect ratio
extern F32 lbl_80406408;            // near distance
extern F32 lbl_8040640C;            // far distance
extern F32 lbl_80406410;            // 1 / (far - near)
extern char lbl_8038B200[];         // vtable of LightGlowSet
extern char lbl_8038B220[];         // vtable of LevelObject

void LightGlowSet__DeleteMovingGlow(LightGlowSet* self, MovingLightGlow* glow);
void LightGlowSet__DeleteMovingGlows(LightGlowSet* self);
void LightGlowSet__DrawGlow(LightGlowSet* self, const Mtx44* viewProjection, const Vec3f* camera, const Vec3f* forward, U32* used,
                 const Vec3f* eye, LightGlow* glow);
int LightGlowSet__DrawMovingGlow(LightGlowSet* self, const Mtx44* viewProjection, const Vec3f* camera, const Vec3f* forward, const Vec3f* eye,
                MovingLightGlow* glow);
void GlowSprite__Construct(S32* sprite);
void GlowSprite__Destroy(S32* sprite, int flags);
void GlowSprite__Create(S32* sprite, int texture, unsigned flags);
void GlowSprite__Release(S32* sprite);
void GlowSprite__Show(S32* sprite, float x, float y, float size, float aspect, float angle, Color* color);

int CreateQuad(int texture, int group, int priority, int flags, Vec3f* pos, Vec2f* texCoord, Color* color, int) asm("EffectHandle__Create");
int ChangeQuad(int id, int group, int priority, int flags, Vec3f* pos, Vec2f* texCoord, Color* colors) asm("EffectHandle__Update");
int ReleaseQuad(int id) asm("EffectHandle__Release");
int ShowQuad(int id) asm("EffectHandle__ClearFrontPriority");
int HideQuad(int id) asm("EffectHandle__SetFrontPriority");
void ReleaseQuadGroup(int group) asm("EffectHandle__ReleaseGroup");
DatabaseTable* FindTable(int type, const char* name, DatabaseFile* database, int) asm("dblFindSection");
LightGlowRecord* GetRecord(DatabaseTable* table, int index) asm("dblGetItem");
Vec3f GlowPosition(LightGlowSet* self, MovingLightGlow* glow) asm("LightGlowSet__GetGlowPosition");
Vec3f GlowDirection(LightGlowSet* self, MovingLightGlow* glow) asm("LightGlowSet__GetGlowDirection");
}

// MovingLightGlow does not declare its destructor, which releases the sprite.
static inline void DeleteGlow(MovingLightGlow* glow)
{
    if (glow) {
        GlowSprite__Destroy(&glow->sprite, 2);
        delete (char*)glow;
    }
}
template <> inline void List<MovingLightGlow>::Delete(MovingLightGlow* glow)
{
    if (head == glow) head = glow->next;
    else glow->prev->next = glow->next;
    if (tail == glow) tail = glow->prev;
    else glow->next->prev = glow->prev;
    if (owns) {
        DeleteGlow(glow);
    } else {
        glow->prev = 0;
        glow->next = 0;
    }
    count--;
}

inline void* operator new(unsigned, void* place) { return place; }

extern "C" LightGlowSet* LevelAlo__Construct(LightGlowSet* self)
{
    OFF(char*, self, 8) = lbl_8038B200;
    S32* sprite = self->sprites;
    int more = kMaxShownGlows - 1;
    do {
        GlowSprite__Construct(sprite);
        sprite++;
    } while (more-- != 0);
    new (&self->moving) List<MovingLightGlow>;
    self->textureSet = 0;
    self->unk_10 = 0;
    self->glows = 0;
    self->count = 0;
    return self;
}

// LightGlowSet::sprites with the destructor of its elements.
struct GlowSprites {
    struct Sprite {
        S32 id;
        ~Sprite() { GlowSprite__Destroy(&id, 0); }
    } sprites[kMaxShownGlows];
};
SIZE_CHECK(GlowSprites, 0x28);

// Destructor.
extern "C" void LightGlowSet__Destroy(LightGlowSet* self, int flags)
{
    OFF(char*, self, 8) = lbl_8038B200;
    if (self->textureSet) ReleaseQuadGroup(kGlowGroup);
    if (self->unk_10) MemFree(self->unk_10);
    if (self->glows) {
        delete[] self->glows;
        self->glows = 0;
    }
    LightGlowSet__DeleteMovingGlows(self);
    self->moving.~List<MovingLightGlow>();
    ((GlowSprites*)self->sprites)->~GlowSprites();
    OFF(char*, self, 8) = lbl_8038B220;
    if (flags & 1) delete (char*)self;
}

// Loads the textures of the glows, 0 if that fails.
extern "C" int LightGlowSet__LoadTextures(LightGlowSet* self, const char* database)
{
    if (!database) return 0;
    self->textureSet = dblLoad(database, 0, 0);
    if (!self->textureSet) return 0;
    return 1;
}

// Reads the glows of the level and creates the sprites. Sprite i takes its flags from glow i, also when there are fewer than
// ten glows, although it shows any glow that is in sight.
extern "C" int LightGlowSet__Load(LightGlowSet* self, DatabaseFile* database, int texture)
{
    DatabaseTable* table = FindTable(kChunkLightGlows, "1000", database, 0);
    if (table) {
        self->count = table->count;
        self->glows = new LightGlow[table->count];
        unsigned i;
        for (i = 0; i < table->count; i++) {
            LightGlowRecord* record = GetRecord(table, i);
            if (record) {
                self->glows[i].pos = record->pos;
                self->glows[i].dir = record->dir;
                self->glows[i].flags = record->flags;
                self->glows[i].size = record->size;
                self->glows[i].color.r = record->color.r;
                self->glows[i].color.g = record->color.g;
                self->glows[i].color.b = record->color.b;
                self->glows[i].color.a = record->color.a;
                texture = record->texture;
            }
        }
        EffectHandle__SelectTextureSet(self->textureSet);
        for (i = 0; i < kMaxShownGlows; i++) GlowSprite__Create(&self->sprites[i], texture, (S16)self->glows[i].flags);
    }
    return 1;
}

// Deletes a moving glow.
extern "C" void LightGlowSet__DeleteMovingGlow(LightGlowSet* self, MovingLightGlow* glow)
{
    if (glow) {
        GlowSprite__Release(&glow->sprite);
        IgnoreList* ignore = (IgnoreList*)glow->ignore;
        if (ignore) PoolDelete(ignore);
        self->moving.Remove(glow);
        DeleteGlow(glow);
    }
}

// Deletes all moving glows.
extern "C" void LightGlowSet__DeleteMovingGlows(LightGlowSet* self)
{
    MovingLightGlow* glow;
    while ((glow = self->moving.head) != 0) LightGlowSet__DeleteMovingGlow(self, glow);
}

static inline Mtx44 Product(const Mtx44& a, const Mtx44& b) { Mtx44 r; r.MulFull(a, b); return r; }

// Updates the sprites of all glows for this view.
void LightGlowSet::Draw(const Mtx44& view)
{
    if (!textureSet) return;
    if (!count && !moving.head) return;
    Mtx44 viewProjection(Product(view, lbl_803E744C));
    Vec3f offset;
    offset = view.Pos();
    Vec3f camera(view.Unrotate(offset));
    Negate(camera);
    Vec3f forward;
    forward = view.Col2();
    Negate(forward);
    Vec3f eye(camera);
    if (count) {
        U32 used = 0;
        for (U32 i = 0; i < count && used < kMaxShownGlows; i++)
            LightGlowSet__DrawGlow(this, &viewProjection, &camera, &forward, &used, &eye, &glows[i]);
        for (U32 j = used; j < kMaxShownGlows; j++) HideQuad(sprites[j]);
    }
    for (MovingLightGlow* glow = moving.head; glow; glow = glow->next) {
        if (!LightGlowSet__DrawMovingGlow(this, &viewProjection, &camera, &forward, &eye, glow)) HideQuad(glow->sprite);
    }
}

static inline Vec4f TransformFull(const Vec3f& v, const Mtx44& m)
{
    return Vec4f(v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0],
                 v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1],
                 v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2],
                 v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + m.m[3][3]);
}
// Place on the screen (0 to 1) and distance of a point; false when it is outside the view.
static inline bool Project(const Vec3f& p, const Mtx44& viewProjection, Vec2f& screen, float& distance)
{
    Vec4f c;
    c = TransformFull(p, viewProjection);
    if (c.z < 0.0f || c.z > c.w || c.x < -c.w || c.x > c.w || c.y < -c.w || !(c.y <= c.w)) return false;
    float inv = 1.0f / c.w;
    screen.x = c.x * inv * 0.5f + 0.5f;
    screen.y = c.y * inv * -0.5f + 0.5f;
    distance = c.w;
    return true;
}

static inline void SetSegment(RayShape& ray, const Vec3f& a, const Vec3f& b)
{
    ray.Start() = a;
    ray.Dir() = b - a;
}

// Shows a glow of the level with the next free sprite if it is in sight. `camera` is not used, it is the same point as `eye`.
extern "C" void LightGlowSet__DrawGlow(LightGlowSet* self, const Mtx44* viewProjection, const Vec3f* camera, const Vec3f* forward, U32* used,
                            const Vec3f* eye, LightGlow* glow)
{
    Vec2f screen;
    float distance;
    if (!Project(glow->pos, *viewProjection, screen, distance)) return;
    if (distance > lbl_8040640C * 0.6f) return;
    float size = glow->size;
    if (glow->flags & kLightGlow_FrontOnly) {
        float facing = Dot(glow->dir, *forward);
        if (facing > 0.0f) return;
        size *= -facing;
    }
    size *= 1.0f - (distance - lbl_80406408) * lbl_80406410;
    if (size < 0.01f) return;
    float least = glow->size * 0.2f;
    if (!(size >= least)) size = least;
    float angle;
    if (glow->flags & kLightGlow_Turned) angle = Atan2N(screen.y - 0.5f, screen.x - 0.5f);
    else angle = 0.0f;
    CQueryLine query;
    SetSegment(query.GetRay(), *eye, glow->pos);
    query.GetRay().t1 = 0.98f;
    query.GetRay().SetMode(kRayAny);
    if (CastQuery(&query)) return;
    GlowSprite__Show(&self->sprites[(*used)++], screen.x, screen.y, size, lbl_80406404, angle, &glow->color);
}

// Moves a moving glow and shows it if it is in sight. Returns 1 when it is shown.
extern "C" int LightGlowSet__DrawMovingGlow(LightGlowSet* self, const Mtx44* viewProjection, const Vec3f* camera, const Vec3f* forward,
                           const Vec3f* eye, MovingLightGlow* glow)
{
    if (glow->driver) ((GlowDriver*)glow->driver)->Update();
    if (glow->hidden) return 0;
    Vec3f pos = GlowPosition(self, glow);
    Vec2f screen;
    float distance;
    if (!Project(pos, *viewProjection, screen, distance)) return 0;
    float size = glow->size;
    if (glow->axis) {
        float facing = Dot(GlowDirection(self, glow), *forward);
        if (facing > 0.0f) return 0;
        size *= -facing;
    }
    if (glow->fades) size *= 1.0f - (distance - lbl_80406408) * lbl_80406410;
    else size *= 1.0f / distance;
    if (size < 0.005f) return 0;
    if (!glow->fades) {
        float least = glow->size * 0.2f;
        if (!(size >= least)) size = least;
    }
    float angle;
    if (glow->turned) angle = Atan2N(screen.y - 0.5f, screen.x - 0.5f);
    else angle = 0.0f;
    CQueryLine query;
    query.SetIgnored((IgnoreList*)glow->ignore, 0);
    if (!glow->allLayers) query.excludeMask = kLayer1FBFFFFF;
    SetSegment(query.GetRay(), *eye, pos);
    query.GetRay().t1 = 0.98f;
    query.GetRay().SetMode(kRayAny);
    if (CastQuery(&query)) return 0;
    GlowSprite__Show(&glow->sprite, screen.x, screen.y, size, lbl_80406404, angle, &glow->color);
    return 1;
}

// The five functions of a glow sprite, an S32 that holds the id of an EffectHandle or 0: constructor, destructor, creation,
// release and showing.
extern "C" void GlowSprite__Construct(S32* sprite) { *sprite = 0; }

extern "C" void GlowSprite__Destroy(S32* sprite, int flags)
{
    GlowSprite__Release(sprite);
    if (flags & 1) delete (char*)sprite;
}

struct GlowQuad {
    Vec3f corners[4];
    Vec2f texCoords[4];
};

// Creates the sprite without a size and hides it. `flags` are those of the glow.
extern "C" void GlowSprite__Create(S32* sprite, int texture, unsigned flags)
{
    Color color;
    color.r = 255; color.g = 255; color.b = 255; color.a = 255;
    GlowQuad quad;
    for (int i = 0; i < 4; i++) {
        quad.corners[i].Zero();
        quad.texCoords[i] = lbl_803E0330[i];
    }
    int quadFlags = flags & kLightGlow_Additive ? kQuadAdditive | kQuadOneColor : kQuadTint | kQuadOneColor;
    *sprite = CreateQuad(texture, kGlowGroup, kGlowPriority, quadFlags, quad.corners, quad.texCoords, &color, -1);
    HideQuad(*sprite);
}

extern "C" void GlowSprite__Release(S32* sprite)
{
    if (*sprite) {
        ReleaseQuad(*sprite);
        *sprite = 0;
    }
}

// Shows the sprite with its middle at (x, y) of the screen. The height is size * aspect. The texture is turned by `angle`
// (radians) about its middle; the quad is not.
extern "C" void GlowSprite__Show(S32* sprite, float x, float y, float size, float aspect, float angle, Color* color)
{
    ShowQuad(*sprite);
    Vec3f corners[4];
    Vec2f half;
    half.x = size * 0.5f;
    half.y = 0.5f * size * aspect;
    corners[0].Set(x - half.x, y - half.y, 0.0f);
    corners[1].Set(x + half.x, y - half.y, 0.0f);
    corners[2].Set(x + half.x, y + half.y, 0.0f);
    corners[3].Set(x - half.x, y + half.y, 0.0f);
    Vec2f texCoords[4];
    Color colors[4];
    if (angle != 0.0f) {
        float s = sinf(angle);
        float c = cosf(angle);
        float a = s, b = c;
        s *= 0.5f;
        c *= 0.5f;
        float offsetX = s - c, offsetY = -(s + c);
        for (int i = 0; i < 4; i++) {
            const Vec2f& t = lbl_803E0330[i];
            texCoords[i].Set(b * t.x - a * t.y + offsetX + 0.5f, a * t.x + b * t.y + offsetY + 0.5f);
        }
        s = 0.0f;   // without effect, but these two keep s and c in other registers than a and b
        c = 0.0f;
    }
    colors[0] = *color;
    colors[1] = *color;
    colors[2] = *color;
    colors[3] = *color;
    ChangeQuad(*sprite, kGlowGroup, kGlowPriority, kQuadOneColor, corners, angle != 0.0f ? texCoords : 0, colors);
}
