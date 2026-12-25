// TuningTable, a named set of tuning values that a .var file fills, and the list of all loaded tables.
#include "game/functions.h"
#include "game/variables.h"

extern "C" {
TuningTableList* TuningTableList__Construct(TuningTableList* self)
{
    self->first = 0;
    return self;
}

// flags: 1 frees the list itself too
void TuningTableList__Destroy(TuningTableList* self, int flags)
{
    TuningTable* next = self->first;
    while (next) {
        TuningTable* table = next;
        next = table->next;
        delete table;
    }
    if (flags & 1) operator delete(self);
}

// The data size tells tables of different classes with the same name apart.
TuningTable* TuningTable__FindByName(TuningTableList* self, const char* name, int dataSize)
{
    if (name && *name) {
        for (TuningTable* table = self->first; table; table = table->next) {
            if (table->name && *table->name && strcmp(name, table->name) == 0 && dataSize == table->GetDataSize()) return table;
        }
    }
    return 0;
}

void TuningTableList__Add(TuningTableList* self, TuningTable* table)
{
    table->next = self->first;
    self->first = table;
}

}

TuningTable::TuningTable()
{
    next = 0;
    name = 0;
}

TuningTable::~TuningTable()
{
    if (name) delete[] name;
}

extern "C" {
// Binds the values of the table and reads them from the file "directory\name". Without a name they get their defaults.
void TuningTable__Load(TuningTable* self, const char* name, const char* directory)
{
    char path[128];
    if (name && *name) {
        char* copy = new char[strlen(name) + 1];
        self->name = copy;
        strcpy(copy, name);
        if (directory && *directory) {
            strcpy(path, directory);
            strcat(path, "\\");
            strcat(path, self->name);
        } else {
            strcpy(path, self->name);
        }
        CmdCon__RemoveContext(gConsole, self->name);
        CmdCon__SetContextScriptPath(gConsole, self->name, path);
    } else {
        self->name = 0;
    }
    self->Register();
    if (self->name) {
        CConsole__ExecVarFile(gConsole, self->name);
        CmdCon__RemoveContext(gConsole, self->name);
    }
}

// The functions below set a value to its default and give it a name in the file. The limits are not used.
// changeEvent: sent to the table when the console changes the value, -1 for none.
void TuningTable__AddFloat(TuningTable* self, F32* target, const char* name, float value, float min, float max, int changeEvent)
{
    *target = value;
    if (self->name) VarRealUnit__CreateWithUnit(gConsole, self->name, name, target, UNIT_REAL, 0, changeEvent, self);
}

void DataVarInt(TuningTable* self, S32* target, const char* name, int value, int min, int max, int changeEvent)
{
    *target = value;
    if (self->name) VarInt__CreateSigned(gConsole, self->name, name, target, 0, 0, changeEvent, self);
}

void DataVarBool(TuningTable* self, S32* target, const char* name, int value, int changeEvent)
{
    *target = value;
    if (self->name) VarBool__Create(gConsole, self->name, name, target, 0, changeEvent, self);
}

void TuningTable__AddString(TuningTable* self, char* target, const char* name, const char* value, int size, int changeEvent)
{
    strncpy(target, value, size);
    if (self->name) VarString__Create(gConsole, self->name, name, target, size, 0, changeEvent, self);
}

void TuningTable__AddVector(TuningTable* self, Vec3f* target, const char* name, float x, float y, float z, float minX, float minY,
                            float minZ, float maxX, float maxY, float maxZ, int changeEvent)
{
    target->x = x;
    target->y = y;
    target->z = z;
    if (self->name) VarVector__Create(gConsole, self->name, name, target, 0, 0, changeEvent, self);
}

}
