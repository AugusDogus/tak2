// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0x92300000 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=0,fn_801CB364=0x92500000
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=0,fn_801CB364=0x92500000
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0x92300000 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=1,fn_80273D64=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=1,fn_80273D64=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0x92300000 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=1,fn_80273D64=1,fn_801CB364=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=0,fn_80273A0C=1,fn_80273D64=1,fn_801CB364=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0x92300000 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=5
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=1,fn_801C0398=5
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0x92300000 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000,a3=0 PPC_POKE=0x803D53E4=0x92400000 PPC_RET=fn_80190C20=0
// ppcdiff-run: PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char *fn_80190DEC(char*, const char*);
char *fn_80190CB4(char*, const char*);
int fn_80190C20(const char*, const char*);
void *fn_801C0398(char*);
int fn_80273A0C(int);
void *fn_80273D64(const char*);
void *fn_801CB364(GP(char)*, char*, int, void*);
void fn_801C035C(void*, char*);
void fn_801C1B80(void*, const char*, ...);
extern GP(char) lbl_803D53E4[];
extern GP(void) lbl_804056A0;
}
extern "C" void *fn_801CB92C(void *arg0, char *name, char *variant, void *loadArg) {
    char buf[256];
    char *p;
    void *model;
    if (fn_80190C20(name, "none") == 0) { return 0; }
    p = buf;
    fn_80190DEC(p, lbl_803D53E4[0]);
    if (variant != 0) { fn_80190CB4(p, variant); } else { fn_80190CB4(p, "Replace\\"); }
    fn_80190CB4(buf, name);
    fn_80190CB4(buf, ".dbl");
    model = fn_801C0398(buf);
    if (model == 0) {
        if (fn_80273A0C(32) != 0) {
            if (fn_80273D64(buf) == 0) { return 0; }
        }
        model = fn_801CB364(lbl_803D53E4, buf, 0, loadArg);
        if (model != 0) {
            fn_801C035C(model, buf);
            fn_801C1B80(lbl_804056A0, " >>>>>>>> Overriding %s with file: %s\n", name, buf);
        }
    }
    return model;
}
