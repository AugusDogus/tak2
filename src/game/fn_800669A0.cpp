#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_804056A0;
void fn_80068070(void*, char*, char*);
void fn_801C1D78(char*, char*);
void fn_801C211C(char*, char*, char*);
void fn_801C3164(char*, char*, char*, Vec3f*, int, int, int, int);
void fn_801C29D8(char*, char*, char*, F32*, int, int, int, int);
void fn_801C239C(char*, char*);
int fn_8018E650(char*, const char*, ...);
}
struct StartInfo { char pad[0x54]; Vec3f pos[2]; F32 rot[2]; };
// Read the two player start positions/rotations from the sect config section.
extern "C" void fn_800669A0(StartInfo* s)
{
    char buf[0x80];
    char name[0x10];
    fn_80068070(s, buf, (char*)"player");
    char* sect = (char*)"player";
    fn_801C1D78(lbl_804056A0, sect);
    fn_801C211C(lbl_804056A0, sect, buf);
    for (int i = 0; i <= 1; i++) {
        fn_8018E650(name, "startPos%d", i);
        Vec3f* p = &s->pos[i];
        p->x = 0.0f; p->y = 0.0f; p->z = 0.0f;
        fn_801C3164(lbl_804056A0, sect, name, p, 0, 0, -1, 0);
        fn_8018E650(name, "startRot%d", i);
        s->rot[i] = 0.0f;
        fn_801C29D8(lbl_804056A0, sect, name, &s->rot[i], 2, 0, -1, 0);
    }
    fn_801C239C(lbl_804056A0, sect);
}
