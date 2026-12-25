// Fixed pools for the renderer: matrices, view volumes for the projected shadows, and instances for the attachers.
// A pool allocates all its records once and moves them between a free and a used list.
#define OWNS_8028B854
#include "game/functions.h"
#include "game/offset.h"
#include "game/list.h"
#include "game/camera.h"
#include "game/model.h"
#include "game/particle.h"

struct MatrixPool {
    S32 count;
    GP(PooledMatrix) records;
    SList free;
    SList used;
};
SIZE_CHECK(MatrixPool, 0x20);

// Entry of the pool of view volumes.
struct PooledFrustum {
    GP(PooledFrustum) next;
    Frustum frustum;
};
SIZE_CHECK(PooledFrustum, 0x1D8);

struct FrustumPool {
    S32 count;
    GP(PooledFrustum) records;
    SList free;
    SList used;
};
SIZE_CHECK(FrustumPool, 0x20);

extern "C" {
extern MatrixPool lbl_803D6EE4;
extern FrustumPool lbl_803D6F04;
extern const F32 kPi asm("lbl_80406F68");

void MatrixPool__Free(void* matrix);
void FrustumPool__Free(void* frustum);
void InstancePool__Free(void* instance);

// ---- Matrices ----

// The link of a matrix is its second word.
int MatrixPool__Initialize(int count)
{
    memset(&lbl_803D6EE4, 0, sizeof(MatrixPool));
    if (!count) return 1;
    lbl_803D6EE4.count = count;
    lbl_803D6EE4.records = (PooledMatrix*)MemAlloc(count * sizeof(PooledMatrix), 8);
    SList__Init(&lbl_803D6EE4.free, 4);
    SList__LinkArray(&lbl_803D6EE4.free, lbl_803D6EE4.records, lbl_803D6EE4.count, sizeof(PooledMatrix));
    SList__Init(&lbl_803D6EE4.used, 4);
    PooledMatrix* matrix = lbl_803D6EE4.records;
    for (int i = 0; i < lbl_803D6EE4.count; i++) {
        OFF(U8, matrix, 0x0) = 7;       // meaning unknown
        OFF(U8, matrix, 0x1) = 0;
        matrix++;
    }
    return 1;
}

// Gives all matrices back.
void MatrixPool__Reset()
{
    while (lbl_803D6EE4.used.head) MatrixPool__Free(lbl_803D6EE4.used.head);
}

// Frees the memory of the pool.
void MatrixPool__Shutdown()
{
    MatrixPool* pool = &lbl_803D6EE4;
    if (pool->count) {
        if (pool->records) MemFree(pool->records);
        memset(pool, 0, sizeof(MatrixPool));
    }
}

// Takes a matrix for `owner`; 0 if all are in use.
PooledMatrix* MatrixPool__Alloc(void* owner)
{
    PooledMatrix* matrix = (PooledMatrix*)SList__PopFront(&lbl_803D6EE4.free);
    if (!matrix) return 0;
    SList__PushFront(&lbl_803D6EE4.used, matrix);
    OFF(void*, matrix, 0x8) = owner;
    return matrix;
}

// Gives a matrix back.
void MatrixPool__Free(void* matrix)
{
    SList__Remove(&lbl_803D6EE4.used, matrix);
    SList__PushFront(&lbl_803D6EE4.free, matrix);
}

// ---- View volumes ----

int FrustumPool__Initialize(int count)
{
    memset(&lbl_803D6F04, 0, sizeof(FrustumPool));
    if (!count) return 1;
    lbl_803D6F04.count = count;
    lbl_803D6F04.records = (PooledFrustum*)MemAlloc(count * sizeof(PooledFrustum), 8);
    SList__Init(&lbl_803D6F04.free, 0);
    SList__LinkArray(&lbl_803D6F04.free, lbl_803D6F04.records, lbl_803D6F04.count, sizeof(PooledFrustum));
    SList__Init(&lbl_803D6F04.used, 0);
    return 1;
}

// Gives all view volumes back.
void FrustumPool__Reset()
{
    while (lbl_803D6F04.used.head) FrustumPool__Free(lbl_803D6F04.used.head);
}

// Frees the memory of the pool.
void FrustumPool__Shutdown()
{
    FrustumPool* pool = &lbl_803D6F04;
    if (pool->count) {
        if (pool->records) MemFree(pool->records);
        memset(pool, 0, sizeof(FrustumPool));
    }
}

// Takes a view volume; 0 if all are in use.
PooledFrustum* FrustumPool__Alloc()
{
    PooledFrustum* frustum = (PooledFrustum*)SList__PopFront(&lbl_803D6F04.free);
    if (!frustum) return 0;
    SList__PushFront(&lbl_803D6F04.used, frustum);
    return frustum;
}

// Gives a view volume back.
void FrustumPool__Free(void* frustum)
{
    SList__Remove(&lbl_803D6F04.used, frustum);
    SList__PushFront(&lbl_803D6F04.free, frustum);
}

// ---- Instances ----

// Every instance starts out empty, with the name "InstancePool" and turned by 180 degrees about y.
int InstancePool__Initialize(int count)
{
    memset(&lbl_803D6F24, 0, sizeof(InstancePool));
    if (!count) return 1;
    lbl_803D6F24.count = count;
    lbl_803D6F24.records = (PooledInstance*)MemAlloc(count * sizeof(PooledInstance), 8);
    SList__Init(&lbl_803D6F24.free, 0);
    SList__LinkArray(&lbl_803D6F24.free, lbl_803D6F24.records, lbl_803D6F24.count, sizeof(PooledInstance));
    SList__Init(&lbl_803D6F24.used, 0);
    PooledInstance* p = lbl_803D6F24.records;
    for (int i = 0; i < lbl_803D6F24.count; i++, p++) {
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
    while (lbl_803D6F24.used.head) InstancePool__Free(lbl_803D6F24.used.head);
}

// Frees the memory of the pool.
void InstancePool__Shutdown()
{
    InstancePool* pool = &lbl_803D6F24;
    if (pool->count) {
        if (pool->records) MemFree(pool->records);
        memset(pool, 0, sizeof(InstancePool));
    }
}

// Takes an instance for an attacher; 0 if all are in use.
PooledInstance* InstancePool__Alloc(Attacher* owner)
{
    PooledInstance* instance = (PooledInstance*)SList__PopFront(&lbl_803D6F24.free);
    if (!instance) return 0;
    SList__PushFront(&lbl_803D6F24.used, instance);
    instance->owner = owner;
    return instance;
}

// Gives an instance back.
void InstancePool__Free(void* instance)
{
    SList__Remove(&lbl_803D6F24.used, instance);
    SList__PushFront(&lbl_803D6F24.free, instance);
}
}
