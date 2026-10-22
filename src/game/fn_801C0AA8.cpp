#include "port/types.h"
struct Prog {
    char data[0x3c];
    virtual void s0();
    virtual void* Find(const char*);       // +0x10: parameter by name
};
extern "C" {
extern GP(Prog) lbl_80405690;
extern GP(Prog) lbl_80405694;
extern GP(void) lbl_80405698;
extern char lbl_8037A23C[];
char* fn_80274F60(int, const char*, void*, S32*);
void* fn_80275B34(char*, int);
void fn_8026648C(void*, void*);
void fn_802665C8(void*, void*);
void fn_80266594(void*);
void fn_802665F8(void*);
void fn_801C0F8C(int);
void fn_801C0FA0(int, void*);
void fn_802648D4(Prog*, void*, float);
void fn_8026491C(Prog*, void*, float);
void fn_802649BC(Prog*, void*);
void fn_80264154(Prog*, void*, int);
void fn_802641E4(Prog*, void*, int);
}
// Set a shader B parameter by name to (x, y, a, b).
extern "C" int fn_801C0AA8(const char* name, int a, int b, int slot, float x, float y)
{
    fn_801C0F8C(slot);
    if (lbl_80405694 && name && name[0]) {
        void* h = lbl_80405694->Find(name);
        if (h) {
            fn_802648D4(lbl_80405694, h, x);
            fn_8026491C(lbl_80405694, h, y);
            fn_80264154(lbl_80405694, h, a);
            fn_802641E4(lbl_80405694, h, b);
            fn_802649BC(lbl_80405694, h);
            fn_801C0FA0(slot, h);
            return 1;
        }
    }
    return 0;
}
