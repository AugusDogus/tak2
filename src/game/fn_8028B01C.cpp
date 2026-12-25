#include "port/types.h"
#include "game/vtab.h"
struct Slot { char a[0x38]; U32 id; char d[0x20]; };
extern "C" {
extern char lbl_803D6224[];
void HwLight__RemoveFromActive(void* p);
void SList__Remove(void* l, void* p);
void SList__PushFront(void* l, void* p);
void SceneLights__RebuildCache(void);
void SceneLights__RefreshProjectedFlag(void);
}
extern "C" int fn_8028B01C(unsigned h)
{
    char* g = lbl_803D6224;
    char* t = PORT_F(char*, g, 4);
    char* s = t + (h >> 16) * 0x5c;
    if (PORT_F(unsigned, s, 0x38) != h) return 0;
    PORT_F(S32, s, 0x38) = 0;
    HwLight__RemoveFromActive(s + 4);
    SList__Remove(g + 0x14, s);
    SList__PushFront(g + 8, s);
    SceneLights__RebuildCache();
    SceneLights__RefreshProjectedFlag();
    return 1;
}
