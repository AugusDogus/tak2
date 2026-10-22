#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern GP(char) lbl_80404EDC;               // front-end state (+0xac screen, +0xb4 unlock-all flag, +0x15c unlock set)
extern S32 lbl_80405C38;
extern F32 lbl_80405C34;
extern S32 lbl_803C64B4[];               // per-item selection counters
extern F32 lbl_8034CC2C[], lbl_8034CC30[], lbl_8034CC34[], lbl_8034CC38[], lbl_8034CC3C[], lbl_8034CC40[];
extern F32 lbl_8034CC44[], lbl_8034CC48[], lbl_8034CC4C[], lbl_8034CC50[], lbl_8034CC54[], lbl_8034CC58[];
extern F32 lbl_8034CC5C[], lbl_8034CC60[], lbl_8034CC64[], lbl_8034CC68[], lbl_8034CC6C[], lbl_8034CC70[];
extern F32 lbl_8034CC74[], lbl_8034CC78[], lbl_8034CC7C[], lbl_8034CC80[], lbl_8034CC84[], lbl_8034CC88[];
extern F64 lbl_8034CC90[];
extern F32 lbl_8034CC98[], lbl_8034CC9C[], lbl_8034CCA0[], lbl_8034CCA4[], lbl_8034CCA8[], lbl_8034CCAC[], lbl_8034CCB0[];
extern char lbl_8034C6A4[], lbl_8034C6B4[], lbl_8034C6C0[], lbl_8034C6CC[], lbl_8034C6D4[], lbl_8034C6DC[], lbl_8034C6EC[];
extern char lbl_8034C6FC[], lbl_8034C708[], lbl_8034C714[], lbl_8034C724[], lbl_8034C734[];
extern char lbl_8034C73C[], lbl_8034C764[], lbl_8034C78C[], lbl_8034C7AC[], lbl_8034C7D4[];
extern char lbl_8034C7F8[], lbl_8034C85C[];                    // locked text, shared tail text
extern char lbl_8034CC00[], lbl_8034CC14[], lbl_8034CC1C[], lbl_8034CC24[];
extern char lbl_8034BC4C[], lbl_8034BC5C[], lbl_8034BC64[], lbl_8034BC6C[], lbl_8034BC78[], lbl_8034BC80[], lbl_8034BC88[], lbl_8034BC90[], lbl_8034BC98[], lbl_8034BCA0[], lbl_8034BCAC[], lbl_8034BCB4[], lbl_8034BCBC[], lbl_8034BCC8[], lbl_8034BCD0[], lbl_8034BCDC[], lbl_8034BCE4[], lbl_8034BCF0[], lbl_8034BCF8[], lbl_8034BD04[], lbl_8034BD0C[], lbl_8034BD18[], lbl_8034BD20[], lbl_8034BD28[], lbl_8034BD30[], lbl_8034BD38[], lbl_8034BD44[], lbl_8034BD50[], lbl_8034C7E4[], lbl_8034C808[], lbl_8034C818[], lbl_8034C828[], lbl_8034C834[], lbl_8034C848[], lbl_8034C86C[], lbl_8034C884[], lbl_8034C898[], lbl_8034C8B0[], lbl_8034C8CC[], lbl_8034C8E8[], lbl_8034C8F8[], lbl_8034C908[], lbl_8034C914[], lbl_8034C924[], lbl_8034C938[], lbl_8034C948[], lbl_8034C954[], lbl_8034C970[], lbl_8034C984[], lbl_8034C990[], lbl_8034C9A0[], lbl_8034C9B4[], lbl_8034C9C4[], lbl_8034C9D8[], lbl_8034C9EC[], lbl_8034CA04[], lbl_8034CA18[], lbl_8034CA2C[], lbl_8034CA38[], lbl_8034CA54[], lbl_8034CA68[], lbl_8034CA74[], lbl_8034CA80[], lbl_8034CA90[], lbl_8034CAA0[], lbl_8034CAAC[], lbl_8034CAC4[], lbl_8034CAE0[], lbl_8034CAF4[], lbl_8034CB08[], lbl_8034CB1C[], lbl_8034CB30[], lbl_8034CB44[], lbl_8034CB58[], lbl_8034CB6C[], lbl_8034CB7C[], lbl_8034CB90[], lbl_8034CBA0[], lbl_8034CBAC[], lbl_8034CBB8[], lbl_8034CBC4[], lbl_8034CBDC[], lbl_8034CBE8[];
float fn_802D2388(void);                 // screen width
float fn_802D23D4(void);                 // screen height
float fn_802D4064(char*);                // widget height
float fn_802D405C(char*);                // widget width
void fn_802D259C(char*);                 // widget reset
void fn_802D24E4(char*, char*, int, int, int, int);   // widget from texture bank entry
void fn_802D3130(char*, float, float);   // size
void fn_802D309C(char*, float, float);   // scale
void fn_802D3024(char*, float, float);
void fn_802D3004(char*, float, float);   // position
void fn_802D30C8(char*, float, float);
void fn_802D30D4(char*);
void fn_802D31F4(char*, int);            // flags
void fn_802D3198(char*, float);
void fn_802D31A0(char*, float);
void fn_802D32EC(char*, float, float, float, float);   // colour
void fn_802D3EEC(char*, int);
void fn_802D2A60(char*);
void fn_802D3DB4(char*);
void fn_802D2620(char*);
void fn_802C7000(char*);
void fn_802C6DA8(char*, float, float);
void fn_802C722C(char*, int);
void* fn_80273AA0(char*, int, int);
void fn_802C8A1C(char*, int, char*, void*, int);
void fn_802C8A14(char*, int);
void fn_802C8E28(char*, int, float, float);
void fn_802C8BDC(char*, float, float, float);
void fn_802C8E6C(char*, int, float, float);
void fn_802C8C60(char*, int, float, float, float);
int fn_80054FD4(char*, char*);           // is the name in the unlock set
}

