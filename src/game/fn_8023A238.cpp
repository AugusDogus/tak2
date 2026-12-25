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
int BoneChain__SetName(Chain*, char*);
int strlen(const char*);
int strncasecmp(const char*, const char*, int);
int sprintf(char*, const char*, ...);
int Skeleton__FindBoneByName(BoneTable*, GP(Bone)*, char*);
}
// Builds the chain from the skeleton's bones called "<name>!<i>" and their optional control bones.
extern "C" int fn_8023A238(Chain* o, Skeleton* skel, char* name)
{
    char buf[0x18];
    char msg[0x100];
    PORT_TEMP0(GP(Bone), bone);
    if (!BoneChain__SetName(o, name)) return o->Fail();
    BoneTable* table = skel->table;
    int n = 1;
    bone = table->bones;
    int len = strlen(name);
    int i;
    for (i = 0; i < table->count; i++) {
        if (strncasecmp(bone->desc->name, name, len) == 0 && bone->desc->name[len] == '!') n++;
        bone++;
    }
    if (!o->Alloc(n)) return o->Fail();
    for (i = 1; i < n; i++) {
        sprintf(buf, "%s!%d", (char*)o->name, i);
        Skeleton__FindBoneByName(table, &bone, buf);
        if (!o->SetBone(i, bone)) return o->Fail();
        sprintf(buf, "%s#%d", (char*)o->name, i);
        if (Skeleton__FindBoneByName(table, &o->links[i].control, buf)) o->links[i].flags = lbl_80407058;
        sprintf(buf, "%s@%d", (char*)o->name, i);
        if (Skeleton__FindBoneByName(table, &bone, buf)) {
            if (o->links[i].control != 0) {
                sprintf(msg, "Overspecified chain control bone for %s!%d\n", (char*)o->name, i);
                sprintf(msg, "    by including both bones %s#%d and %s@%d\n", (char*)o->name, i, (char*)o->name, i);
                return o->Fail();
            }
            o->links[i].control = bone;
            o->links[i].flags = lbl_80407054;
        }
        sprintf(buf, "%s&%d", (char*)o->name, i);
        if (Skeleton__FindBoneByName(table, &bone, buf)) {
            if (o->links[i].control != 0) {
                sprintf(msg, "Overspecified chain control bone for %s!%d\n", (char*)o->name, i);
                if (o->links[i].flags == lbl_80407058)
                    sprintf(msg, "    by including both bones %s#%d and %s&%d\n", (char*)o->name, i, (char*)o->name, i);
                else
                    sprintf(msg, "    by including both bones %s@%d and %s&%d\n", (char*)o->name, i, (char*)o->name, i);
                return o->Fail();
            }
            o->links[i].control = bone;
            o->links[i].flags = lbl_80407054 | lbl_80407058;
        }
    }
    sprintf(buf, "%s@0", (char*)o->name);
    if (Skeleton__FindBoneByName(table, &o->links[0].control, buf)) o->links[0].flags = lbl_80407054;
    sprintf(buf, "%s&0", (char*)o->name);
    if (Skeleton__FindBoneByName(table, &bone, buf)) {
        if (o->links[0].control != 0) {
            sprintf(msg, "Overspecified control for start of chain %s\n", (char*)o->name);
            sprintf(msg, "    by including both bones %s@0 and %s&0\n", (char*)o->name, (char*)o->name);
            return o->Fail();
        }
        o->links[0].control = bone;
        o->links[0].flags = lbl_80407054 | lbl_80407058;
    }
    int group = o->joints[1].bone->desc->group;
    for (i = 2; i < n; i++) {
        int g = o->joints[i].bone->desc->group;
        if (g != group) {
            sprintf(msg, "Chain bone %s!%d is in group %d but is expected to be in group %d.\n", (char*)o->name, i, g, group);
            return o->Fail();
        }
    }
    if (!o->Finish(skel, (char*)skel + 0x10)) return o->Fail();
    o->f188 = 0;
    return 1;
}
