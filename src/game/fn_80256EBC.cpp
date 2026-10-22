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
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80380E54[];
void fn_8018E650(char*, const char*, ...);
int fn_80272CD0(void*);
char* fn_80272CF8(void*, int);
void fn_801CEC8C(void*, const char*);  // out a1=1
int fn_801CEDE4(void*, char*, int);
char* fn_802571A8(void*, char*);
int fn_80190C20(const char*, const char*);
int fn_80190E70(const char*);
int fn_80257258(void*, const char*, int, int, int);
void fn_80256E24(void*);
void fn_801CEDB0(void*);
int fn_802571EC(void*, char*);
int fn_801CE3A8(void*, char*, int);
void fn_801CECC4(void*, int);
}
extern "C" void fn_80256EBC(char* o, void* src, const char* path)
{
    if (F(int, o, 0xc) != 0)
        return;
    char buf[0x88];
    if (!path || !path[0])
        fn_8018E650(buf, lbl_80380E54);
    int n;
    if (src)
        n = fn_80272CD0(src);
    else
        n = 0;
    int total = n;
    char reader[0x100];
    char line[0x100];
    fn_801CEC8C(reader, path);
    int open = F(int, reader, 0) != 0;
    if (open) {
        while (fn_801CEDE4(reader, line, 0x100) > 0) {
            fn_802571A8(o, line);
            int i = 0;
            int found = 0;
            for (;;) {
                if (i >= n) {
                    total++;
                    break;
                }
                if (fn_80190C20(line, fn_80272CF8(src, i)) == 0) {
                    found = 1;
                    break;
                }
                i++;
            }
        }
    }
    int len;
    if (total > 0) {
        char* arr = new char[total * 16];
        F(char*, o, 0xc) = arr;
        if (arr) {
            F(int, o, 0) = 0;
            F(int, o, 8) = 0;
            if (0 < n) {
                do {
                    char* name = fn_80272CF8(src, F(int, o, 0));
                    if (F(int, o, 0) >= total)
                        goto fail;
                    if (!fn_80257258(o, name, fn_80190E70(name), 1, 2))
                        goto fail;
                } while (F(int, o, 0) < n);
            }
            if (F(int, reader, 0) != 0) {
                fn_801CEDB0(reader);
                while ((len = fn_801CEDE4(reader, line, 0x100)) > 0) {
                    char* x = fn_802571A8(o, line);
                    int id = fn_802571EC(o, x);
                    int idx = fn_801CE3A8(o, line, -1);
                    if (idx < 0) {
                        if (F(int, o, 0) >= total)
                            goto fail;
                        if (!fn_80257258(o, line, len, 0, id))
                            goto fail;
                    } else if (id == 0) {
                        char* e = F(char*, o, 0xc) + idx * 16;
                        if (F(int, e, 8) != 0)
                            F(int, o, 8) = F(int, o, 8) - 1;
                        F(int, F(char*, o, 0xc) + idx * 16, 8) = id;
                        F(int, F(char*, o, 0xc) + idx * 16, 0xc) = 1;
                    } else if (id == 1) {
                        char* e = F(char*, o, 0xc) + idx * 16;
                        if (F(int, e, 8) == 0)
                            F(int, o, 8) = F(int, o, 8) + 1;
                        F(int, F(char*, o, 0xc) + idx * 16, 8) = id;
                        F(int, F(char*, o, 0xc) + idx * 16, 0xc) = id;
                    }
                }
            }
            fn_801CECC4(reader, 2);
            return;
        fail:
            fn_80256E24(o);
        }
    }
    fn_801CECC4(reader, 2);
}
