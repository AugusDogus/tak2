#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Kind { GP(S32) type; char pad4[0xc - 4]; S32 deflected; };
struct Def { char pad[0x28]; GP(char) hitFx; char pad2c[4]; GP(char) hitFx2; char pad34[0x40 - 0x34]; S32 hitSnd;
    char pad44[0x50 - 0x44]; GFN(void, onImpact, (char*, void*, void*, void*)); };
extern "C" {
extern char gEvents[];
void fn_8007F834(char*);
void fn_8007C690(char*, void*, void*);
int ParticleEffect_Spawn(char*, char*, int, int, int, float, float, int, float, float, int, int, int, int);
int fn_8007FB0C(char*, void*, void*, void*, int);
void fn_8023B620(char*, char*, char*);
void fn_8008462C(char*, int, float);
void CEventDispatcher_Send(char*, int, int, char*, char*);
void CEventDispatcher_SendTo(char*, int, int, char*, int);
void fn_8007FA3C(char*);
}
// Impact: stop the sound, deflection test, impact effect, bounce when deflected, otherwise
// sound, notify the carrier, run the definition's impact hook and remove the object (owns its literals).
extern "C" void fn_8007F890(char* o, void* pt, void* nrm, void* col)
{
    int kind = *F(Kind*, o, 0x34c)->type;
    fn_8007F834(o);
    fn_8007C690(o, pt, col);
    Def* d = F(Def*, o, 0x36c);
    if (*d->hitFx) {
        int defl = F(Kind*, o, 0x34c)->deflected;
        if (!defl && (!d->hitFx2 || !*d->hitFx2))
            ParticleEffect_Spawn(d->hitFx, o + 0x34, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, defl, defl);
    }
    if (F(Kind*, o, 0x34c)->deflected == 1 && fn_8007FB0C(o, pt, nrm, col, kind)) return;
    fn_8023B620(o, o + 0x34, o + 0x40);
    fn_8008462C(o, F(Def*, o, 0x36c)->hitSnd, 1.0f);
    if (F(char*, o, 0x3c4)) {
        CEventDispatcher_Send(gEvents, 0x50, 0, o, F(char*, o, 0x3c4) + 0x194);
        char* att = F(char*, o, 0x3c4);
        if (F(int, att, 0x5cc)) CEventDispatcher_SendTo(gEvents, 0x50, 0, att, F(int, att, 0x5cc));
    }
    if (F(Def*, o, 0x36c)->onImpact && !F(int, o, 0x460)) F(Def*, o, 0x36c)->onImpact(o, pt, nrm, col);
    fn_8007FA3C(o);
}
