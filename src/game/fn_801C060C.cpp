extern "C" {
extern char* lbl_80405788;               // render engine
extern void* lbl_80405688;
extern void* lbl_8040568C;
extern void* lbl_80405690;
extern void* lbl_80405694;
extern void* lbl_80405698;
extern int lbl_8040569C;
extern char lbl_803D4A50[];
extern char lbl_8037A27C[], lbl_8037A284[], lbl_8037A28C[];
void* fn_8025BDD8(char*, int);
int fn_8025BE68(char*, int, int, int);
int fn_8025C378(char*, int, int, int);
void* fn_8025D12C(char*, const char*, int);
void* fn_8025D1F4(char*, const char*, int);
void* fn_8025D384(char*, const char*, int);
int fn_8025D4B0(char*, void*, int);
int fn_8025CD2C(char*, int);
int fn_8025BE20(char*, void*);
void fn_80266304(void*, void*);
int fn_801C0F68(void);
int fn_801C0F74(void);
int fn_801C0F80(void);
void fn_801C0790(int);
void fn_801C07F8(void*);
void fn_8026B0BC(char*, int, float*);
void* fn_802640DC(void*);
void fn_80263F68(void*, char*);
}
// Set up shader B (two stages) from a, b, c; links it to shader A's program.
extern "C" int fn_801C060C(int a, int b, int c)
{
    lbl_80405688 = fn_8025BDD8(lbl_80405788, a);
    fn_8025C378(lbl_80405788, fn_801C0F74(), b, 3);
    fn_8025C378(lbl_80405788, fn_801C0F80(), c, 3);
    lbl_80405694 = fn_8025D1F4(lbl_80405788, lbl_8037A284, fn_801C0F74());
    lbl_80405698 = fn_8025D384(lbl_80405788, lbl_8037A28C, fn_801C0F80());
    if (lbl_80405698) fn_80266304(lbl_80405698, lbl_80405690);
    fn_801C0790(lbl_8040569C);
    return lbl_80405688 && lbl_80405694 && lbl_80405698;
}
