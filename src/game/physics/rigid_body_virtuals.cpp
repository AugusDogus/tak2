// Short virtual functions of CRigidBody and of the SurfSurf record, and the static construction of RigidBody.cpp.
#include "game/functions.h"
#include "game/collision.h"
#include "game/rigid_body.h"
#include "game/surface_pairs.h"
#include "math/geom.h"

CRigidBody::~CRigidBody() {}

void* CRigidBody::GetBox() { return &box; }

// Force f at the point p, both in world space. The sums are in body space, the torque is about the centre of mass.
void CRigidBody::AddForce(const Vec3f& f, const Vec3f& p)
{
    Vec3f bodyForce = state.orient * f;
    force2 += bodyForce;
    torque2 += Cross(state.orient * (p - state.center), bodyForce);
    forceAdded = 1;
}

Vec3f* CRigidBody::GetPosition() { return &state.center; }

const char* SurfSurfRecord::GetTypeName() { return "SurfSurf"; }

int SurfSurfRecord::GetVersion() { return 1; }

extern "C" {
// RecordTable<SurfacePair>::Load
int SurfSurf__Load(RecordTable<SurfacePair>* self, const char* name) { return SurfSurfGrid__LoadFile(self, (char*)name); }

// RecordTable<SurfacePair>::GetCell
SurfacePair* SurfSurf__GetCell(RecordTable<SurfacePair>* self, int row, int column)
{
    return &self->cells[row * self->columnCount + column];
}

// Entry of the constructor table.
void RigidBody__StaticInit() { StaticInit__RigidBody(1, 0xffff); }

// Entry of the destructor table.
void RigidBody__StaticDestroy() { StaticInit__RigidBody(0, 0xffff); }
}
