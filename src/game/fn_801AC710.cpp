// ppcdiff-plain: off random argc runs the argument loops for billions of iterations and the run loop waits for app->running == 1, which only real virtual calls set
// ppcdiff-run: PPC_ARGS=a1=3 PPC_POKE=0x804055B0=0x81000000,0x81000000=1
// ppcdiff-run: PPC_ARGS=a1=1 PPC_POKE=0x804055B0=0x81000000,0x81000000=1
// ppcdiff-run: PPC_ARGS=a1=2 PPC_POKE=0x804055B0=0x81000000,0x81000000=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=2 PPC_POKE=0x804055B0=0x81000000,0x81000000=0,0x81000384=0x82000000,0x82000020=0,0x82000024=0x80003200 PPC_AFTER=V@80003200:0x81000000+0=1
#include "port/types.h"
#include "game/vtab.h"
struct App;
extern "C" {
extern App* lbl_804055B0;
void fn_8030C8CC();
void fn_801AC900(App*, int, char**);
int fn_80190E70(const char*);          // strlen
char* fn_80190CB4(char*, const char*); // strcat
void fn_801B77D8(const char*, ...);    // log printf
void* fn_801BB95C(int);                // new[]
void fn_801BBA44(void*);               // delete[]
}
// Application object: running flag at +0, controller object at +0x384 (vptr +4).
struct App { S32 running; char pad[0x380]; virtual void s0(); virtual void s1(char*); virtual void s2(); virtual void s3(); };

// Program entry: init the application, log and forward the command line, run until it stops.
extern "C" int fn_801AC710(int argc, char** argv) {
    fn_8030C8CC();
    App* app = lbl_804055B0;
    fn_801AC900(app, argc, argv);
    int len = 0;
    int i;
    for (i = 1; i < argc; i++) {
        int n = len + 1;
        len = n + fn_80190E70(argv[i]);
    }
    for (i = 0; i < argc; i++) fn_801B77D8("arg %d = %s\n", i, argv[i]);
    char* cmd = (char*)fn_801BB95C(len + 1);
    cmd[0] = 0;
    for (i = 1; i < argc; i++) {
        fn_80190CB4(cmd, argv[i]);
        if (i != argc - 1) fn_80190CB4(cmd, " ");
    }
    fn_801B77D8("Command line: %s\n", cmd);
    app->s1(cmd);
    if (cmd) fn_801BBA44(cmd);
    while (app->running != 1) app->s3();
    app->s2();
    return 0;
}
