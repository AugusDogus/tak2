extern "C" {
extern int lbl_80405F7C;
extern char lbl_8037B0A4[];
char* Path__JoinWithExtension(char*, int, int, char*);
int dblLoad(char*, int, int);
void Database__SetPersistent(int, int);
void Database__ResolveRootObject(int*, int, int);
}
extern "C" int* fn_801CB550(int a, int b, int c, int d)
{
    char buf[0x100];
    char* s = Path__JoinWithExtension(buf, a, b, lbl_8037B0A4);
    int h = dblLoad(s, 0, 0);
    if (!h) return 0;
    if (d) Database__SetPersistent(h, 1);
    Database__ResolveRootObject(&lbl_80405F7C, h, 0);
    return &lbl_80405F7C;
}
