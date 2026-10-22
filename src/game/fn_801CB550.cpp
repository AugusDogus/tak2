extern "C" {
extern int lbl_80405F7C;
extern char lbl_8037B0A4[];
char* fn_801CB820(char*, int, int, char*);
int fn_80273AA0(char*, int, int);
void fn_802752C4(int, int);
void fn_8027509C(int*, int, int);
}
extern "C" int* fn_801CB550(int a, int b, int c, int d)
{
    char buf[0x100];
    char* s = fn_801CB820(buf, a, b, lbl_8037B0A4);
    int h = fn_80273AA0(s, 0, 0);
    if (!h) return 0;
    if (d) fn_802752C4(h, 1);
    fn_8027509C(&lbl_80405F7C, h, 0);
    return &lbl_80405F7C;
}
