// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0,fn_802AF10C=0 PPC_VRET=1 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000
// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0,fn_802AF10C=0 PPC_VRET=1 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000,a1+0xc=0x85000000,0x85000034=0x86000000,0x860000d8=0x87000000,0x870000c8=0x05000000,0x85000068=0x86000000,0x8500009c=0x86000000
// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0 PPC_VRET=1 PPC_SEEDSTUB=1 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000,a1+0xc=0x85000000,0x85000034=0x86000000,0x860000d8=0x87000000,0x870000c8=0x05000000,0x85000068=0x86000000,0x8500009c=0x86000000,a1+0x3c=0x84000000,0x84000008=0,0x84000074=0,0x840000e0=0,0x8400014c=0
// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0,fn_802AF10C=1 PPC_VRET=1 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000,a1+0xc=0x85000000,0x85000034=0x86000000,0x860000d8=0x87000000,0x870000c8=0x05000000,0x85000068=0x86000000,0x8500009c=0x86000000,a1+0x3c=0x84000000,0x84000008=0,0x84000074=0,0x840000e0=0,0x8400014c=0
// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0,fn_802AF10C=1 PPC_VRET=1 PPC_SEEDSTUB=1 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000,a1+0xc=0x85000000,0x85000034=0x86000000,0x860000d8=0x87000000,0x870000c8=0x05000000,0x85000068=0x86000000,0x8500009c=0x86000000
// ppcdiff-run: PPC_RET=fn_8023E828=1,fn_80190EDC=0,fn_80190E70=0,fn_802AF10C=1 PPC_VRET=0 PPC_POKE=0x8100000C=0,a2+0xc=0x81000000,0x81000000=0x00030000,0x81000010=0x82000000,0x820000d8=0x83000000,0x820001b8=0x83000000,0x82000298=0x83000000,0x830000b0=0x21000000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "game/vtab.h"
struct BoneDesc { char pad[0xb0]; char name[0x18]; U8 group; };
struct Bone { char pad[0xd8]; GP(BoneDesc) desc; char pad2[4]; };
struct BoneTable { U16 count; char pad[0xe]; GP(Bone) bones; };
struct Skeleton { char pad[0xc]; GP(BoneTable) table; char p10[4]; };
struct Joint { GP(Bone) bone; char pad[0x30]; };
struct Link { S32 f0; S32 flags; GP(Bone) control; char pad[0x60]; };
struct ChainBase {
    S32 f0;
    GP(char) name;
    S32 f8;
    GP(Joint) joints;
    char pad[0x24];
    virtual void a0();
    virtual int Fail();
    virtual int Alloc(int n);
    virtual int SetBone(int i, Bone* b);
    virtual int Finish(Skeleton* s, char* p);
};
struct Chain : ChainBase {
    S32 f38;
    GP(Link) links;
    char pad2[0x188 - 0x40];
    S32 f188;
};
extern "C" {
extern const S32 lbl_80407054, lbl_80407058;   // control flags
int fn_8023E828(Chain*, char*);
int fn_80190E70(const char*);
int fn_80190EDC(const char*, const char*, int);
int fn_8018E650(char*, const char*, ...);
int fn_802AF10C(BoneTable*, GP(Bone)*, char*);
}
// Builds the chain from the skeleton's bones called "<name>!<i>" and their optional control bones.
extern "C" int fn_8023A238(Chain* o, Skeleton* skel, char* name)
{
    char buf[0x18];
    char msg[0x100];
    PORT_TEMP0(GP(Bone), bone);
    if (!fn_8023E828(o, name)) return o->Fail();
    BoneTable* table = skel->table;
    int n = 1;
    bone = table->bones;
    int len = fn_80190E70(name);
    int i;
    for (i = 0; i < table->count; i++) {
        if (fn_80190EDC(bone->desc->name, name, len) == 0 && bone->desc->name[len] == '!') n++;
        bone++;
    }
    if (!o->Alloc(n)) return o->Fail();
    for (i = 1; i < n; i++) {
        fn_8018E650(buf, "%s!%d", (char*)o->name, i);
        fn_802AF10C(table, &bone, buf);
        if (!o->SetBone(i, bone)) return o->Fail();
        fn_8018E650(buf, "%s#%d", (char*)o->name, i);
        if (fn_802AF10C(table, &o->links[i].control, buf)) o->links[i].flags = lbl_80407058;
        fn_8018E650(buf, "%s@%d", (char*)o->name, i);
        if (fn_802AF10C(table, &bone, buf)) {
            if (o->links[i].control != 0) {
                fn_8018E650(msg, "Overspecified chain control bone for %s!%d\n", (char*)o->name, i);
                fn_8018E650(msg, "    by including both bones %s#%d and %s@%d\n", (char*)o->name, i, (char*)o->name, i);
                return o->Fail();
            }
            o->links[i].control = bone;
            o->links[i].flags = lbl_80407054;
        }
        fn_8018E650(buf, "%s&%d", (char*)o->name, i);
        if (fn_802AF10C(table, &bone, buf)) {
            if (o->links[i].control != 0) {
                fn_8018E650(msg, "Overspecified chain control bone for %s!%d\n", (char*)o->name, i);
                if (o->links[i].flags == lbl_80407058)
                    fn_8018E650(msg, "    by including both bones %s#%d and %s&%d\n", (char*)o->name, i, (char*)o->name, i);
                else
                    fn_8018E650(msg, "    by including both bones %s@%d and %s&%d\n", (char*)o->name, i, (char*)o->name, i);
                return o->Fail();
            }
            o->links[i].control = bone;
            o->links[i].flags = lbl_80407054 | lbl_80407058;
        }
    }
    fn_8018E650(buf, "%s@0", (char*)o->name);
    if (fn_802AF10C(table, &o->links[0].control, buf)) o->links[0].flags = lbl_80407054;
    fn_8018E650(buf, "%s&0", (char*)o->name);
    if (fn_802AF10C(table, &bone, buf)) {
        if (o->links[0].control != 0) {
            fn_8018E650(msg, "Overspecified control for start of chain %s\n", (char*)o->name);
            fn_8018E650(msg, "    by including both bones %s@0 and %s&0\n", (char*)o->name, (char*)o->name);
            return o->Fail();
        }
        o->links[0].control = bone;
        o->links[0].flags = lbl_80407054 | lbl_80407058;
    }
    int group = o->joints[1].bone->desc->group;
    for (i = 2; i < n; i++) {
        int g = o->joints[i].bone->desc->group;
        if (g != group) {
            fn_8018E650(msg, "Chain bone %s!%d is in group %d but is expected to be in group %d.\n", (char*)o->name, i, g, group);
            return o->Fail();
        }
    }
    if (!o->Finish(skel, (char*)skel + 0x10)) return o->Fail();
    o->f188 = 0;
    return 1;
}
