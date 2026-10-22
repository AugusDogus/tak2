extern "C" {
extern char lbl_803BF0E0[];        // global sound group list
void fn_80033030(void*);           // its constructor
void fn_80033058(void*, int);      // its destructor
}

// Static initialisation/destruction of lbl_803BF0E0 (g++ __static_initialization_and_destruction).
extern "C" void fn_800339EC(int init, int prio) {
    if (prio == 0xffff) {
        if (init) fn_80033030(lbl_803BF0E0);
        else fn_80033058(lbl_803BF0E0, 2);
    }
}
