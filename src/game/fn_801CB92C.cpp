// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char *strcpy(char*, const char*);
char *strcat(char*, const char*);
int strcasecmp(const char*, const char*);
void *Model__FindLoaded(char*);
int fn_80273A0C(int);
void *dblFind(const char*);
void *fn_801CB364(GP(char)*, char*, int, void*);
int fn_801C035C(void*, char*);
void CmdCon__PrintNotify(void*, const char*, ...);
extern GP(char) gDataPath[];
extern GP(void) gConsole;
}
extern "C" void *LoadModelDBL(void *arg0, char *name, char *variant, void *loadArg) {
    char buf[256];
    char *p;
    void *model;
    if (strcasecmp(name, "none") == 0) { return 0; }
    p = buf;
    strcpy(p, gDataPath[0]);
    if (variant != 0) { strcat(p, variant); } else { strcat(p, "Replace\\"); }
    strcat(buf, name);
    strcat(buf, ".dbl");
    model = Model__FindLoaded(buf);
    if (model == 0) {
        if (fn_80273A0C(32) != 0) {
            if (dblFind(buf) == 0) { return 0; }
        }
        model = fn_801CB364(gDataPath, buf, 0, loadArg);
        if (model != 0) {
            fn_801C035C(model, buf);
            CmdCon__PrintNotify(gConsole, " >>>>>>>> Overriding %s with file: %s\n", name, buf);
        }
    }
    return model;
}
