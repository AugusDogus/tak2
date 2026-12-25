// The voice-over table (gVoiceOver): groups of lines read from a text file, and the choice of the next line of a group.
#define OWNS_80033030
#include "game/functions.h"
#include "game/array.h"
#include "game/files.h"
#include "game/sound.h"
#include "game/world.h"

enum {
    kLineNameSize = 16,     // file name of a line, with the terminator
    kTextSize = 256,        // line of the table file
    kStepCount = 21
};

// What a line of the table file holds, by the first of these letters in it.
enum VoiceOverLineType {
    kLineOther = 0,         // empty, or '#': comment
    kLineGroup = 1,         // 'G': name of a group
    kLineMode = 2,          // 'T': how the group is played
    kLineEntry = 3          // 'E' or 'e': a line of the group
};

struct VoiceOverLineName { char text[kLineNameSize]; };

extern "C" {
extern S32 lbl_80405F88;            // random number stream
extern const S32 lbl_80390DF0[];    // kStepCount primes from 101 to 199
int VoiceOverDB__GetLineType(VoiceOverDB* db, const char* text);
void VoiceOverDB__GetQuotedText(VoiceOverDB* db, char* to, const char* text, int size);
const char* VoiceOverDB__NextLine(VoiceOverDB* db, const char* name);
void VoiceOverEntry__StartRound(VoiceOverEntry* group, int randomStart);
}

static inline void AddLine(VoiceOverEntry* group, char* line) { group->lines.Add(line); }

static inline void AddLineName(VoiceOverEntry* group, const char* name)
{
    VoiceOverLineName* line = PORT_NEW(VoiceOverLineName);
    strcpy(line->text, name);
    AddLine(group, line->text);
    if (group->mode == kVoiceOverRandomIteration) VoiceOverEntry__StartRound(group, 1);
}

static inline VoiceOverEntry* NewGroup(int mode, const char* name)
{
    VoiceOverEntry* group = PORT_NEW(VoiceOverEntry);
    group->step = 1;
    group->current = 0;
    group->start = 0;
    group->mode = mode;
    Array<GP(char)>* lines = &group->lines;
    lines->data = 0;
    lines->count = 0;
    lines->cap = 0;
    lines->clearOnFree = 0;
    lines->grow = 2;
    lines->f14 = 0;
    strcpy(group->name, name);
    return group;
}

// Constructor of VoiceOverDB.
extern "C" VoiceOverDB* VoiceOverDB__ctor(VoiceOverDB* db)
{
    db->grow = 64;
    db->data = 0;
    db->count = 0;
    db->cap = 0;
    db->clearOnFree = 0;
    db->f14 = 0;
    return db;
}

// Destructor of VoiceOverDB. The groups are not freed.
extern "C" void VoiceOverDB__dtor(VoiceOverDB* db, int flags)
{
    if (db->data) operator delete(db->data);
    if (flags & 1) operator delete(db);
}

// Reads the table file. A group starts with its name; the mode has to stand before its first line.
extern "C" void VoiceOverDB__Load(VoiceOverDB* db, char* path)
{
    PORT_TEMP0(char, text[kTextSize]);
    PORT_TEMP0(char, name[kTextSize]);
    PORT_TEMP0(char, modeName[kTextSize]);
    PORT_TEMP0(char, line[kTextSize]);
    DebugPrintf("---------- BEGIN: VoiceOverDB Load(...) ----------\n");
    if (!path) {
        DebugPrintf("\tInvalid filename (NULL) - Load cannot proceed\n");
    } else if (!path[0]) {
        DebugPrintf("\tInvalid filename (Zero Length) - Load cannot proceed\n");
    } else {
        char* file = (char*)File__Open_801BF5C4(path, File::kRead, 1);
        if (file) {
            memset(name, 0, kTextSize);
            memset(modeName, 0, kTextSize);
            memset(line, 0, kTextSize);
            VoiceOverEntry* group = 0;
            while (File__ReadLine(file, text, kTextSize)) {
                switch (VoiceOverDB__GetLineType(db, text)) {
                case kLineOther:
                    break;
                case kLineGroup:
                    if (group) {
                        db->Add(group);
                        group = 0;
                        memset(name, 0, kTextSize);
                        memset(modeName, 0, kTextSize);
                        memset(line, 0, kTextSize);
                        VoiceOverDB__GetQuotedText(db, name, text, kTextSize);
                    } else {
                        VoiceOverDB__GetQuotedText(db, name, text, kTextSize);
                    }
                    break;
                case kLineMode:
                    if (!group) VoiceOverDB__GetQuotedText(db, modeName, text, kTextSize);
                    break;
                case kLineEntry:
                    if (group) {
                        VoiceOverDB__GetQuotedText(db, line, text, kTextSize);
                        AddLineName(group, line);
                    } else {
                        int mode = kVoiceOverRandom;
                        if (modeName[0]) {
                            if (!strcasecmp(modeName, "Random_Iteration")) mode = kVoiceOverRandomIteration;
                            else if (!strcasecmp(modeName, "Sequential")) mode = kVoiceOverSequential;
                            else if (!strcasecmp(modeName, "Sequential_Loop")) mode = kVoiceOverSequentialLoop;
                        }
                        group = NewGroup(mode, name);
                        VoiceOverDB__GetQuotedText(db, line, text, kTextSize);
                        AddLineName(group, line);
                    }
                    break;
                }
            }
            if (group) {
                db->Add(group);
                group = 0;
            }
        } else {
            DebugPrintf("\tFailed to open file: %s\n", path);
        }
    }
    DebugPrintf("---------- END: VoiceOverDB Load(...) ----------\n");
}

