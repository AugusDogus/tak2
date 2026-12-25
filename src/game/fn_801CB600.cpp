#include "port/types.h"
extern "C" {
extern const char lbl_8037B0B0[];
extern const char lbl_8037B0B4[];
char* Path__JoinWithExtension(char* buf, int a, const char* b, const char* ext);
int AnimationTable__Load(char* path, char* obj, int z);
int AnimScript__LoadThread(char* obj, int which, char* path, int kind, int z);
void ts_StartScript(char* obj, int which, int v, int z);
void ts_Advance(char* obj, int which, int z);
}
// Load the three optional resources (s0 / s1 / s2 under `name`) into obj; returns 1 when any of them left a result.
extern "C" int fn_801CB600(void* self, int name, char* obj, const char* s0, const char* s1, int v1, const char* s2, int v2)
{
    char buf[0x100];
    int ok = 0;
    if (s0 && *s0) {
        PORT_F(S32, obj, 0x168) = 0;
        AnimationTable__Load(Path__JoinWithExtension(buf, name, s0, lbl_8037B0B0), obj, 0);
        char* q = obj + 0x150;
        for (int i = 0; i < 4; i++, q -= 0x14) PORT_F(S32, q, 0) = 0;
        ok = PORT_F(S32, obj, 0x168) != 0;
    }
    PORT_F(S32, obj, 0xf0) = 0;
    if (s1 && *s1) {
        AnimScript__LoadThread(obj, 0, Path__JoinWithExtension(buf, name, s1, lbl_8037B0B4), 0x26, 1);
        if (v1 != 0xffff) {
            ts_StartScript(obj, 0, v1, 1);
            ts_Advance(obj, 0, 1);
        }
        ok = (ok | (PORT_F(S32, obj, 0xf0) != 0)) != 0;
    }
    PORT_F(S32, obj, 0xf4) = 0;
    if (s2 && *s2) {
        AnimScript__LoadThread(obj, 1, Path__JoinWithExtension(buf, name, s2, lbl_8037B0B4), 0x26, 1);
        if (v2 != 0xffff) {
            ts_StartScript(obj, 1, v2, 1);
            ts_Advance(obj, 1, 1);
        }
        ok = (ok | (PORT_F(S32, obj, 0xf4) != 0)) != 0;
    }
    return ok;
}
