#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern GP(char) gConsole;
int fn_80068070(void*, char*, char*);
int fn_801C1D78(char*, char*);
int fn_801C211C(char*, char*, char*);
int fn_801C3164(char*, char*, char*, Vec3f*, int, int, int, int);
int fn_801C29D8(char*, char*, char*, F32*, int, int, int, int);
int CConsole_ExecVarFile(char*, char*);
int sprintf(char*, const char*, ...);
}
struct StartInfo { char pad[0x54]; Vec3f pos[2]; F32 rot[2]; };
// Read the two player start positions/rotations from the sect config section.
extern "C" void fn_800669A0(StartInfo* s)
{
    char buf[0x80];
    char name[0x10];
    fn_80068070(s, buf, (char*)"player");
    char* sect = (char*)"player";
    fn_801C1D78(gConsole, sect);
    fn_801C211C(gConsole, sect, buf);
    for (int i = 0; i <= 1; i++) {
        sprintf(name, "startPos%d", i);
        Vec3f* p = &s->pos[i];
        p->x = 0.0f; p->y = 0.0f; p->z = 0.0f;
        fn_801C3164(gConsole, sect, name, p, 0, 0, -1, 0);
        sprintf(name, "startRot%d", i);
        s->rot[i] = 0.0f;
        fn_801C29D8(gConsole, sect, name, &s->rot[i], 2, 0, -1, 0);
    }
    CConsole_ExecVarFile(gConsole, sect);
}
