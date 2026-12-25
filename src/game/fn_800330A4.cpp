#include "port/types.h"
#include "game/array.h"
extern "C" {
void fn_801B77D8(const char*, ...);                     // printf
void* fn_801BF5C4(const char*, int, int);              // open the file (0 on failure)
int fn_801BFC48(void*, char*, int);                    // read a line (0 at end)
int fn_80033774(char*, char*);                         // classify a line: 1 section, 2 key, 3 value
void fn_800337F4(char*, char*, char*, int);            // copy the next token of the line
void fn_80033A40(char*, int);
char* fn_80190DEC(char*, const char*);                 // strcpy
int fn_80190C20(const char*, const char*);             // strcmp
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
        fn_80190DEC(s->s, c);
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
    fn_80190DEC(e->name, n);
    return e;
}

// Load a text file of sections ("[name]" / key / value lines) into the list `db`.
extern "C" void fn_800330A4(Array<GP(Entry)>* db, char* path) {
    PORT_TEMP0(char, line[256]);
    PORT_TEMP0(char, sec[256]);
    PORT_TEMP0(char, key[256]);
    PORT_TEMP0(char, val[256]);
    fn_801B77D8("---------- BEGIN: VoiceOverDB Load(...) ----------\n");
    if (!path) {
        fn_801B77D8("	Invalid filename (NULL) - Load cannot proceed\n");
    } else if (!path[0]) {
        fn_801B77D8("	Invalid filename (Zero Length) - Load cannot proceed\n");
    } else {
        void* f = fn_801BF5C4(path, 0, 1);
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
                            if (!fn_80190C20(key, "Random_Iteration")) kind = 1;
                            else if (!fn_80190C20(key, "Sequential")) kind = 2;
                            else if (!fn_80190C20(key, "Sequential_Loop")) kind = 3;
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
            fn_801B77D8("	Failed to open file: %s\n", path);
        }
    }
    fn_801B77D8("---------- END: VoiceOverDB Load(...) ----------\n");
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=3/0/1/0/4/2/3/1/3/3/4,fn_80190C20=0/0/1/0/1/0 PPC_POKE=a1+0=0x0,a1+4=0x0,a1+8=0x0,a1+0xc=0x2,a1+0x10=0x1,0x92200000=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/0,fn_80033774=0/1/3/1/2/0/4/3,fn_80190C20=1/1/0/1/1/1 PPC_POKE=a1+0=0x0,a1+4=0x4,a1+8=0x7,a1+0xc=0x2,a1+0x10=0x1,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/0,fn_80033774=2/3/3/3/0/1/2,fn_80190C20=0/1/1/0/0/1 PPC_POKE=a1+0=0x0,a1+4=0x4,a1+8=0x7,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/0,fn_80033774=4/3/0/3/4/3/0/3/1/1,fn_80190C20=1/0/1/1/1/1 PPC_POKE=a1+0=0x0,a1+4=0x2,a1+8=0x5,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/0,fn_80033774=0/3/3/4/2,fn_80190C20=0/1/1/1/1/1 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x5,a1+0xc=0x2,a1+0x10=0x1,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/0,fn_80033774=4/4/3/3/3/0/2,fn_80190C20=1/0/1/1/1/0 PPC_POKE=a1+0=0x92100000,a1+4=0x4,a1+8=0x4,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=3/3/4/4/0/1/4/3/4/1/2,fn_80190C20=1/1/1/1/1/1 PPC_POKE=a1+0=0x92100000,a1+4=0x4,a1+8=0x4,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/0,fn_80033774=1/2/3/0/3/1/2/3,fn_80190C20=0/1/0/1/1/1 PPC_POKE=a1+0=0x92100000,a1+4=0x0,a1+8=0x3,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/0,fn_80033774=3/4/1/3/3/3/0/4/2/1,fn_80190C20=0/1/1/1/0/0 PPC_POKE=a1+0=0x0,a1+4=0x0,a1+8=0x0,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/0,fn_80033774=1/2/2/4/0/3/1/4/4,fn_80190C20=1/0/1/1/1/1 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x2,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/0,fn_80033774=2/4/0/0/2/2,fn_80190C20=1/0/1/0/1/1 PPC_POKE=a1+0=0x0,a1+4=0x4,a1+8=0x4,a1+0xc=0x2,a1+0x10=0x1,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/0,fn_80033774=2/3/1/4/3/4/3/1/3,fn_80190C20=1/1/0/1/1/0 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x5,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/0,fn_80033774=1/2/1/0/4/3/0/2/0/1,fn_80190C20=0/0/1/1/1/0 PPC_POKE=a1+0=0x92100000,a1+4=0x4,a1+8=0x7,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=3/3/4/3/4/3/3/1/2/4/1,fn_80190C20=0/0/1/1/0/0 PPC_POKE=a1+0=0x0,a1+4=0x0,a1+8=0x0,a1+0xc=0x2,a1+0x10=0x1,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/0,fn_80033774=0/3/4,fn_80190C20=1/1/1/1/0/0 PPC_POKE=a1+0=0x0,a1+4=0x4,a1+8=0x7,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/0,fn_80033774=3/3/1/3/2/3/1/1/4,fn_80190C20=1/1/1/0/1/1 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x5,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/0,fn_80033774=0/0/2,fn_80190C20=1/0/1/0/1/1 PPC_POKE=a1+0=0x0,a1+4=0x2,a1+8=0x5,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_RET=fn_801BF5C4=0x92300000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=3/4/2/3/3/1/1/4/4/1/2,fn_80190C20=0/1/1/1/1/1 PPC_POKE=a1+0=0x0,a1+4=0x4,a1+8=0x4,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_AFTER=fn_800337F4:a2+0=0x41000000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=1/2/3/3/3/3/3/1/3/3/3,fn_80190C20=1/1/0 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x2,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_AFTER=fn_800337F4:a2+0=0x41000000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=2/3/3/3/3/3/1/2/3/3/3/3/3,fn_80190C20=0 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x2,a1+0xc=0x2,a1+0x10=0x1,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_AFTER=fn_800337F4:a2+0=0x41000000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=1/2/3/3/3/3/3/1/3/3/3,fn_80190C20=1/0 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x2,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_AFTER=fn_800337F4:a2+0=0x41000000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=2/3/3/3/3/3/1/2/3/3/3/3/3,fn_80190C20=1/1/1 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x2,a1+0xc=0x2,a1+0x10=0x1,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_AFTER=fn_800337F4:a2+0=0x41000000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=1/2/3/3/3/3/3/1/3/3/3,fn_80190C20=1/1/0 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x2,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_AFTER=fn_800337F4:a2+0=0x41000000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=2/3/3/3/3/3/1/2/3/3/3/3/3,fn_80190C20=0 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x2,a1+0xc=0x2,a1+0x10=0x1,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_AFTER=fn_800337F4:a2+0=0x41000000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=1/2/3/3/3/3/3/1/3/3/3,fn_80190C20=1/0 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x2,a1+0xc=0x2,a1+0x10=0x0,0x92200000=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92200000 PPC_AFTER=fn_800337F4:a2+0=0x41000000 PPC_RETSEQ=fn_801BFC48=1/1/1/1/1/1/1/1/1/1/1/1/1/0,fn_80033774=2/3/3/3/3/3/1/2/3/3/3/3/3,fn_80190C20=1/1/1 PPC_POKE=a1+0=0x92100000,a1+4=0x2,a1+8=0x2,a1+0xc=0x2,a1+0x10=0x1,0x92200000=0x41000000 PPC_RET=fn_801BB95C=0
