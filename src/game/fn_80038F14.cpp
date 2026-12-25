#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern GP(char) gWorld;               // game globals (+0x3dc players, +0x3e4 count)
extern GP(char) gActorMgr;               // object list owner (+0x2c head, node +0 object, +0x14 next)
extern char lbl_8034BA98[];              // "tak"
extern char lbl_8034BB90[];              // ""
extern char lbl_8034BBB4[];
extern char lbl_8034BBBC[];              // "%s%s" style format
extern F32 lbl_8034BBD0[];             // 0.0
extern char lbl_803D613C[];
extern char gEvents[];              // message dispatcher
extern U32 kClass_Simple[];          // {id, mask} object type tests
extern U32 kClass_Floater[];
int fn_800384C4(char*, int);             // peek a token of the given kind
int fn_80038374(char*, int, int, int);   // read next token of the given kind
char* strncpy(char*, const char*, int);   // strncpy
int strcasecmp(const char*, const char*);    // strcmp
char* strcpy(char*, const char*);        // strcpy
void* memset(void*, int, ...);
int sprintf(char*, const char*, ...);     // sprintf
char* fn_80099780(char*, char*, char*, char*, char*, int, float);   // create an object by names
char* fn_801D5A28(const char*);               // object by name
void fn_8023B708(char*, char*, char*, int, int, int);
void fn_8020B538(char*, float, float);
void fn_8020B614(char*, float);
void fn_8020B5C8(char*, int);
void Instance__SetHolographic(void*, int);
void fn_80207E18(char*);
void CEventDispatcher_SendTo(char*, int, int, int, char*);
void fn_8026F95C(void*, int, int);
void fn_80252418(char*);
void CSimple_UpdateCollisionMask(char*);
void fn_801E3D78(char*, int);
void fn_8023C384(char*, int);
int fn_8028AC10(void);
}

struct PGlobals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
static inline char* Player(unsigned i) { return ((PGlobals*)gWorld)->Get(i); }

// Objects with their vptr at +0x30: vtable entry 0x60 takes a flag (enable), entry 0x1b8 returns a flag.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(char*, o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(char*, o, vo), (d) + 4)

static inline int Contains(char* n, char* obj) {
    if (n) do {
        if (obj == F(GP(char), n, 0)) return 1;
        n = F(GP(char), n, 0x14);
    } while (n);
    return 0;
}

// Is the flag set for the token just peeked? (peek consumed a keyword, +0x1a0 is its value)
#define OPT(k) (fn_800384C4(p, k) && F(S32, p, 0x1a0))

