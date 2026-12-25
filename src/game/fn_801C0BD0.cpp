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
int fn_8026410C(Prog*, void*, int);
void* Sound__GetHandleVoice(void*);             // program of a parameter handle
int fn_80264A50(void*, int);
int fn_801C0A78(const char*, char*, char*, int, float, float);
int Sound__Play3DWithVolumePitch(const char*, char*, char*, int, float, float);
}
extern "C" int Sfx_Play3D(const char* name, char* o, float x, float y, int slot)
{
    return Sound__Play3DWithVolumePitch(name, o + 0x34, o + 0x64, slot, x, y);
}
