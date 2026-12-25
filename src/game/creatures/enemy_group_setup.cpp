// Start and end of a group of enemies; the rest of the group is in enemy_group.cpp.
#define OWNS_800D34A0
#include "game/functions.h"
#include "game/array.h"
#include "game/floater.h"

// Place of an enemy in its group.
struct EnemyGroupMember {
    GP(CEnemy) enemy;
    S32 state;                      // 0x04, copies of the members of the enemy
    S32 statePhase;                 // 0x08
    S32 nextState;                  // 0x0C, state that it gets at the time `until`, -1 for none
    F32 since;                      // 0x10, game time at which the state began
    F32 until;                      // 0x14, -1 for none
};
SIZE_CHECK(EnemyGroupMember, 0x18);

const int kAttackPoints = 4;

// The cells and the two lists after them have no known user.
struct EnemyGroupCell {
    Vec3f unk_0;
    S32 unk_C[3];
};
struct EnemyGroupItem { S32 unk_0[5]; };

struct EnemyGroup {
    S32 id;                         // CEnemy::groupId
    Array<EnemyGroupMember> members;    // 0x04
    Vec3f attackPoints[kAttackPoints];  // 0x1C
    GP(CEnemy) attackers[kAttackPoints];    // 0x4C, the enemy that has reserved the point
    Vec3f positionSum;              // 0x5C, of the members when they joined
    S32 unk_68;
    F32 updateTime;                 // 0x6C, game time of the last update
    EnemyGroupCell unk_70[900];
    Array<EnemyGroupItem> unk_54D0;
    Array<EnemyGroupItem> unk_54E8;

    EnemyGroup(int groupId) : members(8), unk_54D0(8), unk_54E8(8)
    {
        id = groupId;
        unk_68 = 1;
        for (int i = 0; i < kAttackPoints; i++) attackers[i] = 0;
    }
};
SIZE_CHECK(EnemyGroup, 0x5500);
OFFSET_CHECK(EnemyGroup, unk_54D0, 0x54D0);

inline void* operator new(unsigned int, void* storage) { return storage; }

extern "C" {
// Constructor, with storage from the caller.
EnemyGroup* EnemyGroup__ctor(void* storage, int id) { return new (storage) EnemyGroup(id); }

// Destructor.
void EnemyGroup__dtor(EnemyGroup* self, int flags)
{
    self->~EnemyGroup();
    if (flags & 1) delete (char*)self;
}

// Number of members of a kind.
int EnemyGroup__CountKind(EnemyGroup* self, int kind)
{
    int n = 0;
    for (int i = 0; i < self->members.count; i++)
        if (self->members.data[i].enemy->kind == kind) n++;
    return n;
}
}
