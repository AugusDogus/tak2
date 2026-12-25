// The particle system: finding definitions by name, spawning and killing, the update per frame and drawing.
#define OWNS_8028D0C0
#include "game/functions.h"
#include "game/particle.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/camera.h"

// ParticleDef::flags as far as this file reads them.
enum {
    kParticleDefDepthWrite = 0x400,
    kParticleDefUnseen = 0x2000,        // lives on while it is not seen
    kParticleDefAlphaTest = 0x8000,
    kParticleDefAdditive = 0x10000,
    kParticleDefDrawMask = 0x18C00,     // particles that differ in one of these bits are not drawn together
    kParticleDefNoQuad = 0x200000       // is not drawn as a quad
};
enum {
    kParticleViewMask = 0xF000,         // kParticleView0 and the next three bits
    kMaxQuads = 200                     // in one set of vertex buffers
};

// Box in which the particles of a single view are hidden. Nothing in the game sets one up.
struct ParticleHideBox {
    char unk_00[0x34];
    Vec3f center;
    Vec3f halfEdges[3];
};

extern "C" {
extern GP(ParticleHideBox) lbl_803D6F44[5];
extern Sphere lbl_803D616C;                     // bounds for the visibility test
extern S32 lbl_803D6BE8[];                      // fog is allowed
extern Color lbl_80405824;                      // white

Vec3f* SceneLights_GetAmbient() asm("SceneLights__GetAmbientColor");

int ParticleMgr__FindName(const char* name, S32* library, S32* index, Array<ParticleName>* names, int searchSize);
void ParticleMgr__QueueSpawnRequest(int library, int effect, Vec3f* pos, Vec3f* dir, F32* speed, Vec3f* vel, float age, float size, float alpha,
                 int sizeVar, int flags, float color, int view, ParticlePlanes* planes, Path* path, Emitter* box);
int ParticleMgr__RenderLibrary(int library, int view, S32* quads);
void ParticleMgr__CullLibrary(int library, int view);
void ParticleMgr__FlushSpawnRequests();
void ParticleMgr__UpdateEmitters();
}

// Finds an effect by name.
extern "C" int ParticleMgr__FindEffect(const char* name, S32* library, S32* index)
{
    ParticleMgr* mgr = &gParticleSystem;
    return ParticleMgr__FindName(name, library, index, mgr->names[ParticleMgr::kEffectNames], mgr->searchSizes[ParticleMgr::kEffectNames]);
}

// Finds an emitter by name.
extern "C" int ParticleMgr__FindEmitter(const char* name, S32* library, S32* index)
{
    ParticleMgr* mgr = &gParticleSystem;
    return ParticleMgr__FindName(name, library, index, mgr->names[ParticleMgr::kEmitterNames], mgr->searchSizes[ParticleMgr::kEmitterNames]);
}

// Finds a particle definition by name.
extern "C" int ParticleMgr__FindParticle(const char* name, S32* library, S32* index)
{
    ParticleMgr* mgr = &gParticleSystem;
    return ParticleMgr__FindName(name, library, index, mgr->names[ParticleMgr::kParticleNames], mgr->searchSizes[ParticleMgr::kParticleNames]);
}

// Finds a swoosh by name.
extern "C" int ParticleMgr__FindSwoosh(const char* name, S32* library, S32* index)
{
    ParticleMgr* mgr = &gParticleSystem;
    return ParticleMgr__FindName(name, library, index, mgr->names[ParticleMgr::kSwooshNames], mgr->searchSizes[ParticleMgr::kSwooshNames]);
}

// Finds a swoosh generator by name.
extern "C" int ParticleMgr__FindSwooshGenerator(const char* name, S32* library, S32* index)
{
    ParticleMgr* mgr = &gParticleSystem;
    return ParticleMgr__FindName(name, library, index, mgr->names[ParticleMgr::kSwooshGeneratorNames],
                       mgr->searchSizes[ParticleMgr::kSwooshGeneratorNames]);
}

// Past the end of the array every name compares as smaller.
static inline int CompareName(const char* name, Array<ParticleName>* names, int i)
{
    if (i >= names->count) return -1;
    return strcasecmp(name, names->At(i).name);
}

