extern "C" {
extern char lbl_803D5328[];
extern char gEvents[];              // variable registry
extern char gDataPath[];
extern int lbl_80405F88;                 // random seed
void fn_8028BF40(char*);
int fn_801CA4CC(char*);                 // registry ctor
void fn_801CA4E4(char*, int);            // registry dtor
int fn_801CA9A4(char*);
void LoadContext__Destroy(char*, int);
int* fn_801CDE2C(int*, int);             // seed ctor (-1: random)
}
// Static initialisation (init != 0) / destruction of the TU's globals, priority 0xffff.
extern "C" void EngineGlobals__ConstructOrDestroyStatics(int init, int prio)
{
    if (prio != 0xffff) return;
    if (init) {
        fn_8028BF40(lbl_803D5328);
        fn_801CA4CC(gEvents);
        fn_801CA9A4(gDataPath);
        fn_801CDE2C(&lbl_80405F88, -1);
    } else {
        LoadContext__Destroy(gDataPath, 2);
        fn_801CA4E4(gEvents, 2);
    }
}
