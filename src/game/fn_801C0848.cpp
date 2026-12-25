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
// Bind the resource's tables 0x600 / 0x601 to shader program B.
extern "C" int Sound__RegisterEnvSoundTables(void* res)
{
    if (!gSfxEnvGroup) return 0;
    char* t = dblFindSection(0x600, lbl_8037A23C, res, 0);
    if (t) {
        for (unsigned i = 0; i < *(U16*)t; i++) {
            void* e = dblGetItem(t, i);
            if (e) fn_8026648C(gSfxEnvGroup, e);
        }
    }
    t = dblFindSection(0x601, lbl_8037A23C, res, 0);
    if (t) {
        for (unsigned i = 0; i < *(U16*)t; i++) {
            void* e = dblGetItem(t, i);
            if (e) fn_802665C8(gSfxEnvGroup, e);
        }
    }
    return 1;
}
