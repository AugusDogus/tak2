extern "C" {
extern int lbl_804058E4;
void* fn_8027342C(int);
void fn_80274C38(void*, int);
void* fn_8027345C(void);
void fn_802739F8(int);
void fn_802BD600(int);
}
extern "C" void fn_80273934(int a)
{
    for (void* p = fn_8027342C(12); p; p = fn_8027345C()) fn_80274C38(p, a);
    fn_802739F8(0x20);
    fn_802BD600(lbl_804058E4);
}
