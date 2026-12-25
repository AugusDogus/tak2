// The short virtuals of CRigidBody and of the SurfSurf record, and the static construction entries of RigidBody.cpp.
#define OWNS_801B5C94
#include "game/functions.h"
#include "game/collision.h"
#include "game/rigid_body.h"
#include "math/geom.h"

extern "C" int LoadTable(RecordTable<SurfacePair>* table, const char* name) asm("fn_801B53E8");

CRigidBody::~CRigidBody() {}

void* CRigidBody::ActorInterface_v14() { return &box; }

// Force f at the point p, both in world space. The sums are in body space, the torque is about the centre of mass.
void CRigidBody::AddForce(const Vec3f& f, const Vec3f& p)
{
    Vec3f bodyForce = state.orient * f;
    force2 += bodyForce;
    torque2 += Cross(state.orient * (p - state.center), bodyForce);
    forceAdded = 1;
}

Vec3f* CRigidBody::Actor_v10() { return &state.center; }

const char* SurfSurfRecord::GetTypeName() { return "SurfSurf"; }

int SurfSurfRecord::GetVersion() { return 1; }

extern "C" {
// RecordTable<SurfacePair>::Load
int fn_801B5F30(RecordTable<SurfacePair>* self, const char* name) { return LoadTable(self, name); }

// RecordTable<SurfacePair>::GetCell
SurfacePair* fn_801B5F50(RecordTable<SurfacePair>* self, int row, int column)
{
    return &self->cells[row * self->columnCount + column];
}

// Entry of the constructor table.
void fn_801B5F6C() { fn_801B5BDC(1, 0xffff); }

// Entry of the destructor table.
void fn_801B5F98() { fn_801B5BDC(0, 0xffff); }
}
