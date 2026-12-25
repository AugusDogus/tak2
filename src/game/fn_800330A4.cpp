#include "port/types.h"
#include "game/array.h"
extern "C" {
void DebugPrintf(const char*, ...);                     // printf
void* File_Open(const char*, int, int);              // open the file (0 on failure)
int fn_801BFC48(void*, char*, int);                    // read a line (0 at end)
int fn_80033774(char*, char*);                         // classify a line: 1 section, 2 key, 3 value
void fn_800337F4(char*, char*, char*, int);            // copy the next token of the line
void fn_80033A40(char*, int);
char* strcpy(char*, const char*);                 // strcpy
int strcasecmp(const char*, const char*);             // strcmp
}

struct Name16 { char s[16]; };

// One section of the text file: name, kind (from the key line), its value strings.
struct Entry {
    char name[16];
    S32 kind;
    S32 f14, f18, f1c;
    Array<GP(void)> names;               // +0x20
    void AddName(void* n) { names.Add(n); }
    void AddValue(const char* c) {
        Name16* s = PORT_NEW(Name16);
        strcpy(s->s, c);
        AddName(s);
        if (kind == 1) fn_80033A40((char*)this, 1);
    }
};

static inline Entry* NewEntry(int k, const char* n) {
    Entry* e = PORT_NEW(Entry);
    e->f1c = 1;
    e->f14 = 0;
    e->f18 = 0;
    e->kind = k;
    Array<GP(void)>* a = &e->names;
    a->data = 0;
    a->count = 0;
    a->cap = 0;
    a->clearOnFree = 0;
    a->grow = 2;
    a->f14 = 0;
    strcpy(e->name, n);
    return e;
}

// Load a text file of sections ("[name]" / key / value lines) into the list `db`.
extern "C" void fn_800330A4(Array<GP(Entry)>* db, char* path) {
    PORT_TEMP0(char, line[256]);
    PORT_TEMP0(char, sec[256]);
    PORT_TEMP0(char, key[256]);
    PORT_TEMP0(char, val[256]);
    DebugPrintf("---------- BEGIN: VoiceOverDB Load(...) ----------\n");
    if (!path) {
        DebugPrintf("	Invalid filename (NULL) - Load cannot proceed\n");
    } else if (!path[0]) {
        DebugPrintf("	Invalid filename (Zero Length) - Load cannot proceed\n");
    } else {
        void* f = File_Open(path, 0, 1);
        if (f) {
            memset(sec, 0, 256);
            memset(key, 0, 256);
            memset(val, 0, 256);
            GP(Entry) cur = 0;
            while (fn_801BFC48(f, line, 256)) {
                switch (fn_80033774((char*)db, line)) {
                case 0:
                    break;
                case 1:
                    if (cur) {
                        db->Add(cur);
                        cur = 0;
                        memset(sec, 0, 256);
                        memset(key, 0, 256);
                        memset(val, 0, 256);
                        fn_800337F4((char*)db, sec, line, 256);
                    } else {
                        fn_800337F4((char*)db, sec, line, 256);
                    }
                    break;
                case 2:
                    if (!cur) fn_800337F4((char*)db, key, line, 256);
                    break;
                case 3:
                    if (cur) {
                        fn_800337F4((char*)db, val, line, 256);
                        cur->AddValue(val);
                    } else {
                        int kind = 0;
                        if (key[0]) {
                            if (!strcasecmp(key, "Random_Iteration")) kind = 1;
                            else if (!strcasecmp(key, "Sequential")) kind = 2;
                            else if (!strcasecmp(key, "Sequential_Loop")) kind = 3;
                        }
                        Entry* e = NewEntry(kind, sec);
                        cur = e;
                        fn_800337F4((char*)db, val, line, 256);
                        cur->AddValue(val);
                    }
                    break;
                }
            }
            if (cur) {
                db->Add(cur);
                cur = 0;
            }
        } else {
            DebugPrintf("	Failed to open file: %s\n", path);
        }
    }
    DebugPrintf("---------- END: VoiceOverDB Load(...) ----------\n");
}
