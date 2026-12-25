#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037A67C[], lbl_8037A680[];   // token delimiters
char* String__ReadToken(char*, const char*, char*, int, S32*);   // next token
int strcasecmp(const char*, const char*);   // compare names
int fn_801C3E94(char*, char*, char*, char*); // variable assignment
}
typedef int (*CmdFn)(char*, char*, char*);
// Command table entry (16 bytes): this offset, handler, name.
struct Cmd { S16 delta; S16 pad; CmdFn fn; GP(const char) name; S32 x; };
// Run one command line: '#' comments are ignored; a known command word calls its handler,
// anything else is a variable assignment ("[element.]name value").
extern "C" int CmdCon__ExecuteLine(char* o, char* line)
{
    if (line[0] == '#') return 1;
    char cmd[0x100];
    char name[0x100];
    int dot;
    line = String__ReadToken(line, lbl_8037A67C, cmd, 0xff, 0);
    for (int i = 0; i < F(int, o, 0x20); i++)
        if (!strcasecmp(cmd, F(Cmd*, o, 0x1c)[i].name))
            return F(Cmd*, o, 0x1c)[i].fn(o + F(Cmd*, o, 0x1c)[i].delta, cmd, line);
    char* v = String__ReadToken(cmd, lbl_8037A680, name, 0xff, &dot);
    if (dot) fn_801C3E94(o, name, v, line);
    else fn_801C3E94(o, 0, cmd, line);
    return 1;
}