// Binary search without regard to case. searchSize is a power of two above the number of names.
extern "C" int ParticleMgr__FindName(const char* name, S32* library, S32* index, Array<ParticleName>* names, int searchSize)
{
    if (names->count == 0) return 0;
    int step = searchSize >> 1;
    int mid = searchSize / 2 - 1;
    while (step > 0) {
        int c = CompareName(name, names, mid);
        if (c == 0) {
            *library = names->At(mid).library;
            *index = names->At(mid).index;
            return 1;
        }
        step >>= 1;
        if (c < 0) mid -= step;
        else mid += step;
    }
    return 0;
}

// Index of a loaded library, kParticleLibraries if it is not loaded.
extern "C" int ParticleMgr__FindLibrary(int handle)
{
    int i;
    for (i = 0; i < kParticleLibraries; i++)
        if (handle == gParticleSystem.libraries[i]) break;
    return i;
}

// Before the particles of a library are drawn. fn_802B7F40 is empty.
extern "C" void fn_8028D338(int library)
{
    void* textures = gParticleSystem.textureSets[library];
    if (textures) fn_802B7F40((int)textures, 0);
}

// After the particles of a library are drawn.
extern "C" void fn_8028D378(int library)
{
    void* textures = gParticleSystem.textureSets[library];
    if (textures) fn_802B7F34((int)textures, 0);
}

extern "C" void ParticleMgr__SetCollideCallback(ParticleCollideFn collide) { gParticleSystem.collide = collide; }

// Takes a particle from the free list and puts it on the list of the delayed ones. 0 if all are in use.
extern "C" Particle* Particle__AllocEntry(int library)
{
    Particle* p = (Particle*)IntrusiveList__PopFront(&gParticleSystem.freeParticles);
    if (!p) return 0;
    IntrusiveList__PushFront(&gParticleSystem.delayed[library], p);
    ParticleMgr* mgr = &gParticleSystem;
    p->index = p - mgr->particles;
    unsigned short serial = mgr->nextSerial++;
    p->serial = serial;
    if (p->id == 0) {
        serial = mgr->nextSerial++;
        p->serial = serial;
    }
    p->def = 0;
    p->flags = 0;
    return p;
}

// Frees the particles of a library and drops its spawn requests. Handle 0 stands for all libraries.
extern "C" void ParticleMgr__KillLibraryParticles(int handle)
{
    if (handle) {
        int library = ParticleMgr__FindLibrary(handle);
        if (library == kParticleLibraries) return;
        Particle* p = (Particle*)gParticleSystem.active[library].head;
        while (p) {
            Particle* cur = p;
            p = p->next;
            if (cur->library == library) Particle__FreeEntry(cur);
        }
        p = (Particle*)gParticleSystem.delayed[library].head;
        while (p) {
            Particle* cur = p;
            p = p->next;
            if (cur->library == library) Particle__FreeEntry(cur);
        }
        ParticleSpawnRequest* request = (ParticleSpawnRequest*)gParticleSystem.usedRequests.head;
        while (request) {
            ParticleSpawnRequest* cur = request;
            request = request->next;
            if (cur->library == library) {
                SList__Remove(&gParticleSystem.usedRequests, cur);
                SList__PushFront(&gParticleSystem.freeRequests, cur);
            }
        }
    } else {
        for (int i = 0; i < kParticleLibraries; i++) {
            if (gParticleSystem.libraries[i]) ParticleMgr__KillLibraryParticles(gParticleSystem.libraries[i]);
        }
    }
}

// Kills the emitters of a library. Handle 0 stands for all libraries.
extern "C" void ParticleMgr__KillLibraryEmitters(int handle)
{
    int library = -1;
    if (handle) {
        library = ParticleMgr__FindLibrary(handle);
        if (library == kParticleLibraries) return;
    }
    Emitter* e = (Emitter*)gParticleSystem.usedEmitters.head;
    while (e) {
        Emitter* cur = e;
        e = e->next;
        if (!handle || cur->library == library) ParticleEmitter__Kill((void*)(unsigned)cur->id);
    }
}

// Kills the emitters of a group, those of all libraries if handle is 0.
extern "C" void ParticleMgr__KillGroupEmitters(int group, int handle)
{
    int library = -1;
    if (handle) {
        library = ParticleMgr__FindLibrary(handle);
        if (library == kParticleLibraries) return;
    }
    Emitter* e = (Emitter*)gParticleSystem.usedEmitters.head;
    while (e) {
        Emitter* cur = e;
        e = e->next;
        if (cur->group != group) continue;
        if (!handle || cur->library == library) ParticleEmitter__Kill((void*)(unsigned)cur->id);
    }
}

