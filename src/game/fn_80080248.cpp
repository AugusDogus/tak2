#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3i { int x, y, z; };
struct State { int d[15]; };
struct Rec { float t0, t1, t2; V3i prev; int pad18[2]; int owner; int pad24; int carrier; State st; float floor;
    unsigned dead : 1; unsigned hit : 1; unsigned moving : 1; unsigned landed : 1; };
struct Kind { char pad[0x48]; virtual void v0(); virtual int Mode(); };
extern "C" {
extern char* lbl_8040594C;
extern char* lbl_80404F64;
int fn_800846A0(char*, char*, int);
char* fn_802A5D44(int);
int fn_802E82E0(char*, int, char*, char*, int, int, int, float, float, float, float, float, float, float);
void fn_802E8454(char*, int, float);
int fn_80293088(int, char*, char*, int, int, int, int, int, int);
void fn_8008020C(char*);
}
// Save (save != 0) or restore the projectile state record; restoring relinks owner/carrier by id
// and rebuilds the definition, shadow and model (owns its literals).
extern "C" void fn_80080248(char* o, char* buf, int save)
{
    buf += fn_800846A0(o, buf, save);
    Rec* r = (Rec*)buf;
    if (save) {
        r->t0 = F(float, o, 0x360);
        r->t1 = F(float, o, 0x364);
        r->t2 = F(float, o, 0x368);
        r->prev = F(V3i, o, 0x3b8);
        r->carrier = 0;
        r->owner = 0;
        r->st = F(State, o, 0x378);
        r->floor = F(float, o, 0x41c);
        r->dead = F(int, o, 0x44c);
        r->hit = F(int, o, 0x450);
        r->moving = F(int, o, 0x454);
        r->landed = F(int, o, 0x458);
        if (F(char*, o, 0x374)) r->owner = F(int, F(char*, o, 0x374), 0x108);
        if (F(char*, o, 0x3c4)) r->carrier = F(int, F(char*, o, 0x3c4), 0x108);
    } else {
        F(float, o, 0x360) = r->t0;
        F(float, o, 0x364) = r->t1;
        F(float, o, 0x368) = r->t2;
        F(V3i, o, 0x3b8) = r->prev;
        F(State, o, 0x378) = r->st;
        F(float, o, 0x41c) = r->floor;
        F(int, o, 0x44c) = r->dead;
        F(int, o, 0x450) = r->hit;
        F(int, o, 0x454) = r->moving;
        F(char*, o, 0x374) = 0;
        F(char*, o, 0x3c4) = 0;
        F(int, o, 0x458) = r->landed;
        if (r->owner) F(char*, o, 0x374) = fn_802A5D44(r->owner);
        F(char*, o, 0x28) = F(char*, o, 0x374);
        if (r->carrier) F(char*, o, 0x3c4) = fn_802A5D44(r->carrier);
        Kind* k = *F(Kind**, o, 0x34c);
        char* d = 0;
        if (k->Mode() == 1) d = (char*)k + 0x78;
        F(int, o, 0x3b4) = 0;
        F(char*, o, 0x36c) = d;
        F(int, o, 0x370) = 0;
        if (F(float, d, 0x10) != 0.0f) {
            float rad = F(float, F(char*, k, 4), 0x10) + F(float, F(char*, k, 4), 0x10);
            F(int, o, 0x3b4) = fn_802E82E0(lbl_8040594C, F(int, lbl_80404F64, 0x1be8), o + 0x34, o + 0x40,
                0, 0, 0, rad, rad, 5.0f, 20.0f, 25.0f, 0.0f, 0.06f);
            fn_802E8454(lbl_8040594C, F(int, o, 0x3b4), 0.8f);
        }
        if (F(int, F(char*, o, 0x36c), 0x20))
            F(int, o, 0x370) = fn_80293088(F(int, F(char*, o, 0x36c), 0x20), o + 0x34, o + 0x64, 0, 0, 0, 0, 0, -1);
    }
    fn_8008020C(o);
}
