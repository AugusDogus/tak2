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
void fn_8025BE68(char*, int, int, int);
void fn_8025C378(char*, int, int, int);
void* fn_8025D12C(char*, const char*, int);
void* fn_8025D1F4(char*, const char*, int);
void* fn_8025D384(char*, const char*, int);
void fn_8025D4B0(char*, void*, int);
void fn_8025CD2C(char*, int);
void fn_8025BE20(char*, void*);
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
extern "C" void fn_801C07F8(void* p)
{
    if (p) {
        if (lbl_8040569C) fn_80263F68(fn_802640DC(p), lbl_803D4A50);
        else fn_80263F68(fn_802640DC(p), 0);
    }
}
