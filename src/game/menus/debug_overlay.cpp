// The developer display (DebugOverlay): frame rate, player position, camera, renderer and heap statistics, a log,
// and four outlines near the edge of the screen.
#define OWNS_80058818
#include "game/functions.h"
#include "math/geom.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/menu.h"
#include "game/world.h"

// Counters of the renderer (descriptive name).
struct RenderStats {
    char unk_00[0x48];
    S32 strips;                     // 0x48
    U32 polygons;                   // 0x4C
    char unk_50[0x24];
    S32 shadowTriangles;            // 0x74
    S32 frustumTriangles;           // 0x78
    S32 bonesComputed;              // 0x7C
    S32 bonesUpdated;               // 0x80
    S32 bonesRendered;              // 0x84
};
SIZE_CHECK(RenderStats, 0x88);

// Start of the settings and state of the runtime.
struct RuntimeInfo {
    U32 heapSize;                   // 0x00
    S32 heapHandles;                // 0x04
    GP(void) heapBase;              // 0x08
};

extern "C" {
extern F32 gSecPerTick;             // real length of the frame in seconds
extern F32 lbl_803A9398[];           // field of view, set by Gfx__SetFov
extern F32 lbl_80406F8C;            // 180 / pi
extern RenderStats lbl_803D6B0C;
extern RuntimeInfo gHeapInfo;
extern S32 lbl_803D6C30[];           // count the triangles of the shadows
extern U32 lbl_80404F54;            // polygons since the last full second
extern U32 lbl_80404F58;            // polygons of the second before
extern U32 lbl_80404F5C;            // time of the last full second, in milliseconds
const char* GetCameraName(int type) asm("CameraModeName");
void GetHeapUse(S32* freeBytes, S32* freeHandles, S32* usedBytes, S32* usedHandles) asm("MainHeap__GetStats");
int GetHeapHighWater(int, S32* bytes) asm("MainHeap__GetLowWaterMark");
}

DebugOverlay::~DebugOverlay() {}

// Prepares four items as the left, right, top and bottom edge of a rectangle, one pixel wide. The coordinates are
// for a screen of 640 * 480; right and bottom keep their distance from the edge of a larger one.
void DebugOverlay::LayoutFrame(MenuItem* edges, float left, float right, float top, float bottom, float r, float g, float b) {
    for (int i = 0; i < 4; i++) {
        MenuItem* edge = &edges[i];
        AddChild(edge);
        edge->Init(gWorld->hud->textures, kNoImage, 0, 1, 1);
        edge->SetLayer(0xFFF0);
        edge->SetColor(r, g, b, 1.0f);
        edge->HideSelf();
    }
    edges[0].SetSize(1.0f, GetScreenHeightF() - top - (480.0f - bottom));
    edges[0].SetPos(left, top);
    edges[1].SetSize(1.0f, GetScreenHeightF() - top - (480.0f - bottom));
    edges[1].SetPos(right, top);
    edges[2].SetSize(GetScreenWidthF() - left - (640.0f - right), 1.0f);
    edges[2].SetPos(left, top);
    edges[3].SetSize(GetScreenWidthF() - left - (640.0f - right), 1.0f);
    edges[3].SetPos(left, bottom);
}

