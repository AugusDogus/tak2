#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_80275084(int);
char* fn_80274F60(int, char*, int, int);
char* fn_80275B34(char*, int);
char* fn_80293088(char*, char*, int, int, int, int, int, int, int);
int fn_80190E70(const char*);
char* fn_8026C034(void);
char* fn_8026C3A4(char*, char*, int);
void fn_80294F60(char*, char*);
void fn_80294F9C(char*, float, float);
extern char lbl_8034BD84[];
}
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" Cfg lbl_803D53E4;
// Create every entry of resource 0x90 not flagged at +0x18: object, optional texture (second name), size.
extern "C" void fn_8006A448(void)
{
    int ctx = fn_80275084(lbl_803D53E4.lang);
    char* t = fn_80274F60(0x90, lbl_8034BD84, lbl_803D53E4.lang, 0);
    if (t) {
        for (int i = 0; i < F(unsigned short, t, 0); i++) {
            char* e = fn_80275B34(t, i);
            if (F(unsigned short, e, 0x18) == 0) {
                char* name = e + 0x24;
                char* o = fn_80293088(name, e, 0, 0, 0, 0, 1, ctx, -1);
                char* s = e + (fn_80190E70(name) + 0x25);
                if (*s) {
                    char* r = fn_8026C3A4(fn_8026C034(), s, -1);
                    if (r) fn_80294F60(o, r);
                }
                fn_80294F9C(o, F(float, e, 0x1c), F(float, e, 0x20));
            }
        }
    }
}