// Command: name an object (spawn it, or take "tak"/an existing one) and apply options.
// Returns the object, 0 on a parse error.
extern "C" char* fn_80038F14(char* p) {
    PORT_TEMP0(char, name[32]);
    PORT_TEMP0(char, a[100]);
    PORT_TEMP0(char, b[100]);
    char* obj;
    strncpy(name, p + 0x1a8, 0x20);
    name[31] = 0;
    if (!strcasecmp(name, lbl_8034BA98)) {
        char* tak = Player(0);
        F(S32, F(GP(char), tak, 0x410), 8) = 1;
        obj = tak;
        if (OPT(0x30)) F(U32, p, 0x130) |= 0x10000;
        if (OPT(0x2d)) F(U32, p, 0x130) |= 0x400000;
        if (OPT(0x2e)) F(U32, p, 0x130) |= 0x800000;
        if (OPT(0x2f)) F(U32, p, 0x130) |= 0x1000000;
    } else {
        if (!fn_80038374(p, 0xe, -1, -1)) return 0;
        if (F(S32, p, 0x1a0) == 1) {
            if (!fn_80038374(p, 0xf, -1, -1)) return 0;
            strcpy(a, p + 0x1a8);
            if (!fn_80038374(p, 0x10, -1, -1)) return 0;
            strcpy(b, p + 0x1a8);
            char c[100] = "";
            if (fn_800384C4(p, 0x34)) strcpy(c, p + 0x1a8);
            obj = fn_80099780(a, b, c, lbl_8034BB90, lbl_803D613C, -1, lbl_8034BBD0[0]);
            if (obj) {
                strcpy(F(GP(char), F(GP(char), obj, 0x80), 0x94) + 0x20, name);
                VFN(void, (char*, int), obj, 0x30, 0x60)(VTHIS(obj, 0x30, 0x60), 1);
                if (F(S32, F(GP(char), obj, 0x80), 0xc) != 0 && strcasecmp(a, lbl_8034BBB4)) {
                    PORT_TEMP0(char, buf[200]);
                    sprintf(buf, lbl_8034BBBC, a, a);
                    fn_8023B708(obj, buf, lbl_8034BB90, 0xffff, 0, 0xffff);
                }
                char* o = F(GP(char), obj, 0x80);
                if (F(U16, F(GP(char), o, 0x78), 2) & 0x100) F(U16, o, 0x9a) |= 7;
            }
            if (OPT(0x29)) {
                fn_80038374(p, 0x2a, -1, -1);
                if (obj) {
                    float f = F(F32, p, 0x1a4);
                    fn_8020B538(obj, f, f);
                }
                fn_80038374(p, 0x2b, -1, -1);
                if (obj) {
                    fn_8020B614(obj, F(F32, p, 0x1a4));
                    fn_8020B5C8(obj, 1);
                }
            }
            if (fn_800384C4(p, 0x32) && obj && F(S32, p, 0x1a0)) F(U16, F(GP(char), obj, 0x80), 2) |= 8;
            if (fn_800384C4(p, 0x36) && obj && F(S32, p, 0x1a0)) F(U8, F(GP(char), obj, 0x80), 1) |= 0x80;
            F(U32, p, 0x130) |= 0x10;
        } else {
            obj = fn_801D5A28(name);
            if (OPT(0x28)) F(U32, p, 0x130) |= 0x4000;
            if (OPT(0x30)) F(U32, p, 0x130) |= 0x10000;
        }
        if (fn_800384C4(p, 0x31) && obj && F(S32, p, 0x1a0)) Instance__SetHolographic(F(GP(char), obj, 0x80), 1);
        if (fn_800384C4(p, 0x37)) {
            if (!obj) return 0;
            float f = F(F32, p, 0x1a4);
            if (f != lbl_8034BBD0[0]) {
                F(F32, obj, 0x3a0) = f;
                fn_80207E18(obj);
                F(S32, p, 0x210) = 1;
            }
        }
    }
    if (!obj) return 0;
    CEventDispatcher_SendTo(gEvents, 0x30094, 0, 0, obj);
    fn_8026F95C(F(GP(char), obj, 0x80), 1, -1);
    if ((F(U32, F(GP(char), p, 8), 0x4c) ^ 0x8000000) & 0x8000000) {
        int found = Contains(F(GP(char), gActorMgr, 0x2c), obj);
        if (found) {
            F(U32, p, 0x130) |= 0x40;
            fn_80252418(obj);
        }
    }
    if ((F(U32, obj, 0) & kClass_Simple[1]) == kClass_Simple[0]) {
        if (F(S32, obj, 0x250)) F(U32, p, 0x130) |= 0x80;
        F(S32, obj, 0x250) = 1;
        F(S32, obj, 0x24c) = 1;
        CSimple_UpdateCollisionMask(obj);
        if ((F(U32, obj, 0) & kClass_Floater[1]) == kClass_Floater[0]) {
            if (VFN(int, (char*), obj, 0x30, 0x1b8)(VTHIS(obj, 0x30, 0x1b8))) F(U32, p, 0x130) |= 0x20;
            fn_801E3D78(obj, 1);
        }
    }
    F(S32, p, 0x118) = F(S32, obj, 0xb0);
    if (F(U32, F(GP(char), p, 8), 0x4c) & 0x1000000) {
        fn_8023C384(obj, 0);
    } else {
        F(S32, obj, 0xd8) = fn_8028AC10();
        fn_8023C384(obj, 1);
    }
    return obj;
}