// Takes an emitter from the free list. 0 if all are in use.
extern "C" Emitter* Emitter__AllocEntry(int group)
{
    Emitter* e = (Emitter*)SList__PopFront(&gParticleSystem.freeEmitters);
    if (!e) return 0;
    e->flags = 0;
    ParticleMgr* mgr = &gParticleSystem;
    e->index = e - mgr->emitters;
    unsigned short serial = mgr->nextSerial++;
    e->serial = serial;
    if (e->id == 0) {
        serial = mgr->nextSerial++;
        e->serial = serial;
    }
    e->group = group;
    SList__PushFront(&mgr->usedEmitters, e);
    return e;
}

// Spawns an effect by name. Returns 0 if there is no such effect; while effects are off it returns 1.
extern "C" int ParticleEffect__Spawn(const char* name, Vec3f* pos, Vec3f* dir, F32* speed, Vec3f* vel, float age, float size,
                                    int sizeVar, float alpha, float color, int flags, int view, ParticlePlanes* planes, Path* path)
{
    ParticleMgr* mgr = &gParticleSystem;
    if (!mgr->enabled) return 1;
    if (mgr->suspended) return 1;
    S32 library;
    S32 effect;
    if (!ParticleMgr__FindEffect(name, &library, &effect)) return 0;
    ParticleMgr__QueueSpawnRequest(library, effect, pos, dir, speed, vel, age, size, alpha, sizeVar, flags, color, view, planes, path, 0);
    return 1;
}

// Queues a request to spawn an effect. Pointers may be 0. With sizeVar the size is varied, see Particle__RandomizeFloat.
extern "C" void ParticleMgr__QueueSpawnRequest(int library, int effect, Vec3f* pos, Vec3f* dir, F32* speed, Vec3f* vel, float age, float size,
                            float alpha, int sizeVar, int flags, float color, int view, ParticlePlanes* planes, Path* path,
                            Emitter* box)
{
    Mtx44* mtx = gParticleSystem.effectExtra.mtx;
    Vec3f* target = gParticleSystem.effectExtra.target;
    gParticleSystem.effectExtra.mtx = 0;
    gParticleSystem.effectExtra.target = 0;
    if (!gParticleSystem.enabled || size == 0.0f || alpha == 0.0f) return;
    ParticleSpawnRequest* request = (ParticleSpawnRequest*)SList__PopFront(&gParticleSystem.freeRequests);
    if (!request) {
        ParticleMgr__FlushSpawnRequests();
        request = (ParticleSpawnRequest*)SList__PopFront(&gParticleSystem.freeRequests);
    }
    request->view = view;
    request->library = library;
    request->effect = effect;
    if (pos) {
        request->posValue = *pos;
        request->pos = &request->posValue;
    } else {
        request->pos = 0;
    }
    if (dir) {
        request->dirValue = *dir;
        request->dir = &request->dirValue;
        if (LenSq(*dir) == 0.0f) request->dir = 0;
    } else {
        request->dir = 0;
    }
    if (speed) {
        request->speedValue = *speed;
        request->speed = &request->speedValue;
    } else {
        request->speed = 0;
    }
    if (vel) {
        request->velValue = *vel;
        request->vel = &request->velValue;
    } else {
        request->vel = 0;
    }
    request->age = age;
    request->flags = flags;
    if (sizeVar) request->size = Particle__RandomizeFloat(size, sizeVar);
    else request->size = size;
    request->alpha = alpha;
    request->color = color;
    request->mtx = mtx;
    request->target = target;
    request->planes = planes;
    request->box = box;
    request->path = path;
    SList__PushFront(&gParticleSystem.usedRequests, request);
}

// Spawns a single particle by name that lives until it is killed. Returns its id, 0 if that fails.
extern "C" unsigned Particle__SpawnOwned(const char* name, Vec3f* pos, Vec3f* dir, F32* speed, Vec3f* vel, void (*onFree)(void*, unsigned),
                                void* onFreeArg, float size, float alpha)
{
    ParticleMgr* mgr = &gParticleSystem;
    Mtx44* mtx = mgr->particleExtra.mtx;
    Vec3f* target = mgr->particleExtra.target;
    mgr->particleExtra.mtx = 0;
    mgr->particleExtra.target = 0;
    S32 library;
    S32 index;
    if (ParticleMgr__FindParticle(name, &library, &index)) {
        void* def = dblGetItem(mgr->particleDefs[library], index);
        unsigned id = Particle__Spawn(library, (int)pos, (int)dir, (int)speed, (int)vel, 0, 0.0f, size, alpha, 1.0f, 0.01f, (int)def,
                                  -1, (int)mtx, (int)target, 0, 0, 0);
        if (id) {
            Particle* p = mgr->GetParticle(id);
            p->onFree = onFree;
            p->onFreeArg = onFreeArg;
            p->life = 0.0f;
            return id;
        }
    }
    return 0;
}

