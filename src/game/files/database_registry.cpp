// Registry of the loaded objects and their records: registration, removal, searches by type, name and id, and path comparison.
#define OWNS_80272E10
#include "game/functions.h"
#include "game/files.h"
#include "game/list.h"
#include "game/script.h"

enum {
    kEntryPermanent = 4,            // DatabaseObjectEntry::flags
    kRecordOwnsData = 1,            // DatabaseRecord::flags
    kRecordPermanent = 2
};

extern "C" {
extern const char _ctype_[];        // character classes of the C library; bit 0: upper case

DatabaseObjectEntry* Database__GetOrCreateType(void* object, int kind);
int Database__RegisterRecord(void* object, int kind, char* data, int type, int flags, const char* name, int size);
void Database__UnloadRecord(void* object, char* data);
void* Database__FindRecordByPath(int kind, const char* path);
char* Database__FindObjectByType(void* object, int type, const char* name, int id, U16* outType, GP(char)* outName,
                                 S32* outSize, S32* outId);
void Database__SkipRemovedObject(DatabaseObjectEntry* entry);
void Database__SkipRemovedRecord(DatabaseRecord* record);
void* Database__NextObjectFrom(DatabaseObjectEntry* from);
void* Database__FirstObject(int kind);
void* Database__NextObject();
char* Database__NextRecordFrom(DatabaseRecord* from);
char* Database__NextRecord();
int Database__ComparePaths(const char* a, const char* b);
void Database__TraceObject(DatabaseObjectEntry* entry, const char* event);
void Database__TraceRecord(DatabaseRecord* record, DatabaseObjectEntry* entry, const char* event);
}

// Illegal instruction: stops the game.
#define TRAP() asm volatile(".long 1")

static inline int ToLower(int c) {
    if ((_ctype_ + 1)[c] & 1) c += 'a' - 'A';
    return c;
}

// Member by member: an assignment of the struct copies words.
#define COPY_QUERY(to, from) \
    (to).object = (from).object; \
    (to).objectKind = (from).objectKind; \
    (to).record = (from).record; \
    (to).type = (from).type; \
    (to).name = (from).name; \
    (to).id = (from).id; \
    (to).outType = (from).outType; \
    (to).outName = (from).outName; \
    (to).outSize = (from).outSize; \
    (to).outId = (from).outId

