#include "port/types.h"
extern "C" {
void fn_801C1A48(void*, const char*, ...);   // message
void fn_801C1B80(void*, const char*, ...);   // info
void fn_801C1AE4(void*, const char*, ...);   // warning
int fn_80190C20(const char*, const char*);   // compare
extern char lbl_8037A790[], lbl_8037A79C[], lbl_8037A67C[];
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Cmd { S16 delta; S16 pad; GP(void) fn; GP(const char) name; GP(const char) help; };
// "help" command: list the commands.
extern "C" int fn_801C3A04(char* o)
{
    fn_801C1A48(o, lbl_8037A790);
    for (int i = 0; i < F(int, o, 0x20); i++)
        fn_801C1A48(o, lbl_8037A79C, F(Cmd*, o, 0x1c)[i].name, F(Cmd*, o, 0x1c)[i].help);
    fn_801C1A48(o, lbl_8037A67C);
    return 1;
}
