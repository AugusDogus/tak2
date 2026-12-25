#include "port/types.h"
extern "C" {
extern char lbl_8037D0F8[], lbl_8037D100[], lbl_8037D108[];
extern F32 lbl_8037D11C[], lbl_8037D120[];
extern char lbl_80405F88[4];
extern char gAttrReader[];
int sprintf(char*, const char*, ...);   // sprintf
int GetPathMgr(void);
char* PathManager__FindPath(int a, char* name, int b);
void fn_8026E8F4(void* p);
float RandRange(void* g, float a, float b);
void fn_801FEB30(void* o);
int Attr_ReadInt(void* c, const char* a, const char* b);
}
// Looks up the two resources named after the object at +4 (primary name, then the fallback); on success applies them, computes the delay and starts the cursor.
extern "C" void PathFollower__SetupBoundingMatePaths(char* o)
{
    char buf[0x68];
    char* d = PORT_F(char*, o, 4);
    PORT_F(char*, o, 0x10) = d;
    sprintf(buf, lbl_8037D0F8, (char*)PORT_F(GP(char), d, 4));   // "%sMate": a string
    int h = GetPathMgr();
    char* r = PathManager__FindPath(h, buf, -1);
    PORT_F(char*, o, 0x14) = r;
    if (!r) {
        sprintf(buf, lbl_8037D100, (char*)PORT_F(GP(char), PORT_F(char*, o, 4), 4));   // "%s_Mate"
        h = GetPathMgr();
        r = PathManager__FindPath(h, buf, -1);
        PORT_F(char*, o, 0x14) = r;
        if (!r) {
            PORT_F(S32, o, 0x10) = 0;
            return;
        }
    }
    fn_8026E8F4(PORT_F(char*, o, 0x10));
    fn_8026E8F4(PORT_F(char*, o, 0x14));
    PORT_F(F32, o, 0x18) = RandRange(lbl_80405F88, lbl_8037D11C[0], lbl_8037D120[0]);
    fn_801FEB30(o);
    Attr_ReadInt(gAttrReader, lbl_8037D108, lbl_8037D108);
}
