// The surface types of a level: the list of their names (CSurfaceTable), the numbers of their pairs (SurfacePairMap), and
// the surface of each part of the level geometry (SurfaceMap).
#include "game/functions.h"
#include "game/collision.h"
#include "game/files.h"
#include "game/surface_pairs.h"
#include "game/surface_types.h"
#include "game/world.h"

// State of a surface type in the text file, "name:static" or "name:dynamic".
enum SurfaceState {
    kSurfaceStatic = 0,
    kSurfaceKinetic = 1,
    kSurfaceDefault = 2         // not given: kinetic if the type is only in the file
};

// ---- Pairs of surface types ----

GP(SurfacePairMap) gSurfaceMaterials = 0;
GP(CSurfaceTable) gSurfaces = 0;

SurfacePairMap::SurfacePairMap()
{
    types = 0;
    rowCount = 0;
    columnCount = 0;
    toIndex = 0;
    toType = 0;
}

SurfacePairMap::~SurfacePairMap() { SurfacePairMap::Clear(); }

extern "C" {
static inline void FreeIndices(SurfacePairMap* self)
{
    if (self->toIndex) delete[] self->toIndex;
    if (self->toType) delete[] self->toType;
}

// Numbers the types so that the kinetic ones come first. Every pair with a kinetic type gets a number, once for both
// orders. Returns 0 on failure and if the map is in use.
int SurfacePairMap__Build(SurfacePairMap* self, CSurfaceTable* types)
{
    if (self->types || !types) return 0;
    self->toIndex = new S32[types->count];
    if (!self->toIndex) return 0;
    self->toType = new S32[types->count];
    if (!self->toType) {
        if (self->toIndex) delete[] self->toIndex;
        return 0;
    }
    int kinetic = 0;
    int other = types->kineticCount;
    for (int i = 0; i < types->count; i++) {
        int isKinetic = types->entries[i].kinetic;
        if (isKinetic) {
            if (kinetic >= types->kineticCount) {
                FreeIndices(self);
                self->toIndex = 0;
                self->toType = 0;
                return 0;
            }
            self->toIndex[i] = kinetic;
            self->toType[kinetic] = i;
            kinetic++;
        } else {
            if (other >= types->count) {
                // isKinetic is 0 here. With a plain 0 the compiler joins this way out with the one above.
                FreeIndices(self);
                self->toIndex = (S32*)isKinetic;
                self->toType = (S32*)isKinetic;
                return 0;
            }
            self->toIndex[i] = other;
            self->toType[other] = i;
            other++;
        }
    }
    if (kinetic != types->kineticCount || other != types->count) {
        FreeIndices(self);
        self->toIndex = 0;
        self->toType = 0;
        return 0;
    }
    self->types = types;
    int rows = types->kineticCount;
    self->rowCount = rows;
    int left = rows - 1;
    int columns = types->count;
    self->columnCount = columns;
    self->pairCount = (rows * ((columns << 1) - left)) >> 1;
    return 1;
}
}

void SurfacePairMap::Clear()
{
    SurfacePairTable::Clear();
    FreeIndices(this);
    types = 0;
    rowCount = 0;
    columnCount = 0;
    toIndex = 0;
    toType = 0;
}

int SurfacePairMap::FindRow(const char* name)
{
    int type;
    if (types) type = CSurfaceTable__FindType(types, name, -1);
    else type = -1;
    return type;
}

int SurfacePairMap::FindColumn(const char* name)
{
    int type;
    if (types) type = CSurfaceTable__FindType(types, name, -1);
    else type = -1;
    return type;
}

// Row and column are surface types here, in any order.
int SurfacePairMap::GetPair(int row, int column)
{
    if (row < 0 || row >= columnCount || column < 0 || column >= columnCount) return -1;
    int a = toIndex[row];
    int b = toIndex[column];
    if (a > b) {
        int t = a;
        a = b;
        b = t;
    }
    if (a >= rowCount) return -1;
    return b + ((a * ((columnCount << 1) - a - 1)) >> 1);
}

// The names of a pair; 0 if there is no such pair.
int SurfacePairMap::GetPairNames(int pair, const char** row, const char** column)
{
    if (types && pair >= 0) {
        int i = 0;
        if (rowCount > 0) {
            int end = columnCount;      // number of the first pair after row i
            while (pair >= end) {
                i++;
                if (i >= rowCount) return 0;
                end += columnCount - i;
            }
            if (i >= rowCount) return 0;
            end = pair + columnCount - end;
            *row = types->GetEntryName(toType[i]);
            *column = types->GetEntryName(toType[end]);
            return 1;
        }
    }
    return 0;
}

