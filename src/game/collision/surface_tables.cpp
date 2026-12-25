// Text files with surface data: lists of type names (*.tbl), tables with properties for pairs of types (*.tbd), and the
// reader that splits both into tokens.
//
// A *.tbd file has a line ~row:column for each pair, followed by the name and the value of its properties.
#define OWNS_801CDDE0
#include "game/functions.h"
#include "game/collision.h"
#include "game/files.h"
#include "game/offset.h"

extern "C" {
extern char nameTableVtable[] asm("_vt.9NameTable");
extern char surfaceTypeTableVtable[] asm("_vt.16SurfaceTypeTable");
extern char surfacePairTableVtable[] asm("_vt.16SurfacePairTable");

void NameList__Clear(SurfaceTypeTable* table);
int NameList__AddName(SurfaceTypeTable* table, const char* name, int length);
int CSurfaceTable_FindType(NameTable* table, const char* name, int length);
void TableSet__ClearAll(SurfacePairTable* table);
int fn_801CEBB8(SurfacePairTable* table, char* token, char** row, char** column);
void fn_801CEC80(TableReader* reader);
TableReader* fn_801CEC8C(TableReader* reader, const char* name);
void fn_801CECC4(TableReader* reader, int flags);
int TableReader__Open(TableReader* reader, const char* name);
void TableReader__Close(TableReader* reader);
void fn_801CEDB0(TableReader* reader);
int fn_801CEDE4(TableReader* reader, char* out, int size);

// ---- List of names ----

// Constructor.
SurfaceTypeTable* fn_801CE078(SurfaceTypeTable* table) {
    OFF(void*, table, 0x4) = surfaceTypeTableVtable;
    table->count = 0;
    table->entries = 0;
    return table;
}

// Destructor. Bit 0 of the flags frees the memory of the object, here and in the other destructors.
void fn_801CE098(SurfaceTypeTable* table, int flags) {
    OFF(void*, table, 0x4) = surfaceTypeTableVtable;
    NameList__Clear(table);
    OFF(void*, table, 0x4) = nameTableVtable;
    if (flags & 1) delete (void*)table;
}

void NameList__Clear(SurfaceTypeTable* table) {
    if (table->entries) {
        for (int i = 0; i < table->count; i++) {
            char* name = table->entries[i].name;
            if (name) delete[] name;
        }
        if (table->entries) delete[] table->entries;
        table->entries = 0;
        table->count = 0;
    }
}

// Fills an empty list with the tokens of a file, each name once.
void fn_801CE17C(SurfaceTypeTable* table, const char* fileName) {
    if (table->entries == 0) {
        char token[0x100];
        TableReader reader;
        int tokens = 0;
        fn_801CEC8C(&reader, fileName);
        if (reader.IsOpen()) {
            while (fn_801CEDE4(&reader, token, sizeof(token)) > 0) tokens++;
        }
        if (tokens <= 0) {
            fn_801CECC4(&reader, 2);
            return;
        }
        table->entries = new SurfaceTypeTable::Entry[tokens];
        if (!table->entries) {
            fn_801CECC4(&reader, 2);
            return;
        }
        table->count = 0;
        if (reader.IsOpen()) {
            fn_801CEDB0(&reader);
            int length;
            while ((length = fn_801CEDE4(&reader, token, sizeof(token))) > 0) {
                if (CSurfaceTable_FindType(table, token, -1) < 0) {
                    if (table->count >= tokens || !NameList__AddName(table, token, length)) {
                        NameList__Clear(table);
                        fn_801CECC4(&reader, 2);
                        return;
                    }
                }
            }
        }
        fn_801CECC4(&reader, 2);
    }
}

// Adds a copy of the name; 0 if there is no memory. The caller made room for the entry.
int NameList__AddName(SurfaceTypeTable* table, const char* name, int length) {
    int added;
    table->entries[table->count].name = new char[length + 1];
    if (table->entries[table->count].name) {
        strncpy(table->entries[table->count].name, name, length);
        table->entries[table->count].name[length] = 0;
        table->entries[table->count].unk_04 = 0;
        table->count++;
        added = 1;
    } else {
        added = 0;
    }
    return added;
}
}

const char* SurfaceTypeTable::GetEntryName(int i) {
    if (entries && i >= 0 && i < count) return entries[i].name;
    return 0;
}