// Front-end screen with vptr at +8: vtable entry +0x28 returns the texture bank, +0x100 lays out, +0x108 sets
// a help text (string, id), +0x110 redraws, +0x158 / +0x40 other updates.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
#define S_CALL(o, d) VFN(void, (char*), o, 8, d)(VTHIS(o, 8, d))
#define S_BANK(o) VFN(char*, (char*), o, 8, 0x28)(VTHIS(o, 8, 0x28))
#define S_TEXT(o, t, id) VFN(void, (char*, const char*, int), o, 8, 0x108)(VTHIS(o, 8, 0x108), t, id)

// A selectable item: the "locked" text unless the name is unlocked or everything is unlocked.
#define LOCKED(key) (!fn_80054FD4(lbl_80404EDC + 0x15c, key) && F(S32, lbl_80404EDC, 0xb4) == 0)
#define ITEM(key, text, id) \
    if (LOCKED(key)) S_TEXT(s, lbl_8034C7F8, 0x17a); else S_TEXT(s, text, id)
#define FINAL(text, id) S_TEXT(s, text, id)

// ppcdiff-plain: off screen ids outside 0..13 take the default case, where the original passes an uninitialised register (t0) as the help text
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=0,0x928000c8=0,0x92034e54=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=1,0x928000c8=0,0x92034e54=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=0,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=0,0x928000c8=1,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=1,0x928000c8=1,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=1,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=2,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=2,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=2,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=2,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=2,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=3,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=3,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=3,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=3,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=3,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=4,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=4,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=4,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=4,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=4,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=5,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=5,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=5,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=5,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=5,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=6,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=6,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=6,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=6,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=6,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=7,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=7,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=7,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=7,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=7,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=8,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=8,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=8,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=8,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=8,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=9,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=9,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=9,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=9,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=9,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=10,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=10,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=10,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=10,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=10,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=11,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=11,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=11,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=11,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=11,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=12,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=12,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=12,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=12,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=12,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=13,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=13,0x928000b4=1,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=13,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=0/1/1/0/1/0/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=13,0x928000b4=0,0x928000c8=0,0x92034e54=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RETSEQ=fn_80054FD4=1/0/0/1/0/1/1/0 PPC_POKE=0x80404EDC=0x92800000,0x928000ac=13,0x928000b4=0,0x928000c8=0,0x92034e54=1
// Build the front-end menu screen for the current screen id (lbl_80404EDC +0xac): sets up the
// header/sprite widgets, then the per-screen item help texts (locked items show a lock text).
extern "C" void fn_8003EA88(char* p) {
    char* s = p;
    float k = lbl_8034CC2C[0];
    lbl_80405C38 = 0;
    lbl_80405C34 = k;
    char* hdr = p + 0x10;
    float f31 = fn_802D2388() * k;
    float h = fn_802D23D4() * k;
    fn_802D3130(hdr, f31, h);
    fn_802D309C(hdr, k, k);
    fn_802D3024(hdr, k, k);
    S_CALL(s, 0x100);
    if (F(S32, lbl_80404EDC, 0xac) == 0) {
        char* base = p + 0x30000;
        fn_802D259C(base + 0x49b8);
        char* W0 = base + 0x44e4;
        fn_802D259C(base + 0x4b54);
        char* W1 = base + 0x4680;
        char* W2 = base + 0x481c;
        char* W5 = base + 0x4cf0;
        fn_802D24E4(W0, S_BANK(s), 0, 0, 1, 1);
        float wh = fn_802D4064(W0);
        float ww = fn_802D405C(W0);
        float f28 = fn_802D23D4() / wh;
        float f29 = fn_802D2388() * k / ww;
        float sw = fn_802D2388() * k;
        fn_802D3130(W0, sw, fn_802D23D4());
        fn_802D24E4(W1, S_BANK(s), 1, 0, 1, 1);
        float sw1 = fn_802D2388() * k;
        fn_802D3130(W1, sw1, fn_802D23D4());
        fn_802D3004(W1, fn_802D2388() * k, lbl_8034CC30[0]);
        fn_802D24E4(W2, S_BANK(s), 2, 0, 1, 1);
        fn_802D31F4(W2, 0x3000);
        fn_802D309C(W2, k, k);
        float x2 = fn_802D2388() * k + lbl_8034CC34[0];
        fn_802D3004(W2, x2, fn_802D23D4() * k - lbl_8034CC38[0]);
        fn_802D30C8(W2, lbl_8034CC3C[0], lbl_8034CC3C[0]);
        fn_802D24E4(W5, S_BANK(s), 0xc, 0, 1, 1);
        fn_802D31F4(W5, 0x3000);
        fn_802D309C(W5, k, k);
        float x5 = fn_802D2388() * k + lbl_8034CC40[0];
        fn_802D3004(W5, x5, fn_802D23D4() * k - lbl_8034CC44[0]);
        float w5 = fn_802D405C(W5) * f29;
        fn_802D3198(W5, w5 + w5);
        float h5 = fn_802D4064(W5) / f28;
        fn_802D31A0(W5, h5 + h5);
        if (F(S32, base, 0x4e54) == 0) fn_802D3EEC(W5, 0);
        fn_802C7000(F(GP(char), base, 0x4e54));
        fn_802C6DA8(F(GP(char), base, 0x4e54), lbl_8034CC30[0], lbl_8034CC48[0]);
        fn_802C6DA8(F(GP(char), base, 0x4e54), lbl_8034CC4C[0], lbl_8034CC50[0]);
        fn_802C722C(F(GP(char), base, 0x4e54), 1);
        float one = lbl_8034CC54[0];
        fn_802D32EC(W5, one, one, one, one);
        fn_802D2A60(W0);
        fn_802D2A60(W1);
        fn_802D2A60(W2);
        fn_802D2A60(W5);
        fn_802D3DB4(W0);
        fn_802D3DB4(W1);
        fn_802D3DB4(W2);
        fn_802D3DB4(W5);
    } else {
        char* base = p + 0x30000;
        char* W0 = base + 0x44e4;
        fn_802D259C(base + 0x481c);
        char* W1 = base + 0x4680;
        fn_802D259C(base + 0x4cf0);
        char* W3 = base + 0x49b8;
        char* W4 = base + 0x4b54;
        fn_802D24E4(W0, S_BANK(s), 0xa, 0, 1, 1);
        fn_802D4064(W0);
        fn_802D405C(W0);
        fn_802D23D4();
        fn_802D2388();
        float sw = fn_802D2388() * k;
        fn_802D3130(W0, sw, fn_802D23D4());
        fn_802D24E4(W1, S_BANK(s), 0xb, 0, 1, 1);
        float sw1 = fn_802D2388() * k;
        fn_802D3130(W1, sw1, fn_802D23D4());
        fn_802D3004(W1, fn_802D2388() * k, lbl_8034CC30[0]);
        fn_802D24E4(W3, S_BANK(s), 9, 0, 1, 1);
        fn_802D31F4(W3, 0x3000);
        fn_802D309C(W3, k, k);
        float t3 = fn_802D2388();
        float f30 = lbl_8034CC58[0];
        float x3 = t3 * f30;
        fn_802D3004(W3, x3, fn_802D23D4() * lbl_8034CC5C[0]);
        fn_802D30D4(W3);
        fn_802D24E4(W4, S_BANK(s), 0x12345678, 0, 1, 1);
        fn_802D31F4(W4, -1);
        fn_802D309C(W4, k, k);
        fn_802D32EC(W4, lbl_8034CC60[0], lbl_8034CC64[0], lbl_8034CC68[0], lbl_8034CC6C[0]);
        float x4 = fn_802D2388() * f30;
        fn_802D3004(W4, x4, fn_802D23D4() * lbl_8034CC70[0]);
        float sw4 = fn_802D2388() * lbl_8034CC74[0];
        fn_802D3130(W4, sw4, fn_802D23D4() * lbl_8034CC78[0]);
        fn_802D2A60(W0);
        fn_802D2A60(W1);
        fn_802D2A60(W3);
        fn_802D2A60(W4);
        fn_802D3DB4(W0);
        fn_802D3DB4(W1);
        fn_802D3DB4(W3);
        fn_802D3DB4(W4);
    }
    lbl_803C64B4[3] = -1;
    lbl_803C64B4[2] = -1;
    char* dflt = lbl_8034C6A4;
    char* t0 = 0;
    if (F(S32, lbl_80404EDC, 0xac) == 0) {
        lbl_803C64B4[7] = 0x2a;
        t0 = lbl_8034C6B4;
    }
    switch (F(S32, lbl_80404EDC, 0xac)) {
    case 0:
    default:            // screen 0 (and anything above 0xd)
        S_TEXT(s, dflt, 0x100);
        S_TEXT(s, lbl_8034C6C0, 0x101);
        S_TEXT(s, lbl_8034C6CC, 0x10d);
        S_TEXT(s, t0, 0x15d);
        FINAL(lbl_8034C6D4, 0x12d);
        break;
    case 1:
        if (F(S32, lbl_80404EDC, 0xc8) != 0) {
            S_TEXT(s, lbl_8034C6DC, 0x15b);
            FINAL(lbl_8034C6EC, 0x15c);
        } else {
            S_TEXT(s, lbl_8034C6FC, 0x170);
            S_TEXT(s, lbl_8034C708, 0x171);
            S_TEXT(s, lbl_8034C714, 0x172);
            S_TEXT(s, lbl_8034C724, 0x173);
            FINAL(lbl_8034C734, 0x135);
        }
        break;
    case 2:
        S_TEXT(s, lbl_8034C73C, 0x124);
        S_TEXT(s, lbl_8034C764, 0x125);
        S_TEXT(s, lbl_8034C78C, 0x126);
        S_TEXT(s, lbl_8034C7AC, 0x122);
        FINAL(lbl_8034C7D4, 0x123);
        break;
    case 3:
        ITEM(lbl_8034C7E4, lbl_8034C808, 0x175);
        ITEM(lbl_8034BC4C, lbl_8034C818, 0x175);
        ITEM(lbl_8034C828, lbl_8034C834, 0x175);
        ITEM(lbl_8034BC5C, lbl_8034C848, 0x175);
        FINAL(lbl_8034C85C, 0x174);
        break;
    case 4:
        ITEM(lbl_8034BC64, lbl_8034C86C, 0x175);
        ITEM(lbl_8034BC6C, lbl_8034C884, 0x175);
        ITEM(lbl_8034BC78, lbl_8034C898, 0x175);
        ITEM(lbl_8034BC80, lbl_8034C8B0, 0x175);
        FINAL(lbl_8034C85C, 0x174);
        break;
    case 5:
        ITEM(lbl_8034BC88, lbl_8034C8CC, 0x175);
        ITEM(lbl_8034BC90, lbl_8034C8E8, 0x175);
        ITEM(lbl_8034BC98, lbl_8034C8F8, 0x175);
        ITEM(lbl_8034BCA0, lbl_8034C908, 0x175);
        FINAL(lbl_8034C85C, 0x174);
        break;
    case 6:
        ITEM(lbl_8034BCAC, lbl_8034C914, 0x175);
        ITEM(lbl_8034BCB4, lbl_8034C924, 0x175);
        ITEM(lbl_8034BCBC, lbl_8034C938, 0x175);
        ITEM(lbl_8034BCC8, lbl_8034C948, 0x175);
        FINAL(lbl_8034C85C, 0x174);
        break;
    case 7:
        ITEM(lbl_8034BCD0, lbl_8034C954, 0x175);
        ITEM(lbl_8034BCDC, lbl_8034C970, 0x175);
        ITEM(lbl_8034BCE4, lbl_8034C984, 0x175);
        ITEM(lbl_8034BCF0, lbl_8034C990, 0x175);
        FINAL(lbl_8034C85C, 0x174);
        break;
    case 8:
        ITEM(lbl_8034BCF8, lbl_8034C9A0, 0x175);
        ITEM(lbl_8034BD04, lbl_8034C9B4, 0x175);
        ITEM(lbl_8034BD0C, lbl_8034C9C4, 0x175);
        ITEM(lbl_8034BD18, lbl_8034C9D8, 0x175);
        FINAL(lbl_8034C85C, 0x174);
        break;
    case 9:
        ITEM(lbl_8034BD20, lbl_8034C9EC, 0x175);
        ITEM(lbl_8034BD28, lbl_8034CA04, 0x175);
        ITEM(lbl_8034BD30, lbl_8034CA18, 0x175);
        ITEM(lbl_8034BD38, lbl_8034CA2C, 0x175);
        FINAL(lbl_8034C85C, 0x174);
        break;
    case 10:
        ITEM(lbl_8034BD44, lbl_8034CA38, 0x175);
        ITEM(lbl_8034BD50, lbl_8034CA54, 0x175);
        if (LOCKED(lbl_8034CA68)) FINAL(lbl_8034C7F8, 0x17a); else FINAL(lbl_8034CA74, 0x175);
        break;
    case 11:
        S_TEXT(s, lbl_8034CA80, 0x176);
        ITEM(lbl_8034CA90, lbl_8034CAA0, 0x176);
        ITEM(lbl_8034CAAC, lbl_8034CAC4, 0x176);
        if (LOCKED(lbl_8034CAE0)) FINAL(lbl_8034C7F8, 0x17a); else FINAL(lbl_8034CAF4, 0x176);
        break;
    case 12:
        if (LOCKED(lbl_8034CAE0)) {
            S_TEXT(s, lbl_8034C7F8, 0x17a);
            S_TEXT(s, lbl_8034C7F8, 0x17a);
            S_TEXT(s, lbl_8034C7F8, 0x17a);
            FINAL(lbl_8034C7F8, 0x17a);
        } else {
            S_TEXT(s, lbl_8034CB08, 0x176);
            S_TEXT(s, lbl_8034CB1C, 0x176);
            S_TEXT(s, lbl_8034CB30, 0x176);
            FINAL(lbl_8034CB44, 0x176);
        }
        break;
    case 13:
        ITEM(lbl_8034CB58, lbl_8034CB6C, 0x12e);
        ITEM(lbl_8034CB7C, lbl_8034CB90, 0x17b);
        ITEM(lbl_8034CBA0, lbl_8034CBAC, 0x177);
        ITEM(lbl_8034CBB8, lbl_8034CBC4, 0x178);
        if (LOCKED(lbl_8034CBDC)) FINAL(lbl_8034C7F8, 0x17a); else S_TEXT(s, lbl_8034CBE8, 0x179);
        break;
    }
    S_CALL(s, 0x158);
    S_CALL(s, 0x40);
    F(S32, p, 0xc) = 3;
    void* sprite = fn_80273AA0(lbl_8034CC00, 0, 0);
    char* W6 = p + 0x1b8;
    fn_802D2620(W6);
    fn_802D24E4(W6, S_BANK(s), 0x12345678, 0, 1, 1);
    fn_802D3130(W6, fn_802D2388(), lbl_8034CC7C[0]);
    fn_802D309C(W6, lbl_8034CC2C[0], lbl_8034CC2C[0]);
    float x6 = fn_802D2388() * lbl_8034CC2C[0];
    fn_802D3004(W6, x6, fn_802D23D4() - lbl_8034CC80[0]);
    float z = lbl_8034CC30[0];
    fn_802D32EC(W6, z, z, z, z);
    fn_802C8A1C(W6, 0, lbl_8034CC14, sprite, 0x12);
    fn_802C8A1C(W6, 1, lbl_8034CC1C, sprite, 0x17);
    if (F(S32, lbl_80404EDC, 0xac) == 0) {
        fn_802C8A14(W6, 0);
        fn_802C8E28(W6, 0, lbl_8034CC84[0], lbl_8034CC30[0]);
        fn_802C8E28(W6, 1, lbl_8034CC88[0], lbl_8034CC30[0]);
    } else {
        fn_802C8A1C(W6, 2, lbl_8034CC24, sprite, 0x18);
        fn_802C8A14(W6, 1);
        for (int i = 0; i <= 2; i++) {
            float a = fn_802D2388() * ((float)i * lbl_8034CC98[0] + lbl_8034CC9C[0]);
            if (i == 0) fn_802C8E28(W6, 0, a, lbl_8034CCA0[0]);
            else fn_802C8E28(W6, i, a, lbl_8034CCA4[0]);
        }
    }
    fn_802C8BDC(W6, lbl_8034CCA8[0], lbl_8034CCAC[0], lbl_8034CC2C[0]);
    fn_802C8E6C(W6, 0, lbl_8034CC74[0], lbl_8034CC74[0]);
    fn_802C8C60(W6, 0, lbl_8034CCB0[0], lbl_8034CCAC[0], lbl_8034CC2C[0]);
    S_CALL(s, 0x110);
}
