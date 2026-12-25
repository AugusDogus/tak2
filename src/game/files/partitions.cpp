// Partitions of a level: the parts that are read from their own .dbl files while the player comes near, and unloaded when he leaves.
#define OWNS_801CC34C
#include "game/functions.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/list.h"
#include "game/pool.h"
#include "game/query.h"

// Seconds that a partition stays loaded after it was last wanted.
#define kPartitionKeepTime 2.0f

enum {
    kVolumeLoaded = 4,                  // PartitionVolume::flags
    kSceneNodeHidden = 0x40000000       // SceneTreeNode::flags
};

// Node of a chunk kChunkSceneTree.
struct SceneTreeNode {
    S32 id;
    GP(SceneTreeNode) firstChild;
    GP(SceneTreeNode) nextSibling;
    GP(SceneTreeNode) parent;
    S32 unk_10;
    U32 flags;                          // 0x14
};

struct PartitionPool : NodePool<Partition> {
    PartitionPool(int perBlock, int initial) : NodePool<Partition>(perBlock, initial) {}
    // NodePool::Grow, but with one return for both failures: the inlined code of Alloc needs it.
    int Grow(int count)
    {
        GP(Partition) block = PORT_NEW_ARR(Partition, count);
        if (!block || !blocks->Add(block)) return 0;
        Partition* first;
        Partition* last;
        Partition* p = block;
        for (unsigned i = 0; i < (unsigned)count; i++) {
            if (i == 0) first = p;
            if ((int)i == count - 1) last = p;
            Partition* following = p + 1;
            p->prev = following;
            p = following;
        }
        last->prev = head;
        head = first;
        return 1;
    }
    Partition* Alloc()
    {
        if (!blocks) Init(perBlock);
        if (!head) {
            if (!perBlock || !Grow(perBlock)) return 0;
        }
        Partition* p = head;
        head = p->prev;
        return p;
    }
    Partition* New()
    {
        Partition* p = Alloc();
        if (!p) return 0;
        p->database = 0;
        p->buffer = 0;
        return p;
    }
    void Free(Partition* p)
    {
        if (p) {
            Partition__Destroy(p, 2);
            p->prev = head;
            head = p;
        }
    }
};

extern "C" {
void PartitionMgr__UnloadExpired(LoadContext* self, int unloadAll);
void PartitionMgr__ProcessRequests(LoadContext* self);
void PartitionMgr__ServiceFileRead(LoadContext* self);
void PartitionMgr__ReadNextPartition(LoadContext* self);
void PartitionMgr__LoadNextPartition(LoadContext* self, int async);
void PartitionMgr__OnPartitionLoaded(LoadContext* self, DatabaseFile* database);
}

static inline List<Partition>* AsList(PartitionList* list) { return (List<Partition>*)list; }

// Takes a partition out of a list and gives it back to the pool.
static inline void Release(LoadContext* self, PartitionList* list, Partition* p)
{
    if (list->head == p) list->head = p->next;
    else p->prev->next = p->next;
    if (list->tail == p) list->tail = p->prev;
    else p->next->prev = p->prev;
    if (list->owns) {
        if (p) Partition__Destroy(p, 3);
    } else {
        p->prev = 0;
        p->next = 0;
    }
    list->count--;
    self->pool->Free(p);
}

static inline SceneTreeNode* FindSceneTree(DatabaseFile* database)
{
    return (SceneTreeNode*)dblFindSection(kChunkSceneTree, "1000", database, 0);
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
    AsList(&self->wanted)->AddTail(p);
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
            CCollisionMgr__RemoveSection((int)gCollision, p->collision);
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
            AsList(&self->wanted)->Remove(p);
            AsList(&self->toRead)->AddTail(p);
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
            FileHandle__Read((int*)(FileHandle*)self->readHandle, p->buffer, p->bufferSize, 0);
            return;
        }
        FileHandle__Close(self->readHandle, 0);
        AsList(&self->toLoad)->AddTail(self->reading);
        self->reading = 0;
    }
    PartitionMgr__ReadNextPartition(self);
}

// Starts to read the file of the first partition in toRead. One that cannot be read is dropped.
void PartitionMgr__ReadNextPartition(LoadContext* self)
{
    List<Partition>* toRead = AsList(&self->toRead);
    Partition* p = toRead->head;
    if (p) {
        toRead->Remove(p);
        self->reading = p;
        char fileName[64];
        Partition__BuildFileName(self, fileName, p->volume->fileNumber);
        int* handle = FileHandle__Open((int)fileName, 0, kFileOpenAsync);
        self->readHandle = (FileHandle*)handle;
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
        FileHandle__Read((int*)(FileHandle*)self->readHandle, buffer, p->bufferSize, 0);
    }
}

// Sets up the database of the first partition that was read, in the background if async is set.
void PartitionMgr__LoadNextPartition(LoadContext* self, int async)
{
    if (!self->loading) {
        List<Partition>* toLoad = AsList(&self->toLoad);
        Partition* p = toLoad->head;
        self->loading = p;
        if (p) {
            toLoad->Remove(p);
            char fileName[64];
            Partition__BuildFileName(self, fileName, self->loading->volume->fileNumber);
            if (async) {
                Database__LoadFromMemoryAsync(fileName, (int)(char*)self->loading->buffer, self->loading->bufferSize, 0, (int)self,
                                              (int)PartitionMgr__OnPartitionLoaded);
            } else {
                int database = Database__LoadFromMemory(fileName, (int)(char*)self->loading->buffer, self->loading->bufferSize, 0, 0, 0);
                PartitionMgr__OnPartitionLoaded(self, (DatabaseFile*)database);
            }
        }
    }
}

// The database of the partition in `loading` is ready: puts it into the scene and the collision world.
void PartitionMgr__OnPartitionLoaded(LoadContext* self, DatabaseFile* database)
{
    self->loading->database = database;
    SceneTreeNode* tree = FindSceneTree(self->loading->database);
    tree->flags &= ~kSceneNodeHidden;
    SceneNode__AddChild((SceneNode*)self->loading->volume->unk_088, (SceneNode*)tree);
    CCollisionMgr* collision = gCollision;
    self->loading->volume->flags |= kVolumeLoaded;
    self->loading->collision =
        CCollisionMgr__AddSection(collision, self->loading->volume->fileNumber, (int)(DatabaseFile*)self->loading->database);
    self->loading->timeLeft = kPartitionKeepTime;
    AsList(&self->loaded)->AddTail(self->loading);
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
void PartitionMgr__LoadInitialPartitions(LoadContext* self, int pointCount, const Vec3f* points)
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