extern "C" {
// Number of the entry with this name in any letter case, -1 if there is none. A length of 0 or more compares only so many
// characters.
int CSurfaceTable_FindType(NameTable* table, const char* name, int length) {
    if (!name || !*name) return -1;
    int i;
    if (length >= 0) {
        for (i = 0; i < table->count; i++) {
            const char* entry = table->GetEntryName(i);
            if (entry && strncasecmp(name, entry, length) == 0) break;
        }
    } else {
        for (i = 0; i < table->count; i++) {
            const char* entry = table->GetEntryName(i);
            if (entry && strcasecmp(name, entry) == 0) break;
        }
    }
    int found = -1;
    if (i < table->count) found = i;
    return found;
}

// Number of the entry with this name. If there is none, the result is i, or 0 if i is not valid either, and its name is
// written to the buffer of `size` bytes.
int EnumTable__ResolveName(NameTable* table, char* name, int i, int size) {
    int found = CSurfaceTable_FindType(table, name, size - 1);
    if (found >= 0) return found;
    const char* entry;
    if (i >= 0 && i < table->count) {
        entry = table->GetEntryName(i);
        if (!entry) i = -1;
    }
    if (i < 0 || i >= table->count) {
        i = 0;
        entry = table->GetEntryName(0);
    }
    if (entry == 0) {
        name[0] = 0;
    } else {
        strncpy(name, entry, size - 1);
        name[size - 1] = 0;
    }
    return i;
}

// ---- Table of pairs ----

// Constructor.
SurfacePairTable* fn_801CE59C(SurfacePairTable* table) {
    OFF(void*, table, 0x10) = surfacePairTableVtable;
    fn_801CEC80(&table->reader);
    table->records = 0;
    table->pairCount = 0;
    return table;
}
}

SurfacePairTable::~SurfacePairTable() {
    SurfacePairTable::Clear();
    fn_801CECC4(&reader, 2);
}

void SurfacePairTable::Clear() {
    TableSet__ClearAll(this);
    records = 0;
    pairCount = 0;
}

extern "C" {
void TableSet__NotifyBeginLoad(SurfacePairTable* table) {
    for (SurfaceRecord* record = table->records; record; record = record->next) record->AllocateCells(table->pairCount);
}

// Reads a file into the cells of all records; 0 if it cannot be opened. Properties of unknown pairs are skipped.
int fn_801CE6D4(SurfacePairTable* table, const char* fileName) {
    char token[0x100];
    char* row;
    char* column;
    TableReader__Open(&table->reader, fileName);
    if (!table->reader.IsOpen()) return 0;
    int pair = -1;
    while (fn_801CEDE4(&table->reader, token, sizeof(token)) > 0) {
        if (fn_801CEBB8(table, token, &row, &column)) {
            pair = table->GetPair(table->FindRow(row), table->FindColumn(column));
        } else if (pair >= 0) {
            for (SurfaceRecord* record = table->records; record; record = record->next) {
                if (record->ReadProperty(token, pair)) break;
            }
        }
    }
    TableReader__Close(&table->reader);
    return 1;
}

// Allocates the cells of the records and reads the file.
void fn_801CE824(SurfacePairTable* table, const char* fileName) {
    TableSet__NotifyBeginLoad(table);
    fn_801CE6D4(table, fileName);
}

// Writes the table to a file under DATA.
void fn_801CE860(SurfacePairTable* table, const char* fileName) {
    const char* row;
    const char* column;
    char* path = fn_801B8BA0((int)fileName);
    int useGcnDirectory = fn_801B8BE0();
    fn_801B8BD8(0);
    table->output = (File*)File_Open(path, File::kWrite, 1);
    fn_801B8BD8(useGcnDirectory);
    if (table->output) {
        // Fields for the version control system. They are in pieces so that it does not fill them in here.
        File_Write(table->output, "#\n", 2);
        File_Write(table->output, "#   $", 5);
        File_Write(table->output, "Archive: $\n", 11);
        File_Write(table->output, "#  $", 4);
        File_Write(table->output, "Revision: $\n", 12);
        File_Write(table->output, "#      $", 8);
        File_Write(table->output, "Date: $\n", 8);
        File_Write(table->output, "#    $", 6);
        File_Write(table->output, "Author: $\n", 10);
        File_Write(table->output, "#\n", 2);
        File_Write(table->output, "\n", 1);
        for (int i = 0; i < table->pairCount; i++) {
            if (table->GetPairNames(i, &row, &column)) {
                File_Write(table->output, "~", 1);
                File_Write(table->output, row, strlen(row));
                File_Write(table->output, ":", 1);
                File_Write(table->output, column, strlen(column));
                File_Write(table->output, "\n", 1);
                for (SurfaceRecord* record = table->records; record; record = record->next) record->WriteProperties(i);
            }
        }
        File__Release(table->output);
        if (table->output) File_Close(table->output, 3);
        table->output = 0;
    }
}

// Frees the cells of all records.
void TableSet__ClearAll(SurfacePairTable* table) {
    for (SurfaceRecord* record = table->records; record; record = record->next) record->FreeCells();
}

// Adds a record to the table.
void fn_801CEB18(SurfacePairTable* table, SurfaceRecord* record) {
    record->table = table;
    record->next = table->records;
    table->records = record;
}

// Reads the next token of the file, for the values of a property.
int fn_801CEB2C(SurfacePairTable* table, char* out, int size) { return fn_801CEDE4(&table->reader, out, size); }

// Writes one line of a property, indented with a tab.
void TableFile__WriteToken(SurfacePairTable* table, const char* text, int length) {
    File_Write(table->output, "\t", 1);
    File_Write(table->output, text, length);
    File_Write(table->output, "\n", 1);
}

// Splits a token ~row:column in place; 0 if it is something else.
int fn_801CEBB8(SurfacePairTable* table, char* token, char** row, char** column) {
    if (token[0] != '~') return 0;
    *row = token + 1;
    *column = 0;
    for (int i = 1; token[i]; i++) {
        if (token[i] == ':') {
            token[i] = 0;
            *column = &token[i + 1];
            break;
        }
    }
    return *column != 0;
}
}

