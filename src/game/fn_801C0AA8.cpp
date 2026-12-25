#include "port/types.h"
struct Prog {
    char data[0x3c];
    virtual void s0();
    virtual void* Find(const char*);       // +0x10: parameter by name
};
extern "C" {
extern GP(Prog) gSfx2DGroup;
extern GP(Prog) gSfx3DGroup;
extern GP(void) gSfxEnvGroup;
extern char lbl_8037A23C[];
char* dblFindSection(int, const char*, void*, S32*);
void* dblGetItem(char*, int);
int fn_8026648C(void*, void*);
int fn_802665C8(void*, void*);
int fn_80266594(void*);
int SfxEnvPlayer__BuildTriggerTree(void*);
void fn_801C0F8C(int);
void Sound__StoreHandle(int, void*);
int fn_802648D4(Prog*, void*, float);
int fn_8026491C(Prog*, void*, float);
int SfxPlayer__StartVoice(Prog*, void*);
int fn_80264154(Prog*, void*, int);
int fn_802641E4(Prog*, void*, int);
}
// Set a shader B parameter by name to (x, y, a, b).
extern "C" int Sound__Play3DWithVolumePitch(const char* name, int a, int b, int slot, float x, float y)
{
    fn_801C0F8C(slot);
    if (gSfx3DGroup && name && name[0]) {
        void* h = gSfx3DGroup->Find(name);
        if (h) {
            fn_802648D4(gSfx3DGroup, h, x);
            fn_8026491C(gSfx3DGroup, h, y);
            fn_80264154(gSfx3DGroup, h, a);
            fn_802641E4(gSfx3DGroup, h, b);
            SfxPlayer__StartVoice(gSfx3DGroup, h);
            Sound__StoreHandle(slot, h);
            return 1;
        }
    }
    return 0;
}
