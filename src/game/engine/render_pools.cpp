// Fixed pools for the renderer: matrices, view volumes for the projected shadows, and instances for the attachers.
// A pool allocates all its records once and moves them between a free and a used list.
#include "game/functions.h"
#include "game/list.h"
#include "game/camera.h"
#include "game/model.h"
#include "game/particle.h"
#include "game/scene.h"

struct MatrixPool {
    S32 count;
    GP(PooledMatrix) records;
    SList free;
    SList used;
};
SIZE_CHECK(MatrixPool, 0x20);

struct FrustumPool {
    S32 count;
    GP(PooledFrustum) records;
    SList free;
    SList used;
};
SIZE_CHECK(FrustumPool, 0x20);

extern "C" {
MatrixPool gMatrixPool;
FrustumPool gFrustumPool;
InstancePool gInstancePool;

// ---- Matrices ----

int MatrixPool__Initialize(int count)
{
    memset(&gMatrixPool, 0, sizeof(MatrixPool));
    if (!count) return 1;
    gMatrixPool.count = count;
    gMatrixPool.records = (PooledMatrix*)MemAlloc(count * sizeof(PooledMatrix), 8);
    SList__Init(&gMatrixPool.free, 4);
    SList__LinkArray(&gMatrixPool.free, gMatrixPool.records, gMatrixPool.count, sizeof(PooledMatrix));
    SList__Init(&gMatrixPool.used, 4);
    PooledMatrix* matrix = gMatrixPool.records;
    for (int i = 0; i < gMatrixPool.count; i++) {
        matrix->recordType = 7;
        matrix->unk_01 = 0;
        matrix++;
    }
    return 1;
}

// Gives all matrices back.
void MatrixPool__Reset()
{
    while (gMatrixPool.used.head) MatrixPool__Free(gMatrixPool.used.head);
}

// Frees the memory of the pool.
void MatrixPool__Shutdown()
{
    MatrixPool* pool = &gMatrixPool;
    if (pool->count) {
        if (pool->records) MemFree(pool->records);
        memset(pool, 0, sizeof(MatrixPool));
    }
}

// Takes a matrix for `owner`; 0 if all are in use.
PooledMatrix* MatrixPool__Alloc(void* owner)
{
    PooledMatrix* matrix = (PooledMatrix*)SList__PopFront(&gMatrixPool.free);
    if (!matrix) return 0;
    SList__PushFront(&gMatrixPool.used, matrix);
    matrix->owner = owner;
    return matrix;
}

// Gives a matrix back.
void MatrixPool__Free(void* matrix)
{
    SList__Remove(&gMatrixPool.used, matrix);
    SList__PushFront(&gMatrixPool.free, matrix);
}

// ---- View volumes ----

int FrustumPool__Initialize(int count)
{
    memset(&gFrustumPool, 0, sizeof(FrustumPool));
    if (!count) return 1;
    gFrustumPool.count = count;
    gFrustumPool.records = (PooledFrustum*)MemAlloc(count * sizeof(PooledFrustum), 8);
    SList__Init(&gFrustumPool.free, 0);
    SList__LinkArray(&gFrustumPool.free, gFrustumPool.records, gFrustumPool.count, sizeof(PooledFrustum));
    SList__Init(&gFrustumPool.used, 0);
    return 1;
}

// Gives all view volumes back.
void FrustumPool__Reset()
{
    while (gFrustumPool.used.head) FrustumPool__Free(gFrustumPool.used.head);
}

// Frees the memory of the pool.
void FrustumPool__Shutdown()
{
    FrustumPool* pool = &gFrustumPool;
    if (pool->count) {
        if (pool->records) MemFree(pool->records);
        memset(pool, 0, sizeof(FrustumPool));
    }
}

// Takes a view volume; 0 if all are in use.
PooledFrustum* FrustumPool__Alloc()
{
    PooledFrustum* frustum = (PooledFrustum*)SList__PopFront(&gFrustumPool.free);
    if (!frustum) return 0;
    SList__PushFront(&gFrustumPool.used, frustum);
    return frustum;
}

// Gives a view volume back.
void FrustumPool__Free(void* frustum)
{
    SList__Remove(&gFrustumPool.used, frustum);
    SList__PushFront(&gFrustumPool.free, frustum);
}

// ---- Instances ----

// Every instance starts out empty, with the name "InstancePool" and turned by 180 degrees about y.
int InstancePool__Initialize(int count)
{
    memset(&gInstancePool, 0, sizeof(InstancePool));
    if (!count) return 1;
    gInstancePool.count = count;
    gInstancePool.records = (PooledInstance*)MemAlloc(count * sizeof(PooledInstance), 8);
    SList__Init(&gInstancePool.free, 0);
    SList__LinkArray(&gInstancePool.free, gInstancePool.records, gInstancePool.count, sizeof(PooledInstance));
    SList__Init(&gInstancePool.used, 0);
    PooledInstance* p = gInstancePool.records;
    for (int i = 0; i < gInstancePool.count; i++, p++) {
        memset(&p->inst, 0, sizeof(Instance));
        memset(&p->info, 0, sizeof(InstanceInfo));
        p->inst.info = &p->info;
        p->inst.type = 0;
        strcpy(p->info.name, "InstancePool");
        p->inst.mtx.SetRotY(kPi);
        p->inst.alpha = 1.0f;
        p->info.unk_04[0] = 0;
        p->info.unk_04[1] = 0;
    }
    return 1;
}

// Gives all instances back.
void InstancePool__Reset()
{
    while (gInstancePool.used.head) InstancePool__Free(gInstancePool.used.head);
}

// Frees the memory of the pool.
void InstancePool__Shutdown()
{
    InstancePool* pool = &gInstancePool;
    if (pool->count) {
        if (pool->records) MemFree(pool->records);
        memset(pool, 0, sizeof(InstancePool));
    }
}

// Takes an instance for an attacher; 0 if all are in use.
PooledInstance* InstancePool__Alloc(Attacher* owner)
{
    PooledInstance* instance = (PooledInstance*)SList__PopFront(&gInstancePool.free);
    if (!instance) return 0;
    SList__PushFront(&gInstancePool.used, instance);
    instance->owner = owner;
    return instance;
}

// Gives an instance back.
void InstancePool__Free(void* instance)
{
    SList__Remove(&gInstancePool.used, instance);
    SList__PushFront(&gInstancePool.free, instance);
}
}
