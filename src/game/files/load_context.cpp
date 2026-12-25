// The load context: the directory that models are loaded from, the level's database, and the search for instances and
// named points by name in it and in the loaded partitions.
#define OWNS_801C9E10
#include "game/functions.h"
#include "game/files.h"
#include "game/actor_mgr.h"
#include "game/animation.h"
#include "game/array.h"
#include "game/list.h"
#include "game/model.h"
#include "game/script.h"
#include "game/variables.h"

// Entry of a chunk kChunkNamedPoints.
struct NamedPoint {
    Vec3f pos;
    char name[0x20];                // 0x0C
};

enum {
    kChunkScript = 0x26,
    kNoScript = 0xFFFF              // load the script file, but start nothing
};

extern "C" {
void Partition__Destroy(Partition* self, int flags);
void LoadContext__Clear(LoadContext* self);
int Asset__LoadWorldDatabase(LoadContext* self, const char* directory, const char* name, const char* unused);
ModelRef* Model__LoadFromDirectory(const char* directory, const char* name, const char* unused, int persistent);
int LoadContext__LoadActorMotionFrom(LoadContext* self, const char* directory, ts_Actor* ts, const char* motions, const char* script0, int start0,
                const char* script1, int start1);
char* Path__JoinWithExtension(char* out, const char* directory, const char* name, const char* extension);
Instance* Instance__FindInArrayByName(LoadContext* self, DatabaseTable* table, const char* name);
int Instance__CollectFromArrayByPrefix(LoadContext* self, Array<GP(Instance)>* out, DatabaseTable* table, const char* prefix, int length);
NamedPoint* NamedPoint__FindInArrayByName(LoadContext* self, DatabaseTable* table, const char* name);
int NamedPoint__CollectFromArrayByPrefix(LoadContext* self, DatabaseTable* table, const char* prefix, int length, Array<GP(NamedPoint)>* out);
}

static inline void DeleteNode(Partition* node) { if (node) Partition__Destroy(node, 3); }
static inline void DeleteNode(PartitionCallback* node) { delete node; }

static inline Partition* First(const PartitionList* list) { return list->head; }
static inline PartitionCallback* First(const PartitionCallbackList* list) { return list->head; }
// Takes the first node out of a PartitionList or PartitionCallbackList.
template <class L, class N> static inline void RemoveFirst(L* list, N* node)
{
    list->head = node->next;
    if (list->tail == node) list->tail = node->prev;
    else node->next->prev = node->prev;
    if (list->owns) {
        DeleteNode(node);
    } else {
        node->prev = 0;
        node->next = 0;
    }
    list->count--;
}
template <class L> static inline void InitList(L* list)
{
    list->tail = 0;
    list->head = 0;
    list->owns = 1;
    list->count = 0;
}

// Free-list pool of partitions, the layout of NodePool<Partition>.
struct PartitionPool {
    GP(Partition) head;
    S32 perBlock;
    GP(Array<GP(char)>) blocks;
    S32 unk_0C;

    void Free(Partition* partition)
    {
        if (partition) {
            Partition__Destroy(partition, 2);
            partition->prev = head;
            head = partition;
        }
    }
    ~PartitionPool()
    {
        if (blocks) {
            int count = blocks->count;
            for (int i = 0; i < count; i++) delete[] (*blocks)[i];
            delete blocks;
            blocks = 0;
        }
    }
};

// Section `name` of a database; without a name any section of the type.
static inline DatabaseTable* FindTable(int type, const char* name, DatabaseFile* database)
{
    return (DatabaseTable*)dblFindSection(type, name, database, 0);
}

