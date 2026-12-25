#include "port/types.h"
struct L { S32 a; GP(L) next; char pad[0x44]; S32 r; };
extern "C" {
extern GP(L) lbl_803D7078[];
extern char lbl_803D70A4[];
void SwooshStreak__KillLibraryStreaks(int);
void SwooshStreak__FreeLibraryAssets(int);
void AABB__SetEmpty(void*);
void* memset(void*, int, unsigned);
}
extern "C" void SwooshStreak__ResetSystem(void)
{
    SwooshStreak__KillLibraryStreaks(0);
    SwooshStreak__FreeLibraryAssets(0);
    memset(lbl_803D70A4, 0, 0x28);
    L* p = lbl_803D7078[0];
    AABB__SetEmpty((char*)p + 0x4c);
    for (; p; p = p->next) p->a = 0;
}
