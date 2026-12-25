// Animation files (.dbl chunk 0x100): conversion after loading, and the tables that an actor uses.
#define OWNS_802806DC
#include "game/functions.h"
#include "game/animation.h"
#include "game/files.h"
#include "game/heap.h"
#include "game/script.h"

extern "C" {
extern GP(MemHeap) gVirtualPool[];
int OSDisableInterrupts();
void OSRestoreInterrupts(int enabled);
void OSDisableScheduler();
void OSEnableScheduler();
void* CopyMemory(void* to, const void* from, unsigned size) asm("memcpy");

void* AnimationTable__BindAnimation(void* file, ts_Actor* actor, int slot);
int Bits__CountTrailingOnes16(unsigned bits);
}

// The files are little-endian.
static inline char* Bytes(U16& v) { return (char*)&v; }
static inline char* Bytes(S16& v) { return (char*)&v; }
static inline void SwapBytes(U16& x)
{
    U16 v = x;
    U16 r;
    char* from = Bytes(v);
    char* to = Bytes(r);
    to[0] = from[1];
    to[1] = from[0];
    x = r;
}
static inline void SwapBytes(S16& x)
{
    S16 v = x;
    S16 r;
    char* from = Bytes(v);
    char* to = Bytes(r);
    to[0] = from[1];
    to[1] = from[0];
    x = r;
}
static inline void SwapBytes(S32& x)
{
    S32 v = x;
    S32 r;
    char* from = (char*)&v;
    char* to = (char*)&r;
    to[0] = from[3];
    to[1] = from[2];
    to[2] = from[1];
    to[3] = from[0];
    x = r;
}
static inline void SwapBytes(F32& x)
{
    F32 v = x;
    F32 r;
    char* from = (char*)&v;
    char* to = (char*)&r;
    to[0] = from[3];
    to[1] = from[2];
    to[2] = from[1];
    to[3] = from[0];
    x = r;
}
#define SWAP_WORD(x) SwapBytes(*(S32*)&(x))
// A stored pointer is the distance from its own address, less 1; 0 for none.
#define RELOCATE(T, x) if (x) x = (T*)((int)PORT_ADDR(x) + (int)PORT_ADDR(&x) + 1)

extern "C" {

// Loader of kChunkAnimations: moves the data to the virtual heap, or keeps it in the file buffer if there is no room, and
// converts it in place.
int AnimationTable__LoadChunk(AnimationTable* table, DatabaseChunk* chunk, GP(AnimationTable)* out, S32* outSize)
{
    int enabled = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(enabled);
    int heap = MemPool__SetCurrent((int)PORT_ADDR(gVirtualPool[0]));
    AnimationTable* copy = (AnimationTable*)MemAlloc(chunk->size, 8);
    MemPool__SetCurrent(heap);
    enabled = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(enabled);
    if (copy) {
        CopyMemory(copy, table, chunk->size);
        table = copy;
    }

    SwapBytes(table->count);
    SwapBytes(table->jointCount);
    SWAP_WORD(table->animations);
    SWAP_WORD(table->joints);
    RELOCATE(GP(Animation), table->animations);
    RELOCATE(AnimJoint, table->joints);
    int i;
    for (i = 0; i < table->jointCount; i++) {
        AnimJoint* joint = &table->joints[i];
        SwapBytes(joint->unk_10);
        SwapBytes(joint->unk_12);
        SwapBytes(joint->rotation[0]);
        SwapBytes(joint->rotation[1]);
        SwapBytes(joint->rotation[2]);
        SwapBytes(joint->rotation[3]);
        SwapBytes(joint->rotation[4]);
        SwapBytes(joint->rotation[5]);
        SwapBytes(joint->rotation[6]);
        SwapBytes(joint->rotation[7]);
        SwapBytes(joint->rotation[8]);
    }
    for (i = 0; i < table->count; i++) {
        SWAP_WORD(table->animations[i]);
        RELOCATE(Animation, table->animations[i]);
        Animation* anim = table->animations[i];
        SwapBytes(anim->length);
        SwapBytes(anim->trackCount);
        SWAP_WORD(anim->tracks);
        SWAP_WORD(anim->groupMask);
        RELOCATE(AnimationTrack, anim->tracks);
        for (int j = 0; j < anim->trackCount; j++) {
            AnimationTrack* track = &anim->tracks[j];
            SwapBytes(track->mask);
            SwapBytes(track->bone);
            SWAP_WORD(track->joint);
            SWAP_WORD(track->curves);
            RELOCATE(AnimJoint, track->joint);
            RELOCATE(AnimCurve, track->curves);
            int curveCount = Bits__CountTrailingOnes16(track->mask);
            for (int k = 0; k < curveCount; k++) {
                AnimCurve* curve = &track->curves[k];
                SwapBytes(curve->count);
                SwapBytes(curve->current);
                SWAP_WORD(curve->keys);
                SwapBytes(curve->scale);
                RELOCATE(AnimKey, curve->keys);
                for (int l = 0; l < curve->count; l++) {
                    AnimKey* key = &curve->keys[l];
                    SwapBytes(key->time);
                    SwapBytes(key->value);
                }
            }
        }
    }

    if (copy) chunk->flags |= kChunkDiscard;
    else chunk->flags &= ~kChunkDiscard;
    *out = table;
    *outSize = chunk->size;
    return 1;
}

// Loads an animation file and gives its table to an actor. Returns the file, 0 if it has no animations.
void* AnimationTable__Load(const char* path, ts_Actor* actor, int slot)
{
    void* file = (void*)dblLoad(path, 0, 0);
    if (file) return AnimationTable__BindAnimation(file, actor, slot);
    return 0;
}

// Puts the table of a loaded file into a slot of an actor and makes it the active one. actor may be 0. Returns the file.
void* AnimationTable__BindAnimation(void* file, ts_Actor* actor, int slot)
{
    AnimationTable* table = (AnimationTable*)dblFindSection(kChunkAnimations, "1000", file, 0);
    if (!file || !table) return 0;
    if (actor) {
        actor->animationSlots[slot] = table;
        actor->animations = table;
    }
    return file;
}

// The animation with a number, 0 for 0xFFFF.
Animation* AnimationTable__GetById(AnimationTable* self, int id)
{
    if (id == 0xFFFF) return 0;
    return self->animations[id & 0xFFFF];
}

// Number of bits set in the lower half of a word, not only of the trailing ones.
int Bits__CountTrailingOnes16(unsigned bits)
{
    int count = 0;
    for (int i = 0; i < 16; i++) {
        if (bits & 1) count++;
        bits >>= 1;
    }
    return count;
}

}