extern "C" {
// Name of a row.
const char* SurfacePairMap__GetRowName(SurfacePairMap* self, int row) { return self->types->GetEntryName(self->toType[row]); }

// Name of a column.
const char* SurfacePairMap__GetColumnName(SurfacePairMap* self, int column) { return self->types->GetEntryName(self->toType[column]); }

// The number of the pair of a row and a column, in any order; -1 if neither is kinetic.
int SurfacePairMap__GetCompactPairIndex(SurfacePairMap* self, int a, int b)
{
    if (a > b) {
        int t = a;
        a = b;
        b = t;
    }
    if (a >= self->rowCount) return -1;
    return b + ((a * ((self->columnCount << 1) - a - 1)) >> 1);
}

// ---- Surface types ----

}

CSurfaceTable::CSurfaceTable()
{
    count = 0;
    entries = 0;
    kineticCount = 0;
    maxLength = 7;
}

CSurfaceTable::~CSurfaceTable() { SurfaceType__Clear(this); }

extern "C" {
void SurfaceType__Clear(CSurfaceTable* self)
{
    if (self->entries) {
        for (int i = 0; i < self->count; i++) {
            char* name = self->entries[i].name;
            if (name) delete[] name;
        }
        if (self->entries) delete[] self->entries;
        self->entries = 0;
        self->count = 0;
        self->kineticCount = 0;
        self->maxLength = 7;
    }
}

// Fills an empty table with the surface names of the level database, then with the entries "name" or "name:state" of a
// text file. The file can also set the state of a type of the level.
void SurfaceType__Load(CSurfaceTable* self, void* database, const char* path)
{
    if (self->entries) return;
    char message[0x80];         // never shown
    if (!path || !path[0]) sprintf(message, "Loading surface type table without file.\n");
    int levelTypes;
    if (database) levelTypes = Database__GetSurfaceTypeCount((DatabaseFile*)database);
    else levelTypes = 0;
    int total = levelTypes;
    char token[0x100];
    TableReader reader(path);
    if (reader.IsOpen()) {
        while (TableReader__ReadToken(&reader, token, sizeof(token)) > 0) {
            SurfaceType__SplitKeyValue(self, token);
            int i;
            for (i = 0; i < levelTypes; i++) {
                if (strcasecmp(token, Database__GetSurfaceTypeName((DatabaseFile*)database, i)) == 0) break;
            }
            if (i >= levelTypes) total++;
        }
    }
    if (total <= 0) return;
    self->entries = new CSurfaceTable::Entry[total];
    if (!self->entries) return;
    self->count = 0;
    self->kineticCount = 0;
    while (self->count < levelTypes) {
        char* name = Database__GetSurfaceTypeName((DatabaseFile*)database, self->count);
        if (self->count >= total || !SurfaceType__AddEntry(self, name, strlen(name), 1, kSurfaceDefault)) {
            SurfaceType__Clear(self);
            return;
        }
    }
    if (reader.IsOpen()) {
        TableReader__Rewind(&reader);
        int length;
        while ((length = TableReader__ReadToken(&reader, token, sizeof(token))) > 0) {
            int state = SurfaceType__ParseKinetic(self, SurfaceType__SplitKeyValue(self, token));
            int i = CSurfaceTable__FindType(self, token, -1);
            if (i < 0) {
                // The length still counts the state, but the text ends after the name.
                if (self->count >= total || !SurfaceType__AddEntry(self, token, length, 0, state)) {
                    SurfaceType__Clear(self);
                    return;
                }
            } else if (state == kSurfaceStatic) {
                if (self->entries[i].kinetic != 0) self->kineticCount--;
                self->entries[i].kinetic = state;
                self->entries[i].fixed = 1;
            } else if (state == kSurfaceKinetic) {
                if (self->entries[i].kinetic == 0) self->kineticCount++;
                self->entries[i].kinetic = state;
                self->entries[i].fixed = state;
            }
        }
    }
}

// Ends the text at the first colon and returns what follows it, 0 if there is no colon.
char* SurfaceType__SplitKeyValue(CSurfaceTable* self, char* text)
{
    for (int i = 0; text[i] != 0; i++) {
        if (text[i] == ':') {
            text[i] = 0;
            return &text[i + 1];
        }
    }
    return 0;
}

// Returns a SurfaceState.
int SurfaceType__ParseKinetic(CSurfaceTable* self, const char* value)
{
    if (value == 0) return kSurfaceDefault;
    if (strcasecmp(value, "static") == 0) return kSurfaceStatic;
    if (strcasecmp(value, "dynamic") == 0) return kSurfaceKinetic;
    return kSurfaceDefault;
}

// Wrote the table to a text file. Not in retail: its linker dropped the function and kept the strings. The code is a guess after
// TableSet__Save.
void SurfaceType__Dropped1(CSurfaceTable* self, const char* path)
{
    char message[0x80];         // never shown
    if (path && path[0]) {
        sprintf(message, "Saving surface type table %s.\n", path);
    } else {
        sprintf(message, "Trying to save surface type table to unspecified file.\n");
        return;
    }
    File* file = (File*)File__Open_801BF5C4(File__GetDataPath(path), File::kWrite, 1);
    if (!file) return;
    // Fields for the version control system. They are in pieces so that it does not fill them in here.
    File__Write(file, "#\n", 2);
    File__Write(file, "#   $", 5);
    File__Write(file, "Archive: $\n", 11);
    File__Write(file, "#  $", 4);
    File__Write(file, "Revision: $\n", 12);
    File__Write(file, "#      $", 8);
    File__Write(file, "Date: $\n", 8);
    File__Write(file, "#    $", 6);
    File__Write(file, "Author: $\n", 10);
    File__Write(file, "#\n", 2);
    File__Write(file, "\n", 1);
    for (int i = 0; i < self->count; i++) {
        const char* name = self->entries[i].name;
        File__Write(file, name, strlen(name));
        if (self->entries[i].kinetic) File__Write(file, ":dynamic", 8);
        else File__Write(file, ":static", 7);
        File__Write(file, "\n", 1);
    }
    File__Release(file);
    File__Close(file, 3);
}

// Adds a copy of the name; 0 if there is no memory. The caller made room for the entry.
int SurfaceType__AddEntry(CSurfaceTable* self, const char* name, int length, int fromLevel, int state)
{
    self->entries[self->count].name = new char[length + 1];
    if (!self->entries[self->count].name) return 0;
    strncpy(self->entries[self->count].name, name, length);
    self->entries[self->count].name[length] = 0;
    if (length > self->maxLength) self->maxLength = length;
    if (fromLevel) self->entries[self->count].fromFile = 0;
    else self->entries[self->count].fromFile = 1;
    switch (state) {
    case kSurfaceStatic:
        self->entries[self->count].kinetic = state;
        self->entries[self->count].fixed = 1;
        break;
    case kSurfaceKinetic:
        self->entries[self->count].kinetic = state;
        self->entries[self->count].fixed = state;
        break;
    case kSurfaceDefault:
        self->entries[self->count].kinetic = fromLevel ^ 1;
        self->entries[self->count].fixed = 0;
        break;
    }
    if (self->entries[self->count].kinetic) self->kineticCount++;
    self->count++;
    return 1;
}
}

