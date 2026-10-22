#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(GP(char)) lbl_80405F20;
void fn_80273A2C(void);
void fn_802739E4(int v);
void fn_802739F8(int v);
void fn_80275454(int a, int b);
int fn_80273FA0(void* o, int a, int b, int c);
void fn_80273A54(void);
void fn_801BC1C4(void);
}
// Worker thread body: initialises, runs the main loop and calls the finish callback with its result.
extern "C" void fn_80273CE4(void)
{
    char* o = *lbl_80405F20;
    fn_80273A2C();
    fn_802739E4(0x10);
    fn_802739F8(2);
    fn_80275454(PORT_F(S32, o, 0x100), PORT_F(S32, o, 0x104));
    int r = fn_80273FA0(o, PORT_F(S32, o, 0x10c), 0, 0);
    fn_80273A54();
    ((void (*)(int, int))PORT_F(void*, o, 0x110))(PORT_F(S32, o, 0x108), r);
    fn_801BC1C4();
}