SurfaceRecord::~SurfaceRecord() {}

extern "C" {
// ---- Token reader ----

// Constructor.
void fn_801CEC80(TableReader* reader) { reader->file = 0; }

// Constructor that opens a file.
TableReader* fn_801CEC8C(TableReader* reader, const char* name) {
    reader->file = 0;
    TableReader__Open(reader, name);
    return reader;
}

// Destructor.
void fn_801CECC4(TableReader* reader, int flags) {
    TableReader__Close(reader);
    if (flags & 1) delete (void*)reader;
}

int TableReader__Open(TableReader* reader, const char* name) {
    TableReader__Close(reader);
    reader->file = (File*)File_Open((char*)name, File::kRead, 1);
    return reader->IsOpen();
}

void TableReader__Close(TableReader* reader) {
    if (reader->file) {
        File__Release(reader->file);
        if (reader->file) File_Close(reader->file, 3);
        reader->file = 0;
    }
}

// Back to the start of the file.
void fn_801CEDB0(TableReader* reader) {
    if (reader->file) File__Seek((int)reader->file, 0, File::kFromStart);
}

// Reads the next token: a run of printable characters or a string in quotes, which may be empty. # starts a comment up to
// the end of the line. The result is the length without what does not fit into `size` bytes, -1 at the end of the file.
int fn_801CEDE4(TableReader* reader, char* out, int size) {
    unsigned char c;        // the two casts to char are needed for the same code
    if (reader->file == 0) return -1;
    for (;;) {
        if (File_Read(reader->file, &c, 1) != 1) return -1;
        if ((char)c == '#') {
            for (;;) {
                if (File_Read(reader->file, &c, 1) != 1) return -1;
                if (c == '\n') break;
            }
            continue;
        }
        if (c < '!' || c > '~') continue;
        break;
    }
    size--;
    int length = 0;
    if ((char)c == '"') {
        while (File_Read(reader->file, &c, 1) == 1 && c != '"') {
            if (length < size) out[length++] = c;
        }
    } else {
        do {
            if (c < '!' || c > '~') break;
            if (c == '#') {
                File__Seek((int)reader->file, -1, File::kFromCurrent);
                break;
            }
            if (length < size) out[length++] = c;
        } while (File_Read(reader->file, &c, 1) == 1);
    }
    out[length] = 0;
    return length;
}
}
