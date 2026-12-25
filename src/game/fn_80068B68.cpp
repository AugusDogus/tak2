#include "port/types.h"
#include "math/vec.h"
struct Player;
// Camera mode: node of a camera's mode ring, vptr at +0xc.
struct Mode {
    GP(Mode) next;
    GP(Mode) prev;
    S32 id;
    virtual void v0();
    virtual void v1();
    virtual void Enter();                  // +0x18
    virtual void Init();                   // +0x20
    void SetId(int n) { id = n; }
    void Insert(Mode* n)
    {
        Mode* nx = next;
        next = n;
        n->prev = this;
        n->next = nx;
        if (nx) {
            nx->prev = n;
        } else {
            n->next = this;
            prev = n;
        }
    }
};
struct Mat33 {
    F32 m[9];
    Mat33& operator=(const Mat33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Modes {
    char p0[0x10];
    GP(Mode) cur;                          // +0x10
    void Add(Mode* n)
    {
        if (cur) {
            cur->Insert(n);
        } else {
            cur = n;
            n->Enter();
        }
        n->Init();
    }
};
struct HudBase {
    char p0[0x198];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125();
    virtual void Refresh();                // +0x3f8
};
struct Camera;
struct Behavior;
struct DisplayInfo { char p0[0x18]; F32 fov; };
extern "C" {
extern GP(Camera) gCameraMgr;            // player cameras
extern GP(char) gConsole;              // settings
extern GP(char) gSurfaces;              // material names
extern DisplayInfo gScreenWidth;
extern char lbl_803D61C4[];
extern char lbl_8036B148[], FCB_MassMovement__vtable[], FCB_CollisionSphere__vtable[], FCB_DoubleCollisionSphere__vtable[], FCB_LineOfSite__vtable[],
    lbl_8036E7E8[], FCB_SplineBased__vtable[];        // camera behaviour vtables
int fn_801C1D78(void*, const char*);
int CConsole_BindFloat(float, void*, const char*, const char*, F32*, int, int, int, int);
int CConsole_ExecFile(void*, const char*);
void fn_802B3F2C(float);
void fn_80100168(void*, Player*);
void fn_80101320(void*, Player*, float, float, float);
void fn_800FC350(void*);
void fn_800FF80C(void*);
void fn_80102178(void*, Player*);
void fn_80106D1C(void*, int, float);
int fn_80106BA0(void*, int, Behavior*, float, float);
int CSurfaceTable_FindType(void*, const char*, int);
HudBase* fn_8005F8AC(void);
int fn_80214620(void*, int);               // camera mode switch
void fn_8010F108(Player*, int);
void fn_801CD4A8(void*, Camera*, const char*);
void CameraLOD__SetCamera(void*, int, Camera*);
void MeshLOD__Initialize(void*, int, const char*);
void fn_802809E4(void*, int, Camera*);
}
struct Camera {
    char p0[0x40];
    Vec3f pos;
    Mat33 rot;
    Modes modes;                           // +0x70
    S32 hasSaved;                          // +0x84
    F32 blend, now;
    char p90[4];
    Vec3f pos2;
    Mat33 rot2;
    char pc4[0xe0 - 0xc4];
    Modes& GetModes() { return modes; }
    void SetMode(int mode)
    {
        if (fn_80214620(&modes, mode)) {
            now = 0.0f;
            if (hasSaved) {
                now = blend;
                pos2 = pos;
                rot2 = rot;
            }
        }
    }
};
static inline Camera* Cam(int i) { char* c = (char*)(i * sizeof(Camera)); c += (int)PORT_ADDR(gCameraMgr); return PORT_PTR(Camera, c); }
// Behaviours of the flexible camera (FCB_*), vptr at +4.
struct Behavior {
    F32 time;
    GP(char) vt;
    Behavior() { time = 0.0f; }
};
struct FollowPlayer : Behavior {
    GP(Player) player;
    FollowPlayer(Player* p) { vt = lbl_8036B148; player = p; }
};
struct LookPlayer : Behavior {
    GP(Player) player;
    LookPlayer(Player* p) { vt = lbl_8036E7E8; player = p; }
};
struct MassMovement : Behavior {
    F32 a, b, c;
    char p14[0xc];
    MassMovement(float x, float y, float z) { vt = FCB_MassMovement__vtable; a = x; b = y; c = z; }
};
struct CollisionSphere : Behavior {
    F32 radius;
    char pc[0x3c];
    S32 ignore;
    CollisionSphere(float r) { vt = FCB_CollisionSphere__vtable; radius = r; ignore = CSurfaceTable_FindType(gSurfaces, "CamNoCollide", -1); }
};
struct DoubleCollisionSphere : CollisionSphere {
    F32 lo, hi;
    DoubleCollisionSphere(float r, float l, float h) : CollisionSphere(r) { vt = FCB_DoubleCollisionSphere__vtable; lo = l; hi = h; }
};
struct LineOfSight : Behavior {
    F32 a, b;
    LineOfSight(float x, float y) { vt = FCB_LineOfSite__vtable; a = x; b = y; }
};
struct SplineBased : Behavior {
    GP(const char) name;
    F32 offset;
    SplineBased() { vt = FCB_SplineBased__vtable; }
    SplineBased(const char* n, float o) { vt = FCB_SplineBased__vtable; offset = o; name = n; }
};
struct Mode1 : Mode { char p10[0x5c - 0x10]; S32 on; char p60[0x198 - 0x60]; void SetOn(int v) { on = v; } };
struct Mode2 : Mode { char p10[0x34 - 0x10]; GP(Player) player; char p38[4]; };
struct Mode3 : Mode { char p10[0x34 - 0x10]; GP(Player) player; F32 f38, f3c, f40, f44, f48, f4c; char p50[0xc]; };
struct Mode4 : Mode { char p10[0x34]; };
struct Mode5 : Mode { char p10[0x34]; };
struct Mode6 : Mode { char p10[0x10]; };
struct Mode9 : Mode { char p10[0x50]; };
struct Mode10 : Mode { GP(Player) player; char p14[0x260 - 0x14]; };
struct Mode11 : Mode { char p10[0x34]; };
struct Mode12 : Mode { char p10[0x28]; };
struct Mode13 : Mode { GP(Player) player; char p14[0x12c - 0x14]; };
struct Mode14 : Mode { GP(Player) player; char p14[0x6c - 0x14]; };
struct Mode15 : Mode { char p10[0xb4 - 0x10]; };
struct Mode16 : Mode { GP(Player) player; char p14[0x58 - 0x14]; };
struct Mode17 : Mode { char p10[0x410 - 0x10]; };
struct Mode18 : Mode { F32 f10; char p14[8]; GP(Player) player; Vec3f offset; char p2c[0xc]; };
struct Mode20 : Mode { char p10[0x14]; };
struct LevelInfo { S32 p0; S32 world; char p8[8]; U32 players; char p14[4]; S32 views; char p1c[4]; S32 state; };
struct Game {
    char p0[0x3a0];
    GP(LevelInfo) info;                    // +0x3a0
    char p3a4[0x3dc - 0x3a4];
    GP(Player) players[2];                 // +0x3dc
    char p3e4[0x1c08 - 0x3e4];
    F32 fov, fov0;                         // +0x1c08
    char p1c10[0x1dd0 - 0x1c10];
    Mode17 mode17[2];                      // +0x1dd0
    Mode3 mode3[2];                        // +0x25f0
    Mode18 mode18[2];                      // +0x26a8
    Mode1 mode1[2];                        // +0x2718
    Mode2 mode2[2];                        // +0x2a48
    Mode20 mode20[2];                      // +0x2ac0
    Mode4 mode4[2];                        // +0x2b08
    Mode9 mode9[2];                        // +0x2b90
    Mode5 mode5[2];                        // +0x2c50
    Mode6 mode6[2];                        // +0x2cd8
    Mode10 mode10[2];                      // +0x2d18
    Mode11 mode11[2];                      // +0x31d8
    Mode12 mode12[2];                      // +0x3260
    Mode13 mode13[2];                      // +0x32d0
    Mode14 mode14[2];                      // +0x3528
    Mode15 mode15[2];                      // +0x3600
    Mode16 mode16[2];                      // +0x3768
    char lod[0x50];                        // +0x3818
    S32 cameraMode, f386c, f3870;          // +0x3868
};

// Camera setup for every player: field of view (x0.8 with two players), the camera modes of each player
// (added to the camera's mode ring, ids and constants set), the flexible camera's behaviours and the first
// mode for the level, then the cameras are registered for the actor and mesh LOD.
extern "C" int fn_80068B68(Game* self)
{
    const char* sec = "Display";
    self->fov = gScreenWidth.fov;
    self->fov0 = gScreenWidth.fov;
    fn_801C1D78(gConsole, sec);
    CConsole_BindFloat(1.0f, gConsole, sec, "FieldOfView", &self->fov, 0, 0, -1, 0);
    CConsole_ExecFile(gConsole, sec);
    if ((S32)self->info->players == 2) self->fov *= 0.8f;
    fn_802B3F2C(self->fov);
    fn_801C1D78(gConsole, sec);
    for (unsigned i = 0; i < self->info->players; i++) {
        Cam(i)->GetModes().Add(&self->mode1[i]);
        Cam(i)->GetModes().Add(&self->mode2[i]);
        Cam(i)->GetModes().Add(&self->mode3[i]);
        Cam(i)->GetModes().Add(&self->mode17[i]);
        Cam(i)->GetModes().Add(&self->mode18[i]);
        Cam(i)->GetModes().Add(&self->mode20[i]);
        Cam(i)->GetModes().Add(&self->mode4[i]);
        Cam(i)->GetModes().Add(&self->mode5[i]);
        Cam(i)->GetModes().Add(&self->mode6[i]);
        Cam(i)->GetModes().Add(&self->mode9[i]);
        Cam(i)->GetModes().Add(&self->mode10[i]);
        Cam(i)->GetModes().Add(&self->mode11[i]);
        Cam(i)->GetModes().Add(&self->mode12[i]);
        Cam(i)->GetModes().Add(&self->mode13[i]);
        Cam(i)->GetModes().Add(&self->mode14[i]);
        Cam(i)->GetModes().Add(&self->mode15[i]);
        Cam(i)->GetModes().Add(&self->mode16[i]);
        self->mode4[i].SetId(4);
        fn_80100168(&self->mode5[i], self->players[i]);
        self->mode17[i].SetId(0x11);
        self->mode18[i].SetId(0x12);
        self->mode18[i].player = self->players[i];
        self->mode18[i].offset.Set(0.0f, 0.5f, 0.0f);
        self->mode18[i].f10 = -0.5f;
        self->mode1[i].SetId(1);
        fn_80101320(&self->mode1[i], self->players[i], 3.0f, 1.0f, 0.0f);
        self->mode1[i].SetOn(1);
        self->mode3[i].SetId(3);
        self->mode3[i].player = self->players[i];
        self->mode3[i].f38 = 3.0f;
        self->mode3[i].f3c = 3.0f;
        self->mode3[i].f40 = 4.0f;
        self->mode3[i].f44 = 7.0f;
        self->mode3[i].f48 = 1.0f;
        self->mode3[i].f4c = 0.5f;
        self->mode10[i].SetId(10);
        self->mode10[i].player = self->players[i];
        fn_800FC350(&self->mode10[i]);
        self->mode11[i].SetId(11);
        fn_800FF80C(&self->mode11[i]);
        self->mode12[i].SetId(12);
        self->mode13[i].SetId(13);
        self->mode13[i].player = self->players[i];
        self->mode14[i].SetId(14);
        self->mode14[i].player = self->players[i];
        self->mode6[i].SetId(6);
        fn_80102178(&self->mode6[i], self->players[i]);
        self->mode16[i].SetId(16);
        self->mode16[i].player = self->players[i];
        self->mode2[i].player = self->players[i];
        self->mode2[i].SetId(2);
        self->mode20[i].SetId(20);
        self->mode9[i].SetId(9);
        self->mode15[i].SetId(15);
        self->cameraMode = 10;
        self->f386c = 0;
        fn_80106D1C(&self->mode15[i], 12, 0.0f);
        switch (self->info->world) {
        case 2:
        case 8:
        case 0x15:
        case 0x26:
        case 0x27:
            self->cameraMode = 15;
            fn_80106BA0(&self->mode15[i], 3, new FollowPlayer(self->players[i]), 1.0f, 0.0f);
            fn_80106BA0(&self->mode15[i], 7, new MassMovement(0.06f, 0.9f, 1.8f), 1.0f, 0.0f);
            fn_80106BA0(&self->mode15[i], 4, new CollisionSphere(0.5f), 1.0f, 0.0f);
            fn_80106BA0(&self->mode15[i], 5, new MassMovement(0.1f, 0.9f, 1.0f), 1.0f, 0.0f);
            fn_80106BA0(&self->mode15[i], 6, new MassMovement(0.1f, 0.8f, 1.0f), 1.0f, 0.0f);
            fn_80106BA0(&self->mode15[i], 10, new DoubleCollisionSphere(1.0f, 2.1f, 0.75f), 1.0f, 0.0f);
            fn_80106BA0(&self->mode15[i], 2, new LineOfSight(2.0f, 0.0f), 0.5f, 0.0f);
        case 0x14:
            fn_80106BA0(&self->mode15[i], 0, new LookPlayer(self->players[i]), 1.0f, 0.0f);
            fn_80106BA0(&self->mode15[i], 1, new SplineBased("target", 12.0f), 1.0f, 0.0f);
            {
                SplineBased* b = new SplineBased;
                b->name = "camera";
                b->offset = -2.0f;
                fn_80106BA0(&self->mode15[i], 2, b, 0.5f, 0.0f);
            }
            break;
        case 0x19:
        case 0x1a:
        case 0x1b:
            self->cameraMode = 14;
            break;
        case 0x1c:
            self->cameraMode = 16;
            break;
        case 0x34:
            switch (self->info->state) {
            case 5:
                self->cameraMode = 10;
                if (fn_8005F8AC()) fn_8005F8AC()->Refresh();
                break;
            case 1:
                self->cameraMode = 10;
                break;
            case 7:
                self->cameraMode = 10;
                break;
            }
            break;
        case 0x10:
        case 0x12:
        case 0x13:
            self->cameraMode = 10;
            break;
        default:
            self->cameraMode = 10;
            break;
        }
        self->f3870 = self->f386c;
        Cam(i)->SetMode(self->cameraMode);
        fn_8010F108(self->players[i], 1);
    }
    fn_801CD4A8(self->lod, gCameraMgr, "ActorLOD");
    if (self->info->views == 2) CameraLOD__SetCamera(self->lod, 1, &gCameraMgr[1]);
    MeshLOD__Initialize(lbl_803D61C4, self->info->views, "MeshLOD");
    fn_802809E4(lbl_803D61C4, 0, gCameraMgr);
    if (self->info->views == 2) fn_802809E4(lbl_803D61C4, 1, &gCameraMgr[1]);
    return 1;
}
