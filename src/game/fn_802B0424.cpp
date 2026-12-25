// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct BoneDef { char pad[0xb0]; char name[1]; };
struct Track { char pad[4]; GP(char) data; };
struct Bone { char pad[0xc4]; GP(Bone) next; char pad2[0xd4 - 0xc8]; GP(Track) track; GP(BoneDef) def; };
struct Channel { U32 key; GP(Bone) first; };
struct Instance { char pad[8]; GP(void) mirror; char pad2[8]; GP(Channel) channels; };
char* fn_802B0370(char*, void*);
Track* fn_802AC470(unsigned, char*);
void fn_802AC7BC(Bone*, char*);
}
static inline unsigned Key(unsigned anim, unsigned flags)
{
    if (flags & 0x10) return anim | 1;
    return anim;
}
extern "C" void fn_802B0424(unsigned anim, Instance* inst, int idx, unsigned flags)
{
    if (inst->channels[idx].key != Key(anim, flags)) {
        for (Bone* b = inst->channels[idx].first; b != 0; b = b->next) {
            char* name;
            if (flags & 0x10)
                name = fn_802B0370(b->def->name, inst->mirror);
            else
                name = b->def->name;
            b->track = fn_802AC470(anim, name);
            if (b->track != 0)
                fn_802AC7BC(b, b->track->data + 0x14);
        }
        Channel* channels = inst->channels;
        channels[idx].key = Key(anim, flags);
    }
}
