// MeshFaces, the triangles of the terrain that touch a shape: their shared corners and edges, debug drawing, centres.
#define OWNS_802355B8
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"

extern "C" {
void DebugDraw__Line(const Vec3f* a, const Vec3f* b, int color) asm("DebugDraw__Line_801BDA74");

int MeshFaces__FindOrAddVertex(MeshFaces* self, const Vec3f* pos, const Vec3f* local);
int MeshFaces__FindOrAddEdge(MeshFaces* self, int a, int b);
}

static inline Vec3f Center(const TerrainTriangle* t) { return (t->P0() + t->P1() + t->P2()) * (1.0f / 3.0f); }

extern "C" {
// Fills in the vertices once; 0 if there is no list for them.
int MeshFaces__BuildVertices(MeshFaces* self)
{
    if (!self->vertices) return 0;
    if (self->vertices->count <= 0) {
        for (int i = 0, n = self->faces->count; i < n; i++) {
            MeshFace* face = &(*self->faces)[i];
            face->vertices[0] = MeshFaces__FindOrAddVertex(self, &face->triangle->P0(), &face->points[0]);
            face->vertices[1] = MeshFaces__FindOrAddVertex(self, &face->triangle->P1(), &face->points[1]);
            face->vertices[2] = MeshFaces__FindOrAddVertex(self, &face->triangle->P2(), &face->points[2]);
        }
    }
    return 1;
}

// Number of the vertex at pos (closer than 0.01), added if it is new; -1 if there is no memory.
int MeshFaces__FindOrAddVertex(MeshFaces* self, const Vec3f* pos, const Vec3f* local)
{
    int n = self->vertices->count;
    for (int i = 0; i < n; i++) {
        if (DistSq(*pos, (*self->vertices)[i].pos) < 0.0001f) return i;
    }
    MeshVertex* vertex = self->vertices->Alloc(1);
    if (!vertex) return -1;
    vertex->pos = *pos;
    vertex->local = *local;
    return n;
}

// Fills in the edges once, from the numbers of the vertices; 0 if there is no list for them.
int MeshFaces__BuildEdges(MeshFaces* self)
{
    if (!self->edges) return 0;
    if (self->edges->count <= 0) {
        for (int i = 0, n = self->faces->count; i < n; i++) {
            MeshFace* face = &(*self->faces)[i];
            face->edges[0] = MeshFaces__FindOrAddEdge(self, face->vertices[0], face->vertices[1]);
            face->edges[1] = MeshFaces__FindOrAddEdge(self, face->vertices[1], face->vertices[2]);
            face->edges[2] = MeshFaces__FindOrAddEdge(self, face->vertices[2], face->vertices[0]);
        }
    }
    return 1;
}

// Number of the edge between two vertices, added if it is new; -1 if there is no memory or no such edge.
int MeshFaces__FindOrAddEdge(MeshFaces* self, int a, int b)
{
    if (a < 0 || b < 0 || a == b) return -1;
    int low, high;
    if (a < b) {
        low = a;
        high = b;
    } else {
        low = b;
        high = a;
    }
    int n = self->edges->count;
    for (int i = 0; i < n; i++) {
        if (low == (*self->edges)[i].a && high == (*self->edges)[i].b) return i;
    }
    MeshEdge* edge = self->edges->Alloc(1);
    if (!edge) return -1;
    edge->a = low;
    edge->b = high;
    return n;
}

// Draws the edges.
void MeshFaces__DebugDrawEdges(MeshFaces* self, int color)
{
    if (MeshFaces__BuildVertices(self) && MeshFaces__BuildEdges(self)) {
        for (int i = 0, n = self->edges->count; i < n; i++) {
            MeshEdge& edge = (*self->edges)[i];
            DebugDraw__Line(&(*self->vertices)[edge.a].pos, &(*self->vertices)[edge.b].pos, color);
        }
    }
}

// Draws the normal of every face at its centre.
void MeshFaces__DebugDrawNormals(MeshFaces* self, int color)
{
    if (self->faces) {
        for (int i = 0, n = self->faces->count; i < n; i++) {
            TerrainTriangle* t = (*self->faces)[i].triangle;
            Vec3f center;
            center = Center(t);
            Vec3f normal = t->Normal();
            DebugDraw__Vector(&center, &normal, color, 0.75f);
        }
    }
}

// Centre of face i; 0 if there is no such face.
int MeshFaces__GetFaceCenter(MeshFaces* self, int i, Vec3f* out)
{
    if (!self->faces || i < 0 || i >= self->faces->count) return 0;
    *out = Center((*self->faces)[i].triangle);
    return 1;
}

// Centre of face i, which must exist.
Vec3f MeshFaces__FaceCenter(MeshFaces* self, int i)
{
    Vec3f center = Center((*self->faces)[i].triangle);
    return center;
}
}
