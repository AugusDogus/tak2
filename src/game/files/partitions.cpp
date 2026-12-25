// Partitions of a level: the parts that are read from their own .dbl files while the player comes near, and unloaded when he leaves.
#include "game/functions.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/list.h"
#include "game/pool.h"
#include "game/query.h"

// Seconds that a partition stays loaded after it was last wanted.
#define kPartitionKeepTime 2.0f

// SceneNode::flags
enum { kNodeHidden = 0x40000000 };

// Node of a scene tree, only what the partitions need (all of it: world/scene_tree.cpp).
struct SceneNode {
    GP(Instance) instance;
    GP(SceneNode) child;                // 0x04
    GP(SceneNode) next;                 // 0x08
    GP(SceneNode) parent;               // 0x0C
    GP(SceneNode) nextInBucket;         // 0x10
    U32 flags;                          // 0x14
};

__asm__(".set _._9Partition,Partition__Destroy");      // the name g++ gives Partition::~Partition

// Takes a partition out of a list and gives it back to the pool.
static inline void Release(LoadContext* self, PartitionList* list, Partition* p)
{
    list->Delete(p);
    self->pool->Free(p);
}

static inline SceneNode* FindSceneTree(DatabaseFile* database)
{
    return (SceneNode*)dblFindSection(kChunkSceneTree, "1000", database, 0);
}

