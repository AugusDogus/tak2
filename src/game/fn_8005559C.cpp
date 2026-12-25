// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_ARGS=a2=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Slot { unsigned char count, max; char p2[2]; int loaded; float t; };
struct Mode { char p[0x4c]; unsigned hi : 20; unsigned paused : 1; unsigned lo : 11; int Paused() { return paused; } };
struct Level { int pad; int id; };
struct Game { char p[0x3a0]; Level* level; };
struct Stats { Slot s[0x43]; int cur; float time; int busy; };
extern "C" {
extern char* lbl_80404EDC;              // HUD
extern Game* lbl_80404F64;              // game globals
extern int lbl_8039A420[];
extern char lbl_803D5340[];
extern char lbl_8034FEB0[];             // item counter name format
int fn_8018E650(char*, const char*, ...);   // sprintf
unsigned int fn_80054FD4(void*, const char*);   // flag word by name
void fn_80055000(void*, const char*, unsigned int);   // store a flag word by name
void fn_8005F40C(void*);
void fn_8005EF08(void*, int);
void fn_801CA6EC(void*, int, void*, int, int);
}

// Select item `item` for time t (falls back to none when its slot is empty), counting how
// often each item was used.
extern "C" void fn_8005559C(Stats* p, int item, float t, int busy) {
    int lvl = lbl_80404F64->level->id;
    if (lvl == 0x34 || lvl == -1) return;
    if (p->busy) return;
    if (F(Mode*, lbl_80404EDC, 0x54a0)->Paused()) return;
    if (p->s[item].t > 0.0f) item = 0;
    if (item == p->cur) return;
    p->cur = item;
    if (p->s[item].max) {
        char name[16];
        fn_8018E650(name, lbl_8034FEB0, item);
        if (!p->s[item].loaded) {
            p->s[item].count = fn_80054FD4(lbl_80404EDC + 0x15c, name);
            p->s[item].loaded = 1;
        }
        if (p->s[item].count >= p->s[item].max) return;   // at the limit: no switch, no time/busy update (bge to the end)
        p->s[item].count++;
        fn_80055000(lbl_80404EDC + 0x15c, name, p->s[item].count);
    }
    if (!item) {
        fn_8005F40C(F(void*, lbl_80404F64, 0x388c));
    } else {
        fn_8005EF08(F(void*, lbl_80404F64, 0x388c), lbl_8039A420[item]);
        fn_801CA6EC(lbl_803D5340, 0x8013f, &item, 0, 0);
    }
    p->time = t;
    p->busy = busy;
}
