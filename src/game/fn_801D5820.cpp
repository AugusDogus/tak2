extern "C" {
extern char lbl_803D5328[];
extern char lbl_803D5340[];              // variable registry
extern char lbl_803D53E4[];
extern int lbl_80405F88;                 // random seed
void fn_8028BF40(char*);
void fn_801CA4CC(char*);                 // registry ctor
void fn_801CA4E4(char*, int);            // registry dtor
void fn_801CA9A4(char*);
void fn_801CAA44(char*, int);
int* fn_801CDE2C(int*, int);             // seed ctor (-1: random)
}
// Static initialisation (init != 0) / destruction of the TU's globals, priority 0xffff.
extern "C" void fn_801D5820(int init, int prio)
{
    if (prio != 0xffff) return;
    if (init) {
        fn_8028BF40(lbl_803D5328);
        fn_801CA4CC(lbl_803D5340);
        fn_801CA9A4(lbl_803D53E4);
        fn_801CDE2C(&lbl_80405F88, -1);
    } else {
        fn_801CAA44(lbl_803D53E4, 2);
        fn_801CA4E4(lbl_803D5340, 2);
    }
}
