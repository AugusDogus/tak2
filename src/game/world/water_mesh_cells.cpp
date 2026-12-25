// WaterMesh: the cells of a water surface, their texture coordinates for the different kinds of maps, and the impulses that
// start waves.
#define OWNS_8030531C
#include "game/functions.h"
#include "game/water.h"

extern "C" {
float floorf(float);

void WaterMesh__SplitGridCoord(S32* cell, S32* nextCell, F32* fraction, float pos, float cellsPerUnit);
void WaterMesh__SetCellImpulse(WaterMesh* self, int x, int y, float height);

// Colour from four integers 0..255, as the settings have them.
Color Color__PackFromInt4(CWaterMgr* self, S32* rgba)
{
    Color c;
    c.r = rgba[0];
    c.g = rgba[1];
    c.b = rgba[2];
    c.a = rgba[3];
    return c;
}

WaterCell* WaterMesh__GetCell(WaterMesh* self, int x, int y) { return self->Cell(x, y); }

// Texture coordinates of a specular map: how near the reflected light is to the direction of the camera. Both are
// 2 * (cos^2 - 0.75), limited to 0..1.
void WaterMesh__GetSpecularCoord(WaterMesh* self, int x, int y, Vec3f* localCamera, WaterMeshLayer* layer, Vec2f* out)
{
    WaterCell* cell = self->Cell(x, y);
    float s = Dot(Reflect(*cell->normals[0], layer->light), cell->view);
    out->y = out->x = Clamp((s * s - 0.75f) * 2.0f, 0.0f, 1.0f);
}
}

// -1..1 to -size..size
static inline float ToMap(float v, float size) { return (v * 0.5f + 0.5f) * size * 2.0f - size; }

extern "C" {
// Texture coordinates of an environment map: the direction to the camera, reflected by the surface.
void WaterMesh__GetEnvironmentCoord(WaterMesh* self, WaterCell* cell, Vec3f* localCamera, WaterMeshLayer* layer, Vec2f* out)
{
    Vec3f dir = Reflect(*cell->normals[0], cell->view);
    const Vec3f& d = dir;
    out->x = ToMap(d.x, layer->uWrap);
    out->y = ToMap(d.y, layer->vWrap);
}

// Texture coordinates of the height maps: 0..0.5 for the height between the limits of the layer, which are in localLight.
void WaterMesh__GetHeightCoord(WaterMesh* self, int x, int y, WaterCell* cell, WaterMeshLayer* layer, Vec2f* out)
{
    float height = cell->height + self->vertices.Pos(x + y * self->xPoints).z;
    float v;
    if (layer->mapType == kWaterMap_Height)
        v = Clamp(height, layer->localLight.x, layer->localLight.y);
    else if (layer->mapType == kWaterMap_NegHeight)
        v = Clamp(-height, layer->localLight.x, layer->localLight.y);
    else if (layer->mapType == kWaterMap_AbsHeight)
        v = Clamp(__builtin_fabsf(height), layer->localLight.x, layer->localLight.y);
    out->y = out->x = (v - layer->localLight.x) * layer->localLight.z;
}

// Texture coordinates of a turbulence map: the slope of the surface times the factors of the layer, which are in localLight.
void WaterMesh__GetTurbulenceCoord(WaterMesh* self, WaterCell* cell, WaterMeshLayer* layer, Vec2f* out)
{
    Vec3f* normal = cell->normals[0];
    float u = Clamp(__builtin_fabsf(normal->x) * layer->localLight.x, 0.0f, 1.0f);
    float v = Clamp(__builtin_fabsf(normal->y) * layer->localLight.y, 0.0f, 1.0f);
    float uWrap = layer->uWrap;
    out->x = 2 * (u * 0.5f * uWrap) - uWrap;
    float vWrap = layer->vWrap;
    out->y = 2 * (v * 0.5f * vWrap) - vWrap;
}

// Pushes the four cells around a point of the mesh.
void WaterMesh__AddImpulseBilinear(WaterMesh* self, const Vec3f* pos, float power)
{
    S32 x0, x1;
    F32 fractionX;
    S32 y0, y1;
    F32 fractionY;
    WaterMesh__SplitGridCoord(&x0, &x1, &fractionX, pos->x, self->invDx);
    WaterMesh__SplitGridCoord(&y0, &y1, &fractionY, pos->y, self->invDy);
    float fx = fractionX;
    float one = 1.0f;
    float fy = fractionY;
    float gx = one - fx;
    power = power * 0.5f;
    float gy = one - fy;
    WaterMesh__SetCellImpulse(self, x0, y0, (gx + gy) * power);
    WaterMesh__SetCellImpulse(self, x1, y0, (fx + gy) * power);
    WaterMesh__SetCellImpulse(self, x0, y1, (gx + fy) * power);
    WaterMesh__SetCellImpulse(self, x1, y1, (fx + fy) * power);
}

// The cell that a position is in, the next one, and the place between the two, 0..1.
void WaterMesh__SplitGridCoord(S32* cell, S32* nextCell, F32* fraction, float pos, float cellsPerUnit)
{
    float t = pos * cellsPerUnit;
    float whole = floorf(t);
    float one = 1.0f;
    *cell = (int)whole;
    *nextCell = (int)floorf(t + one);
    *fraction = t - (float)*cell;
}

// Sets the height of a cell, if it is in the grid and can move.
void WaterMesh__SetCellImpulse(WaterMesh* self, int x, int y, float height)
{
    if (x < 0) return;
    if (x >= self->xPoints) return;
    if (y < 0) return;
    if (y >= self->yPoints) return;
    WaterCell* cell = self->Cell(x, y);
    if (cell->flags & kWaterCell_Fixed) return;
    cell->height = height;
}
}
