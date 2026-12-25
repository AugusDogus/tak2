// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=-1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=-1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=9 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=7 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=1 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=2 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=8 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=4 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=-1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=5 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=-1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=4 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=3 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=5 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=6 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=9 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=9 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=7 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=3 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=-1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=6 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=-1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=5 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=0.001,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=6 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=4 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=3 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=2 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=8 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=6 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=4 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=-1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=9 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=8 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=5 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=4 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=-1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=2 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=0.001,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=1 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=1 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=9 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=5 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
#include "port/types.h"
#include "math/vec.h"
struct Character { char pad[0x34]; Vec3f pos; char pad40[0x60fc - 0x40]; S32 slot; char pad6100[0x294]; char anim[4]; };
struct Rider { GP(Character) c; };
struct Session { char pad[0xf4]; S32 character[4]; };   // character of each player slot
extern "C" {
extern char lbl_803D5340[];              // message hub
extern GP(Session) lbl_80404EDC;
void fn_80115880(Character*, float);     // change the player's health
int fn_801187FC(Character*, U16, int, int, int, int);   // start a move
int fn_8018E650(char*, const char*, ...);       // out a1=4   (sprintf)
char* fn_80190CB4(char*, const char*);    // in a1=4 out a1=4   (strcat)
char* fn_80190DEC(char*, const char*);    // out a1=4   (strcpy)
int fn_801C0C2C(const char*, Vec3f*, int, float, float);    // sound at a position
int fn_801C9E8C(char*, char*, int, float);      // play a named animation on the rider
void fn_801CA8D4(void*, int, int, void*);       // post a message
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
// Event on the float (raft; fl -> player at +0): optional damage (health change and message 0x200db with the amount
// in hundredths), an optional named event (sound at the player, the rider animation "<name>2" in its
// per-character form when the character has one, falling back to the plain one, and the effect of the same name),
// and an optional move for the player.
extern "C" void fn_80167D8C(Rider* fl, const char* name, int move, float damage)
{
    if ((int)(damage * 100.0f) > 0) {
        float loss = -damage;
        fn_80115880(fl->c, loss);
        fn_801CA8D4(lbl_803D5340, 0x200db, (int)(loss * 100.0f), fl->c);
    }
    if (name) {
        float rate = 1.0f;
        fn_801C0C2C(name, &fl->c->pos, 0, rate, 0.0f);
        int played = 0;
        PORT_TEMP0(char, plain[0x40]);
        PORT_TEMP0(char, own[0x40]);
        fn_80190DEC(plain, name);
        fn_80190CB4(plain, "2");
        switch (lbl_80404EDC->character[fl->c->slot]) {
        case 4: fn_8018E650(own, "jib_%s", plain); break;
        case 2: fn_8018E650(own, "jbv_%s", plain); break;
        case 8: fn_8018E650(own, "TLA_%s", plain); break;
        case 5: fn_8018E650(own, "flo_%s", plain); break;
        case 6: fn_8018E650(own, "fau_%s", plain); break;
        case 7: fn_8018E650(own, "dju_%s", plain); break;
        case 3: fn_8018E650(own, "loc_%s", plain); break;
        default: played = fn_801C9E8C(fl->c->anim, plain, 0, rate); break;
        }
        if (!played) {
            if (!fn_801C9E8C(fl->c->anim, own, 0, rate))
                fn_801C9E8C(fl->c->anim, plain, 0, rate);
        }
    }
    if (name) fn_8028D774(name, &fl->c->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (move != -1) fn_801187FC(fl->c, move, 1, 0, 0, 1);
}