// Plays the next line of the group with this name, or the line `name` itself if there is no such group.
extern "C" void VoiceOverDB__Play(VoiceOverDB* db, const char* name, int flags)
{
    const char* line = VoiceOverDB__NextLine(db, name);
    if (line) CWorld__PlayVoiceOver(gWorld, line, flags);
    else CWorld__PlayVoiceOver(gWorld, name, flags);
}

// The VoiceOverLineType of a line of the table file.
extern "C" int VoiceOverDB__GetLineType(VoiceOverDB* db, const char* text)
{
    if (!text) return kLineOther;
    for (int i = 0; text[i]; i++) {
        switch (text[i]) {
        case '#': return kLineOther;
        case 'G': return kLineGroup;
        case 'T': return kLineMode;
        case 'E':
        case 'e': return kLineEntry;
        }
    }
    return kLineOther;
}

// Copies what stands between quotes in `text`, cut to size - 1 characters.
extern "C" void VoiceOverDB__GetQuotedText(VoiceOverDB* db, char* to, const char* text, int size)
{
    if (!text) return;
    int n = 0;
    int quoted = 0;
    for (int i = 0; text[i]; i++) {
        if (quoted) {
            if (text[i] == '"') quoted = 0;
            else if (n < size) to[n++] = text[i];
        } else if (text[i] == '"') {
            quoted = 1;
        }
    }
    if (n > 0) {
        if (n < size) {
            to[n] = 0;
            return;
        }
        to[n - 1] = 0;
        return;
    }
    to[0] = 0;
}

// The next line of the group with this name; 0 if there is no such group or it is empty.
extern "C" const char* VoiceOverDB__NextLine(VoiceOverDB* db, const char* name)
{
    for (int i = 0; i < db->count; i++) {
        if (strcasecmp((*db)[i]->name, name) == 0) {
            VoiceOverEntry* group = (*db)[i];
            int count = group->lines.count;
            if (count <= 0) return 0;
            int line;
            switch (group->mode) {
            case kVoiceOverRandom:
                line = Rand__RangeInt(&lbl_80405F88, 0, count - 1);
                break;
            case kVoiceOverRandomIteration:
                group->current = (group->current + group->step) % count;
                line = group->current;
                if (line == group->start) VoiceOverEntry__StartRound(group, 0);
                break;
            case kVoiceOverSequential:
                line = group->current;
                group->current = line + 1;
                if (line + 1 >= count) group->current = count - 1;
                break;
            case kVoiceOverSequentialLoop:
                line = group->current;
                group->current = (line + 1) % count;
                break;
            }
            return group->lines[line];
        }
    }
    return 0;
}

// Static construction and destruction of gVoiceOver, as the compiler writes it.
extern "C" void VoiceOverDB__StaticInitAndDestroy(int construct, int priority)
{
    if (priority == 0xffff) {
        if (construct) VoiceOverDB__ctor(&gVoiceOver);
        else VoiceOverDB__dtor(&gVoiceOver, 2);
    }
}

// Starts a round of kVoiceOverRandomIteration. The step is a prime above 100 modulo the number of lines, so that a group of
// up to 100 lines plays each of them once per round.
extern "C" void VoiceOverEntry__StartRound(VoiceOverEntry* group, int randomStart)
{
    int count = group->lines.count;
    if (randomStart) {
        int line = Rand__RangeInt(&lbl_80405F88, 0, count - 1);
        group->current = line;
        group->start = line;
    } else {
        group->start = group->current;
    }
    group->step = lbl_80390DF0[Rand__RangeInt(&lbl_80405F88, 0, kStepCount - 1)] % count;
}

// Entry of the constructor table.
extern "C" void VoiceOverDB__StaticInit() { VoiceOverDB__StaticInitAndDestroy(1, 0xffff); }

// Entry of the destructor table.
extern "C" void VoiceOverDB__StaticDestroy() { VoiceOverDB__StaticInitAndDestroy(0, 0xffff); }
