// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_801CEB2C=5,fn_8018E730=1
// ppcdiff-run: PPC_RETSEQ=fn_80190C20=1/0 PPC_RET=fn_801CEB2C=5,fn_8018E730=1
// ppcdiff-run: PPC_RETSEQ=fn_80190C20=1/1/0 PPC_RET=fn_801CEB2C=5,fn_8018E730=1
// ppcdiff-run: PPC_RETSEQ=fn_80190C20=1/1/1/0 PPC_RET=fn_801CEB2C=5,fn_8018E730=1
// ppcdiff-run: PPC_RETSEQ=fn_80190C20=1/1/1/1/0 PPC_RET=fn_801CEB2C=5,fn_8018E730=1
// ppcdiff-run: PPC_RET=fn_80190C20=1
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_801CEB2C=0
// ppcdiff-run: PPC_RETSEQ=fn_80190C20=1/1/0 PPC_RET=fn_801CEB2C=5,fn_8018E730=0
// ppcdiff-run: PPC_RETSEQ=fn_80190C20=1/1/1/1/0 PPC_RET=fn_801CEB2C=-1
#include "port/types.h"
extern "C" {
extern char lbl_8035DF8C[], lbl_8035DFA0[], lbl_8035DFB0[], lbl_8035DFC0[], lbl_8035DFD0[];   // property names
extern char lbl_8035DF9C[];              // "%f"
int fn_8018E730(const char*, const char*, ...);  // out a3=1   sscanf
int fn_80190C20(const char*, const char*);   // strcmp
int fn_801CEB2C(char*, char*, int);      // out a2=4   read the value text of the current property
}
struct Rec { F32 a, b, c, d, e; };
struct Table { GP(char) file; char pad[0x28]; GP(Rec) recs; };
// Parse one float property of record `idx` of a five-float table: the key selects the field, the value text is read
// from the table's file and scanned as a float. Returns 1 when the field was set.
extern "C" int fn_800E95EC(Table* t, const char* key, int idx)
{
    char buf[0x50];
    F32 a, b, c, d, e;
    if (fn_80190C20(key, lbl_8035DF8C) == 0) {
        if (fn_801CEB2C(t->file, buf, 0x50) > 0 && fn_8018E730(buf, lbl_8035DF9C, &a) == 1) {
            t->recs[idx].a = a;
            return 1;
        }
    } else if (fn_80190C20(key, lbl_8035DFA0) == 0) {
        if (fn_801CEB2C(t->file, buf, 0x50) > 0 && fn_8018E730(buf, lbl_8035DF9C, &b) == 1) {
            t->recs[idx].b = b;
            return 1;
        }
    } else if (fn_80190C20(key, lbl_8035DFB0) == 0) {
        if (fn_801CEB2C(t->file, buf, 0x50) > 0 && fn_8018E730(buf, lbl_8035DF9C, &c) == 1) {
            t->recs[idx].c = c;
            return 1;
        }
    } else if (fn_80190C20(key, lbl_8035DFC0) == 0) {
        if (fn_801CEB2C(t->file, buf, 0x50) > 0 && fn_8018E730(buf, lbl_8035DF9C, &d) == 1) {
            t->recs[idx].d = d;
            return 1;
        }
    } else if (fn_80190C20(key, lbl_8035DFD0) == 0) {
        if (fn_801CEB2C(t->file, buf, 0x50) > 0 && fn_8018E730(buf, lbl_8035DF9C, &e) == 1) {
            t->recs[idx].e = e;
            return 1;
        }
    }
    return 0;
}
