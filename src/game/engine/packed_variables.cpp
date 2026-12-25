// Reader of the packed .var files of a world (chunk 0x404 of its .dbv file). They hold the values as binary records that
// name a variable by its context and its index there.
#define OWNS_801C66FC
#include "game/functions.h"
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

enum { kChunkPackedVariables = 0x404 };

extern "C" {
extern GP(VariableContext) lbl_804056AC;    // context of the values that are read
void* CopyBytes(void*, const void*, unsigned) asm("memcpy");
int PackedVars__ReadValue();
}

// Size of a string in a record, with its terminator and padding.
#define PACKED_STRING_SIZE(text) ((strlen(text) + 4) & ~3)

// Opens the packed variables of a world. Without its .dbv file the .var files are read as text.
extern "C" void VariableContext__LoadWorldDbv(const char* world)
{
    char path[200];
    sprintf(path, "Worlds\\%s\\%s.dbv", world, world);
    char* file = dblFind(path);
    if (file) lbl_804056A8 = dblFindSection(kChunkPackedVariables, "1000", file, 0);
    else lbl_804056A8 = file;
}

// Ends the reading of packed variables.
extern "C" void VariableContext__CloseWorldDbv() { lbl_804056A8 = 0; }

// Reads the context records at the cursor, the last one stays selected.
extern "C" void PackedVars__ReadContexts()
{
    char* record = lbl_804056A8;
    if (!record) return;
    while (*(S32*)record == kPackedContext) {
        lbl_804056A8 = record + 4;
        lbl_804056AC = (VariableContext*)CmdCon__FindContext(gConsole, record + 4);
        int size = PACKED_STRING_SIZE(lbl_804056A8);
        char* text = lbl_804056A8;
        lbl_804056A8 = text + size;
        record = text + size;
    }
}

// Whether the file record at the cursor has this name; its own name is returned in found.
extern "C" int PackedVars__IsFileNamed(const char* name, GP(char)* found)
{
    *found = lbl_804056A8 + 8;
    return strcmp(name, lbl_804056A8 + 8) == 0;
}

// Whether the file of the record at the cursor exists.
extern "C" int PackedVars__FileExists()
{
    return *(S32*)(lbl_804056A8 + 4) == kPackedFile;
}

// Skips the header and the name of a file record.
extern "C" void PackedVars__SkipFileRecord()
{
    lbl_804056A8 += 8;
    lbl_804056A8 += PACKED_STRING_SIZE(lbl_804056A8);
}

// Reads all values of a file. Returns 0 if the next record is for another file or the file does not exist.
extern "C" int PackedVars__ReadFile(const char* name)
{
    char* found;
    if (!PackedVars__IsFileNamed(name, &found)) return 0;
    int exists = PackedVars__FileExists();
    PackedVars__SkipFileRecord();
    if (!exists) return 0;
    while (*(S32*)lbl_804056A8 && PackedVars__ReadValue()) {}
    PackedVars__SkipFileRecord();
    return 1;
}

// Reads one value into its variable. Returns 0 if there is no such variable, 1 also at the end of a file.
extern "C" int PackedVars__ReadValue()
{
    if (!lbl_804056A8) return 0;
    PackedVars__ReadContexts();
    if (!lbl_804056AC) return 0;
    U32 header = *(U32*)lbl_804056A8;
    if (!header) return 1;
    lbl_804056A8 += 4;
    int type = header >> 16;
    void* target = VariableContext__GetTarget(lbl_804056AC, header & 0xFFFF);
    if (!target) return 0;
    int value;
    switch (type) {
    case kPackedFloat:
        *(F32*)target = *(F32*)lbl_804056A8;
        lbl_804056A8 += 4;
        break;
    case kPackedInt:
        *(S32*)target = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        break;
    case kPackedInt32:
        *(S32*)target = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        break;
    case kPackedInt16:
        value = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        *(S16*)target = value;
        break;
    case kPackedInt8:
        value = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        *(char*)target = value;
        break;
    case kPackedBool: {
        value = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        int on = 1;
        if (!value) on = 0;
        *(S32*)target = on;
        break;
    }
    case kPackedString:
        strcpy((char*)target, lbl_804056A8);
        lbl_804056A8 += PACKED_STRING_SIZE(lbl_804056A8);
        break;
    case kPackedVector:
        CopyBytes(target, lbl_804056A8, sizeof(Vec3f));
        lbl_804056A8 += sizeof(Vec3f);
        break;
    case kPackedMatrix4:
        CopyBytes(target, lbl_804056A8, sizeof(Mtx44));
        lbl_804056A8 += sizeof(Mtx44);
        break;
    case kPackedMatrix3:
        CopyBytes(target, lbl_804056A8, sizeof(Mtx33));
        lbl_804056A8 += sizeof(Mtx33);
        break;
    }
    return 1;
}