// Spawns the particles of all requests and makes the requests free again.
extern "C" void ParticleMgr__FlushSpawnRequests()
{
    ParticleSpawnRequest* request = (ParticleSpawnRequest*)gParticleSystem.usedRequests.head;
    for (; request; request = request->next) ParticleMgr__SpawnRequest(request);
    SList__Init(&gParticleSystem.freeRequests, 0);
    ParticleMgr* mgr = &gParticleSystem;
    SList__LinkArray(&gParticleSystem.freeRequests, mgr->requests, mgr->requestCount, sizeof(ParticleSpawnRequest));
    SList__Init(&mgr->usedRequests, 0);
}

static inline float RealFrameTime(const Clock& clock) { return clock.delta * 0.001f; }

// Update per frame. Particles that were not seen in the last frame are freed, unless their definition keeps them.
extern "C" void ParticleMgr__Update()
{
    if (gParticleSystem.paused || !gParticleSystem.enabled) return;
    gParticleSystem.dt = gTime.dt;
    gParticleSystem.realDt = RealFrameTime(gTime);
    if (__builtin_fabsf(gParticleSystem.dt) < 1e-7f) return;
    gParticleSystem.updating = 1;
    int i;
    Particle* p;
    Particle* cur;
    for (i = 0; i < kParticleLibraries; i++) {
        p = (Particle*)gParticleSystem.active[i].head;
        while (p) {
            cur = p;
            p = cur->next;
            if (cur->flags & kParticleSeen) continue;
            if (cur->def->flags & kParticleDefUnseen) continue;
            Particle__FreeEntry(cur);
        }
    }
    ParticleMgr__UpdateEmitters();
    ParticleMgr__FlushSpawnRequests();
    int wind = WindMgr__CollectActive(0, 3);
    if (wind) WindMgr__TransformForces(0, 0);
    for (i = 0; i < kParticleLibraries; i++) {
        if (!gParticleSystem.libraries[i]) continue;
        p = (Particle*)gParticleSystem.delayed[i].head;
        while (p) {
            cur = p;
            p = cur->next;
            float dt = (cur->flags & kParticleRealTime) ? gParticleSystem.realDt : gParticleSystem.dt;
            cur->delay -= dt;
            if (cur->delay <= 0.0f) {
                IntrusiveList__Remove(&gParticleSystem.delayed[i], cur);
                IntrusiveList__PushFront(&gParticleSystem.active[i], cur);
                if (cur->child) Emitter__Activate((void*)(unsigned)cur->child);
            }
        }
        if (!gParticleSystem.active[i].head) {
            gParticleSystem.updating = 0;
            continue;
        }
        // The list can change while the particles are updated.
        gParticleSystem.orderCount = 0;
        for (cur = (Particle*)gParticleSystem.active[i].head; cur; cur = cur->next) {
            gParticleSystem.order[gParticleSystem.orderCount++] = cur;
            cur->flags |= kParticlePending;
        }
        for (int j = 0; j < gParticleSystem.orderCount; j++) {
            cur = gParticleSystem.order[j];
            if (cur->flags & kParticlePending) Particle__Update(cur, wind);
        }
    }
    if (gParticleSystem.fade.active) {
        gParticleSystem.fade.time += gParticleSystem.dt;
        if (gParticleSystem.fade.time > gParticleSystem.fade.length) gParticleSystem.fade.active = 0;
    }
    gParticleSystem.updating = 0;
}

extern "C" void ParticleMgr__UpdateEmitters()
{
    Emitter* e = (Emitter*)gParticleSystem.usedEmitters.head;
    while (e) {
        Emitter* cur = e;
        e = e->next;
        if (!gParticleSystem.suspended || (cur->flags & kEmitterAlways)) {
            if (cur->flags & kEmitterActive) Emitter__Update(cur);
        }
    }
}

