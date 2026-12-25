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

void fn_8028BA24(void* matrix);
void fn_8028BBF4(void* frustum);
void fn_8028BEF8(void* instance);

// ---- Matrices ----

// The link of a matrix is its second word.
int MatrixPool__Initialize(int count)
{
    memset(&lbl_803D6EE4, 0, sizeof(MatrixPool));
    if (!count) return 1;
    lbl_803D6EE4.count = count;
    lbl_803D6EE4.records = (PooledMatrix*)MemAlloc(count * sizeof(PooledMatrix), 8);
    fn_801BBAB8(&lbl_803D6EE4.free, 4);
    SList__LinkArray(&lbl_803D6EE4.free, lbl_803D6EE4.records, lbl_803D6EE4.count, sizeof(PooledMatrix));
    fn_801BBAB8(&lbl_803D6EE4.used, 4);
    PooledMatrix* matrix = lbl_803D6EE4.records;
    for (int i = 0; i < lbl_803D6EE4.count; i++) {
        OFF(U8, matrix, 0x0) = 7;       // meaning unknown
        OFF(U8, matrix, 0x1) = 0;
        matrix++;
    }
    return 1;
}

// Gives all matrices back.
void fn_8028B920()
{
    while (lbl_803D6EE4.used.head) fn_8028BA24(lbl_803D6EE4.used.head);
}

// Frees the memory of the pool.
void fn_8028B970()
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
    PooledMatrix* matrix = (PooledMatrix*)fn_801BBBB8(&lbl_803D6EE4.free);
    if (!matrix) return 0;
    SList__PushFront(&lbl_803D6EE4.used, matrix);
    OFF(void*, matrix, 0x8) = owner;
    return matrix;
}

// Gives a matrix back.
void fn_8028BA24(void* matrix)
{
    SList__Remove(&lbl_803D6EE4.used, matrix);
    SList__PushFront(&lbl_803D6EE4.free, matrix);
}

// ---- View volumes ----

int fn_8028BA6C(int count)
{
    memset(&lbl_803D6F04, 0, sizeof(FrustumPool));
    if (!count) return 1;
    lbl_803D6F04.count = count;
    lbl_803D6F04.records = (PooledFrustum*)MemAlloc(count * sizeof(PooledFrustum), 8);
    fn_801BBAB8(&lbl_803D6F04.free, 0);
    SList__LinkArray(&lbl_803D6F04.free, lbl_803D6F04.records, lbl_803D6F04.count, sizeof(PooledFrustum));
    fn_801BBAB8(&lbl_803D6F04.used, 0);
    return 1;
}

// Gives all view volumes back.
void fn_8028BAF8()
{
    while (lbl_803D6F04.used.head) fn_8028BBF4(lbl_803D6F04.used.head);
}

// Frees the memory of the pool.
void fn_8028BB48()
{
    FrustumPool* pool = &lbl_803D6F04;
    if (pool->count) {
        if (pool->records) MemFree(pool->records);
        memset(pool, 0, sizeof(FrustumPool));
    }
}

// Takes a view volume; 0 if all are in use.
PooledFrustum* fn_8028BBA0()
{
    PooledFrustum* frustum = (PooledFrustum*)fn_801BBBB8(&lbl_803D6F04.free);
    if (!frustum) return 0;
    SList__PushFront(&lbl_803D6F04.used, frustum);
    return frustum;
}

// Gives a view volume back.
void fn_8028BBF4(void* frustum)
{
    SList__Remove(&lbl_803D6F04.used, frustum);
    SList__PushFront(&lbl_803D6F04.free, frustum);
}

// ---- Instances ----

// Every instance starts out empty, with the name "InstancePool" and turned by 180 degrees about y.
int fn_8028BC3C(int count)
{
    memset(&lbl_803D6F24, 0, sizeof(InstancePool));
    if (!count) return 1;
    lbl_803D6F24.count = count;
    lbl_803D6F24.records = (PooledInstance*)MemAlloc(count * sizeof(PooledInstance), 8);
    fn_801BBAB8(&lbl_803D6F24.free, 0);
    SList__LinkArray(&lbl_803D6F24.free, lbl_803D6F24.records, lbl_803D6F24.count, sizeof(PooledInstance));
    fn_801BBAB8(&lbl_803D6F24.used, 0);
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
void fn_8028BDF4()
{
    while (lbl_803D6F24.used.head) fn_8028BEF8(lbl_803D6F24.used.head);
}

// Frees the memory of the pool.
void fn_8028BE44()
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
    PooledInstance* instance = (PooledInstance*)fn_801BBBB8(&lbl_803D6F24.free);
    if (!instance) return 0;
    SList__PushFront(&lbl_803D6F24.used, instance);
    instance->owner = owner;
    return instance;
}

// Gives an instance back.
void fn_8028BEF8(void* instance)
{
    SList__Remove(&lbl_803D6F24.used, instance);
    SList__PushFront(&lbl_803D6F24.free, instance);
}
}
