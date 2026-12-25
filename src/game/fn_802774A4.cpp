#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Kw { GP(const char) name; S32 kind; };
extern "C" {
extern Kw lbl_803A8CD0[];
int Database__GetObjectName(void*);
char* Database__FindInCurrentFile(int, int, int);
int strcmp(const char*, const char*);
int strlen(const char*);
int atoi(const char*);
double atof(const char*);
char* dblGetItem(char*, int);
int fn_802B7EE4(void);
char* TextureAnim__CreateForSet(int a);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
void TextureAnim__RefreshUvFlag(char*);
}
struct Anim {
    char pad[0x18];
    F32 f18, f1c, f20, f24, f28, f2c;
    void Set18(float v) { f18 = v; TextureAnim__RefreshUvFlag((char*)this); }
    void Set1c(float v) { f1c = v; TextureAnim__RefreshUvFlag((char*)this); }
    void Set20(float v) { f20 = v; TextureAnim__RefreshUvFlag((char*)this); }
    void Set24(float v) { f24 = v; TextureAnim__RefreshUvFlag((char*)this); }
    void Set28(float v) { f28 = v; TextureAnim__RefreshUvFlag((char*)this); }
    void Set2c(float v) { f2c = v; TextureAnim__RefreshUvFlag((char*)this); }
};
extern "C" int fn_802774A4(const char* s, void* name)
{
    char* obj = Database__FindInCurrentFile(0x60, Database__GetObjectName(name), 0);
    if (!obj)
        return 0;
    char* cur = 0;
    const char* p = s;
    int j;
    if (*p) {
        do {
            j = 0;
            for (;; j++) {
                if (lbl_803A8CD0[j].kind == -1)
                    break;
                if (!strcmp(lbl_803A8CD0[j].name, p))
                    break;
            }
            p += strlen(p) + 1;
            if (!cur && lbl_803A8CD0[j].kind != 0)
                return 0;
            switch (lbl_803A8CD0[j].kind) {
            case 0: {
                j = atoi(p);
                if (j < 0 || j >= F(unsigned short, obj, 0))
                    return 0;
                cur = dblGetItem(obj, j);
                break;
            }
            case 1:
                if (!F(char*, cur, 0x90)) {
                    F(char*, cur, 0x90) = TextureAnim__CreateForSet(fn_802B7EE4());
                    if (!F(char*, cur, 0x90))
                        return 0;
                }
                break;
            case 2:
                F(Anim*, cur, 0x90)->Set18(atof(p));
                break;
            case 3:
                F(Anim*, cur, 0x90)->Set24(atof(p));
                break;
            case 4:
                F(Anim*, cur, 0x90)->Set1c(atof(p));
                break;
            case 5:
                F(Anim*, cur, 0x90)->Set28(atof(p));
                break;
            case 6:
                F(Anim*, cur, 0x90)->Set20(atof(p));
                break;
            case 7:
                F(Anim*, cur, 0x90)->Set2c(atof(p));
                break;
            default:
                break;
            }
            p += strlen(p) + 1;
        } while (*p);
    }
    return 1;
}
