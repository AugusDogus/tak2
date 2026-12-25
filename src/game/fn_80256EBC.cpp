#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000 PPC_POKE=0x9200000c=0,0x92200000=0x61620000,0x92900008=0,0x92900018=1 PPC_RET=fn_80272CD0=1,fn_80272CF8=0x92300000,fn_801BB95C=0x92900000,fn_80190E70=3,fn_802571A8=0x92400000,fn_802571EC=0,fn_801CE3A8=-1,fn_80257258=1 PPC_RETSEQ=fn_801CEDE4=5/0/5/5/0,fn_80190C20=0/1 PPC_AFTER=fn_801CEC8C:a1+0=1;fn_80257258:a1+0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000 PPC_POKE=0x9200000c=0,0x92200000=0x61620000,0x92900008=0,0x92900018=1 PPC_RET=fn_80272CD0=1,fn_80272CF8=0x92300000,fn_801BB95C=0x92900000,fn_80190E70=3,fn_802571A8=0x92400000,fn_802571EC=1,fn_801CE3A8=0,fn_80257258=1 PPC_RETSEQ=fn_801CEDE4=5/0/5/5/0,fn_80190C20=1/1 PPC_AFTER=fn_801CEC8C:a1+0=1;fn_80257258:a1+0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000 PPC_POKE=0x9200000c=0,0x92200000=0x61620000,0x92900008=0,0x92900018=1 PPC_RET=fn_80272CD0=1,fn_80272CF8=0x92300000,fn_801BB95C=0x92900000,fn_80190E70=3,fn_802571A8=0x92400000,fn_802571EC=0,fn_801CE3A8=0,fn_80257258=1 PPC_RETSEQ=fn_801CEDE4=5/0/5/5/0,fn_80190C20=1/1 PPC_AFTER=fn_801CEC8C:a1+0=1;fn_80257258:a1+0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000 PPC_POKE=0x9200000c=0,0x92200000=0x61620000,0x92900008=0,0x92900018=1 PPC_RET=fn_80272CD0=1,fn_80272CF8=0x92300000,fn_801BB95C=0x92900000,fn_80190E70=3,fn_802571A8=0x92400000,fn_802571EC=1,fn_801CE3A8=1,fn_80257258=1 PPC_RETSEQ=fn_801CEDE4=5/0/5/5/0,fn_80190C20=1/1 PPC_AFTER=fn_801CEC8C:a1+0=1;fn_80257258:a1+0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000 PPC_POKE=0x9200000c=0,0x92200000=0x61620000,0x92900008=0,0x92900018=1 PPC_RET=fn_80272CD0=1,fn_80272CF8=0x92300000,fn_801BB95C=0x92900000,fn_80190E70=3,fn_802571A8=0x92400000,fn_802571EC=0,fn_801CE3A8=-1,fn_80257258=0 PPC_RETSEQ=fn_801CEDE4=5/0/5/5/0,fn_80190C20=1/1 PPC_AFTER=fn_801CEC8C:a1+0=1;fn_80257258:a1+0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000 PPC_POKE=0x9200000c=0,0x92200000=0x61620000,0x92900008=0,0x92900018=1 PPC_RET=fn_80272CD0=1,fn_80272CF8=0x92300000,fn_801BB95C=0x92900000,fn_80190E70=3,fn_802571A8=0x92400000,fn_802571EC=0,fn_801CE3A8=-1,fn_80257258=0 PPC_RETSEQ=fn_801CEDE4=5/0/5/5/0,fn_80190C20=0/1 PPC_AFTER=fn_801CEC8C:a1+0=1;fn_80257258:a1+0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000 PPC_POKE=0x9200000c=0,0x92200000=0x61620000,0x92900008=0,0x92900018=1 PPC_RET=fn_80272CD0=1,fn_80272CF8=0x92300000,fn_801BB95C=0x92900000,fn_80190E70=3,fn_802571A8=0x92400000 PPC_AFTER=fn_801CEC8C:a1+0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000 PPC_POKE=0x9200000c=0,0x92200000=0x61620000,0x92900008=0,0x92900018=1 PPC_RET=fn_80272CD0=1,fn_80272CF8=0x92300000,fn_801BB95C=0x92900000,fn_80190E70=3,fn_802571A8=0x92400000,fn_801BB95C=0 PPC_RETSEQ=fn_801CEDE4=5/0 PPC_AFTER=fn_801CEC8C:a1+0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0 PPC_POKE=0x9200000c=0 PPC_AFTER=fn_801CEC8C:a1+0=0
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0
// A text file read token by token.
struct TokenFile {
    S32 handle;
    TokenFile(const char* path) asm("fn_801CEC8C");
    void Destroy(int flags) asm("fn_801CECC4");   // the destructor: a real ~TokenFile() cannot carry the label
    void Rewind() asm("fn_801CEDB0");
    int Read(char* buf, int n) asm("fn_801CEDE4");
    bool IsOpen() { return handle != 0; }
};
struct Row { GP(char) name; S32 builtin; S32 on; S32 fixed; };
struct NameTable {
    S32 count;
    GP(void) vt;
    S32 active;
    GP(Row) rows;
    S32 maxlen;
};
extern "C" {
int fn_8018E650(char*, const char*, ...);
int fn_80272CD0(void*);
char* fn_80272CF8(void*, int);
void* fn_801BB95C(unsigned int);
char* fn_802571A8(NameTable*, char*);
int fn_80190C20(const char*, const char*);
int fn_80190E70(const char*);
int fn_80257258(NameTable*, const char*, int, int, int);
void fn_80256E24(NameTable*);
int fn_802571EC(NameTable*, char*);
int fn_801CE3A8(NameTable*, char*, int);
}
// Builds the table from the names of the resource and the tokens "name:state" of the file.
extern "C" void fn_80256EBC(NameTable* o, void* src, const char* path)
{
    if (o->rows) return;
    char buf[0x80];
    if (!path || !path[0]) fn_8018E650(buf, "Loading surface type table without file.\n");
    int n;
    if (src) n = fn_80272CD0(src);
    else n = 0;
    int total = n;
    char line[0x100];
    TokenFile file(path);
    if (file.IsOpen()) {
        while (file.Read(line, 0x100) > 0) {
            fn_802571A8(o, line);
            int i;
            for (i = 0; i < n; i++) {
                if (fn_80190C20(line, fn_80272CF8(src, i)) == 0) break;
            }
            if (i >= n) total++;
        }
    }
    if (total <= 0) {
        file.Destroy(2);
        return;
    }
    o->rows = (Row*)fn_801BB95C(total * 16);
    if (!o->rows) {
        file.Destroy(2);
        return;
    }
    o->count = 0;
    o->active = 0;
    while (o->count < n) {
        char* name = fn_80272CF8(src, o->count);
        if (o->count >= total || !fn_80257258(o, name, fn_80190E70(name), 1, 2)) {
            fn_80256E24(o);
            file.Destroy(2);
            return;
        }
    }
    if (file.IsOpen()) {
        file.Rewind();
        int len;
        while ((len = file.Read(line, 0x100)) > 0) {
            int state = fn_802571EC(o, fn_802571A8(o, line));
            int idx = fn_801CE3A8(o, line, -1);
            if (idx < 0) {
                if (o->count >= total || !fn_80257258(o, line, len, 0, state)) {
                    fn_80256E24(o);
                    file.Destroy(2);
                    return;
                }
            } else if (state == 0) {
                if (o->rows[idx].on != 0) o->active--;
                o->rows[idx].on = state;
                o->rows[idx].fixed = 1;
            } else if (state == 1) {
                if (o->rows[idx].on == 0) o->active++;
                o->rows[idx].on = state;
                o->rows[idx].fixed = state;
            }
        }
    }
    file.Destroy(2);
}