extern "C" {
// Destructor.
void Partition__Destroy(Partition* self, int flags) {
    if (self->database) Database__UnloadFile(self->database, 0);
    else if (self->buffer) MemFree(self->buffer);
    if (flags & 1) delete self;
}

// Constructor. The lists of partitions do not own their nodes, which come from the pool.
LoadContext* LoadContext__Construct(LoadContext* self) {
    PartitionList* loaded = &self->loaded;
    PartitionList* wanted = &self->wanted;
    PartitionList* toRead = &self->toRead;
    PartitionList* toLoad = &self->toLoad;
    InitList(loaded);
    InitList(wanted);
    InitList(toRead);
    InitList(toLoad);
    InitList(&self->callbacks);
    self->path = 0;
    self->previousPath = 0;
    self->previousPath2 = 0;
    self->unk_00C = 0;
    self->database = 0;
    self->reading = 0;
    self->loading = 0;
    loaded->owns = 0;
    wanted->owns = 0;
    toRead->owns = 0;
    toLoad->owns = 0;
    return self;
}

// Destructor.
void LoadContext__Destroy(LoadContext* self, unsigned flags) {
    LoadContext__Clear(self);
    PartitionCallbackList* added = &self->callbacks;
    while (added->head) RemoveFirst(added, added->head);
    // The destructors of the lists.
#define DESTROY_LIST(list) if (list->owns && self->list.head) do RemoveFirst(list, list->head); while (list->head)
    PartitionCallbackList* callbacks = &self->callbacks;
    PartitionList* toLoad = &self->toLoad;
    PartitionList* toRead = &self->toRead;
    PartitionList* wanted = &self->wanted;
    PartitionList* loaded = &self->loaded;
    DESTROY_LIST(callbacks);
    DESTROY_LIST(toLoad);
    DESTROY_LIST(toRead);
    DESTROY_LIST(wanted);
    DESTROY_LIST(loaded);
#undef DESTROY_LIST
    if (flags & 1) delete self;
}

// Unloads all partitions and frees the pool and the paths.
void LoadContext__Clear(LoadContext* self) {
    delete[] self->path;
    self->path = 0;
    delete[] self->unk_00C;
    self->unk_00C = 0;
    while (First(&self->loaded)) {
        self->pool->Free(First(&self->loaded));
        RemoveFirst(&self->loaded, First(&self->loaded));
    }
    while (First(&self->wanted)) {
        self->pool->Free(First(&self->wanted));
        RemoveFirst(&self->wanted, First(&self->wanted));
    }
    while (First(&self->toRead)) {
        self->pool->Free(First(&self->toRead));
        RemoveFirst(&self->toRead, First(&self->toRead));
    }
    while (First(&self->toLoad)) {
        self->pool->Free(First(&self->toLoad));
        RemoveFirst(&self->toLoad, First(&self->toLoad));
    }
    delete self->pool;
    self->pool = 0;
}

// Replaces the current directory. Returns 0 when out of memory.
int LoadContext__SetBasePath(LoadContext* self, const char* path) {
    if (self->path) delete[] self->path;
    self->path = 0;
    if (path) {
        self->path = new char[strlen(path) + 2];
        if (!self->path) return 0;
        strcpy(self->path, path);
    }
    return 1;
}

// Enters a subdirectory of the current directory; LoadContext__PopPath goes back. Returns 0 when out of memory.
int LoadContext__PushPath(LoadContext* self, const char* directory) {
    self->previousPath2 = self->previousPath;
    self->previousPath = self->path;
    if (directory && *directory) {
        int length = strlen(self->path) + strlen(directory);
        self->path = new char[length + 2];
        if (!self->path) return 0;
        strcpy(self->path, self->previousPath);
        strcat(self->path, directory);
        if (self->path[strlen(self->path) - 1] != '\\' && self->path[strlen(self->path) - 1] != '/') strcat(self->path, "\\");
    }
    return 1;
}

int LoadContext__PopPath(LoadContext* self) {
    if (self->path) delete[] self->path;
    char* previous = self->previousPath;
    char* previous2 = self->previousPath2;
    self->path = previous;
    self->previousPath = previous2;
    self->previousPath2 = 0;
    return 1;
}

// The caller deletes the copy, which is 0 if there is no current directory.
void LoadContext__CopyCurrentPath(LoadContext* self, GP(char)* out) {
    if (self->path) {
        *out = new char[strlen(self->path) + 1];
        strcpy(*out, self->path);
    } else
        *out = 0;
}

// Loads the level's database from a path that is complete.
int LoadContext__LoadWorldDatabase(LoadContext* self, const char* name, const char* unused) {
    const char* arg = unused;
    if (!arg) arg = self->unk_00C;
    return Asset__LoadWorldDatabase(self, 0, name, arg);
}

// Loads a model from the current directory.
ModelRef* LoadContext__LoadModel(LoadContext* self, const char* name, const char* unused, int persistent) {
    const char* directory = self->path;
    if (!unused) unused = self->unk_00C;
    return Model__LoadFromDirectory(directory, name, unused, persistent);
}

// Loads the motions and scripts of an actor from the current directory.
int LoadContext__LoadActorMotion(LoadContext* self, ts_Actor* ts, const char* motions, const char* script0, int start0,
                                 const char* script1, int start1) {
    return LoadContext__LoadActorMotionFrom(self, self->path, ts, motions, script0, start0, script1, start1);
}

// Loads the level's database. Returns 0 if it is missing, or if its first model is neither of type 0x11 nor has flag 0x20.
int Asset__LoadWorldDatabase(LoadContext* self, const char* directory, const char* name, const char* unused) {
    char* base = self->name;
    Path__JoinWithExtension(base, directory, name, 0);
    // Keeps five characters after the last separator: the names of the partition files continue them.
    char* end = strrchr(base, '\\');
    if (!end) end = base;
    end[6] = 0;
    char path[0x100];
    self->database = (DatabaseFile*)dblLoad(Path__JoinWithExtension(path, directory, name, "dbl"), 0, 0);
    if (!self->database) return 0;
    TextureMgr__RememberLevelSets();
    RenderSettings__SetDatabase(self->database);
    fn_8027534C(self->database);
    Model* model = (Model*)dblFindSection(kChunkModels22, "1000", self->database, 0);
    if (!model) model = (Model*)dblFindSection(kChunkModels23, "1000", self->database, 0);
    if (!model) model = (Model*)dblFindSection(kChunkModels28, "1000", self->database, 0);
    if (model) {
        model = (Model*)dblGetItem(model, 0);
    } else {
        model = (Model*)dblFindSection(kChunkModel20, "1000", self->database, 0);
        if (!model) model = (Model*)dblFindSection(kChunkModel21, "1000", self->database, 0);
    }
    if (model->type != 0x11) {
        int flags = model->flags;
        if (!(flags & 0x20)) return 0;
    }
    return 1;
}

// Loads a model. The result is valid until the next call; 0 if the file is missing.
ModelRef* Model__LoadFromDirectory(const char* directory, const char* name, const char* unused, int persistent) {
    char buf[0x100];
    char* path = Path__JoinWithExtension(buf, directory, name, "dbl");
    DatabaseFile* database = (DatabaseFile*)dblLoad(path, 0, 0);
    if (!database) return 0;
    if (persistent) Database__SetPersistent(database, 1);
    Database__ResolveRootObject(&lbl_80405F7C, (int)database, 0);
    return &lbl_80405F7C;
}

// Unloads the file that an object came from.
int LoadContext__UnloadObject(LoadContext* self, void* object) { return Database__UnloadFile(Database__FindFileContainingObject(object), 0); }

// Loads the motions (.mdb) and up to two scripts (.sdb) of an actor from a directory. An empty name is skipped. A script
// starts at the given script id unless it is 0xFFFF. Returns 1 if any of them was loaded.
int LoadContext__LoadActorMotionFrom(LoadContext* self, const char* directory, ts_Actor* ts, const char* motions, const char* script0, int start0,
                const char* script1, int start1) {
    char buf[0x100];
    int loaded = 0;
    if (motions && *motions) {
        ts->animations = 0;
        AnimationTable__Load(Path__JoinWithExtension(buf, directory, motions, "mdb"), (int)ts, 0);
        for (int i = 3; i >= 0; i--) ts->players[i].current = 0;
        loaded = ts->animations != 0;
    }
    ts->threads[0] = 0;
    if (script0 && *script0) {
        AnimScript__LoadThread(ts, 0, Path__JoinWithExtension(buf, directory, script0, "sdb"), kChunkScript, 1);
        if (start0 != kNoScript) {
            ts_StartScript(ts, 0, start0, 1);
            ts_Advance(ts, 0, 1);
        }
        loaded = (loaded | (ts->threads[0] != 0)) != 0;
    }
    ts->threads[1] = 0;
    if (script1 && *script1) {
        AnimScript__LoadThread(ts, 1, Path__JoinWithExtension(buf, directory, script1, "sdb"), kChunkScript, 1);
        if (start1 != kNoScript) {
            ts_StartScript(ts, 1, start1, 1);
            ts_Advance(ts, 1, 1);
        }
        loaded = (loaded | (ts->threads[1] != 0)) != 0;
    }
    return loaded;
}

// Writes directory\name.extension to out, with backslashes only. An extension in the name is kept.
char* Path__JoinWithExtension(char* out, const char* directory, const char* name, const char* extension) {
    if (!directory) {
        out[0] = 0;
    } else {
        strcpy(out, directory);
        if (strlen(out) != 0) {
            if (out[strlen(out) - 1] != '\\') strcat(out, "\\");
        }
    }
    strcat(out, name);
    if (extension) {
        const char* base = strrchr(name, '\\');
        if (!base) base = name;
        if (!strchr(base, '.')) {
            strcat(out, ".");
            strcat(out, extension);
        }
    }
    for (char* p = out; *p; p++)
        if (*p == '/') *p = '\\';
    return out;
}

// Finds a replacement for the model of an instance: <current directory><directory or Replace\><name>.dbl. The name
// "none" gives 0. The context is ignored, the global one is used.
ModelRef* LoadModelDBL(LoadContext* self, const char* name, const char* directory, int persistent) {
    char buf[256];
    if (strcasecmp(name, "none") == 0) return 0;
    char* path = buf;
    strcpy(path, gDataPath.path);
    if (directory != 0) strcat(path, directory);
    else strcat(path, "Replace\\");
    strcat(buf, name);
    strcat(buf, ".dbl");
    ModelRef* model = (ModelRef*)Model__FindLoaded(buf);
    if (model == 0) {
        if (DBFileMgr__TestFlags(kDbFileLoadedOnly) != 0) {
            if (dblFind(buf) == 0) return 0;
        }
        model = LoadContext__LoadModel(&gDataPath, buf, 0, persistent);
        if (model != 0) {
            ModelRef__Register(model, (int)buf);
            CmdCon__PrintNotify(gConsole, " >>>>>>>> Overriding %s with file: %s\n", name, buf);
        }
    }
    return model;
}

// Finds an instance of the level or of a loaded partition, and with searchActors also that of an actor.
Instance* LoadContext__FindInstanceByName(LoadContext* self, const char* name, const char* section, int searchActors) {
    DatabaseTable* table = FindTable(kChunkInstances, section, self->database);
    if (table) {
        Instance* found = Instance__FindInArrayByName(self, table, name);
        if (found) return found;
    }
    for (Partition* partition = self->loaded.head; partition; partition = partition->next) {
        table = FindTable(kChunkInstances, section, partition->database);
        if (table) {
            Instance* found = Instance__FindInArrayByName(self, table, name);
            if (found) return found;
        }
    }
    if (searchActors) {
        for (ActorListNode* node = gActorMgr->all.head; node; node = gActorMgr->all.Next(node)) {
            if (strcasecmp(name, node->actor->ts->info->name) == 0) return node->actor->ts;
        }
    }
    return 0;
}

Instance* Instance__FindInArrayByName(LoadContext* self, DatabaseTable* table, const char* name) {
    for (unsigned i = 0; i < table->count; i++) {
        Instance* instance = (Instance*)dblGetItem(table, i);
        if (strcasecmp(name, instance->info->name) == 0) return instance;
    }
    return 0;
}

// Adds to out all instances whose names start with prefix, from the places LoadContext__FindInstanceByName searches. Returns their number.
int LoadContext__FindInstancesByPrefix(LoadContext* self, Array<GP(Instance)>* out, const char* prefix, const char* section, int searchActors) {
    int length = strlen(prefix);
    int count = 0;
    DatabaseTable* table = FindTable(kChunkInstances, section, self->database);
    if (table) count = Instance__CollectFromArrayByPrefix(self, out, table, prefix, length);
    for (Partition* partition = self->loaded.head; partition; partition = partition->next) {
        table = FindTable(kChunkInstances, section, partition->database);
        if (table) count += Instance__CollectFromArrayByPrefix(self, out, table, prefix, length);
    }
    if (searchActors) {
        for (ActorListNode* node = gActorMgr->all.Next(0); node; node = gActorMgr->all.Next(node)) {
            if (strncasecmp(prefix, node->actor->ts->info->name, length) == 0) {
                count++;
                Instance* instance = node->actor->ts;
                out->Add(instance);
            }
        }
    }
    return count;
}

// Adds to out the instances of one table whose names start with prefix. Returns their number.
int Instance__CollectFromArrayByPrefix(LoadContext* self, Array<GP(Instance)>* out, DatabaseTable* table, const char* prefix, int length) {
    int count = 0;
    for (unsigned i = 0; i < table->count; i++) {
        Instance* instance = (Instance*)dblGetItem(table, i);
        if (strncasecmp(prefix, instance->info->name, length) == 0) {
            count++;
            Instance* found = instance;
            out->Add(found);
        }
    }
    return count;
}

// Adds to out all named points of the level and the loaded partitions whose names start with prefix. Returns their number.
int NamedPoint__FindAllByPrefix(LoadContext* self, Array<GP(NamedPoint)>* out, const char* prefix, const char* section) {
    int length = strlen(prefix);
    int count = 0;
    DatabaseTable* table = FindTable(kChunkNamedPoints, section, self->database);
    if (table) count = NamedPoint__CollectFromArrayByPrefix(self, table, prefix, length, out);
    for (Partition* partition = self->loaded.head; partition; partition = partition->next) {
        table = FindTable(kChunkNamedPoints, section, partition->database);
        if (table) count += NamedPoint__CollectFromArrayByPrefix(self, table, prefix, length, out);
    }
    return count;
}

NamedPoint* NamedPoint__FindByName(LoadContext* self, const char* name, const char* section) {
    DatabaseTable* table = FindTable(kChunkNamedPoints, section, self->database);
    if (table) {
        NamedPoint* found = NamedPoint__FindInArrayByName(self, table, name);
        if (found) return found;
    }
    for (Partition* partition = self->loaded.head; partition; partition = partition->next) {
        table = FindTable(kChunkNamedPoints, section, partition->database);
        if (table) {
            NamedPoint* found = NamedPoint__FindInArrayByName(self, table, name);
            if (found) return found;
        }
    }
    return 0;
}

NamedPoint* NamedPoint__FindInArrayByName(LoadContext* self, DatabaseTable* table, const char* name) {
    for (unsigned i = 0; i < table->count; i++) {
        NamedPoint* point = (NamedPoint*)dblGetItem(table, i);
        if (strcasecmp(name, point->name) == 0) return point;
    }
    return 0;
}

// Adds to out the named points of one table whose names start with prefix. Returns their number.
int NamedPoint__CollectFromArrayByPrefix(LoadContext* self, DatabaseTable* table, const char* prefix, int length, Array<GP(NamedPoint)>* out) {
    int count = 0;
    for (unsigned i = 0; i < table->count; i++) {
        NamedPoint* point = (NamedPoint*)dblGetItem(table, i);
        if (strncasecmp(prefix, point->name, length) == 0) {
            count++;
            NamedPoint* found = point;
            out->Add(found);
        }
    }
    return count;
}

// Named point i of the level's own database, 0 if there is none. The partitions are not searched.
NamedPoint* NamedPoint__GetByIndex(LoadContext* self, int i, const char* section) {
    DatabaseTable* table = FindTable(kChunkNamedPoints, section, self->database);
    if (table && table->count > i) return (NamedPoint*)dblGetItem(table, i);
    return 0;
}

// Number of named points in the level's own database.
int NamedPoint__GetCount(LoadContext* self, const char* section) {
    DatabaseTable* table = FindTable(kChunkNamedPoints, section, self->database);
    int count;
    if (!table) count = 0;
    else count = table->count;
    return count;
}
}