// Before the scenes are drawn: counts the particles and marks them as not seen.
extern "C" void ParticleMgr__ResetRenderState()
{
    ParticleMgr* mgr = &gParticleSystem;
    mgr->activeCount = 0;
    mgr->drawnCount = 0;
    for (int i = 0; i < kParticleLibraries; i++) {
        for (Particle* p = (Particle*)mgr->active[i].head; p; p = p->next) {
            gParticleSystem.activeCount++;
            p->flags &= ~kParticleSeen;
        }
    }
}

// Draws the particles in a scene.
extern "C" void ParticleMgr__Render(Scene* scene)
{
    int i;
    for (i = 0; i < kParticleLibraries; i++)
        if (gParticleSystem.libraries[i] && gParticleSystem.active[i].head) break;
    if (i == kParticleLibraries) return;
    gParticleSystem.fog = RenderState__Get(kRenderState_Fog) && lbl_803D6BE8[0];
    View* view = &scene->view;
    gParticleSystem.nearZ = view->fogStart;
    gParticleSystem.farZ = view->fogEnd;
    gParticleSystem.invDepth = 1.0f / (gParticleSystem.farZ - gParticleSystem.nearZ);
    gParticleSystem.lodScale = 100.0f / view->farClip;
    int viewIndex = 0;
    Scene* s = (Scene*)SceneMgr__FindSceneByType(kSceneScreen);
    while (s && s != scene) {
        viewIndex++;
        s = (Scene*)SceneMgr__FindSceneInListByType(s, kSceneScreen);
    }
    if (gParticleSystem.fade.active) {
        float f = 1.0f;
        if (gParticleSystem.fade.time < gParticleSystem.fade.fadeIn) f = gParticleSystem.fade.time / gParticleSystem.fade.fadeIn;
        else if (gParticleSystem.fade.time > gParticleSystem.fade.fadeOut)
            f -= (gParticleSystem.fade.time - gParticleSystem.fade.fadeOut) / (gParticleSystem.fade.length - gParticleSystem.fade.fadeOut);
        float ambientScale = (gParticleSystem.fade.ambient - 1.0f) * f + 1.0f;
        float lightScale = (gParticleSystem.fade.unk_08 - 1.0f) * f + 1.0f;
        Vec3f ambient;
        ambient.x = SceneLights_GetAmbient()->x * ambientScale;
        ambient.y = SceneLights_GetAmbient()->y * ambientScale;
        ambient.z = SceneLights_GetAmbient()->z * ambientScale;
        ambient.x = Min(ambient.x, 1.0f);
        ambient.y = Min(ambient.y, 1.0f);
        ambient.z = Min(ambient.z, 1.0f);
        SceneLights__ApplyAmbient(ambient, lightScale);
    }
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__LoadIdentity();
    RenderState__Change(kRenderState_LightsChanged, 1);
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Load(&lbl_803D5FB8);
    RenderState__MarkAllDirty();
    RenderState__SetDefaults();
    TevMaterial__Bind(gGfxContext, 15);
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    RenderState__Change(21, 10);
    RenderState__Change(kRenderState_CullMode, 2);
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Push();
    gParticleSystem.camera = *(Mtx44*)MatrixStack__GetTop(kMatrixStack_Projection);
    gParticleSystem.eye = gParticleSystem.camera.Pos();
    gParticleSystem.eyeZ = gParticleSystem.eye.Ref().z;
    S32 quads = 0;
    gParticleSystem.quadPos = 0;
    gParticleSystem.quadColor = 0;
    ParticleMgr__BeginVertexBuffers(&quads);
    RenderState__Change(kRenderState_CullMode, 2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 3);         // position, 16-bit index
    GXSetVtxDesc(11, 3);        // colour, 16-bit index
    GXSetVtxDesc(13, 2);        // texture coordinates, 8-bit index
    Gfx__SetMaterialChannel(gGfxContext, 1, &lbl_80405824);
    for (int j = 0; j < kParticleLibraries; j++)
        if (gParticleSystem.libraries[j]) ParticleMgr__RenderLibrary(j, viewIndex, &quads);
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Pop();
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__Pop();
    ParticleMgr__FlushVertexBuffers();
    RenderState__MarkDirty(kRenderState_Color);
    RenderState__Change(kRenderState_DepthWrite, 1);
    if (gParticleSystem.fade.active) SceneLights__RestoreAmbient();
}

