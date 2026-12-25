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
// Set up shader B (two stages) from a, b, c; links it to shader A's program.
extern "C" int Sfx_Init3D(int a, int b, int c)
{
    lbl_80405688 = Audio__LoadBank(gSound, a);
    fn_8025C378(gSound, fn_801C0F74(), b, 3);
    fn_8025C378(gSound, fn_801C0F80(), c, 3);
    gSfx3DGroup = fn_8025D1F4(gSound, lbl_8037A284, fn_801C0F74());
    gSfxEnvGroup = Audio__CreateSfxEnvPlayer(gSound, lbl_8037A28C, fn_801C0F80());
    if (gSfxEnvGroup) fn_80266304(gSfxEnvGroup, gSfx2DGroup);
    fn_801C0790(lbl_8040569C);
    return lbl_80405688 && gSfx3DGroup && gSfxEnvGroup;
}
