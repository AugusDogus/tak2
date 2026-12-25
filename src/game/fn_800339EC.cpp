extern "C" {
extern char gVoiceOver[];        // global sound group list
int fn_80033030(void*);           // its constructor
void fn_80033058(void*, int);      // its destructor
}

// Static initialisation/destruction of gVoiceOver (g++ __static_initialization_and_destruction).
extern "C" void fn_800339EC(int init, int prio) {
    if (prio == 0xffff) {
        if (init) fn_80033030(gVoiceOver);
        else fn_80033058(gVoiceOver, 2);
    }
}
