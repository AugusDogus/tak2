#include "port/types.h"
#include "game/vtab.h"
struct App;
extern "C" {
extern App* gEngine;
void fn_801AC900(App*, int, char**);
int strlen(const char*);          // strlen
char* strcat(char*, const char*); // strcat
void DebugPrintf(const char*, ...);    // log printf
void* Heap_NewArray(int);                // new[]
void Heap_DeleteArray(void*);               // delete[]
}
// Application object: running flag at +0, controller object at +0x384 (vptr +4).
struct App { S32 running; char pad[0x380]; virtual void s0(); virtual void s1(char*); virtual void s2(); virtual void s3(); };

// Program entry: init the application, log and forward the command line, run until it stops.
extern "C" int main(int argc, char** argv) {
    App* app = gEngine;
    fn_801AC900(app, argc, argv);
    int len = 0;
    int i;
    for (i = 1; i < argc; i++) {
        int n = len + 1;
        len = n + strlen(argv[i]);
    }
    for (i = 0; i < argc; i++) DebugPrintf("arg %d = %s\n", i, argv[i]);
    char* cmd = (char*)Heap_NewArray(len + 1);
    cmd[0] = 0;
    for (i = 1; i < argc; i++) {
        strcat(cmd, argv[i]);
        if (i != argc - 1) strcat(cmd, " ");
    }
    DebugPrintf("Command line: %s\n", cmd);
    app->s1(cmd);
    if (cmd) Heap_DeleteArray(cmd);
    while (app->running != 1) app->s3();
    app->s2();
    return 0;
}
