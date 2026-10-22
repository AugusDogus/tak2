extern "C" {
extern char lbl_803D3420[];              // the game object
char* fn_801ABEE0(char*);                // its ctor
void fn_801ABF7C(char*, int);            // its dtor
}
// Static initialisation (init != 0) / destruction of the game object, priority 0xffff.
extern "C" void fn_801AE9FC(int init, int prio)
{
    if (prio == 0xffff) {
        if (init) fn_801ABEE0(lbl_803D3420);
        else fn_801ABF7C(lbl_803D3420, 2);
    }
}
