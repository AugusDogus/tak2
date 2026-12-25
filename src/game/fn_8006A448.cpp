#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_80275084(int);
char* dblFindSection(int, char*, int, int);
char* dblGetItem(char*, int);
char* ParticleEmitter_Create(char*, char*, int, int, int, int, int, int, int);
int strlen(const char*);
char* GetPathMgr(void);
char* PathManager__FindPath(char*, char*, int);
int fn_80294F60(char*, char*);
int fn_80294F9C(char*, float, float);
extern char lbl_8034BD84[];
}
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" Cfg gDataPath;
// Create every entry of resource 0x90 not flagged at +0x18: object, optional texture (second name), size.
extern "C" void fn_8006A448(void)
{
    int ctx = fn_80275084(gDataPath.lang);
    char* t = dblFindSection(0x90, lbl_8034BD84, gDataPath.lang, 0);
    if (t) {
        for (int i = 0; i < F(unsigned short, t, 0); i++) {
            char* e = dblGetItem(t, i);
            if (F(unsigned short, e, 0x18) == 0) {
                char* name = e + 0x24;
                char* o = ParticleEmitter_Create(name, e, 0, 0, 0, 0, 1, ctx, -1);
                char* s = e + (strlen(name) + 0x25);
                if (*s) {
                    char* r = PathManager__FindPath(GetPathMgr(), s, -1);
                    if (r) fn_80294F60(o, r);
                }
                fn_80294F9C(o, F(float, e, 0x1c), F(float, e, 0x20));
            }
        }
    }
}