extern "C" {
// "<level>.DBL", or "<level>003.DBL" for the file with number 3. Returns out.
char* Partition__BuildFileName(LoadContext* self, char* out, int fileNumber)
{
    strcpy(out, self->name);
    char suffix[16];
    if (fileNumber == 0) sprintf(suffix, ".DBL");
    else sprintf(suffix, "%03x.DBL", fileNumber);
    strcat(out, suffix);
    return out;
}

// Asks for the partition of a volume. PartitionMgr__ProcessRequests decides whether it has to be read.
void PartitionMgr__RequestPartition(LoadContext* self, PartitionVolume* volume)
{
    Partition* p = self->pool->New();
    p->volume = volume;
    self->wanted.AddTail(p);
}

int PartitionMgr__ListContains(LoadContext* self, PartitionList* list, PartitionVolume* volume)
{
    for (Partition* p = list->head; p; p = p->next)
        if (p->volume == volume) return 1;
    return 0;
}

void PartitionMgr__Update(LoadContext* self)
{
    PartitionMgr__UnloadExpired(self, 0);
    PartitionMgr__ProcessRequests(self);
    PartitionMgr__ServiceFileRead(self);
    PartitionMgr__LoadNextPartition(self, 1);
    if (self->changed) {
        for (PartitionCallback* c = self->callbacks.head; c; c = c->next) c->func(c->arg);
        self->changed = 0;
    }
}

// Unloads the partitions that were not wanted for two seconds, or all of them.
void PartitionMgr__UnloadExpired(LoadContext* self, int unloadAll)
{
    float dt = Min(gTime.dt, 1.0f / 15.0f);
    if (unloadAll) dt = 4.0f;           // more than kPartitionKeepTime
    Partition* next = self->loaded.head;
    while (next) {
        Partition* p = next;
        next = p->next;
        if (PartitionMgr__ListContains(self, &self->wanted, p->volume)) p->timeLeft = kPartitionKeepTime;
        p->timeLeft -= dt;
        if (p->timeLeft < 0.0f) {
            SceneNode__Unlink((SceneNode*)FindSceneTree(p->database));
            CCollisionMgr__RemoveSection((int)gCollision, (int)p->collision);
            p->volume->flags &= ~kVolumeLoaded;
            Release(self, &self->loaded, p);
            self->changed = 1;
        }
    }
}

// Drops the partitions that wait to be read but are not wanted any more, then moves the wanted ones that are neither
// loaded nor on their way to that list.
void PartitionMgr__ProcessRequests(LoadContext* self)
{
    Partition* next = self->toRead.head;
    while (next) {
        Partition* p = next;
        next = p->next;
        if (PartitionMgr__ListContains(self, &self->wanted, p->volume)) continue;
        Release(self, &self->toRead, p);
    }
    while (self->wanted.head) {
        Partition* p = self->wanted.head;
        if (PartitionMgr__ListContains(self, &self->loaded, p->volume) ||
            PartitionMgr__ListContains(self, &self->toRead, p->volume) ||
            PartitionMgr__ListContains(self, &self->toLoad, p->volume) ||
            (self->reading && self->reading->volume == p->volume) ||
            (self->loading && self->loading->volume == p->volume)) {
            Release(self, &self->wanted, p);
        } else {
            self->wanted.Remove(p);
            self->toRead.AddTail(p);
        }
    }
}

// Waits for the file that is being read (a failed read is started again), then starts the next one.
void PartitionMgr__ServiceFileRead(LoadContext* self)
{
    if (self->reading) {
        int error;
        if (!FileHandle__WaitForCompletion(self->readHandle, 0, 0, 0, &error)) return;
        if (error) {
            Partition* p = self->reading;
            FileHandle__Read(self->readHandle, p->buffer, p->bufferSize, 0);
            return;
        }
        FileHandle__Close(self->readHandle, 0);
        self->toLoad.AddTail(self->reading);
        self->reading = 0;
    }
    PartitionMgr__ReadNextPartition(self);
}

// Starts to read the file of the first partition in toRead. One that cannot be read is dropped.
void PartitionMgr__ReadNextPartition(LoadContext* self)
{
    PartitionList* toRead = &self->toRead;
    Partition* p = toRead->head;
    if (p) {
        toRead->Remove(p);
        self->reading = p;
        char fileName[64];
        Partition__BuildFileName(self, fileName, p->volume->fileNumber);
        FileHandle* handle = FileHandle__Open(fileName, 0, kFileOpenAsync);
        self->readHandle = handle;
        if (!handle) {
            DebugPrintf("Unable to open partition file %s\n", fileName);
            self->pool->Free(p);
            self->reading = 0;
            PartitionMgr__ReadNextPartition(self);
            return;
        }
        p->bufferSize = FileHandle__GetSize(handle);
        char* buffer = (char*)MemAlloc(p->bufferSize, 8);
        p->buffer = buffer;
        if (!buffer) {
            DebugPrintf("No memory available for partition file %s, space needed = %d\n", fileName, p->bufferSize);
            FileHandle__Close(self->readHandle, 0);
            self->pool->Free(p);
            self->reading = 0;
            PartitionMgr__ReadNextPartition(self);
            return;
        }
        FileHandle__Read(self->readHandle, buffer, p->bufferSize, 0);
    }
}

// Sets up the database of the first partition that was read, in the background if async is set.
void PartitionMgr__LoadNextPartition(LoadContext* self, int async)
{
    if (!self->loading) {
        PartitionList* toLoad = &self->toLoad;
        Partition* p = toLoad->head;
        self->loading = p;
        if (p) {
            toLoad->Remove(p);
            char fileName[64];
            Partition__BuildFileName(self, fileName, self->loading->volume->fileNumber);
            if (async) {
                Database__LoadFromMemoryAsync(fileName, self->loading->buffer, self->loading->bufferSize, 0, self,
                                              PartitionMgr__OnPartitionLoaded);
            } else {
                DatabaseFile* database = Database__LoadFromMemory(fileName, self->loading->buffer, self->loading->bufferSize, 0, 0, 0);
                PartitionMgr__OnPartitionLoaded(self, database);
            }
        }
    }
}

// The database of the partition in `loading` is ready: puts it into the scene and the collision world.
void PartitionMgr__OnPartitionLoaded(void* owner, DatabaseFile* database)
{
    LoadContext* self = (LoadContext*)owner;
    self->loading->database = database;
    SceneNode* tree = FindSceneTree(self->loading->database);
    tree->flags &= ~kNodeHidden;
    SceneNode__AddChild(self->loading->volume->node, (SceneNode*)tree);
    CCollisionMgr* collision = gCollision;
    self->loading->volume->flags |= kVolumeLoaded;
    self->loading->collision =
        (void*)CCollisionMgr__AddSection(collision, self->loading->volume->fileNumber, (int)self->loading->database);
    self->loading->timeLeft = kPartitionKeepTime;
    self->loaded.AddTail(self->loading);
    self->loading = 0;
    self->changed = 1;
}

int PartitionMgr__IsBusy(LoadContext* self)
{
    int busy = 0;
    if (self->loading || self->reading || self->toRead.head || self->toLoad.head) busy = 1;
    return busy;
}

// Creates the pool and loads the partitions around the given points, the places where the players start, before it returns.
// The angles are not used.
void PartitionMgr__LoadInitialPartitions(LoadContext* self, int pointCount, const Vec3f* points, const F32* angles)
{
    self->pool = new PartitionPool(16, 16);
    Scene* scene = (Scene*)SceneMgr__FindSceneByType(kSceneScreen);
    if (Scene__CullsPartitions(scene)) {
        for (int i = 0; i < pointCount; i++) {
            scene->pos = points[i];
            Scene__UpdatePartitionVolumes(scene, 0);
        }
        PartitionMgr__ProcessRequests(self);
        do {
            LoadIdleCallback();
            PartitionMgr__ServiceFileRead(self);
            PartitionMgr__LoadNextPartition(self, 0);
        } while (PartitionMgr__IsBusy(self));
    }
}

}
