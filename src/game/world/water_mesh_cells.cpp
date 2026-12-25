// Inline functions of the water surfaces that the original defines behind the code that calls them: the cells of a WaterMesh, their
// texture coordinates for the different kinds of maps, and the impulses that start waves.
#include "game/functions.h"
#include "game/water.h"

// Colour from four integers 0..255, as the settings have them.
extern "C" inline Color Color__PackFromInt4(CWaterMgr* self, S32* rgba)
{
    Color c;
    c.r = rgba[0];
    c.g = rgba[1];
    c.b = rgba[2];
    c.a = rgba[3];
    return c;
}

inline WaterCell* WaterMesh::GetCell(int x, int y) { return Cell(x, y); }

// The functions named Dropped are not in the game: only their constants are, the code is a guess.
// Size of the grid.
inline Vec2f WaterMesh::Dropped1() { return Vec2f((float)xPoints * dx, (float)yPoints * dy); }
// Changes the water level at once.
inline void WaterMesh::Dropped2(float newLevel)
{
    level = targetLevel = newLevel;
    levelSpeed = 0.0f;
}
// Middle of the grid.
inline Vec2f WaterMesh::Dropped3() { return Vec2f((float)xPoints * dx * 0.5f, (float)yPoints * dy * 0.5f); }

// Texture coordinates of a specular map: how near the reflected light is to the direction of the camera. Both are
// 2 * (cos^2 - 0.75), limited to 0..1.
inline void WaterMesh::GetSpecularCoord(int x, int y, Vec3f* localCamera, WaterMeshLayer* layer, Vec2f* out)
{
    WaterCell* cell = Cell(x, y);
    float s = Dot(Reflect(*cell->normals[0], layer->localLight), cell->view);
    out->y = out->x = Clamp((s * s - 0.75f) * 2.0f, 0.0f, 1.0f);
}

// -1..1 to -size..size
static inline float ToMap(float v, float size) { return (v * 0.5f + 0.5f) * size * 2.0f - size; }

// Texture coordinates of an environment map: the direction to the camera, reflected by the surface.
inline void WaterMesh::GetEnvironmentCoord(WaterCell* cell, Vec3f* localCamera, WaterMeshLayer* layer, Vec2f* out)
{
    Vec3f dir = Reflect(*cell->normals[0], cell->view);
    const Vec3f& d = dir;
    out->x = ToMap(d.x, layer->uWrap);
    out->y = ToMap(d.y, layer->vWrap);
}

// Texture coordinates of the height maps: 0..0.5 for the height between the limits of the layer, which are in `light`.
inline void WaterMesh::GetHeightCoord(int x, int y, WaterCell* cell, WaterMeshLayer* layer, Vec2f* out)
{
    float height = cell->height + vertices.Pos(x + y * xPoints).z;
    float v;
    if (layer->mapType == kWaterMap_Height)
        v = Clamp(height, layer->light.x, layer->light.y);
    else if (layer->mapType == kWaterMap_NegHeight)
        v = Clamp(-height, layer->light.x, layer->light.y);
    else if (layer->mapType == kWaterMap_AbsHeight)
        v = Clamp(__builtin_fabsf(height), layer->light.x, layer->light.y);
    out->y = out->x = (v - layer->light.x) * layer->light.z;
}

// Texture coordinates of a turbulence map: the slope of the surface times the factors of the layer, which are in `light`.
inline void WaterMesh::GetTurbulenceCoord(WaterCell* cell, WaterMeshLayer* layer, Vec2f* out)
{
    Vec3f* normal = cell->normals[0];
    float u = Clamp(__builtin_fabsf(normal->x) * layer->light.x, 0.0f, 1.0f);
    float v = Clamp(__builtin_fabsf(normal->y) * layer->light.y, 0.0f, 1.0f);
    float uWrap = layer->uWrap;
    out->x = 2 * (u * 0.5f * uWrap) - uWrap;
    float vWrap = layer->vWrap;
    out->y = 2 * (v * 0.5f * vWrap) - vWrap;
}

// Not in the game, see WaterMesh::Dropped1: perhaps the simple form of AddImpulseBilinear.
inline void WaterMesh::Dropped4(const Vec3f* pos, float power)
{
    SetCellImpulse((int)(pos->x * invDx), (int)(pos->y * invDy), Clamp(power, 0.0f, 1.0f));
}

// Pushes the four cells around a point of the mesh.
inline void WaterMesh::AddImpulseBilinear(const Vec3f* pos, float power)
{
    S32 x0, x1;
    F32 fractionX;
    S32 y0, y1;
    F32 fractionY;
    SplitGridCoord(&x0, &x1, &fractionX, pos->x, invDx);
    SplitGridCoord(&y0, &y1, &fractionY, pos->y, invDy);
    float fx = fractionX;
    float one = 1.0f;
    float fy = fractionY;
    float gx = one - fx;
    power = power * 0.5f;
    float gy = one - fy;
    SetCellImpulse(x0, y0, (gx + gy) * power);
    SetCellImpulse(x1, y0, (fx + gy) * power);
    SetCellImpulse(x0, y1, (gx + fy) * power);
    SetCellImpulse(x1, y1, (fx + fy) * power);
}

// The cell that a position is in, the next one, and the place between the two, 0..1.
inline void WaterMesh::SplitGridCoord(S32* cell, S32* nextCell, F32* fraction, float pos, float cellsPerUnit)
{
    float t = pos * cellsPerUnit;
    float whole = floorf(t);
    float one = 1.0f;
    *cell = (int)whole;
    *nextCell = (int)floorf(t + one);
    *fraction = t - (float)*cell;
}

// Sets the height of a cell, if it is in the grid and can move.
inline void WaterMesh::SetCellImpulse(int x, int y, float height)
{
    if (x < 0) return;
    if (x >= xPoints) return;
    if (y < 0) return;
    if (y >= yPoints) return;
    WaterCell* cell = Cell(x, y);
    if (cell->flags & kWaterCell_Fixed) return;
    cell->height = height;
}