// The list has to be reached in these steps for the code to come out right; &gParticleSystem.active[library] is the same.
static inline char* AddOffset(char* base, const int& offset) { return base + offset; }
static inline char* MemberAt(char* base, int offset) { return AddOffset(base, offset); }

// Draws the particles of a library, all with the same texture and draw flags in one go. *quads is the number of quads
// already in the vertex buffers. Declared int, but returns nothing.
extern "C" int ParticleMgr__RenderLibrary(int library, int view, S32* quads)
{
    IntrusiveList* list = (IntrusiveList*)MemberAt((char*)&gParticleSystem, 0x20) + library;
    if (list->head) {
        ParticleMgr__BindTexture(0);
        ParticleMgr__CullLibrary(library, view);
        fn_8028D338(library);
        Particle* next = (Particle*)list->head;
        if (next) {
            do {
                Particle* p = next;
                while (p && (p->flags & kParticleSkip)) p = p->next;
                if (!p) break;
                ParticleDef* def = p->def;
                next = p->next;
                unsigned flags = def->flags;
                int count = 0;
                int batch = def->batch;
                int first = *quads;
                unsigned drawFlags = flags & kParticleDefDrawMask;
                unsigned texture = p->texture;
                if (flags & kParticleDefDepthWrite) RenderState__Change(kRenderState_DepthWrite, 1);
                else RenderState__Change(kRenderState_DepthWrite, 0);
                RenderState__Change(kRenderState_AlphaRef, (drawFlags & kParticleDefAlphaTest) ? 0x60 : 0);
                RenderState__Change(kRenderState_BlendMode, (drawFlags & kParticleDefAdditive) ? kBlend_Add : kBlend_Alpha);
                while (p) {
                    if (!(p->flags & kParticleSkip) && p->texture == texture && p->def->batch == batch
                        && (p->def->flags & kParticleDefDrawMask) == drawFlags) {
                        p->flags |= kParticleSkip;
                        gParticleSystem.drawnCount++;
                        count += Particle__AddQuad(p, drawFlags, quads, (p->def->flags & kParticleDefNoQuad) != 0);
                    }
                    p = p->next;
                    if ((unsigned)(count + first) >= kMaxQuads) p = 0;
                }
                ParticleMgr__BindTexture(texture);
                ParticleMgr__DrawIndexedQuads(first, count * 4);
                if ((unsigned)(count + first) >= kMaxQuads) ParticleMgr__BeginVertexBuffers(quads);
            } while (next);
        }
        fn_8028D378(library);
    }
}

// The visibility test only comes out right with the height read through this inline.
static inline float Y(const Vec2f& v) { return v.y; }
static inline float Larger(const Vec2f& v) { return Max(v.x, v.y); }

// Marks the particles of a library that this view does not show with kParticleSkip, the others with kParticleSeen.
extern "C" void ParticleMgr__CullLibrary(int library, int view)
{
    for (Particle* p = (Particle*)gParticleSystem.active[library].head; p; p = p->next) {
        p->flags &= ~kParticleSkip;
        if (p->flags & kParticleViewMask) {
            if (!(p->flags & (kParticleView0 << view))) {
                p->flags |= kParticleSkip;
                continue;
            }
            int i = 0;
            do {
                ParticleHideBox* box = lbl_803D6F44[i];
                if (box && Box__ContainsPoint(box->halfEdges, &box->center, &p->pos)) {
                    p->flags |= kParticleSkip;
                    break;
                }
                i++;
            } while (i < 5);
            if (p->flags & kParticleSkip) continue;
        }
        lbl_803D616C.center = p->pos;
        lbl_803D616C.radius = Larger(p->size);
        lbl_803D616C.radius += p->orbitRadius;
        View* v = (View*)SceneMgr__GetCurrentView();
        if (Frustum__TestSphereIn((char*)&v->frustum, &lbl_803D616C, 0)) p->flags |= kParticleSeen;
        else p->flags |= kParticleSkip;
        if (p->size.x == 0.0f || Y(p->size) == 0.0f || p->color[3] == 0) p->flags |= kParticleSkip;
    }
}

extern "C" SwooshDef* ParticleMgr__GetSwooshDef(int library, int index)
{
    return (SwooshDef*)dblGetItem(gParticleSystem.swooshDefs[library], index);
}

// Definition of a swoosh generator.
extern "C" void* ParticleMgr__GetSwooshGeneratorDef(int library, int index)
{
    return dblGetItem(gParticleSystem.swooshGeneratorDefs[library], index);
}
