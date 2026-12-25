extern "C" {
extern char gEngineStatic[];              // the game object
char* CEngine_ctor(char*);                // its ctor
void fn_801ABF7C(char*, int);            // its dtor
}
// Static initialisation (init != 0) / destruction of the game object, priority 0xffff.
extern "C" void fn_801AE9FC(int init, int prio)
{
    if (prio == 0xffff) {
        if (init) CEngine_ctor(gEngineStatic);
        else fn_801ABF7C(gEngineStatic, 2);
    }
}
