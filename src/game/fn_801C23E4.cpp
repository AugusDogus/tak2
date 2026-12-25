#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Script variable (flags at +0, vptr at +4).
struct Var {
    U32 flags;
    virtual void s0();
    virtual const char* Name();            // +0x10
    virtual void s2(); virtual void s3();
    virtual int Value(char*, int);         // +0x28: text of the value
};
extern "C" {
extern char lbl_8037A5BC[], lbl_8037A5DC[], lbl_8037A5FC[], lbl_8037A600[], lbl_8037A610[],
    lbl_8037A61C[], lbl_8037A624[], lbl_8037A62C[];
char* fn_801C1E9C(void*, const char*);   // element by name
int strcpy(char*, const char*);    // strcpy
int strlen(const char*);            // strlen
int strcat(char*, const char*);    // strcat
void CmdCon__BuildVarPath(void*, const char*, char*);   // build path
const char* fn_801B8BA0(const char*);
int fn_801B8BE0(void);
void fn_801B8BD8(int);
char* File_Open(const char*, int, int);    // open stream
void fn_801BFB08(char*, const char*, ...);   // stream printf
Var* fn_801C6424(char*, S32*);           // next variable
void File_Close(char*, int);            // stream dtor
void CmdCon__PrintError(void*, const char*, ...);   // warning
void CmdCon__PrintNotify(void*, const char*, ...);   // info
}
// Save element name's variables to file (default: the element's own file; "./x" is relative to it).
extern "C" int fn_801C23E4(void* o, const char* name, const char* file)
{
    char* e = fn_801C1E9C(o, name);
    if (!e) return 0;
    char tmp[0x200];
    char path[0x200];
    char val[0x1000];
    int it;
    if (!file || !file[0]) {
        file = F(char*, e, 0x24);
        if (!file) file = name;
    } else if (file[0] == '.' && (file[1] == '/' || file[1] == '\\') && F(char*, e, 0x24)) {
        strcpy(tmp, F(char*, e, 0x24));
        for (int i = strlen(tmp) - 1; i >= 0; i--) {
            char c = tmp[i];
            if (c == '/' || c == '\\') {
                tmp[i + 1] = 0;
                strcat(tmp, file + 2);
                file = tmp;
                break;
            }
        }
    }
    CmdCon__BuildVarPath(o, file, path);
    const char* p = fn_801B8BA0(path);
    int old = fn_801B8BE0();
    fn_801B8BD8(0);
    char* s = File_Open(p, 1, 1);
    fn_801B8BD8(old);
    if (!s) {
        CmdCon__PrintError(o, lbl_8037A5BC, p);
        return 0;
    }
    fn_801BFB08(s, lbl_8037A5DC, e);
    fn_801BFB08(s, lbl_8037A5FC);
    fn_801BFB08(s, lbl_8037A600, e);
    it = 0;
    Var* v;
    while ((v = fn_801C6424(e, &it)) != 0) {
        if (v->flags & 8) continue;
        if (v->flags & 0x10) continue;
        bool ok = v->Value(val, 0xfff) != 0;
        if (!ok) continue;
        if (v->flags & 1) fn_801BFB08(s, lbl_8037A610, v->Name(), val);
        else fn_801BFB08(s, lbl_8037A61C, v->Name(), val);
    }
    fn_801BFB08(s, lbl_8037A624);
    if (s) File_Close(s, 3);
    CmdCon__PrintNotify(o, lbl_8037A62C, e, p);
    return 1;
}
