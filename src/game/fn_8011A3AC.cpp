// ppcdiff-run: PPC_ARGS=a2=1 PPC_RET=fn_801C0398=0x92100000 PPC_POKE=0x9210000c=0
// ppcdiff-run: PPC_ARGS=a2=2 PPC_RET=fn_801C0398=0x92100000,fn_801BA0CC=0x92200000,fn_802398C0=0 PPC_POKE=0x9220000c=5
// ppcdiff-run: PPC_ARGS=a2=0 PPC_RET=fn_801C0398=0,fn_801CB364=0
// ppcdiff-run: PPC_ARGS=a2=3 PPC_RET=fn_801C0398=0,fn_801CB364=0x92100000,fn_801BA0CC=0x92200000,fn_802398C0=0x92300000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_803D53E4[];              // file system (+0 current directory)
extern char lbl_8034BB90[];              // ""
extern char lbl_8034BBB0[];              // ""
extern char lbl_80351EE0[];              // model file extension
extern char lbl_80376308[];              // item table (0x1c-byte entries; +8 model, +0xc..+0x14 animation names)
void fn_8011A2B4(char*, U32, U32);       // in a1=4 out a1=4   (builds a name for a player kind)
void fn_80190CB4(char*, const char*);    // in a1=4 out a1=4   (strcat)
void fn_80190DEC(char*, const char*);    // out a1=4   (strcpy)
char* fn_801BA0CC(int, int);             // allocate
void fn_801BD5C4(void*, void*, void*, int);
void fn_801C035C(char*, char*);          // in a2=4
char* fn_801C0398(char*);                // in a1=4   (loaded file by name)
void fn_801CB128(void* g, const char* path);    // in a2=4   (set the current directory)
char* fn_801CB364(void*, const char*, int, int);       // in a2=4   (load a file)
void fn_801CB398(void* t, void* p, char* a, char* b, int x, char* c, int y);   // in a3=4 a4=4 a6=4
char* fn_802398C0(char*);            // instance of a model record
void fn_80239B54(char*);
void fn_802B01AC(char*, float);
int fn_802B0CAC(int, int);
void* memset(void*, int, unsigned);
}
static inline void Clear(char* b)
{
    b[0] = lbl_8034BBB0[0];
    memset(b + 1, 0, 0xff);
}
// Loads the model of held item `idx` for the player's item holder (s; +0 player, +4 player kind; three words per
// item at s+8: loaded flag, model, instance): the item table gives the model and three animation names, built per
// player kind by fn_8011A2B4; the model file is found or loaded from the root directory, a 0x1cc-byte model record
// is set up from it and its animations registered. The current directory is restored afterwards.
extern "C" void fn_8011A3AC(char* s, int idx)
{
    PORT_TEMP0(char, saved[0x100]);
    PORT_TEMP0(char, model[0x100]);
    PORT_TEMP0(char, an1[0x100]);
    PORT_TEMP0(char, an2[0x100]);
    PORT_TEMP0(char, an3[0x100]);
    PORT_TEMP0(char, path[0x100]);
    F(S32, s + 8, idx * 0xc) = 1;
    fn_80190DEC(saved, F(GP(char), lbl_803D53E4, 0));
    fn_801CB128(lbl_803D53E4, lbl_8034BB90);
    Clear(model);
    Clear(an1);
    Clear(an2);
    Clear(an3);
    char* e = lbl_80376308 + idx * 0x1c;
    fn_8011A2B4(model, F(U32, s, 4), F(U32, e, 8));
    fn_8011A2B4(an1, F(U32, s, 4), F(U32, e, 0xc));
    fn_8011A2B4(an2, F(U32, s, 4), F(U32, e, 0x10));
    fn_8011A2B4(an3, F(U32, s, 4), F(U32, e, 0x14));
    fn_80190DEC(path, model);
    fn_80190CB4(path, lbl_80351EE0);
    char* file = fn_801C0398(path);
    if (file == 0) {
        file = fn_801CB364(lbl_803D53E4, path, 0, 0);
        if (file == 0) {
            fn_801CB128(lbl_803D53E4, saved);
            return;
        }
        fn_801C035C(file, path);
    }
    char* slot = s + 0xc + idx * 0xc;
    char* m = fn_801BA0CC(0x1cc, 8);
    F(GP(char), slot, 0) = m;
    memset(m, 0, 0x1cc);
    m = F(GP(char), slot, 0);
    fn_801BD5C4(file, m, m + 0xb0, 0);
    m = F(GP(char), slot, 0);
    F(U32, m, 0x1a8) = F(U32, file, 0);
    F(U32, m, 0x1ac) = F(U32, file, 4);
    m = F(GP(char), slot, 0);
    F(U32, m, 0x1c0) = F(U32, m, 0x7c);
    F(U32, F(GP(char), slot, 0), 0xc8) = F(U32, s, 0);
    m = F(GP(char), slot, 0);
    F(GP(char), m, 0x100) = m;
    m = F(GP(char), slot, 0);
    if (F(S32, m, 0xc) != 0) {
        int r = fn_802B0CAC(7, F(S32, m, 0xc));
        F(S32, F(GP(char), slot, 0), 0x174) = r;
    } else {
        F(S32, m, 0x174) = 0;
    }
    char* inst = fn_802398C0(F(GP(char), slot, 0));
    F(GP(char), s + 0x10, idx * 0xc) = inst;
    if (inst != 0)
        fn_80239B54(inst);
    fn_802B01AC(F(GP(char), slot, 0) + 0x108, 1.0f);
    fn_802B01AC(F(GP(char), slot, 0) + 0x11c, 1.0f);
    fn_801CB398(lbl_803D53E4, F(GP(char), slot, 0), an1, an2, 0xffff, an3, 0xffff);
    fn_801CB128(lbl_803D53E4, saved);
}
