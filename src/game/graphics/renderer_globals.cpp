// End of the renderer's source file: construction and destruction of its global objects, and the inline functions of its
// classes that the compiler wrote out.
#define OWNS_802AF964
#include "game/functions.h"
#include "math/plain_calls.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/chain.h"
#include "game/light.h"
#include "game/model.h"
#include "game/script.h"

// Priority of the constructors of ordinary globals, given by the compiler.
enum { kDefaultInitPriority = 0xFFFF };

inline void* operator new(unsigned, void* at) { return at; }

// Arrays of vectors whose constructors do nothing: only the empty loops over them are left. Which globals they belong to
// is not known.
struct EightPoints {
    Vec3f points[8];
    EightPoints() {}
};
struct FourPoints {
    Vec3f points[4];
    FourPoints() {}
};

// Copies an array member element by element.
template <class T> static inline void CopyArray(T* to, const T* from, int count) {
    while (count--) *to++ = *from++;
}

extern "C" {
extern char lbl_803D68C0[0x148];    // only constructed and destroyed
extern Vec2f lbl_803D6AB4[4];       // texture coordinates of a sprite that shows its whole texture
extern S32 lbl_80406058;            // state of the random numbers for the particles
extern S32 lbl_8040605C;            // state of the random numbers for the effects

// Constructs the globals, or destroys them in the opposite order.
void Renderer__InitGlobals(int construct, int priority) {
    if (priority != kDefaultInitPriority) return;
    if (construct) {
        new (&lbl_803D617C) EightPoints;
        LightMgr__Construct(&lbl_803D617C);
        MeshLOD__Construct((char*)&lbl_803D61C4);
        Rand__Construct(&lbl_80406058, 0);
        fn_8029A2C0(lbl_803D68C0);
        new (lbl_803D6AB4) FourPoints;
        new (lbl_803D6AB4) FourPoints;
        Vec2f* corner = lbl_803D6AB4;
        corner->Set(0.0f, 0.0f);
        corner++;
        corner->Set(1.0f, 0.0f);
        corner++;
        corner->Set(1.0f, 1.0f);
        corner++;
        corner->Set(0.0f, 1.0f);
        Rand__Construct(&lbl_8040605C, 0);
        IdGenerator__Construct(&gScriptSystem);
        AnimSample* sample = &lbl_803D6AE4;
        sample->pos.Set(0.0f, 0.0f, 0.0f);
        sample->scale.Set(1.0f, 1.0f, 1.0f);
        ((Vec3f*)sample->rot)->Set(0.0f, 0.0f, 0.0f);
        sample->rot[3] = 1.0f;
    } else {
        IdGenerator__Destroy(&gScriptSystem, 2);
        fn_8029A340(lbl_803D68C0, 2);
        MeshLOD__Destroy((char*)&lbl_803D61C4, 2);
        LightMgr__Destroy((char*)&lbl_803D617C, 2);
    }
}

// Shows a distance that is stored squared: the console variables of the detail levels.
float MeshLOD__SquaredToDistance(float squared) { return sqrtf(squared); }

// Stores a distance squared.
float MeshLOD__DistanceToSquared(float value) { return value * value; }

View* View__Copy(View* to, const View* from);

// Copies a scene.
Scene* Scene__Copy(Scene* to, const Scene* from) {
    to->next = from->next;
    to->handle = from->handle;
    to->camera = from->camera;
    View__Copy(&to->view, &from->view);
    to->cameraToWorld = from->cameraToWorld;
    to->pos = from->pos;
    to->root = from->root;
    to->partitions = from->partitions;
    to->partitionCount = from->partitionCount;
    to->cullPartitions = from->cullPartitions;
    CopyArray(to->sliceCount, from->sliceCount, 5);
    CopyArray(to->sliceOrder, from->sliceOrder, 5);
    CopyArray(to->sliceDepth, from->sliceDepth, 5);
    to->type = from->type;
    to->texture = from->texture;
    to->enabled = from->enabled;
    to->locked = from->locked;
    to->overlayColor = from->overlayColor;
    to->overlayFlags = from->overlayFlags;
    to->overlayOn = from->overlayOn;
    to->overlayVertices = from->overlayVertices;
    to->overlayModel = from->overlayModel;
    to->stats = from->stats;
    return to;
}

}

RenderEffect::~RenderEffect() {}

// Clears the name of the instance: an effect without a name of its own.
void RenderEffect::GetName(Instance* inst) { inst->info->name[0] = 0; }

Aabb* SecondaryModel::GetBox() { return &box; }

extern "C" {

// The place of a vertex in the rest pose.
Vec3f* SecondaryModel__GetRestPosition(SecondaryModel* self, int i) { return &self->def->verts[i].pos; }

// The present place of a vertex, in the render mesh.
Vec3f* SecondaryModel__GetVertexPosition(SecondaryModel* self, int i) { return &self->verts[i].refs->Pos(); }

}

int MeshLOD::GetLevel(const Vec3f* pos) { return MeshLOD__ComputeLevel(this, (Vec3f*)pos, 1); }

extern "C" {

// Copies a view.
View* View__Copy(View* to, const View* from) {
    to->nearClip = from->nearClip;
    to->farClip = from->farClip;
    to->fov = from->fov;
    to->aspect = from->aspect;
    to->fogStart = from->fogStart;
    to->fogEnd = from->fogEnd;
    to->fogOn = from->fogOn;
    to->fogColor = from->fogColor;
    to->fogMode = from->fogMode;
    to->fogDensity = from->fogDensity;
    to->projection = from->projection;
    to->projectionDirty = from->projectionDirty;
    to->viewport = from->viewport;
    to->useViewport = from->useViewport;
    to->width = from->width;
    to->height = from->height;
    to->frustumDirty = from->frustumDirty;
    to->frustum = from->frustum;
    to->clearColor = from->clearColor;
    to->clearFlags = from->clearFlags;
    to->applying = from->applying;
    to->savedFogOn = from->savedFogOn;
    to->savedFogCulls = from->savedFogCulls;
    to->savedFrustumFogOn = from->savedFrustumFogOn;
    return to;
}

// Run at the start and at the end of the program.
void Renderer__ConstructGlobals() { Renderer__InitGlobals(1, kDefaultInitPriority); }
void Renderer__DestroyGlobals() { Renderer__InitGlobals(0, kDefaultInitPriority); }

}
