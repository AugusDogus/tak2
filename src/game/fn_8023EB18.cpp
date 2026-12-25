// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

#include "math/vec.h"
extern "C" {
struct Bone { char pad[0xC0]; GP(Bone) parent; char pad2[0x14]; S32 id; };
struct Link { GP(Bone) bone; char pad[48]; };
struct Chain { S32 m0; GP(char) name; S32 m8; GP(Link) links; S32 m10; F32 maxDistSq; };
int sprintf(char*, const char*, ...);
void CmdCon__PrintNotify(void*, const char*, ...);
void fn_80241530(Chain*, int, int, int, Vec3f*);
extern char lbl_803807F8[];
extern GP(void) gConsole;

int BoneChain__CheckParent(Chain* self, int i, int a, Vec3f* out) {
    Bone* b = self->links[i].bone;
    if (b->parent != self->links[i - 1].bone) {
        char buf[256];
        sprintf(buf, lbl_803807F8, i - 1, (char*)self->name, i);
        CmdCon__PrintNotify(gConsole, buf);
        return 0;
    }
    fn_80241530(self, a, b->id, 0, out);
    float d = (*out * *out).Ref().Sum();
    if (!(d <= self->maxDistSq)) self->maxDistSq = d;
    return 1;
}
}
