#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Script variable (flags at +0, vptr at +4).
struct Var {
    U32 flags;
    virtual void s0();
    virtual const char* Name();            // +0x10
    virtual const char* Type();            // +0x18
    virtual void s3();
    virtual int Value(char*, int);         // +0x28: text of the value
};
extern "C" {
extern char lbl_8037A7D4[], lbl_8037A7F4[], lbl_8037A808[], lbl_8037A81C[], lbl_8037A824[],
    lbl_8037A840[], lbl_8037A854[], lbl_8037A870[], lbl_8037A7CC[];
int fn_801C1F04(char*, const char*);     // select by name
Var* fn_801C6424(char*, S32*);           // next variable
void CmdCon__Print(void*, const char*, ...);   // message
void CmdCon__PrintError(void*, const char*, ...);   // warning
}
// "vars" command: list the variables of the selected (or named) element.
extern "C" int Cmd_list(char* o, const char* cmd, const char* name)
{
    char* save = F(char*, o, 0x10);
    if (name[0] && !fn_801C1F04(o, name)) {
        CmdCon__PrintError(o, lbl_8037A7D4, name);
        return 0;
    }
    CmdCon__Print(o, lbl_8037A7F4, F(char*, o, 0x10));
    const char* file = F(char*, F(char*, o, 0x10), 0x24);
    if (!file) file = lbl_8037A81C;
    CmdCon__Print(o, lbl_8037A808, file);
    char val[0x1000];
    int it = 0;
    Var* v;
    while ((v = fn_801C6424(F(char*, o, 0x10), &it)) != 0) {
        const char* t;
        if (v->flags & 2) {
            t = v->Type();
            CmdCon__Print(o, lbl_8037A824, t, v->Name());
            continue;
        }
        bool ok = v->Value(val, 0xfff) != 0;
        if (!ok) {
            t = v->Type();
            CmdCon__Print(o, lbl_8037A840, t, v->Name());
        } else if (v->flags & 8) {
            t = v->Type();
            CmdCon__Print(o, lbl_8037A854, t, v->Name(), val);
        } else {
            t = v->Type();
            CmdCon__Print(o, lbl_8037A870, t, v->Name(), val);
        }
    }
    CmdCon__Print(o, lbl_8037A7CC);
    F(char*, o, 0x10) = save;
    return 1;
}
