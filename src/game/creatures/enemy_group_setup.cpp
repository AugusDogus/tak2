// Start and end of a group of enemies; the rest of the group is in enemy_group.cpp.
#include "game/functions.h"
#include "game/enemy.h"

EnemyGroup::EnemyGroup(int groupId) : members(8), unk_54D0(8), unk_54E8(8)
{
    id = groupId;
    unk_68 = 1;
    for (int i = 0; i < kNumAttackPoints; i++) attackers[i] = 0;
}

EnemyGroup::~EnemyGroup() {}

extern "C" {
// Number of members of a kind.
int EnemyGroup__CountKind(EnemyGroup* self, int kind)
{
    int n = 0;
    for (int i = 0; i < self->members.count; i++)
        if (self->members.data[i].enemy->kind == kind) n++;
    return n;
}
}
