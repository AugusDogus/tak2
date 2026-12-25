#include "port/types.h"
extern "C" {
void CmdCon__Print(void*, const char*, ...);   // message
void CmdCon__PrintNotify(void*, const char*, ...);   // info
void CmdCon__PrintError(void*, const char*, ...);   // warning
int strcasecmp(const char*, const char*);   // compare
extern char lbl_8037A790[], lbl_8037A79C[], lbl_8037A67C[];
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Cmd { S16 delta; S16 pad; GP(void) fn; GP(const char) name; GP(const char) help; };
// "help" command: list the commands.
extern "C" int CmdCon__Help(char* o)
{
    CmdCon__Print(o, lbl_8037A790);
    for (int i = 0; i < F(int, o, 0x20); i++)
        CmdCon__Print(o, lbl_8037A79C, F(Cmd*, o, 0x1c)[i].name, F(Cmd*, o, 0x1c)[i].help);
    CmdCon__Print(o, lbl_8037A67C);
    return 1;
}
