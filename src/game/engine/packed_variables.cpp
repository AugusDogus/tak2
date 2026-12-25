// Reader of the packed .var files of a world (chunk 0x404 of its .dbv file). They hold the values as binary records that
// name a variable by its context and its index there.
#include "game/functions.h"
#include "game/files.h"
#include "game/variables.h"

// Records, all aligned to 4 bytes:
//   file      { S32; S32 kPackedFile; char name[]; }, one for each file the game looks for, in that order
//             before the values of a file and, with 0 as its first word, after them
//   context   { S32 kPackedContext; char name[]; }, the context of the values that follow
//   value     { U16 type; U16 index; data }
enum {
    kPackedContext = 1,
    kPackedFile = 2                         // any other number: the file does not exist
};

// Types of the values
enum {
    kPackedFloat = 4,
    kPackedInt = 5,
    kPackedInt32 = 6,
    kPackedInt16 = 7,
    kPackedInt8 = 8,
    kPackedBool = 9,
    kPackedString = 10,
    kPackedVector = 11,
    kPackedMatrix4 = 12,
    kPackedMatrix3 = 13
};

extern "C" {
extern GP(VariableContext) gPackedVarsContext;    // context of the values that are read
}

// Size of a string in a record, with its terminator and padding.
#define PACKED_STRING_SIZE(text) ((strlen(text) + 4) & ~3)

// Opens the packed variables of a world. Without its .dbv file the .var files are read as text.
extern "C" void VariableContext__LoadWorldDbv(const char* world)
{
    char path[200];
    sprintf(path, "Worlds\\%s\\%s.dbv", world, world);
    DatabaseFile* file = dblFind(path);
    if (file) gWorldVarFiles = dblFindSection(kChunkPackedVariables, "1000", file, 0);
    else gWorldVarFiles = (char*)file;
}

// Ends the reading of packed variables. The world is not used.
extern "C" void VariableContext__CloseWorldDbv(const char* world) { gWorldVarFiles = 0; }

// Reads the context records at the cursor, the last one stays selected.
extern "C" void PackedVars__ReadContexts()
{
    char* record = gWorldVarFiles;
    if (!record) return;
    while (*(S32*)record == kPackedContext) {
        gWorldVarFiles = record + 4;
        gPackedVarsContext = CmdCon__FindContext(gConsole, record + 4);
        int size = PACKED_STRING_SIZE(gWorldVarFiles);
        char* text = gWorldVarFiles;
        gWorldVarFiles = text + size;
        record = text + size;
    }
}

// Whether the file record at the cursor has this name; its own name is returned in found.
extern "C" int PackedVars__IsFileNamed(const char* name, GP(char)* found)
{
    *found = gWorldVarFiles + 8;
    return strcmp(name, gWorldVarFiles + 8) == 0;
}

// Whether the file of the record at the cursor exists.
extern "C" int PackedVars__FileExists()
{
    return *(S32*)(gWorldVarFiles + 4) == kPackedFile;
}

// Skips the header and the name of a file record.
extern "C" void PackedVars__SkipFileRecord()
{
    gWorldVarFiles += 8;
    gWorldVarFiles += PACKED_STRING_SIZE(gWorldVarFiles);
}

// Reads all values of a file. Returns 0 if the next record is for another file or the file does not exist.
extern "C" int PackedVars__ReadFile(const char* name)
{
    char* found;
    if (!PackedVars__IsFileNamed(name, &found)) return 0;
    int exists = PackedVars__FileExists();
    PackedVars__SkipFileRecord();
    if (!exists) return 0;
    while (*(S32*)gWorldVarFiles && PackedVars__ReadValue()) {}
    PackedVars__SkipFileRecord();
    return 1;
}

// Reads one value into its variable. Returns 0 if there is no such variable, 1 also at the end of a file.
extern "C" int PackedVars__ReadValue()
{
    if (!gWorldVarFiles) return 0;
    PackedVars__ReadContexts();
    if (!gPackedVarsContext) return 0;
    U32 header = *(U32*)gWorldVarFiles;
    if (!header) return 1;
    gWorldVarFiles += 4;
    int type = header >> 16;
    void* target = VariableContext__GetTarget(gPackedVarsContext, header & 0xFFFF);
    if (!target) return 0;
    int value;
    switch (type) {
    case kPackedFloat:
        *(F32*)target = *(F32*)gWorldVarFiles;
        gWorldVarFiles += 4;
        break;
    case kPackedInt:
        *(S32*)target = *(S32*)gWorldVarFiles;
        gWorldVarFiles += 4;
        break;
    case kPackedInt32:
        *(S32*)target = *(S32*)gWorldVarFiles;
        gWorldVarFiles += 4;
        break;
    case kPackedInt16:
        value = *(S32*)gWorldVarFiles;
        gWorldVarFiles += 4;
        *(S16*)target = value;
        break;
    case kPackedInt8:
        value = *(S32*)gWorldVarFiles;
        gWorldVarFiles += 4;
        *(char*)target = value;
        break;
    case kPackedBool: {
        value = *(S32*)gWorldVarFiles;
        gWorldVarFiles += 4;
        int on = 1;
        if (!value) on = 0;
        *(S32*)target = on;
        break;
    }
    case kPackedString:
        strcpy((char*)target, gWorldVarFiles);
        gWorldVarFiles += PACKED_STRING_SIZE(gWorldVarFiles);
        break;
    case kPackedVector:
        CopyBytes(target, gWorldVarFiles, sizeof(Vec3f));
        gWorldVarFiles += sizeof(Vec3f);
        break;
    case kPackedMatrix4:
        CopyBytes(target, gWorldVarFiles, sizeof(Mtx44));
        gWorldVarFiles += sizeof(Mtx44);
        break;
    case kPackedMatrix3:
        CopyBytes(target, gWorldVarFiles, sizeof(Mtx33));
        gWorldVarFiles += sizeof(Mtx33);
        break;
    }
    return 1;
}
