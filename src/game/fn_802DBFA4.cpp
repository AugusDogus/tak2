extern "C" {
extern char lbl_803DC248[];              // the TU's global object
void fn_802C7870(char*);                 // its ctor
void fn_802C788C(char*, int);            // its dtor
}
// Static initialisation (init != 0) / destruction of the TU's global, priority 0xffff.
extern "C" void fn_802DBFA4(int init, int prio)
{
    if (prio == 0xffff) {
        if (init) fn_802C7870(lbl_803DC248);
        else fn_802C788C(lbl_803DC248, 2);
    }
}
