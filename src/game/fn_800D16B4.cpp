// ppcdiff-plain: off the kind switch is random; every steered run pins it// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=1,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=1,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=0,a1+0x874=1,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=1,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=1,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=1,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=2,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=2,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_ARGS=f1=0.75 PPC_POKE=a1+0x824=2,a1+0x874=0,0x803C5E8C=0x10,0x803C5E90=0xff,a1+0xa38=0x91800000,0x91800000=0x10,0x91800824=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1
#include "port/types.h"
#include "math/vec.h"
struct TypeId { S32 id, mask; };
struct Clock { char pad[0x20]; F32 time; };
struct Piece { GP(char) obj; GP(Piece) next; F32 time; };
struct M33 : Mtx33 {
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
struct Creature {
    S32 type;
    char p0[0x34 - 4];
    Vec3f pos;              // +0x34
    Mtx33 rot;              // +0x40
    Vec3f vel;              // +0x64
    char p1[0x824 - 0x70];
    S32 kind;               // +0x824
    char p2[0x874 - 0x828];
    S32 shield;             // +0x874
    char p3[0xa38 - 0x878];
    GP(Creature) attacker;  // +0xa38
    char p4[0xa78 - 0xa3c];
    GP(Piece) pieces;       // +0xa78
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    const Vec3f& Vel() const { return vel; }
    int Is(const TypeId& t) const { return (type & t.mask) == t.id; }
};
extern "C" {
extern TypeId lbl_803C5E8C[];
extern Clock lbl_803D525C;
extern char lbl_80405F88[4];             // random generator
Mtx33* fn_8020D210(Mtx33*, const Vec3f*, int, int, int);    // look-along matrix constructor
int fn_8023B99C(Creature*, const char*);             // bone by name
Vec3f fn_8023BE98(Creature*, int);                   // bone position
void fn_800D2EEC(Creature*, const char*, Vec3f*, Vec3f*);   // spawn a body part
void fn_800A09C4(char*, const char*);                // attach an effect
float fn_801CDFCC(char*, float, float);
}
static inline void SetYZX(Vec3f& v, float x, float y, float z) { v.y = y; v.z = z; v.x = x; }
#define RND(a, b) fn_801CDFCC(lbl_80405F88, (a), (b))
// One part at a bone; (X, Y, Z) is its impulse in the creature's frame, added to the creature's velocity.
#define PART(bone, name, flash, X, Y, Z) \
    pos = fn_8023BE98(s, fn_8023B99C(s, bone)); \
    ofs.x = 0.0f; ofs.y = 0.0f; ofs.z = 0.0f; \
    SetYZX(ofs, X, Y, Z); \
    ofs = ofs * s->Rot(); \
    ofs = ofs + s->Vel(); \
    fn_800D2EEC(s, name, &pos, &ofs); \
    s->pieces->time = lbl_803D525C.time + 1.5f; \
    fn_800A09C4(s->pieces->obj, flash)

// Tikimen break-up: throws the body parts of a dying creature from their bones, per kind. Kind 2 (shaman) and
// 1 (warrior) use fixed impulses and burning parts; kind 0 (grunt) is thrown away from the attacker with strength k.
extern "C" void fn_800D16B4(Creature* s, float k)
{
    PORT_TEMP0(Vec3f, pos);
    PORT_TEMP0(Vec3f, ofs);
    PORT_TEMP0(M33, M);     // frame looking away from the attacker
    if (s->attacker) {
        PORT_TEMP0(Vec3f, d);
        d = s->Pos() - s->attacker->Pos();
        fn_8020D210(&M, &d, 2, 1, 1);
    } else {
        M.SetIdentity();
    }
    switch (s->kind) {
    case 2:
        PART("head", "TikimenShaman_Head_A", "WoodyGruntFlame", 1.5f, 2.0f, -1.0f);
        PART("head", "TikimenShaman_Head_B", "WoodyGruntFlame", -1.5f, 2.0f, -1.5f);
        PART("head", "TikimenShaman_Head_C", "WoodyGruntFlame", -2.5f, 1.0f, -1.0f);
        PART("head", "TikimenShaman_Head_D", "WoodyGruntFlame", 2.5f, 1.0f, -1.0f);
        break;
    case 1:
        PART("spine1", "TikimenWarrior_Body_A", "ThwarkTossChargedUp", -1.0f, 6.0f, -5.0f);
        PART("spine1", "TikimenWarrior_Body_B", "ThwarkTossChargedUp", 3.0f, 4.0f, -5.0f);
        PART("spine1", "TikimenWarrior_Body_C", "ThwarkTossChargedUp", 3.0f, 6.0f, -5.5f);
        PART("footleft", "TikimenWarrior_FootLeft_a", "ThwarkTossChargedUp", 3.25f, 4.5f, -3.25f);
        PART("footleft", "TikimenWarrior_FootLeft_b", "ThwarkTossChargedUp", -3.25f, 4.5f, -3.25f);
        PART("footright", "TikimenWarrior_FootRight_a", "ThwarkTossChargedUp", -2.25f, 5.5f, -3.25f);
        PART("footright", "TikimenWarrior_FootRight_b", "ThwarkTossChargedUp", 2.25f, 5.5f, -3.25f);
        PART("handright", "TikimenWarrior_HandRight", "ThwarkTossChargedUp", -2.25f, 4.5f, -5.25f);
        PART("handleft", "TikimenWarrior_HandLeft", "ThwarkTossChargedUp", 2.25f, 4.5f, -5.25f);
        break;
    case 0:
        if (s->attacker && s->attacker->Is(lbl_803C5E8C[0]) && s->attacker->kind == 1) k = 1.5f;
        pos = fn_8023BE98(s, fn_8023B99C(s, "head"));
        ofs.Set(0.0f, k * 4.0f, k);
        ofs = ofs * M;
        fn_800D2EEC(s, "TikimenGrunt_Head", &pos, &ofs);
        s->pieces->time = lbl_803D525C.time + 1.5f;
        pos = fn_8023BE98(s, fn_8023B99C(s, "jaw"));
        ofs.Set(0.0f, k * 5.0f, k * 2.0f);
        ofs = ofs * M;
        fn_800D2EEC(s, "TikimenGrunt_Mouth", &pos, &ofs);
        s->pieces->time = lbl_803D525C.time + 2.0f;
        pos = fn_8023BE98(s, fn_8023B99C(s, "pelvis"));
        ofs.Set(0.0f, k * 3.0f, k);
        ofs.x = RND(-1.0f, 1.0f) * k;
        ofs = ofs * M;
        fn_800D2EEC(s, "TikimenGrunt_Pelvis", &pos, &ofs);
        s->pieces->time = lbl_803D525C.time + 2.0f;
        pos = fn_8023BE98(s, fn_8023B99C(s, "club"));
        ofs.x = 0.0f; ofs.y = k * 2.0f; ofs.z = 0.0f;
        ofs.x = RND(-1.0f, 1.0f) * k;
        ofs = ofs * M;
        fn_800D2EEC(s, "TikimenGrunt_Club", &pos, &ofs);
        s->pieces->time = lbl_803D525C.time + 1.5f;
        if (s->shield) {
            pos = fn_8023BE98(s, fn_8023B99C(s, "shield"));
            ofs.x = 0.0f; ofs.z = 0.0f; ofs.y = k * 4.0f;
            ofs.x = RND(-1.0f, 1.0f) * k;
            ofs.z = k * 0.5f;
            ofs = ofs * M;
            fn_800D2EEC(s, "TikimenGrunt_Shield", &pos, &ofs);
        }
        break;
    }
}
