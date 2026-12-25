#ifndef GAME_TERRAIN_WALK_H
#define GAME_TERRAIN_WALK_H
// Inline parts of the tests against the terrain meshes: the walks over the triangles, and the list of the faces that touch a shape.
#include "game/collision.h"
#include "game/functions.h"
#include "game/offset.h"
#include "game/pool.h"

// ---- Triangles found by a walk ----

inline void TriangleCells::Release()
{
    if (pool && lock) pool->Unlock(lock);
    lock = 0;
}
inline TerrainTriangle* TriangleCells::Next(int stamp)
{
    while (cell != Count()) {
        if (triangle == At(cell).count) {
            cell++;
            if (cell == count) {
                Release();
                return 0;
            }
            triangle = 0;
        }
        TerrainTriangle* t = At(cell).triangles[triangle++];
        if (t->stamp != stamp) {
            t->stamp = stamp;
            return t;
        }
    }
    Release();
    return 0;
}

// ---- Triangles ----

// Cross of math/geom.h with the products in local variables, which the tests need.
inline Vec3f EdgeCross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    float x = Y(a) * Z(b) - Y(b) * Z(a);
    float y = -(X(a) * Z(b) - X(b) * Z(a));
    float z = X(a) * Y(b) - X(b) * Y(a);
    Self(r).Set(x, y, z);
    return r;
}

// ---- Near a box ----

inline int IsActive(const TerrainMesh* mesh, const TerrainMeshPart* part)
{
    int r = 1;
    if (!(part->layer & *mesh->layers)) r = 0;
    return r;
}
// mesh->parts[i].stamp.current; the code only comes out right with one offset from the mesh.
inline int StampOf(const TerrainMesh* mesh, int i) { return OFF(S32, (const TerrainMeshPart*)(const void*)mesh + i, 0x20); }
inline TerrainTriangle* BoxPartWalk::Get(int stamp) { return walk.found.Next(stamp); }
inline int BoxPartWalk::First(TerrainMesh* m)
{
    mesh = m;
    for (part = 0; part < mesh->count; part++) {
        TerrainMeshPart* p = &mesh->parts[part];
        if (IsActive(mesh, p) && BoxToTerrain__Begin(&walk, p, pool)) return 1;
    }
    return 0;
}
inline TerrainTriangle* BoxPartWalk::Next()
{
    TerrainTriangle* t = Get(StampOf(mesh, part));
    if (t) return t;
    for (part++; part < mesh->count; part++) {
        TerrainMeshPart* p = &mesh->parts[part];
        if (IsActive(mesh, p) && BoxToTerrain__Begin(&walk, p, pool) && (t = Get(p->stamp.current))) return t;
    }
    return 0;
}
inline int BoxTerrainWalk::First(MeshShape* shape)
{
    for (mesh = shape->meshes.head; mesh; mesh = mesh->next)
        if (parts.First(mesh)) break;
    return mesh != 0;
}
inline TerrainTriangle* BoxTerrainWalk::Next()
{
    TerrainTriangle* t = parts.Next();
    while (!t) {
        mesh = mesh->next;
        if (!mesh) break;
        if (parts.First(mesh)) t = parts.Next();
    }
    return t;
}

// ---- Along a segment ----

inline void LineTerrainWalk::SetSegment(const Vec3f& from, const Vec3f& to)
{
    parts.walk.SetSegment(from, to);
}
inline int StampOf(const TerrainMeshPart& part) { return part.stamp.current; }
inline int LinePartWalk::First(TerrainMesh* m)
{
    mesh = m;
    for (part = 0; part < mesh->count; part++) {
        TerrainMeshPart* p = &mesh->parts[part];
        if (mesh->Active(*p) && LineToTerrain__Begin(&walk, p, pool)) return 1;
    }
    return 0;
}
inline TerrainTriangle* LinePartWalk::Next()
{
    TerrainTriangle* t = LineToTerrain__Next(&walk, StampOf(mesh->parts[part]));
    if (t) return t;
    while (++part < mesh->count) {
        TerrainMeshPart* p = &mesh->parts[part];
        if (mesh->Active(*p) && LineToTerrain__Begin(&walk, p, pool)) {
            t = LineToTerrain__Next(&walk, p->stamp.current);
            if (t) return t;
        }
    }
    return 0;
}
inline bool LineTerrainWalk::First(MeshShape* shape)
{
    mesh = shape->meshes.head;
    while (mesh) {
        if (parts.First(mesh)) break;
        mesh = mesh->next;
    }
    return mesh != 0;
}
inline TerrainTriangle* LineTerrainWalk::Next()
{
    TerrainTriangle* t = parts.Next();
    while (!t) {
        mesh = mesh->next;
        if (!mesh) break;
        if (parts.First(mesh)) t = parts.Next();
    }
    return t;
}
// ---- Faces ----

template <class T> inline PooledArray<T>* NewArray(PooledArray<T>*, MarkPool* pool)
{
    if (pool) return new (pool) PooledArray<T>(pool);
    return new PooledArray<T>(5);
}
template <class T> inline void Delete(PooledArray<T>* array)
{
    if (array) PoolDelete(array);
}
inline void Delete(MeshFaces& m)
{
    Delete(m.edges);
    Delete(m.vertices);
    Delete(m.faces);
}
// Starts a list of faces; 0 if there is no memory.
inline int BeginFaces(MeshFaces& m, MarkPool* pool)
{
    Delete(m);
    m.pool = pool;
    m.vertices = 0;
    m.edges = 0;
    m.faces = NewArray((PooledArray<MeshFace>*)0, pool);
    if (!m.faces) return 0;
    m.open = 1;
    return 1;
}
inline MeshFace* AddFace(MeshFaces& m) { return m.faces->Alloc(1); }
// Ends the list and makes room for the vertices and edges, three for each face.
inline void EndFaces(MeshFaces& m)
{
    if (m.open) {
        int n = m.faces->count;
        if (n <= 0) {
            Delete(m.faces);
            m.faces = 0;
        } else {
            n = n * 3;
            m.vertices = NewArray((PooledArray<MeshVertex>*)0, m.pool);
            if (m.vertices && !m.vertices->Reserve(n)) {
                Delete(m.vertices);
                m.vertices = 0;
            }
            m.edges = NewArray((PooledArray<MeshEdge>*)0, m.pool);
            if (m.edges && !m.edges->Reserve(n)) {
                Delete(m.edges);
                m.edges = 0;
            }
        }
        m.open = 0;
    }
}
#endif
