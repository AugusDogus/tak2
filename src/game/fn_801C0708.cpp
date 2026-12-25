extern "C" {
extern char* gSound;               // render engine
extern void* lbl_80405688;
extern void* lbl_8040568C;
extern void* gSfx2DGroup;
extern void* gSfx3DGroup;
extern void* gSfxEnvGroup;
extern int lbl_8040569C;
extern char lbl_803D4A50[];
extern char lbl_8037A27C[], lbl_8037A284[], lbl_8037A28C[];
void* Audio__LoadBank(char*, int);
int fn_8025BE68(char*, int, int, int);
int fn_8025C378(char*, int, int, int);
void* Audio__CreateSfx2DPlayer(char*, const char*, int);
void* fn_8025D1F4(char*, const char*, int);
void* Audio__CreateSfxEnvPlayer(char*, const char*, int);
int Audio__DestroySfxPlayer(char*, void*, int);
int fn_8025CD2C(char*, int);
int Audio__UnloadBank(char*, void*);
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
// Release shader B.
extern "C" void fn_801C0708(void)
{
    Audio__DestroySfxPlayer(gSound, gSfxEnvGroup, 0);
    gSfxEnvGroup = 0;
    Audio__DestroySfxPlayer(gSound, gSfx3DGroup, 0);
    gSfx3DGroup = 0;
    fn_8025CD2C(gSound, fn_801C0F74());
    fn_8025CD2C(gSound, fn_801C0F80());
    Audio__UnloadBank(gSound, lbl_80405688);
    lbl_80405688 = 0;
}
