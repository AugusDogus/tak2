#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char lbl_8034B6DC[], lbl_8034B710[], lbl_8034B740[], lbl_8034B7A8[], lbl_8034B7C4[];
extern char lbl_8034B778[], lbl_8034B78C[], lbl_8034B798[];
int fn_801B77D8(const char*, ...);                     // printf
void* fn_801BF5C4(const char*, int, int);              // open the file (0 on failure)
int fn_801BFC48(void*, char*, int);                    // read a line (0 at end)
int fn_80033774(char*, char*);                         // classify a line: 1 section, 2 key, 3 value
void fn_800337F4(char*, char*, char*, int);            // copy the next token of the line
void fn_80033A40(char*, int);
char* fn_80190DEC(char*, const char*);                 // strcpy
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);   // called unprototyped-style (crclr cr1eq) in the original
void* memmove(void*, const void*, unsigned int);
int fn_80190C20(const char*, const char*);             // strcmp
}

struct Name16 { char s[16]; };

// Growable array of guest pointers (game/array.h layout): data, count, capacity, grow step, clear-on-free flag, +0x14.
struct PArr {
    GP(GP(void)) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
    void Insert(int i, void* const& v) {
        if (count == cap) {
            int oldSize = count * 4;
            int newSize = (count + grow) * 4;
            GP(void)* nd = (GP(void)*)PORT_NEW_ARR(char, newSize);
            if (!nd) return;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(void)* d = data;
        GP(void)* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * 4);
        d[i] = v;
        count++;
    }
    void Add(void* const& v) { Insert(count, v); }
};

// One section of the text file: name, kind (from the key line), its value strings.
struct Entry {
    char name[16];
    S32 kind;
    S32 f14, f18, f1c;
    PArr names;             // +0x20
};

static inline Entry* NewEntry(int k) {
    Entry* e = PORT_NEW(Entry);
    e->f1c = 1;
    e->f14 = 0;
    e->f18 = 0;
    e->kind = k;
    PArr* a = &e->names;
    a->data = 0;
    a->f14 = 0;
    a->count = 0;
    a->cap = 0;
    a->clearOnFree = 0;
    a->grow = 2;
    return e;
}

static inline void AddValue(Entry* e, char* c) {
    Name16* s = PORT_NEW(Name16);
    fn_80190DEC(s->s, c);
    e->names.Add((void*)s);
    if (e->kind == 1) fn_80033A40((char*)e, 1);
}

// Load a text file of sections ("[name]" / key / value lines) into the list `db`.
extern "C" void fn_800330A4(char* db, char* path) {
    PORT_TEMP0(char, line[256]);
    PORT_TEMP0(char, sec[256]);
    PORT_TEMP0(char, key[256]);
    PORT_TEMP0(char, val[256]);
    Entry* cur;
    fn_801B77D8(lbl_8034B6DC);
    if (!path) {
        fn_801B77D8(lbl_8034B710);
    } else if (!path[0]) {
        fn_801B77D8(lbl_8034B740);
    } else {
        void* f = fn_801BF5C4(path, 0, 1);
        if (f) {
            memset(sec, 0, 256);
            memset(key, 0, 256);
            memset(val, 0, 256);
            cur = 0;
            while (fn_801BFC48(f, line, 256)) {
                switch (fn_80033774(db, line)) {
                case 1:
                    if (cur) {
                        ((PArr*)db)->Add((void*)cur);
                        cur = 0;
                        memset(sec, 0, 256);
                        memset(key, 0, 256);
                        memset(val, 0, 256);
                    }
                    fn_800337F4(db, sec, line, 256);
                    break;
                case 2:
                    if (!cur) fn_800337F4(db, key, line, 256);
                    break;
                case 3:
                    if (cur) {
                        fn_800337F4(db, val, line, 256);
                        AddValue(cur, val);
                    } else {
                        int kind = 0;
                        if (key[0]) {
                            if (!fn_80190C20(key, lbl_8034B778)) kind = 1;
                            else if (!fn_80190C20(key, lbl_8034B78C)) kind = 2;
                            else if (!fn_80190C20(key, lbl_8034B798)) kind = 3;
                        }
                        Entry* e = NewEntry(kind);
                        fn_80190DEC(e->name, sec);
                        cur = e;
                        fn_800337F4(db, val, line, 256);
                        AddValue(e, val);
                    }
                    break;
                }
            }
            if (cur) {
                ((PArr*)db)->Add((void*)cur);
                cur = 0;
            }
        } else {
            fn_801B77D8(lbl_8034B7A8, path);
        }
    }
    fn_801B77D8(lbl_8034B7C4);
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
