#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gConsole;
extern char lbl_8036019C[];
extern char lbl_80351DD8[];
extern char lbl_8034BB90[];
extern char lbl_80360264[];
extern char lbl_8035DBEC[];
extern char lbl_803601AC[];
extern char lbl_803601C4[];
extern char lbl_803601D8[];
extern char lbl_803601EC[];
extern char lbl_803601FC[];
extern char lbl_80360210[];
extern char lbl_80360224[];
extern char lbl_80360234[];
extern char lbl_80360244[];
extern char lbl_80360254[];
extern char lbl_80360278[];
extern char lbl_80360280[];
extern char lbl_8036028C[];
extern char lbl_8036029C[];
extern char lbl_803602B0[];
extern char lbl_803602C4[];
extern char lbl_803602DC[];
extern char lbl_803602FC[];
extern char lbl_80360310[];
extern char lbl_8036032C[];
extern char lbl_80360340[];
extern char lbl_8036035C[];
extern char lbl_8036036C[];
extern char lbl_80360380[];
extern char lbl_80360398[];
extern char lbl_803603AC[];
extern char lbl_803603C0[];
extern char lbl_803603D4[];
extern char lbl_803603EC[];
extern char lbl_80360404[];
extern char lbl_8036041C[];
int strlen(const char*);
char* strcpy(char*, const char*);
char* strcat(char*, const char*);
void* Heap_NewArray(int);
int fn_801C1D78(char*, const char*);
int fn_801C211C(char*, const char*, char*);  // in a3=1
int VarToggle__Create(char*, const char*, const char*, S32*, int, int);  // out a4=1
void AvatarConfig__RegisterFloatSetting(char*, void*, const char*, float, float, float, int);  // out a2=1
void AvatarConfig__RegisterStringSetting(char*, void*, const char*, const char*, int, int);  // out a2=1
}
struct Tuning;
typedef void (Tuning::*Handler)();
// callback bound to a member function of the tuning set
struct Functor {
    GP(char) vt;
    GP(Tuning) owner;
    Handler fn;
    void Set(Tuning* o, Handler f) { owner = o; fn = f; }
};
struct Tuning {
    char pad[0x78];
    Functor update;
    void UpdateCollision() asm("UpdateCollision_8011D3C0");
};
extern "C" int AvatarRegisterScriptMethod(void*, Functor*, const char*, int);  // in a2=4

// Tuning-parameter set: registers the named parameters (field address, label, flag, three float
// settings) of one controller object, then the extra fields; optionally publishes the object
// under name (+ prefix) in the global registry and notifies owner.
extern "C" void fn_8011CACC(char* t, const char* name, const char* prefix, char* owner) {
    char tmp[128];
    F(int, t, 4) = 0;
    if (name && *name) {
        char* buf = (char*)Heap_NewArray(strlen(name) + 1);
        F(char*, t, 0) = buf;
        strcpy(buf, name);
        if (prefix && *prefix) {
            strcpy(tmp, prefix);
            strcat(tmp, lbl_80351DD8);
            strcat(tmp, F(char*, t, 0));
        } else {
            strcpy(tmp, F(char*, t, 0));
        }
        fn_801C1D78(gConsole, F(char*, t, 0));
        fn_801C211C(gConsole, F(char*, t, 0), tmp);
        VarToggle__Create(gConsole, F(char*, t, 0), lbl_8036019C, &F(int, t, 4), -1, 0);
    }
    AvatarConfig__RegisterFloatSetting(t, t + 0x8, lbl_803601AC, 0.1f, 0.0f, 2.0f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0xc, lbl_803601C4, 0.1f, 0.0f, 2.0f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0x10, lbl_803601D8, (-0.1f), (-2.0f), 0.0f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0x14, lbl_803601EC, 0.75f, 0.5f, 2.5f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0x18, lbl_803601FC, 0.25f, (-1.5f), 0.5f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0x34, lbl_80360210, 0.25f, 0.0f, 2.0f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0x38, lbl_80360224, 0.25f, 0.0f, 2.0f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0x3c, lbl_80360234, (-0.25f), (-2.0f), 0.0f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0x40, lbl_80360244, 1.0f, 0.5f, 2.5f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0x44, lbl_80360254, 0.1f, (-1.5f), 0.5f, 0x1);
    AvatarConfig__RegisterStringSetting(t, t + 0x8c, lbl_80360264, lbl_8034BB90, 0x14, 1);
    F(int, t, 0xa0) = -1;
    AvatarConfig__RegisterFloatSetting(t, t + 0xac, lbl_8035DBEC, 1e+03f, 0.0f, 5e+03f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0xa8, lbl_80360278, 9.81f, 0.0f, 4e+01f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0xb0, lbl_80360280, 0.5f, 0.0f, 1.0f, 0x1);
    AvatarConfig__RegisterFloatSetting(t, t + 0xb4, lbl_8036028C, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xb8, lbl_8036029C, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xbc, lbl_803602B0, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xc0, lbl_803602C4, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xc4, lbl_803602DC, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xc8, lbl_803602FC, 1e+01f, 1.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xcc, lbl_80360310, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xe4, lbl_8036032C, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xd0, lbl_80360340, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xd4, lbl_8036035C, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xd8, lbl_8036036C, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xdc, lbl_80360380, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xe0, lbl_80360398, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xe8, lbl_803603AC, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xec, lbl_803603C0, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xf0, lbl_803603D4, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xf4, lbl_803603EC, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xfc, lbl_80360404, 2.0f, 0.0f, 1e+03f, 0x0);
    AvatarConfig__RegisterFloatSetting(t, t + 0xf8, lbl_8036041C, 2.0f, 0.0f, 1e+03f, 0x0);
    float z = 0.0f;
    F(float, t, 0x48) = F(float, t, 0x34);
    F(float, t, 0x4c) = F(float, t, 0x38);
    F(float, t, 0x50) = F(float, t, 0x3c);
    F(float, t, 0x54) = F(float, t, 0x40);
    F(float, t, 0x58) = F(float, t, 0x44);
    F(float, t, 0x70) = z;
    F(char*, t, 0x88) = owner;
    if (owner) {
        Tuning* u = (Tuning*)t;
        u->update.Set(u, &Tuning::UpdateCollision);
        AvatarRegisterScriptMethod(owner, &u->update, "UpdateCollision", 0);
    }
}
