#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80190E70=1,fn_8018F71C=1,fn_80274FA8=0x92100000,fn_80275B34=0x92200000,fn_802B7EE4=5,fn_802B8654=0x92400000 PPC_RETSEQ=fn_80190D44=0/1/0/1/1/0/1/1/1/0/1/1/1/1/0/1/1/1/1/1/0/1/1/1/1/1/1/0/1/1/1/1/1/1/1/0/1/1/1/1/1/1/1/1/1 PPC_POKE=0x92000000=0x61006200,0x92000004=0x61006200,0x92000008=0x61006200,0x9200000c=0x61006200,0x92000010=0x61006200,0x92000014=0x61006200,0x92000018=0x61006200,0x9200001c=0x61006200,0x92000020=0x61006200,0x92000024=0x00000000,0x92100000=0x00030000,0x92200090=0x92300000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80190E70=1,fn_8018F71C=1,fn_80274FA8=0x92100000,fn_80275B34=0x92200000,fn_802B7EE4=5,fn_802B8654=0x92400000 PPC_RETSEQ=fn_80190D44=0/1/0/1/1/0/1/1/1/0/1/1/1/1/0/1/1/1/1/1/0/1/1/1/1/1/1/0/1/1/1/1/1/1/1/0/1/1/1/1/1/1/1/1/1 PPC_POKE=0x92000000=0x61006200,0x92000004=0x61006200,0x92000008=0x61006200,0x9200000c=0x61006200,0x92000010=0x61006200,0x92000014=0x61006200,0x92000018=0x61006200,0x9200001c=0x61006200,0x92000020=0x61006200,0x92000024=0x00000000,0x92100000=0x00030000,0x92200090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80190E70=1,fn_8018F71C=1,fn_80274FA8=0x92100000,fn_80275B34=0x92200000,fn_802B7EE4=5,fn_802B8654=0x92400000 PPC_RETSEQ=fn_80190D44=1/0 PPC_POKE=0x92000000=0x61006200,0x92000004=0x61006200,0x92000008=0x61006200,0x9200000c=0x61006200,0x92000010=0x61006200,0x92000014=0x61006200,0x92000018=0x61006200,0x9200001c=0x61006200,0x92000020=0x61006200,0x92000024=0x00000000,0x92100000=0x00030000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80190E70=1,fn_8018F71C=5,fn_80274FA8=0x92100000,fn_80275B34=0x92200000,fn_802B7EE4=5,fn_802B8654=0x92400000 PPC_RETSEQ=fn_80190D44=0 PPC_POKE=0x92000000=0x61006200,0x92000004=0x61006200,0x92000008=0x61006200,0x9200000c=0x61006200,0x92000010=0x61006200,0x92000014=0x61006200,0x92000018=0x61006200,0x9200001c=0x61006200,0x92000020=0x61006200,0x92000024=0x00000000,0x92100000=0x00030000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80190E70=1,fn_8018F71C=-1,fn_80274FA8=0x92100000,fn_80275B34=0x92200000,fn_802B7EE4=5,fn_802B8654=0x92400000 PPC_RETSEQ=fn_80190D44=0 PPC_POKE=0x92000000=0x61006200,0x92000004=0x61006200,0x92000008=0x61006200,0x9200000c=0x61006200,0x92000010=0x61006200,0x92000014=0x61006200,0x92000018=0x61006200,0x9200001c=0x61006200,0x92000020=0x61006200,0x92000024=0x00000000,0x92100000=0x00030000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80190E70=1,fn_8018F71C=1,fn_80274FA8=0,fn_80275B34=0x92200000,fn_802B7EE4=5,fn_802B8654=0x92400000 PPC_RETSEQ=fn_80190D44=0 PPC_POKE=0x92000000=0x61006200,0x92000004=0x61006200,0x92000008=0x61006200,0x9200000c=0x61006200,0x92000010=0x61006200,0x92000014=0x61006200,0x92000018=0x61006200,0x9200001c=0x61006200,0x92000020=0x61006200,0x92000024=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80190E70=1,fn_8018F71C=1,fn_80274FA8=0x92100000,fn_80275B34=0x92200000,fn_802B7EE4=5,fn_802B8654=0x92400000 PPC_RETSEQ=fn_80190D44=0 PPC_POKE=0x92000000=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80190E70=1,fn_8018F71C=1,fn_80274FA8=0x92100000,fn_80275B34=0x92200000,fn_802B7EE4=5,fn_802B8654=0 PPC_RETSEQ=fn_80190D44=0/1/0 PPC_POKE=0x92000000=0x61006200,0x92000004=0x61006200,0x92000008=0x61006200,0x9200000c=0x61006200,0x92000010=0x61006200,0x92000014=0x61006200,0x92000018=0x61006200,0x9200001c=0x61006200,0x92000020=0x61006200,0x92000024=0x00000000,0x92100000=0x00030000,0x92200090=0
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Kw { GP(const char) name; S32 kind; };
extern "C" {
extern Kw lbl_803A8CD0[];
int fn_80273A7C(void*);
char* fn_80274FA8(int, int, int);
int fn_80190D44(const char*, const char*);
int fn_80190E70(const char*);
int fn_8018F71C(const char*);
double fn_8018F6F8(const char*);
char* fn_80275B34(char*, int);
int fn_802B7EE4(void);
char* fn_802B8654(int a);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
void fn_802B7464(char*);
}
struct Anim {
    char pad[0x18];
    F32 f18, f1c, f20, f24, f28, f2c;
    void Set18(float v) { f18 = v; fn_802B7464((char*)this); }
    void Set1c(float v) { f1c = v; fn_802B7464((char*)this); }
    void Set20(float v) { f20 = v; fn_802B7464((char*)this); }
    void Set24(float v) { f24 = v; fn_802B7464((char*)this); }
    void Set28(float v) { f28 = v; fn_802B7464((char*)this); }
    void Set2c(float v) { f2c = v; fn_802B7464((char*)this); }
};
extern "C" int fn_802774A4(const char* s, void* name)
{
    char* obj = fn_80274FA8(0x60, fn_80273A7C(name), 0);
    if (!obj)
        return 0;
    char* cur = 0;
    const char* p = s;
    int j;
    if (*p) {
        do {
            j = 0;
            for (;; j++) {
                if (lbl_803A8CD0[j].kind == -1)
                    break;
                if (!fn_80190D44(lbl_803A8CD0[j].name, p))
                    break;
            }
            p += fn_80190E70(p) + 1;
            if (!cur && lbl_803A8CD0[j].kind != 0)
                return 0;
            switch (lbl_803A8CD0[j].kind) {
            case 0: {
                j = fn_8018F71C(p);
                if (j < 0 || j >= F(unsigned short, obj, 0))
                    return 0;
                cur = fn_80275B34(obj, j);
                break;
            }
            case 1:
                if (!F(char*, cur, 0x90)) {
                    F(char*, cur, 0x90) = fn_802B8654(fn_802B7EE4());
                    if (!F(char*, cur, 0x90))
                        return 0;
                }
                break;
            case 2:
                F(Anim*, cur, 0x90)->Set18(fn_8018F6F8(p));
                break;
            case 3:
                F(Anim*, cur, 0x90)->Set24(fn_8018F6F8(p));
                break;
            case 4:
                F(Anim*, cur, 0x90)->Set1c(fn_8018F6F8(p));
                break;
            case 5:
                F(Anim*, cur, 0x90)->Set28(fn_8018F6F8(p));
                break;
            case 6:
                F(Anim*, cur, 0x90)->Set20(fn_8018F6F8(p));
                break;
            case 7:
                F(Anim*, cur, 0x90)->Set2c(fn_8018F6F8(p));
                break;
            default:
                break;
            }
            p += fn_80190E70(p) + 1;
        } while (*p);
    }
    return 1;
}