void DebugOverlay::Setup() {
    menu.LoadTextures("shell\\shell.dbl");
    menu.BuildRows();
    AddChild(&fpsText);
    AddChild(&cameraText);
    AddChild(&posText);
    AddChild(&velocityText);
    fpsText.SetLineHeight(24.0f);
    fpsText.SetPos(500.0f, 20.0f);
    posText.SetLineHeight(24.0f);
    posText.SetPos(10.0f, 20.0f);
    velocityText.SetLineHeight(24.0f);
    velocityText.SetPos(10.0f, 44.0f);
    cameraText.SetLineHeight(24.0f);
    cameraText.SetPos(360.0f, 20.0f);
    AddChild(&cutsceneText);
    cutsceneText.SetText("Placeholder cut scene");
    cutsceneText.SetLineHeight(60.0f);
    cutsceneText.SetPos(80.0f, 350.0f);
    cutsceneText.HideSelf();
    for (int i = 0; i < 6; i++) {
        AddChild(&statLines[i]);
        statLines[i].SetLineHeight(20.0f);
        statLines[i].SetPos(8.0f, i * 24.0f + 352.0f);
        statLines[i].SetCellWidth(20.0f);
    }
    logStart = 0;
    frame0Shown = 0;
    frame1Shown = 0;
    frame2Shown = 0;
    frame3Shown = 0;
    LayoutFrame(frame0, 20.0f, 615.0f, 40.0f, 450.00003f, 1.0f, 0.0f, 0.0f);
    LayoutFrame(frame1, 20.0f, 620.0f, 20.0f, 460.0f, 0.0f, 1.0f, 1.0f);
    LayoutFrame(frame2, 25.599995f, 614.4f, 35.999992f, 444.0f, 1.0f, 1.0f, 1.0f);
    LayoutFrame(frame3, 32.000008f, 608.0f, 24.000006f, 456.0f, 0.0f, 1.0f, 0.0f);
    ShowFrame0(0);
    ShowFrame1(0);
    ShowFrame2(0);
    ShowFrame3(0);
    ShowAll(0);
    ShowFps(0);
    ShowPos(0);
    ready = 1;
}

// Updates the lines that are on. The angle in radians is computed and not used.
void DebugOverlay::Draw() {
    if (showAll || showFps) fpsText.SetText(CMenuItem__Printf("FPS %3.0f (%.0f)", 1.0f / gSecPerTick, lbl_803A9398[0]));
    if (showAll || showPos) {
        Vec3f pos = gWorld->GetPlayer(0)->pos;
        const Vec3f& p = pos;
        posText.SetText(CMenuItem__Printf("TakPos: X=%.1f Y=%.1f Z=%.1f", p.x, p.y, p.z));
        Vec3f vel = gWorld->GetPlayer(0)->vel;
        Vec3f& v = vel;
        if (Abs(vel.x) < 0.001f) v.x = 0.0f;
        if (Abs(vel.y) < 0.001f) v.y = 0.0f;
        if (Abs(vel.z) < 0.001f) v.z = 0.0f;
        Vec3f forward = gWorld->GetPlayer(0)->rot.Fwd();
        forward.Normalize();
        float degrees = Atan2(-forward.x, -forward.z) * lbl_80406F8C;
        float radians = WrapPi(Rad(degrees));
        velocityText.SetText(CMenuItem__Printf("TakVel: X=%.2f Y=%.2f Z=%.2f Heading=%3.0f", vel.x, vel.y, vel.z, degrees));
    }
    if (showAll || showCamera) cameraText.SetText(CMenuItem__Printf("%s", GetCameraName(gCameraMgr->stack.CurrentId())));
    if (showAll) {
        U32 polygons = lbl_803D6B0C.polygons;
        int strips = lbl_803D6B0C.strips;
        float averageStrip;
        if (polygons) averageStrip = (float)polygons / (float)strips;
        else averageStrip = 0.0f;
        lbl_80404F54 += polygons;
        if (Timer__GetMilliseconds() - lbl_80404F5C > 1000) {
            lbl_80404F5C = Timer__GetMilliseconds();
            lbl_80404F58 = lbl_80404F54;
            lbl_80404F54 = 0;
        }
        statLines[2].SetText(CMenuItem__Printf("Strips/Plys/APPS/PPS: %5ld/%8ld/%3.1f/%8ld", strips, lbl_803D6B0C.polygons,
                                              averageStrip, lbl_80404F58));
        statLines[3].SetText(CMenuItem__Printf("Bones Comp/Updt/Rend: %4ld/%4ld/%4ld", lbl_803D6B0C.bonesComputed,
                                              lbl_803D6B0C.bonesUpdated, lbl_803D6B0C.bonesRendered));
        if (gWorld->showHeap) {
            if (!gHeapInfo.heapBase) {
                statLines[2].SetText("Not using Avalanche memory manager");
            } else {
                S32 freeBytes, freeHandles, usedBytes, usedHandles, highWater;
                GetHeapUse(&freeBytes, &freeHandles, &usedBytes, &usedHandles);
                GetHeapHighWater(0, &highWater);
                statLines[0].SetText(CMenuItem__Printf("Heap:  0x%08x, %d, %d handles", gHeapInfo.heapBase, MainHeap__GetSize(),
                                                      gHeapInfo.heapHandles));
                statLines[1].SetText(CMenuItem__Printf("Free:  %d bytes, %d handles", freeBytes, freeHandles));
                statLines[2].SetText(CMenuItem__Printf("Alloc: %d bytes, %d handles", usedBytes, usedHandles));
                statLines[3].SetText(CMenuItem__Printf("High:  %d bytes (%s)", highWater, MainHeap__IsLowWaterTracked() ? "On" : "Off"));
            }
        }
        if (lbl_803D6C30[0]) {
            statLines[2].SetText(CMenuItem__Printf("Shadow tris/tris in frustum: %d/%d", lbl_803D6B0C.shadowTriangles,
                                                  lbl_803D6B0C.frustumTriangles));
        }
        int first = logStart;
        for (int i = 0; i < 8; i++) {
            int line = (first + i) % 8;
            AddChild(&logLines[line]);
            logLines[line].SetPivot(1.0f, 0.0f);
            logLines[line].SetPos(608.0f, i * 20.0f + 60.0f);
            logLines[line].MenuItem_v45(255, 255, 255, 255);
            logLines[line].SetLineHeight(24.0f);
        }
    }
    MenuItem::Draw();
}

