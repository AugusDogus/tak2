#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_80087388(char*);
void fn_801E3FF8(char*, char*, int);
void fn_80087390(char*);
}
// Save/restore the collected flag, then the base record.
extern "C" void fn_800873CC(char* o, char* buf, int save)
{
    if (save) F(int, buf, 0) = F(int, o, 0x534);
    else F(int, o, 0x534) = F(int, buf, 0);
    fn_801E3FF8(o, buf + fn_80087388(o), save);
    fn_80087390(o);
}