const char* CSurfaceTable::GetEntryName(int i)
{
    if (entries && i >= 0 && i < count) return entries[i].name;
    return 0;
}

// Number of the kinetic type with this name. If there is none, the result is i, or the first kinetic type if i is not
// one, and its name is written to the buffer of `size` bytes.
extern "C" int SurfaceType__ResolveKineticName(CSurfaceTable* self, char* name, int i, int size)
{
    int found = CSurfaceTable__FindType(self, name, size - 1);
    if (found >= 0 && self->entries[found].kinetic) return found;
    const char* entry;
    if (i >= 0 && i < self->count) {
        entry = self->GetEntryName(i);
        if (!entry || !self->entries[i].kinetic) i = -1;
    }
    if (i < 0 || i >= self->count) {
        for (i = 0; i < self->count; i++) {
            if (self->entries[i].kinetic) break;
        }
        if (i >= self->count) i = 0;
        entry = self->GetEntryName(i);
    }
    if (!entry) {
        name[0] = 0;
    } else {
        strncpy(name, entry, size - 1);
        name[size - 1] = 0;
    }
    return i;
}

// Titles of the columns of FormatRow. Columns that do not fit are left out.
int CSurfaceTable::FormatHeader(char* buf, int size)
{
    buf[0] = 0;
    int room = size - 1;
    room -= maxLength;
    if (room >= 0) {
        sprintf(buf, "%-*s", maxLength, "SURFACE");
        room -= 10;
        if (room < 0) return 1;
        strcat(buf, "  SOURCE  ");
        room -= 10;
        if (room < 0) return 1;
        strcat(buf, "  KINETIC ");
        if (room - 10 < 0) return 1;
        strcat(buf, "  SPECIFY ");
    }
    return 1;
}

const char* CSurfaceTable::FormatRow(int i, char* buf, int size)
{
    buf[0] = 0;
    if (entries && i >= 0 && i < count) {
        int room = size - maxLength;
        if (room - 1 >= 0) {
            sprintf(buf, "%-*s", maxLength, (char*)entries[i].name);
            room -= 11;
            if (room >= 0) {
                if (!entries[i].fromFile) strcat(buf, "  database");
                else strcat(buf, "  program ");
                room -= 10;
                if (room >= 0) {
                    if (entries[i].kinetic) strcat(buf, "  dynamic ");
                    else strcat(buf, "  static  ");
                    if (room - 10 >= 0) {
                        if (entries[i].fixed) strcat(buf, "  explicit");
                        else strcat(buf, "  implicit");
                    }
                }
            }
        }
    }
    return buf;
}

// ---- Surfaces of the level geometry ----

// An empty map.
SurfaceMap::SurfaceMap()
{
    defaultSurface = 0;
    first = -64;
    newestPart = -1;
    last = -1;
    ordered = 1;
    for (int i = 0; i < 64; i++) table[i] = -1;
}

// Sets the surface of the parts that are not in the map.
extern "C" void SurfaceMap__SetDefaultSurface(SurfaceMap* self, int surface) { self->defaultSurface = surface; }
