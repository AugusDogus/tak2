#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
struct Item { S32 level; S32 index; U16 cost[3]; S16 pade; S32 unlocked; S32 found; S32 type; S32 id; GP(char) name; S32 pad24; };
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
extern Item lbl_8039A5CC[];
extern char lbl_8034CE68[];
extern char gEvents[];   // message dispatcher
int Sfx_Play2D(char*, float, int, float);
void fn_8011BC54(char*, int, int, float);
void fn_80060A38(int);
void fn_8004E3E8(int, int);
void fn_8004E4F0(int);
void fn_80055000(void*, int, int);
void CEventDispatcher_Send(void*, int, int, int, int);
void fn_80062AE8(char*);
}

// Mix recipe i: take its ingredients from the player, mark it unlocked, and grant its reward by
// type (level flags, a single unlock, or a flag-store entry plus message 0x10150) (owns its
// literals).
extern "C" void fn_80063B5C(char* p, int i, int sound)
{
    if (sound) Sfx_Play2D(lbl_8034CE68, 1.0f, 0, 0.0f);
    char* pl = ((Globals*)gWorld)->Get(0);
    fn_8011BC54(F(char*, pl, 0x5bf8), 0x11, 0, (float)lbl_8039A5CC[i].cost[0]);
    fn_8011BC54(F(char*, pl, 0x5bf8), 0x10, 0, (float)lbl_8039A5CC[i].cost[1]);
    fn_8011BC54(F(char*, pl, 0x5bf8), 0xf, 0, (float)lbl_8039A5CC[i].cost[2]);
    lbl_8039A5CC[i].unlocked = 1;
    fn_80060A38(i);
    int t = lbl_8039A5CC[i].type;
    if (t == 0) {
        if (lbl_8039A5CC[i].id != -1) fn_8004E3E8(lbl_8039A5CC[i].id, 1);
    } else if (t == 1) {
        if (lbl_8039A5CC[i].id != -1) fn_8004E3E8(lbl_8039A5CC[i].id, 0);
    } else if (t == 2) {
        int id = lbl_8039A5CC[i].id;
        if (id != -1) {
            fn_8004E3E8(id, 1);
            fn_8004E3E8(id, 0);
        }
    } else if (t == 3) {
        fn_8004E4F0(lbl_8039A5CC[i].id);
    } else if (t == 4) {
        fn_80055000(gGame + 0x15c, lbl_8039A5CC[i].id, 1);
    } else if (t == 5) {
        fn_80055000(gGame + 0x15c, lbl_8039A5CC[i].id, 1);
        CEventDispatcher_Send(gEvents, 0x10150, lbl_8039A5CC[i].id, 0, 0);
    }
    if (F(int, p, 0x19c)) fn_80062AE8(p);
}