extern "C" {
void Database__Shutdown() {
    Database* db = &lbl_803D6D58;
    if (db->objectPool) MemFree(db->objectPool);
    if (db->recordPool) MemFree(db->recordPool);
    memset(db, 0, sizeof(Database));
}

// Marks all that is registered as permanent. The ids given so far stay reserved: ts_Init goes on after them.
void Database__FinalizeRegistration() {
    for (DatabaseObjectEntry* entry = lbl_803D6D58.objects.head; entry; entry = entry->next) {
        entry->flags |= kEntryPermanent;
        Database__TraceObject(entry, "Mark permanent");
        for (DatabaseRecord* record = entry->records.head; record; record = record->next) {
            record->flags |= kRecordPermanent;
            Database__TraceRecord(record, entry, "Mark permanent");
        }
    }
    IdGenerator__Commit((char*)&gScriptSystem);
}

// Registers an object without records; false when the pool is empty.
bool Database__RegisterObject(void* object, int kind) { return Database__GetOrCreateType(object, kind) != 0; }

// Adds a record to an object, which is registered if necessary. Data that the object already has is not added again.
// Returns 0 when a pool is empty.
int Database__RegisterRecord(void* object, int kind, char* data, int type, int flags, const char* name, int size) {
    DatabaseObjectEntry* entry = Database__GetOrCreateType(object, kind);
    if (!entry) return 0;
    for (DatabaseRecord* old = entry->records.head; old; old = old->next) {
        if (old->data == data) return 1;
    }
    DatabaseRecord* record = (DatabaseRecord*)SList__PopFront(&lbl_803D6D58.freeRecords);
    if (!record) {
        Database__OutOfRecords();
        return 0;
    }
    SList__PushFront(&entry->records, record);
    record->data = data;
    record->type = type;
    record->flags = flags;
    if (name) strcpy(record->name, name);
    else strcpy(record->name, "");
    record->id = IdGenerator__Allocate((char*)&gScriptSystem);
    record->size = size;
    Database__TraceRecord(record, entry, "Add new");
    return 1;
}

// Entry of an object, a new one if it is not registered yet; 0 when the pool is empty.
DatabaseObjectEntry* Database__GetOrCreateType(void* object, int kind) {
    DatabaseObjectEntry* entry;
    for (entry = lbl_803D6D58.objects.head; entry; entry = entry->next) {
        if (entry->object == object) break;
    }
    if (!entry) {
        entry = (DatabaseObjectEntry*)SList__PopFront(&lbl_803D6D58.freeObjects);
        if (!entry) {
            Database__OutOfRecords();
            return 0;
        }
        SList__PushFront(&lbl_803D6D58.objects, entry);
        entry->object = object;
        entry->kind = kind;
        entry->flags = 0;
        SList__Init(&entry->records, 0);
        Database__TraceObject(entry, "Add new");
    }
    return entry;
}

// Removes an object and all its records.
void Database__UnloadType(void* object) {
    DatabaseObjectEntry* entry = lbl_803D6D58.objects.head;
    while (entry) {
        if (object == entry->object) break;
        entry = entry->next;
    }
    if (entry) {
        Database__TraceObject(entry, "Remove");
        while (entry->records.head) Database__UnloadRecord(object, entry->records.head->data);
        Database__SkipRemovedObject(entry);
        SList__Remove(&lbl_803D6D58.objects, entry);
        SList__PushFront(&lbl_803D6D58.freeObjects, entry);
    }
}

// Removes one record of an object, and frees its data if the record owns it.
void Database__UnloadRecord(void* object, char* data) {
    DatabaseObjectEntry* entry = lbl_803D6D58.objects.head;
    while (entry != 0 && object != entry->object) entry = entry->next;
    if (entry == 0) return;
    DatabaseRecord* record = entry->records.head;
    while (record != 0 && record->data != data) record = record->next;
    if (record == 0) return;
    Database__TraceRecord(record, entry, "Remove");
    if (record->flags & kRecordOwnsData) MemFree(record->data);
    Database__SkipRemovedRecord(record);
    SList__Remove(&entry->records, record);
    SList__PushFront(&lbl_803D6D58.freeRecords, record);
}

// Saves the running searches. Only one level: a second call before Database__RestoreQuery stops the game.
void Database__SaveQuery() {
    Database* db = &lbl_803D6D58;
    if (db->querySaved) TRAP();
    db->querySaved = 1;
    COPY_QUERY(db->savedQuery, db->query);
}

// Goes back to the searches saved by Database__SaveQuery.
void Database__RestoreQuery() {
    Database* db = &lbl_803D6D58;
    if (!db->querySaved) TRAP();
    db->querySaved = 0;
    COPY_QUERY(db->query, db->savedQuery);
}

void Database__ResetObjectQuery() { lbl_803D6D58.query.object = 0; }

void Database__ResetRecordQuery() { lbl_803D6D58.query.record = 0; }

// Moves the running search past an object that is removed.
void Database__SkipRemovedObject(DatabaseObjectEntry* entry) {
    Database* db = &lbl_803D6D58;
    if (db->query.object == entry) db->query.object = entry->next;
}

// Moves the running search past a record that is removed.
void Database__SkipRemovedRecord(DatabaseRecord* record) {
    Database* db = &lbl_803D6D58;
    if (db->query.record == record) db->query.record = record->next;
}

static inline void* TakeObject() {
    DatabaseObjectEntry* entry = lbl_803D6D58.query.object;
    if (entry) {
        void* object = entry->object;
        lbl_803D6D58.query.object = entry->next;
        return object;
    }
    return 0;
}

// First object of the searched kind, starting at an entry; 0 at the end.
void* Database__NextObjectFrom(DatabaseObjectEntry* from) {
    lbl_803D6D58.query.object = from;
    while (lbl_803D6D58.query.object && lbl_803D6D58.query.object->kind != lbl_803D6D58.query.objectKind)
        lbl_803D6D58.query.object = lbl_803D6D58.query.object->next;
    if (lbl_803D6D58.query.object) return TakeObject();
    return 0;
}

// First object of a kind (DatabaseObjectKind). Database__NextObject gives the others.
void* Database__FirstObject(int kind) {
    Database* db = &lbl_803D6D58;
    db->query.objectKind = kind;
    return Database__NextObjectFrom(db->objects.head);
}

void* Database__NextObject() { return Database__NextObjectFrom(lbl_803D6D58.query.object); }

// First record that fits the search, starting at the given one. Fills the outputs of the query and returns the data; 0 at the end.
char* Database__NextRecordFrom(DatabaseRecord* from) {
    Database* start = &lbl_803D6D58;
    int found = 0;
    start->query.record = from;
    if (!from) return 0;
    do {
        U16 type = kRecordAny;
        U16 wanted = lbl_803D6D58.query.type;
        if (wanted != kRecordAny) type = lbl_803D6D58.query.record->type;
        char* name = 0;
        if (lbl_803D6D58.query.name) name = lbl_803D6D58.query.record->name;
        int id = 0;
        if (lbl_803D6D58.query.id) id = lbl_803D6D58.query.record->id;
        if (type == wanted && id == lbl_803D6D58.query.id) {
            if (!name) {
                if (!lbl_803D6D58.query.name) found = 1;
            } else if (lbl_803D6D58.query.name) {
                found = Database__ComparePaths(name, lbl_803D6D58.query.name) == 0;
            }
        }
        if (found) break;
    } while ((lbl_803D6D58.query.record = lbl_803D6D58.query.record->next) != 0);
    Database* db = &lbl_803D6D58;
    if (!db->query.record) return 0;
    if (db->query.outType) *db->query.outType = db->query.record->type;
    if (db->query.outName) *db->query.outName = db->query.record->name;
    if (db->query.outSize) *db->query.outSize = db->query.record->size;
    if (db->query.outId) *db->query.outId = db->query.record->id;
    DatabaseRecord* record = db->query.record;
    char* data = record->data;
    db->query.record = record->next;
    return data;
}

// First record of an object with this type (or kRecordAny), name (or 0) and id (or 0). Returns its data and fills the
// outputs that are not null. Database__NextRecord gives the others.
char* Database__FindObjectByType(void* object, int type, const char* name, int id, U16* outType, GP(char)* outName,
                                 S32* outSize, S32* outId) {
    DatabaseObjectEntry* entry;
    for (entry = lbl_803D6D58.objects.head; entry; entry = entry->next) {
        if (object == entry->object) break;
    }
    if (!entry) return 0;
    Database* db = &lbl_803D6D58;
    db->query.type = type;
    db->query.name = name;
    db->query.id = id;
    db->query.outType = outType;
    db->query.outName = outName;
    db->query.outSize = outSize;
    db->query.outId = outId;
    return Database__NextRecordFrom(entry->records.head);
}

char* Database__NextRecord() { return Database__NextRecordFrom(lbl_803D6D58.query.record); }

// Gives an object a file name, unless an object of this kind has the name already.
int Database__RegisterRecordByPath(void* object, int kind, const char* path) {
    if (Database__FindRecordByPath(kind, path)) return 1;
    char* copy = (char*)MemAlloc(strlen(path) + 1, 8);
    strcpy(copy, path);
    return Database__RegisterRecord(object, kind, copy, kRecordName, kRecordOwnsData, 0, strlen(path) + 1);
}

// Object of a kind that is registered under this file name, 0 if there is none.
void* Database__FindRecordByPath(int kind, const char* path) {
    for (void* object = Database__FirstObject(kind); object; object = Database__NextObject()) {
        for (char* name = Database__FindObjectByType(object, kRecordName, 0, 0, 0, 0, 0, 0); name; name = Database__NextRecord()) {
            if (!Database__ComparePaths(path, name)) return object;
        }
    }
    return 0;
}

// Compares two paths like strcmp, but ignores case and takes / and \ as equal.
int Database__ComparePaths(const char* a, const char* b) {
    while (*a && *b) {
        char ca = ToLower(*a);
        char cb = ToLower(*b);
        if (ca == '/') ca = '\\';
        if (cb == '/') cb = '\\';
        if (ca < cb) return -1;
        if (ca > cb) return 1;
        a++;
        b++;
    }
    if (*a < *b) return -1;
    return *a > *b;
}

// These two are told about each change of an object or a record ("Add new", "Remove", "Mark permanent"). They do nothing.
void Database__TraceObject(DatabaseObjectEntry* entry, const char* event) {}

void Database__TraceRecord(DatabaseRecord* record, DatabaseObjectEntry* entry, const char* event) {}
}
