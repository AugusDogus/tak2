#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Slot { unsigned char count, max; char p2[2]; int loaded; float t; };
struct Mode { char p[0x4c]; unsigned hi : 20; unsigned paused : 1; unsigned lo : 11; int Paused() { return paused; } };
struct Level { int pad; int id; };
struct Game { char p[0x3a0]; Level* level; };
struct Stats { Slot s[0x43]; int cur; float time; int busy; };
extern "C" {
extern char* gGame;              // HUD
extern Game* gWorld;              // game globals
extern int lbl_8039A420[];
extern char gEvents[];
extern char lbl_8034FEB0[];             // item counter name format
int sprintf(char*, const char*, ...);   // sprintf
unsigned int CPersistentData_GetInt(void*, const char*);   // flag word by name
void fn_80055000(void*, const char*, unsigned int);   // store a flag word by name
void fn_8005F40C(void*);
void fn_8005EF08(void*, int);
void CEventDispatcher_Send(void*, int, void*, int, int);
}

// Select item `item` for time t (falls back to none when its slot is empty), counting how
// often each item was used.
extern "C" void CGameMgr_ShowHint(Stats* p, int item, float t, int busy) {
    int lvl = gWorld->level->id;
    if (lvl == 0x34 || lvl == -1) return;
    if (p->busy) return;
    if (F(Mode*, gGame, 0x54a0)->Paused()) return;
    if (p->s[item].t > 0.0f) item = 0;
    if (item == p->cur) return;
    p->cur = item;
    if (p->s[item].max) {
        char name[16];
        sprintf(name, lbl_8034FEB0, item);
        if (!p->s[item].loaded) {
            p->s[item].count = CPersistentData_GetInt(gGame + 0x15c, name);
            p->s[item].loaded = 1;
        }
        if (p->s[item].count >= p->s[item].max) return;   // at the limit: no switch, no time/busy update (bge to the end)
        p->s[item].count++;
        fn_80055000(gGame + 0x15c, name, p->s[item].count);
    }
    if (!item) {
        fn_8005F40C(F(void*, gWorld, 0x388c));
    } else {
        fn_8005EF08(F(void*, gWorld, 0x388c), lbl_8039A420[item]);
        CEventDispatcher_Send(gEvents, 0x8013f, &item, 0, 0);
    }
    p->time = t;
    p->busy = busy;
}