void DebugOverlay::SetLogLine(int i, const char* text) { logLines[i].SetText(text); }

// Switches everything on or off.
void DebugOverlay::DebugOverlay_v103() {
    if (!showAll) {
        ShowAll(1);
        fn_80052418(0, 1);
    } else {
        ShowAll(0);
        fn_80052418(0, 0);
    }
}

void DebugOverlay::ShowAll(int on) {
    showAll = on;
    if (on) {
        for (int i = 0; i < 6; i++) statLines[i].ShowSelf();
        for (int i = 0; i < 8; i++) logLines[i].ShowSelf();
        fpsText.ShowSelf();
        posText.ShowSelf();
        velocityText.ShowSelf();
        cameraText.ShowSelf();
    } else {
        for (int i = 0; i < 6; i++) statLines[i].HideSelf();
        for (int i = 0; i < 8; i++) logLines[i].HideSelf();
        fpsText.HideSelf();
        posText.HideSelf();
        velocityText.HideSelf();
        cameraText.HideSelf();
    }
}

void DebugOverlay::ToggleFps() {
    if (!showFps) ShowFps(1);
    else ShowFps(0);
}

void DebugOverlay::ShowFps(int on) {
    showFps = on;
    if (on) fpsText.ShowSelf();
    else fpsText.HideSelf();
}

void DebugOverlay::TogglePos() {
    if (!showPos) ShowPos(1);
    else ShowPos(0);
}

void DebugOverlay::ShowPos(int on) {
    showPos = on;
    if (on) {
        posText.ShowSelf();
        velocityText.ShowSelf();
    } else {
        posText.HideSelf();
        velocityText.HideSelf();
    }
}

void DebugOverlay::ShowFrame(int on, MenuItem* edges, S32* shown) {
    *shown = on;
    for (int i = 0; i < 4; i++) {
        if (*shown) edges[i].ShowSelf();
        else edges[i].HideSelf();
    }
}

void DebugOverlay::ShowFrame0(int on) { ShowFrame(on, frame0, &frame0Shown); }
void DebugOverlay::ShowFrame1(int on) { ShowFrame(on, frame1, &frame1Shown); }
void DebugOverlay::ShowFrame2(int on) { ShowFrame(on, frame2, &frame2Shown); }
void DebugOverlay::ShowFrame3(int on) { ShowFrame(on, frame3, &frame3Shown); }
